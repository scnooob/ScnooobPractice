#!/usr/bin/env python3
"""
MCP Python Sandbox SSE Server
Provides a secure Python code execution environment via MCP protocol over SSE transport
Listens on port 7000 and integrates with RikkaHub via Caddy reverse proxy
"""

import asyncio
import json
import logging
import os
import signal
import sys
import time
from contextlib import asynccontextmanager
from io import StringIO
from typing import Any, Dict, Optional

from fastapi import FastAPI, Header, HTTPException, Request
from fastapi.middleware.cors import CORSMiddleware
from fastapi.responses import StreamingResponse
from RestrictedPython import compile_restricted, safe_globals
from RestrictedPython.Guards import guarded_iter_unpack_sequence, safe_builtins

# 配置日志
logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s - %(name)s - %(levelname)s - %(message)s'
)
logger = logging.getLogger(__name__)

# 从环境变量加载配置
API_KEY = os.getenv("API_KEY", "")
PORT = int(os.getenv("PORT", "7000"))
HOST = os.getenv("HOST", "0.0.0.0")
MEMORY_LIMIT_MB = int(os.getenv("MEMORY_LIMIT_MB", "256"))
MAX_TIMEOUT = int(os.getenv("MAX_TIMEOUT", "60"))

# MCP 服务器信息
SERVER_NAME = "mcp-python-sandbox"
SERVER_VERSION = "1.0.0"


# 应用生命周期管理
@asynccontextmanager
async def lifespan(app: FastAPI):
    """FastAPI 应用启动和关闭时的处理"""
    logger.info(f"Starting {SERVER_NAME} v{SERVER_VERSION}")
    logger.info(f"Listening on {HOST}:{PORT}")
    if API_KEY:
        logger.info("API Key authentication enabled")
    else:
        logger.warning("API Key authentication disabled - not secure for production!")
    yield
    logger.info(f"Shutting down {SERVER_NAME}")


# 创建 FastAPI 应用
app = FastAPI(
    title=SERVER_NAME,
    version=SERVER_VERSION,
    description="MCP Python Sandbox with SSE transport",
    lifespan=lifespan
)

# 配置 CORS - 允许 RikkaHub 跨域调用
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],  # 生产环境应该限制具体域名
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)


def verify_api_key(x_api_key: Optional[str] = Header(None)) -> None:
    """
    验证 API Key
    如果设置了 API_KEY 环境变量，则要求请求头包含正确的 X-API-Key
    """
    if not API_KEY:  # 如果未设置 API_KEY，跳过验证
        return
    
    if not x_api_key or x_api_key != API_KEY:
        logger.warning(f"Unauthorized access attempt with key: {x_api_key}")
        raise HTTPException(status_code=401, detail="Invalid or missing API key")


class PythonSandbox:
    """
    Python 代码安全沙箱执行器
    使用 RestrictedPython 限制危险操作
    """
    
    def __init__(self, memory_limit_mb: int = 256):
        self.memory_limit_mb = memory_limit_mb
        
        # 配置安全的全局变量
        self.safe_globals = {
            '__builtins__': self._get_safe_builtins(),
            '_getiter_': iter,
            '_iter_unpack_sequence_': guarded_iter_unpack_sequence,
            '__name__': 'restricted_module',
            '__metaclass__': type,
        }
    
    def _get_safe_builtins(self) -> Dict[str, Any]:
        """
        返回安全的内置函数集合
        移除危险函数如 open, exec, eval, __import__ 等
        """
        safe_builtins_dict = safe_builtins.copy()
        
        # 移除危险的内置函数
        dangerous_builtins = [
            'open', 'compile', 'exec', 'eval', '__import__',
            'input', 'breakpoint', 'exit', 'quit', 'help',
            'license', 'copyright', 'credits'
        ]
        
        for builtin in dangerous_builtins:
            safe_builtins_dict.pop(builtin, None)
        
        # 添加安全的内置函数
        safe_builtins_dict.update({
            'print': print,
            'range': range,
            'len': len,
            'str': str,
            'int': int,
            'float': float,
            'bool': bool,
            'list': list,
            'dict': dict,
            'set': set,
            'tuple': tuple,
            'abs': abs,
            'min': min,
            'max': max,
            'sum': sum,
            'sorted': sorted,
            'enumerate': enumerate,
            'zip': zip,
            'map': map,
            'filter': filter,
            'reversed': reversed,
            'any': any,
            'all': all,
            'round': round,
            'pow': pow,
            'divmod': divmod,
        })
        
        return safe_builtins_dict
    
    async def execute(self, code: str, timeout: int = 10) -> Dict[str, Any]:
        """
        在沙箱中执行 Python 代码
        
        Args:
            code: 要执行的 Python 代码
            timeout: 执行超时时间（秒）
        
        Returns:
            包含执行结果的字典，包括 success, output, error 等字段
        """
        # 限制超时时间
        timeout = max(1, min(timeout, MAX_TIMEOUT))
        
        start_time = time.time()
        
        try:
            # 使用 RestrictedPython 编译代码
            byte_code = compile_restricted(
                code,
                filename='<user_code>',
                mode='exec'
            )
            
            # 检查编译错误
            if byte_code.errors:
                error_msg = "\n".join(byte_code.errors)
                logger.warning(f"Code compilation errors: {error_msg}")
                return {
                    "success": False,
                    "output": "",
                    "error": f"Compilation Error:\n{error_msg}",
                    "execution_time": 0
                }
            
            # 捕获标准输出
            old_stdout = sys.stdout
            sys.stdout = captured_output = StringIO()
            
            try:
                # 在单独的线程中执行以支持超时
                loop = asyncio.get_event_loop()
                await asyncio.wait_for(
                    loop.run_in_executor(
                        None,
                        self._execute_code,
                        byte_code.code,
                        self.safe_globals.copy()
                    ),
                    timeout=timeout
                )
                
                output = captured_output.getvalue()
                execution_time = time.time() - start_time
                
                logger.info(f"Code executed successfully in {execution_time:.2f}s")
                return {
                    "success": True,
                    "output": output,
                    "error": None,
                    "execution_time": execution_time
                }
                
            except asyncio.TimeoutError:
                execution_time = time.time() - start_time
                error_msg = f"Execution timeout after {timeout} seconds"
                logger.warning(error_msg)
                return {
                    "success": False,
                    "output": captured_output.getvalue(),
                    "error": error_msg,
                    "execution_time": execution_time
                }
                
            except Exception as e:
                execution_time = time.time() - start_time
                error_msg = f"{type(e).__name__}: {str(e)}"
                logger.warning(f"Code execution error: {error_msg}")
                return {
                    "success": False,
                    "output": captured_output.getvalue(),
                    "error": error_msg,
                    "execution_time": execution_time
                }
                
            finally:
                sys.stdout = old_stdout
                
        except Exception as e:
            execution_time = time.time() - start_time
            error_msg = f"Unexpected error: {type(e).__name__}: {str(e)}"
            logger.error(error_msg)
            return {
                "success": False,
                "output": "",
                "error": error_msg,
                "execution_time": execution_time
            }
    
    def _execute_code(self, byte_code, globals_dict):
        """
        执行字节码
        在单独的函数中以便在线程池中执行
        """
        exec(byte_code, globals_dict)


# 创建沙箱实例
sandbox = PythonSandbox(memory_limit_mb=MEMORY_LIMIT_MB)


@app.get("/health")
async def health_check():
    """
    健康检查端点
    用于监控服务状态
    """
    return {
        "status": "healthy",
        "server": SERVER_NAME,
        "version": SERVER_VERSION,
        "port": PORT
    }


@app.post("/sse")
async def sse_endpoint(request: Request, x_api_key: Optional[str] = Header(None)):
    """
    MCP SSE 传输端点
    接收 MCP 请求并通过 SSE 返回响应
    """
    # 验证 API Key
    verify_api_key(x_api_key)
    
    try:
        # 读取请求体
        body = await request.json()
        logger.info(f"Received MCP request: {body.get('method', 'unknown')}")
        
        # 处理 MCP 请求
        response = await handle_mcp_request(body)
        
        # 使用 SSE 格式返回响应
        async def event_generator():
            # SSE 格式: data: {...}\n\n
            yield f"data: {json.dumps(response)}\n\n"
        
        return StreamingResponse(
            event_generator(),
            media_type="text/event-stream",
            headers={
                "Cache-Control": "no-cache",
                "Connection": "keep-alive",
                "X-Accel-Buffering": "no",  # 禁用 nginx 缓冲
            }
        )
        
    except json.JSONDecodeError:
        logger.error("Invalid JSON in request body")
        raise HTTPException(status_code=400, detail="Invalid JSON")
    except Exception as e:
        logger.error(f"Error processing SSE request: {str(e)}")
        raise HTTPException(status_code=500, detail=str(e))


async def handle_mcp_request(request: Dict[str, Any]) -> Dict[str, Any]:
    """
    处理 MCP 协议请求
    实现 initialize, tools/list, tools/call 等方法
    """
    method = request.get("method")
    request_id = request.get("id")
    params = request.get("params", {})
    
    # 基础响应结构
    response = {
        "jsonrpc": "2.0",
        "id": request_id
    }
    
    try:
        if method == "initialize":
            # 返回服务器信息和能力
            response["result"] = {
                "protocolVersion": "1.0.0",
                "serverInfo": {
                    "name": SERVER_NAME,
                    "version": SERVER_VERSION
                },
                "capabilities": {
                    "tools": {
                        "listChanged": False
                    }
                }
            }
            
        elif method == "tools/list":
            # 返回可用工具列表
            response["result"] = {
                "tools": [
                    {
                        "name": "execute_python",
                        "description": "Execute Python code in a restricted sandbox environment. "
                                     "Supports basic Python operations with security restrictions. "
                                     "Dangerous modules (os, sys, subprocess, etc.) are disabled.",
                        "inputSchema": {
                            "type": "object",
                            "properties": {
                                "code": {
                                    "type": "string",
                                    "description": "Python code to execute"
                                },
                                "timeout": {
                                    "type": "integer",
                                    "description": f"Execution timeout in seconds (1-{MAX_TIMEOUT})",
                                    "default": 10,
                                    "minimum": 1,
                                    "maximum": MAX_TIMEOUT
                                }
                            },
                            "required": ["code"]
                        }
                    }
                ]
            }
            
        elif method == "tools/call":
            # 执行工具调用
            tool_name = params.get("name")
            tool_arguments = params.get("arguments", {})
            
            if tool_name == "execute_python":
                code = tool_arguments.get("code")
                timeout = tool_arguments.get("timeout", 10)
                
                if not code:
                    response["error"] = {
                        "code": -32602,
                        "message": "Missing required argument: code"
                    }
                else:
                    # 执行 Python 代码
                    execution_result = await sandbox.execute(code, timeout)
                    
                    # 格式化输出
                    if execution_result["success"]:
                        content_text = f"Execution completed in {execution_result['execution_time']:.2f}s\n\n"
                        if execution_result["output"]:
                            content_text += f"Output:\n{execution_result['output']}"
                        else:
                            content_text += "No output (code executed successfully)"
                    else:
                        content_text = f"Execution failed after {execution_result['execution_time']:.2f}s\n\n"
                        if execution_result["output"]:
                            content_text += f"Output:\n{execution_result['output']}\n\n"
                        content_text += f"Error:\n{execution_result['error']}"
                    
                    response["result"] = {
                        "content": [
                            {
                                "type": "text",
                                "text": content_text
                            }
                        ],
                        "isError": not execution_result["success"]
                    }
            else:
                response["error"] = {
                    "code": -32601,
                    "message": f"Unknown tool: {tool_name}"
                }
                
        else:
            response["error"] = {
                "code": -32601,
                "message": f"Method not found: {method}"
            }
            
    except Exception as e:
        logger.error(f"Error handling MCP request: {str(e)}")
        response["error"] = {
            "code": -32603,
            "message": f"Internal error: {str(e)}"
        }
    
    return response


def signal_handler(signum, frame):
    """处理终止信号"""
    logger.info(f"Received signal {signum}, shutting down...")
    sys.exit(0)


if __name__ == "__main__":
    # 注册信号处理器
    signal.signal(signal.SIGINT, signal_handler)
    signal.signal(signal.SIGTERM, signal_handler)
    
    # 启动服务器
    import uvicorn
    
    uvicorn.run(
        app,
        host=HOST,
        port=PORT,
        log_level="info",
        access_log=True
    )
