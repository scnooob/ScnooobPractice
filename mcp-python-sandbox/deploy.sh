#!/bin/bash

##############################################################################
# MCP Python Sandbox 一键部署脚本
# 
# 功能：
# - 检查系统环境和依赖
# - 创建虚拟环境并安装依赖
# - 生成安全的 API Key
# - 安装并配置 systemd 服务
# - 启动服务并显示状态
#
# 使用方法：
#   sudo bash deploy.sh
##############################################################################

set -e  # 遇到错误立即退出

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 打印带颜色的信息
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 打印标题
print_header() {
    echo ""
    echo "=============================================="
    echo "$1"
    echo "=============================================="
    echo ""
}

# 错误处理
error_exit() {
    print_error "$1"
    exit 1
}

##############################################################################
# 前置检查
##############################################################################

print_header "MCP Python Sandbox 部署脚本"

# 检查是否以 root 运行
if [[ $EUID -ne 0 ]]; then
   error_exit "此脚本必须以 root 权限运行。请使用: sudo bash deploy.sh"
fi

print_info "检查 root 权限... OK"

# 获取脚本所在目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
print_info "脚本目录: $SCRIPT_DIR"

# 目标安装目录
INSTALL_DIR="/opt/mcp-python-sandbox"
SERVICE_NAME="mcp-python-sandbox"
SERVICE_FILE="/etc/systemd/system/${SERVICE_NAME}.service"

##############################################################################
# 检查依赖
##############################################################################

print_header "检查系统依赖"

# 检查 Python 3
if ! command -v python3 &> /dev/null; then
    error_exit "Python 3 未安装。请先安装: apt-get install python3"
fi
PYTHON_VERSION=$(python3 --version)
print_success "Python 已安装: $PYTHON_VERSION"

# 检查 pip
if ! command -v pip3 &> /dev/null; then
    print_warning "pip3 未安装，正在安装..."
    apt-get update
    apt-get install -y python3-pip || error_exit "pip3 安装失败"
fi
print_success "pip3 已安装"

# 检查 python3-venv
if ! dpkg -l | grep -q python3-venv; then
    print_warning "python3-venv 未安装，正在安装..."
    apt-get install -y python3-venv || error_exit "python3-venv 安装失败"
fi
print_success "python3-venv 已安装"

##############################################################################
# 检查端口占用
##############################################################################

print_header "检查端口 7000"

if netstat -tuln 2>/dev/null | grep -q ":7000 " || ss -tuln 2>/dev/null | grep -q ":7000 "; then
    print_warning "端口 7000 已被占用"
    print_info "正在尝试停止现有的 ${SERVICE_NAME} 服务..."
    systemctl stop ${SERVICE_NAME} 2>/dev/null || true
    sleep 2
    
    if netstat -tuln 2>/dev/null | grep -q ":7000 " || ss -tuln 2>/dev/null | grep -q ":7000 "; then
        print_error "端口 7000 仍被占用，请手动检查："
        echo "  netstat -tuln | grep :7000"
        echo "  或"
        echo "  ss -tuln | grep :7000"
        error_exit "部署终止"
    fi
fi
print_success "端口 7000 可用"

##############################################################################
# 创建安装目录
##############################################################################

print_header "准备安装目录"

if [ -d "$INSTALL_DIR" ]; then
    print_warning "目录 $INSTALL_DIR 已存在"
    print_info "备份旧版本..."
    BACKUP_DIR="${INSTALL_DIR}.backup.$(date +%Y%m%d_%H%M%S)"
    mv "$INSTALL_DIR" "$BACKUP_DIR" || error_exit "备份失败"
    print_success "旧版本已备份到: $BACKUP_DIR"
fi

print_info "创建目录: $INSTALL_DIR"
mkdir -p "$INSTALL_DIR" || error_exit "创建目录失败"
print_success "目录创建成功"

##############################################################################
# 复制文件
##############################################################################

print_header "复制项目文件"

print_info "复制 server.py..."
cp "$SCRIPT_DIR/server.py" "$INSTALL_DIR/" || error_exit "复制 server.py 失败"

print_info "复制 requirements.txt..."
cp "$SCRIPT_DIR/requirements.txt" "$INSTALL_DIR/" || error_exit "复制 requirements.txt 失败"

print_success "文件复制完成"

##############################################################################
# 创建虚拟环境
##############################################################################

print_header "创建 Python 虚拟环境"

cd "$INSTALL_DIR"

print_info "创建虚拟环境..."
python3 -m venv venv || error_exit "创建虚拟环境失败"
print_success "虚拟环境创建成功"

print_info "升级 pip..."
venv/bin/pip install --upgrade pip > /dev/null || error_exit "升级 pip 失败"

print_info "安装 Python 依赖（这可能需要几分钟）..."
venv/bin/pip install -r requirements.txt || error_exit "安装依赖失败"
print_success "依赖安装完成"

##############################################################################
# 配置环境变量
##############################################################################

print_header "配置环境变量"

CONFIG_FILE="$INSTALL_DIR/config.env"

if [ -f "$CONFIG_FILE" ]; then
    print_warning "配置文件 $CONFIG_FILE 已存在，保留原有配置"
else
    print_info "生成新的配置文件..."
    
    # 生成随机 API Key (32 字节，base64 编码)
    API_KEY=$(openssl rand -base64 32 | tr -d "=+/" | cut -c1-32)
    
    cat > "$CONFIG_FILE" <<EOF
# MCP Python Sandbox Configuration
# Generated at: $(date)

# API Key for authentication
API_KEY=$API_KEY

# Server listening configuration
PORT=7000
HOST=0.0.0.0

# Sandbox resource limits
MEMORY_LIMIT_MB=256
MAX_TIMEOUT=60
EOF
    
    print_success "配置文件创建成功"
    print_info "API Key: $API_KEY"
fi

##############################################################################
# 安装 systemd 服务
##############################################################################

print_header "安装 systemd 服务"

print_info "复制服务文件到: $SERVICE_FILE"
cp "$SCRIPT_DIR/${SERVICE_NAME}.service" "$SERVICE_FILE" || error_exit "复制服务文件失败"

print_info "设置文件权限..."
chmod 644 "$SERVICE_FILE"
chmod 755 "$INSTALL_DIR/server.py"
chown -R nobody:nogroup "$INSTALL_DIR"

print_info "重新加载 systemd..."
systemctl daemon-reload || error_exit "systemd reload 失败"

print_success "systemd 服务安装成功"

##############################################################################
# 启动服务
##############################################################################

print_header "启动服务"

print_info "启用服务（开机自启）..."
systemctl enable ${SERVICE_NAME} || error_exit "启用服务失败"

print_info "启动服务..."
systemctl start ${SERVICE_NAME} || error_exit "启动服务失败"

# 等待服务启动
sleep 3

print_info "检查服务状态..."
if systemctl is-active --quiet ${SERVICE_NAME}; then
    print_success "服务启动成功！"
else
    error_exit "服务启动失败，请查看日志: journalctl -u ${SERVICE_NAME} -n 50"
fi

##############################################################################
# 测试服务
##############################################################################

print_header "测试服务"

print_info "测试健康检查端点..."
sleep 2  # 等待服务完全就绪

if curl -s -f http://localhost:7000/health > /dev/null; then
    print_success "健康检查通过"
    HEALTH_RESPONSE=$(curl -s http://localhost:7000/health)
    echo "  响应: $HEALTH_RESPONSE"
else
    print_warning "健康检查失败，但服务可能仍在启动中"
fi

##############################################################################
# 显示部署信息
##############################################################################

print_header "部署完成"

# 读取 API Key
if [ -f "$CONFIG_FILE" ]; then
    source "$CONFIG_FILE"
fi

echo -e "${GREEN}✓${NC} MCP Python Sandbox 已成功部署！"
echo ""
echo "服务信息："
echo "  - 服务名称: ${SERVICE_NAME}"
echo "  - 监听地址: 0.0.0.0:7000"
echo "  - 安装目录: ${INSTALL_DIR}"
echo "  - 配置文件: ${CONFIG_FILE}"
echo ""
echo "API 认证："
echo "  - API Key: ${API_KEY:-未设置}"
echo ""
echo "常用命令："
echo "  - 查看状态: systemctl status ${SERVICE_NAME}"
echo "  - 查看日志: journalctl -u ${SERVICE_NAME} -f"
echo "  - 重启服务: systemctl restart ${SERVICE_NAME}"
echo "  - 停止服务: systemctl stop ${SERVICE_NAME}"
echo ""
echo "RikkaHub 配置示例："
echo '  {'
echo '    "mcpServers": {'
echo '      "python-sandbox": {'
echo '        "url": "https://your-domain.com/sse",'
echo '        "transport": "sse",'
echo '        "headers": {'
echo "          \"X-API-Key\": \"${API_KEY:-your-api-key}\""
echo '        }'
echo '      }'
echo '    }'
echo '  }'
echo ""
echo "本地测试："
echo "  curl -H \"X-API-Key: ${API_KEY}\" http://localhost:7000/health"
echo ""
print_success "部署完成！"
