# MCP Python Sandbox (SSE Transport)

一个安全的 Python 代码执行沙箱，实现 Model Context Protocol (MCP) 协议，支持通过 Server-Sent Events (SSE) 传输与 RikkaHub 集成。

## 🌟 特性

- **安全执行环境**：使用 RestrictedPython 限制危险操作
- **SSE 传输**：完整支持 MCP SSE 协议
- **资源限制**：内存、CPU 和执行时间限制
- **API 认证**：基于 X-API-Key 的请求认证
- **一键部署**：自动化部署脚本
- **Systemd 集成**：作为系统服务运行，支持自动重启

## 📋 系统要求

- **操作系统**：Ubuntu 20.04+ (或其他支持 systemd 的 Linux 发行版)
- **内存**：至少 512MB RAM
- **CPU**：1 核心或更多
- **Python**：Python 3.8+
- **权限**：需要 root/sudo 权限进行部署

## 🏗️ 架构说明

```
┌─────────────┐      HTTPS       ┌──────────────┐      HTTP        ┌──────────────────┐
│  RikkaHub   │ ────────────────> │    Caddy     │ ───────────────> │  MCP Python      │
│   Client    │    (Port 443)     │ Reverse Proxy│  (Port 7000)    │   Sandbox        │
└─────────────┘                   └──────────────┘                  └──────────────────┘
                                   your-domain.com                    localhost:7000
```

**流程说明：**
1. RikkaHub 通过 HTTPS 访问你的域名 (your-domain.com)
2. Caddy 反向代理将请求转发到本地 7000 端口
3. MCP Python Sandbox 处理请求并执行 Python 代码
4. 结果通过 SSE 返回给 RikkaHub

## 🚀 快速开始

### 1. 克隆仓库

```bash
git clone <your-repo-url>
cd ScnooobPractice/mcp-python-sandbox
```

### 2. 一键部署

```bash
sudo bash deploy.sh
```

部署脚本会自动：
- ✅ 检查系统依赖（Python、pip、venv）
- ✅ 创建虚拟环境并安装依赖
- ✅ 生成安全的 API Key
- ✅ 配置 systemd 服务
- ✅ 启动并启用服务（开机自启）
- ✅ 显示配置信息

### 3. 验证部署

```bash
# 检查服务状态
systemctl status mcp-python-sandbox

# 测试健康检查
curl http://localhost:7000/health
```

### 4. 本地测试

```bash
# 安装测试依赖
pip3 install requests

# 运行测试脚本
python3 test_local.py
```

## ⚙️ 配置

### Caddy 反向代理配置

在你的服务器上编辑 Caddyfile：

```caddy
your-domain.com {
    reverse_proxy localhost:7000
}
```

重启 Caddy：
```bash
sudo systemctl restart caddy
```

### RikkaHub 配置

在 RikkaHub 中添加 MCP 服务器配置：

```json
{
  "mcpServers": {
    "python-sandbox": {
      "url": "https://your-domain.com/sse",
      "transport": "sse",
      "headers": {
        "X-API-Key": "your-api-key-from-config-env"
      }
    }
  }
}
```

**重要提示：**
- 将 `your-domain.com` 替换为你的实际域名
- 将 `your-api-key-from-config-env` 替换为部署时生成的 API Key
- API Key 可在 `/opt/mcp-python-sandbox/config.env` 中找到

### 环境变量

配置文件位于：`/opt/mcp-python-sandbox/config.env`

```bash
# API 认证密钥
API_KEY=your-secure-random-key-here

# 服务器监听配置
PORT=7000
HOST=0.0.0.0

# 沙箱资源限制
MEMORY_LIMIT_MB=256    # 单次执行内存限制
MAX_TIMEOUT=60         # 最大执行超时（秒）
```

修改配置后需要重启服务：
```bash
sudo systemctl restart mcp-python-sandbox
```

## 🔧 MCP 协议实现

### 支持的方法

#### 1. `initialize`
初始化 MCP 连接，返回服务器信息和能力。

**请求示例：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "method": "initialize",
  "params": {
    "protocolVersion": "1.0.0",
    "clientInfo": {
      "name": "client-name",
      "version": "1.0.0"
    }
  }
}
```

**响应示例：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "result": {
    "protocolVersion": "1.0.0",
    "serverInfo": {
      "name": "mcp-python-sandbox",
      "version": "1.0.0"
    },
    "capabilities": {
      "tools": {
        "listChanged": false
      }
    }
  }
}
```

#### 2. `tools/list`
列出所有可用的工具。

**请求示例：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "method": "tools/list"
}
```

**响应示例：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "result": {
    "tools": [
      {
        "name": "execute_python",
        "description": "Execute Python code in a restricted sandbox environment",
        "inputSchema": {
          "type": "object",
          "properties": {
            "code": {
              "type": "string",
              "description": "Python code to execute"
            },
            "timeout": {
              "type": "integer",
              "description": "Execution timeout in seconds (1-60)",
              "default": 10
            }
          },
          "required": ["code"]
        }
      }
    ]
  }
}
```

#### 3. `tools/call`
执行 `execute_python` 工具。

**请求示例：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "method": "tools/call",
  "params": {
    "name": "execute_python",
    "arguments": {
      "code": "print('Hello, World!')",
      "timeout": 10
    }
  }
}
```

**响应示例（成功）：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "result": {
    "content": [
      {
        "type": "text",
        "text": "Execution completed in 0.01s\n\nOutput:\nHello, World!\n"
      }
    ],
    "isError": false
  }
}
```

**响应示例（失败）：**
```json
{
  "jsonrpc": "2.0",
  "id": 1,
  "result": {
    "content": [
      {
        "type": "text",
        "text": "Execution failed after 0.01s\n\nError:\nNameError: name 'undefined_var' is not defined"
      }
    ],
    "isError": true
  }
}
```

## 🔒 安全特性

### RestrictedPython 限制
- ❌ 禁止导入模块（os, sys, subprocess, socket 等）
- ❌ 禁止文件操作（open, file 等）
- ❌ 禁止执行外部命令
- ❌ 禁止访问内部属性（`__dict__`, `__class__` 等）
- ✅ 允许基本数学和字符串操作
- ✅ 允许数据结构操作（list, dict, set 等）

### Systemd 安全沙箱
- **用户隔离**：以 `nobody:nogroup` 运行
- **文件系统保护**：`ProtectSystem=strict`, `ProtectHome=true`
- **临时目录隔离**：`PrivateTmp=true`
- **资源限制**：`MemoryMax=400M`, `CPUQuota=90%`
- **特权限制**：`NoNewPrivileges=true`

### 资源限制
- **内存限制**：每次执行 256MB（可配置）
- **执行超时**：默认 10 秒，最大 60 秒
- **CPU 配额**：systemd 限制 90% CPU 使用

## 📊 使用示例

### 基本计算
```python
# 计算阶乘
def factorial(n):
    if n <= 1:
        return 1
    return n * factorial(n - 1)

print(f"10! = {factorial(10)}")
```

### 数据处理
```python
# 处理列表数据
data = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
result = {
    'sum': sum(data),
    'average': sum(data) / len(data),
    'squares': [x**2 for x in data],
    'evens': [x for x in data if x % 2 == 0]
}

for key, value in result.items():
    print(f"{key}: {value}")
```

### 字符串处理
```python
# 统计单词频率
text = "hello world hello python world"
words = text.split()
freq = {}

for word in words:
    freq[word] = freq.get(word, 0) + 1

for word, count in sorted(freq.items()):
    print(f"{word}: {count}")
```

## 🛠️ 管理命令

### 服务管理
```bash
# 查看服务状态
sudo systemctl status mcp-python-sandbox

# 启动服务
sudo systemctl start mcp-python-sandbox

# 停止服务
sudo systemctl stop mcp-python-sandbox

# 重启服务
sudo systemctl restart mcp-python-sandbox

# 查看实时日志
sudo journalctl -u mcp-python-sandbox -f

# 查看最近 100 行日志
sudo journalctl -u mcp-python-sandbox -n 100
```

### 手动测试
```bash
# 读取 API Key
API_KEY=$(grep API_KEY /opt/mcp-python-sandbox/config.env | cut -d'=' -f2)

# 测试健康检查
curl -H "X-API-Key: $API_KEY" http://localhost:7000/health

# 测试 initialize
curl -X POST http://localhost:7000/sse \
  -H "Content-Type: application/json" \
  -H "X-API-Key: $API_KEY" \
  -d '{
    "jsonrpc": "2.0",
    "id": 1,
    "method": "initialize",
    "params": {}
  }'

# 测试执行 Python 代码
curl -X POST http://localhost:7000/sse \
  -H "Content-Type: application/json" \
  -H "X-API-Key: $API_KEY" \
  -d '{
    "jsonrpc": "2.0",
    "id": 1,
    "method": "tools/call",
    "params": {
      "name": "execute_python",
      "arguments": {
        "code": "print(\"Hello from Python!\")",
        "timeout": 10
      }
    }
  }'
```

## 🐛 故障排查

### 服务无法启动

**检查端口占用：**
```bash
sudo netstat -tuln | grep 7000
# 或
sudo ss -tuln | grep 7000
```

**查看服务日志：**
```bash
sudo journalctl -u mcp-python-sandbox -n 50
```

**检查服务状态：**
```bash
sudo systemctl status mcp-python-sandbox
```

### 权限问题

**检查文件所有者：**
```bash
ls -la /opt/mcp-python-sandbox/
```

**修复权限：**
```bash
sudo chown -R nobody:nogroup /opt/mcp-python-sandbox
sudo chmod 755 /opt/mcp-python-sandbox/server.py
```

### API 认证失败

**检查 API Key：**
```bash
cat /opt/mcp-python-sandbox/config.env | grep API_KEY
```

**验证请求头：**
```bash
# 确保使用正确的 API Key
curl -v -H "X-API-Key: your-api-key" http://localhost:7000/health
```

### Caddy 代理问题

**检查 Caddy 日志：**
```bash
sudo journalctl -u caddy -f
```

**测试本地连接：**
```bash
# 先确保本地 7000 端口正常
curl http://localhost:7000/health

# 再测试通过域名访问
curl https://your-domain.com/health
```

### Python 执行超时

**调整超时配置：**
编辑 `/opt/mcp-python-sandbox/config.env`，增加 `MAX_TIMEOUT` 值：
```bash
MAX_TIMEOUT=120  # 增加到 120 秒
```

重启服务：
```bash
sudo systemctl restart mcp-python-sandbox
```

## 📈 性能监控

### 资源使用统计
```bash
# 查看内存使用
systemctl show mcp-python-sandbox | grep Memory

# 查看 CPU 使用
systemctl show mcp-python-sandbox | grep CPU

# 实时监控
watch -n 1 'ps aux | grep server.py'
```

### 请求日志
```bash
# 查看访问日志
sudo journalctl -u mcp-python-sandbox | grep "Received MCP request"

# 统计请求数量
sudo journalctl -u mcp-python-sandbox | grep "Received MCP request" | wc -l
```

## 📦 文件结构

```
mcp-python-sandbox/
├── server.py                    # MCP SSE 服务器主程序
├── requirements.txt             # Python 依赖
├── deploy.sh                    # 一键部署脚本
├── config.env.example           # 环境变量示例
├── mcp-python-sandbox.service   # systemd 服务配置
├── test_local.py                # 本地测试脚本
└── README.md                    # 本文档
```

**部署后的文件位置：**
```
/opt/mcp-python-sandbox/
├── venv/                        # Python 虚拟环境
├── server.py                    # 服务器程序
├── requirements.txt             # 依赖列表
└── config.env                   # 配置文件（包含 API Key）

/etc/systemd/system/
└── mcp-python-sandbox.service   # systemd 服务文件
```

## 🔄 更新部署

重新部署新版本：
```bash
cd ScnooobPractice/mcp-python-sandbox
git pull
sudo bash deploy.sh
```

部署脚本会自动备份旧版本到 `/opt/mcp-python-sandbox.backup.YYYYMMDD_HHMMSS/`

## 📝 开发调试

### 本地开发模式

```bash
# 创建虚拟环境
python3 -m venv venv
source venv/bin/activate

# 安装依赖
pip install -r requirements.txt

# 设置环境变量（不需要认证）
export API_KEY=""
export PORT=7000

# 运行服务器
python3 server.py
```

### 查看详细日志
```bash
# 修改 server.py 中的日志级别为 DEBUG
# logging.basicConfig(level=logging.DEBUG)

# 或在启动时设置
LOG_LEVEL=DEBUG python3 server.py
```

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📄 许可证

MIT License

## 🔗 相关链接

- [Model Context Protocol (MCP)](https://modelcontextprotocol.io/)
- [RestrictedPython Documentation](https://restrictedpython.readthedocs.io/)
- [FastAPI Documentation](https://fastapi.tiangolo.com/)
- [Server-Sent Events (SSE)](https://developer.mozilla.org/en-US/docs/Web/API/Server-sent_events)

## 💡 常见问题

### Q: 为什么选择 RestrictedPython？
A: RestrictedPython 提供了编译时和运行时的双重安全保护，能有效防止恶意代码执行。

### Q: 可以执行哪些 Python 库？
A: 只能使用 Python 内置函数和数据结构，不能导入任何外部库（包括标准库）。

### Q: 如何增加可用的函数或模块？
A: 编辑 `server.py` 中的 `_get_safe_builtins()` 方法，添加需要的函数到 `safe_builtins_dict`。

### Q: 为什么需要 Caddy？
A: Caddy 提供 HTTPS 支持和反向代理，保护 API Key 在传输过程中不被窃听。

### Q: 可以在 Docker 中运行吗？
A: 可以，但需要注意 systemd 在 Docker 中的兼容性问题。建议直接在主机上部署。

---

**如有问题，请查看日志或提交 Issue。**
