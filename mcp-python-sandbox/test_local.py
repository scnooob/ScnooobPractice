#!/usr/bin/env python3
"""
MCP Python Sandbox 本地测试脚本

测试所有 MCP 方法和工具调用
需要在部署后运行
"""

import json
import os
import sys
import time
from pathlib import Path

try:
    import requests
except ImportError:
    print("错误: 需要安装 requests 库")
    print("运行: pip install requests")
    sys.exit(1)


# 颜色输出
class Colors:
    GREEN = '\033[92m'
    RED = '\033[91m'
    YELLOW = '\033[93m'
    BLUE = '\033[94m'
    CYAN = '\033[96m'
    RESET = '\033[0m'
    BOLD = '\033[1m'


def print_header(text):
    """打印测试标题"""
    print(f"\n{Colors.BOLD}{Colors.CYAN}{'='*60}{Colors.RESET}")
    print(f"{Colors.BOLD}{Colors.CYAN}{text}{Colors.RESET}")
    print(f"{Colors.BOLD}{Colors.CYAN}{'='*60}{Colors.RESET}\n")


def print_success(text):
    """打印成功信息"""
    print(f"{Colors.GREEN}✓ {text}{Colors.RESET}")


def print_error(text):
    """打印错误信息"""
    print(f"{Colors.RED}✗ {text}{Colors.RESET}")


def print_info(text):
    """打印普通信息"""
    print(f"{Colors.BLUE}ℹ {text}{Colors.RESET}")


def print_result(data):
    """格式化打印 JSON 结果"""
    print(f"{Colors.YELLOW}{json.dumps(data, indent=2, ensure_ascii=False)}{Colors.RESET}")


def load_config():
    """加载配置文件"""
    config_paths = [
        "/opt/mcp-python-sandbox/config.env",
        "./config.env",
        "../config.env"
    ]
    
    for config_path in config_paths:
        if os.path.exists(config_path):
            print_info(f"从 {config_path} 加载配置")
            config = {}
            with open(config_path) as f:
                for line in f:
                    line = line.strip()
                    if line and not line.startswith('#') and '=' in line:
                        key, value = line.split('=', 1)
                        config[key.strip()] = value.strip()
            return config
    
    print_error("未找到配置文件")
    return {}


def test_health(base_url, headers):
    """测试健康检查端点"""
    print_header("测试 1: 健康检查")
    
    try:
        response = requests.get(f"{base_url}/health", headers=headers, timeout=5)
        
        if response.status_code == 200:
            print_success(f"健康检查通过 (HTTP {response.status_code})")
            print_result(response.json())
            return True
        else:
            print_error(f"健康检查失败 (HTTP {response.status_code})")
            return False
    except Exception as e:
        print_error(f"健康检查异常: {e}")
        return False


def send_mcp_request(base_url, headers, method, params=None):
    """发送 MCP 请求"""
    request_data = {
        "jsonrpc": "2.0",
        "id": 1,
        "method": method,
        "params": params or {}
    }
    
    try:
        response = requests.post(
            f"{base_url}/sse",
            headers={**headers, "Content-Type": "application/json"},
            json=request_data,
            timeout=30
        )
        
        if response.status_code == 200:
            # 解析 SSE 响应
            text = response.text
            if text.startswith("data: "):
                json_text = text[6:].strip()
                return json.loads(json_text)
            else:
                print_error(f"无效的 SSE 格式: {text[:100]}")
                return None
        else:
            print_error(f"HTTP 错误 {response.status_code}: {response.text}")
            return None
            
    except Exception as e:
        print_error(f"请求异常: {e}")
        return None


def test_initialize(base_url, headers):
    """测试 initialize 方法"""
    print_header("测试 2: Initialize 方法")
    
    response = send_mcp_request(base_url, headers, "initialize", {
        "protocolVersion": "1.0.0",
        "clientInfo": {
            "name": "test-client",
            "version": "1.0.0"
        }
    })
    
    if response and "result" in response:
        print_success("Initialize 成功")
        print_result(response["result"])
        return True
    else:
        print_error("Initialize 失败")
        if response:
            print_result(response)
        return False


def test_tools_list(base_url, headers):
    """测试 tools/list 方法"""
    print_header("测试 3: Tools/List 方法")
    
    response = send_mcp_request(base_url, headers, "tools/list")
    
    if response and "result" in response:
        print_success("Tools/List 成功")
        print_result(response["result"])
        return True
    else:
        print_error("Tools/List 失败")
        if response:
            print_result(response)
        return False


def test_execute_python(base_url, headers, code, description, timeout=10):
    """测试 execute_python 工具"""
    print(f"\n{Colors.BOLD}测试代码: {description}{Colors.RESET}")
    print(f"{Colors.YELLOW}代码:{Colors.RESET}")
    print(f"{Colors.CYAN}{code}{Colors.RESET}")
    
    response = send_mcp_request(base_url, headers, "tools/call", {
        "name": "execute_python",
        "arguments": {
            "code": code,
            "timeout": timeout
        }
    })
    
    if response and "result" in response:
        result = response["result"]
        is_error = result.get("isError", False)
        
        if not is_error:
            print_success("执行成功")
        else:
            print_error("执行失败")
        
        print(f"\n{Colors.YELLOW}结果:{Colors.RESET}")
        for content in result.get("content", []):
            if content.get("type") == "text":
                print(content.get("text"))
        
        return not is_error
    else:
        print_error("工具调用失败")
        if response:
            print_result(response)
        return False


def test_all_python_executions(base_url, headers):
    """测试所有 Python 执行示例"""
    print_header("测试 4: Execute Python 工具")
    
    test_cases = [
        {
            "code": "print('Hello, MCP Sandbox!')",
            "description": "简单打印"
        },
        {
            "code": """
# 计算斐波那契数列
def fibonacci(n):
    if n <= 1:
        return n
    return fibonacci(n-1) + fibonacci(n-2)

for i in range(10):
    print(f"fibonacci({i}) = {fibonacci(i)}")
""",
            "description": "递归函数 - 斐波那契数列"
        },
        {
            "code": """
# 列表推导式和数据处理
numbers = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
squares = [n**2 for n in numbers]
evens = [n for n in numbers if n % 2 == 0]

print(f"原始列表: {numbers}")
print(f"平方列表: {squares}")
print(f"偶数列表: {evens}")
print(f"总和: {sum(numbers)}")
""",
            "description": "列表操作和推导式"
        },
        {
            "code": """
# 字典和字符串处理
text = "Hello World Python Sandbox"
word_count = {}

for word in text.split():
    word_count[word] = word_count.get(word, 0) + 1

print("单词统计:")
for word, count in sorted(word_count.items()):
    print(f"  {word}: {count}")
""",
            "description": "字典和字符串处理"
        },
        {
            "code": """
# 数学计算
import math

# 这应该失败，因为 math 未被允许
result = math.sqrt(16)
print(f"sqrt(16) = {result}")
""",
            "description": "测试限制 - 禁止导入模块（预期失败）"
        },
        {
            "code": """
# 尝试打开文件（应该失败）
with open('/etc/passwd', 'r') as f:
    print(f.read())
""",
            "description": "测试限制 - 禁止文件操作（预期失败）"
        },
        {
            "code": """
# 无限循环测试（会超时）
while True:
    pass
""",
            "description": "测试超时限制（预期超时）",
            "timeout": 3
        },
    ]
    
    success_count = 0
    total_count = len(test_cases)
    
    for i, test_case in enumerate(test_cases, 1):
        result = test_execute_python(
            base_url,
            headers,
            test_case["code"],
            f"{i}/{total_count} - {test_case['description']}",
            test_case.get("timeout", 10)
        )
        
        # 某些测试预期会失败
        if "预期失败" in test_case["description"] or "预期超时" in test_case["description"]:
            if not result:
                print_info("(这是预期的失败，测试通过)")
                success_count += 1
        elif result:
            success_count += 1
        
        time.sleep(0.5)  # 避免请求过快
    
    print(f"\n{Colors.BOLD}执行测试总结: {success_count}/{total_count} 通过{Colors.RESET}")
    return success_count == total_count


def main():
    """主测试函数"""
    print(f"{Colors.BOLD}{Colors.GREEN}")
    print("╔════════════════════════════════════════════════════════════╗")
    print("║        MCP Python Sandbox 本地测试脚本                    ║")
    print("╚════════════════════════════════════════════════════════════╝")
    print(f"{Colors.RESET}")
    
    # 加载配置
    config = load_config()
    api_key = config.get("API_KEY", "")
    port = config.get("PORT", "7000")
    
    # 设置连接信息
    base_url = f"http://localhost:{port}"
    headers = {}
    
    if api_key:
        headers["X-API-Key"] = api_key
        print_info(f"使用 API Key: {api_key}")
    else:
        print_info("未设置 API Key（无认证模式）")
    
    print_info(f"测试服务器: {base_url}")
    print()
    
    # 运行测试
    tests = [
        ("健康检查", lambda: test_health(base_url, headers)),
        ("Initialize", lambda: test_initialize(base_url, headers)),
        ("Tools/List", lambda: test_tools_list(base_url, headers)),
        ("Execute Python", lambda: test_all_python_executions(base_url, headers)),
    ]
    
    results = []
    for test_name, test_func in tests:
        try:
            result = test_func()
            results.append((test_name, result))
        except KeyboardInterrupt:
            print(f"\n{Colors.YELLOW}测试被用户中断{Colors.RESET}")
            sys.exit(1)
        except Exception as e:
            print_error(f"测试 {test_name} 发生异常: {e}")
            results.append((test_name, False))
    
    # 打印测试总结
    print_header("测试总结")
    
    passed = sum(1 for _, result in results if result)
    total = len(results)
    
    for test_name, result in results:
        if result:
            print_success(f"{test_name}")
        else:
            print_error(f"{test_name}")
    
    print()
    if passed == total:
        print(f"{Colors.GREEN}{Colors.BOLD}所有测试通过！({passed}/{total}){Colors.RESET}")
        return 0
    else:
        print(f"{Colors.YELLOW}{Colors.BOLD}部分测试失败: {passed}/{total} 通过{Colors.RESET}")
        return 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        print(f"\n{Colors.YELLOW}测试被中断{Colors.RESET}")
        sys.exit(1)
