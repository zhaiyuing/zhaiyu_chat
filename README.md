# 宅鱼聊天（zhaiyu chat）
一个面向本地学习的 C/S 架构即时通讯项目，包含 Qt 桌面客户端和基于 Node.js / gRPC / C++ 的服务端集群。
项目当前面向 Windows 本地调试；启动前需要准备 MySQL、Redis，并复制示例配置文件到真实配置文件中。

## 功能
- 邮箱验证码注册
- 邮箱 + 密码登录
- 忘记密码 / 重置密码
- 联系人列表
- 好友申请与认证
- 一对一文本聊天
- 基于 StatusServer 的多 ChatServer 选点和负载感知

## 技术栈
- 客户端：Qt、C++11/14/17
- 接入层：Boost.Beast + Boost.Asio、HTTP
- 验证服务：Node.js、gRPC-js、Redis、Nodemailer
- 聊天 / 状态服务：C++、gRPC、Protobuf、MySQL、Redis

## 目录结构
```
.
├── README.md
├── .gitattributes
├── .gitignore
├── zhaiyuchat_client              # Qt 桌面客户端
│   ├── zhaiyuchat.pro
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── chatdialog.cpp
│   ├── chatpage.cpp
│   ├── registerdialog.cpp
│   ├── resetdialog.cpp
│   ├── style/stylesheet.qss
│   ├── res/                       # 头像、图标、气泡素材等
│   └── config.example.ini
└── zhaiyuchat_server              # 服务端
    ├── VerifyServer               # Node.js 验证码服务
    │   ├── package.json
    │   ├── server.js
    │   ├── proto.js
    │   ├── email.js
    │   ├── redis.js
    │   ├── const.js
    │   ├── message.proto
    │   └── config.example.json
    ├── GateServer                  # 接入网关
    │   ├── GateServer.cpp
    │   ├── CServer.cpp
    │   ├── HttpConnection.cpp
    │   ├── LogicSystem.cpp
    │   ├── config.example.ini
    │   └── vcxproj
    ├── ChatServer                  # 聊天逻辑服务
    │   ├── ChatServer.cpp
    │   ├── CServer.cpp
    │   ├── CSession.cpp
    │   ├── LogicSystem.cpp
    │   ├── UserMgr.cpp
    │   ├── MysqlDao.cpp
    │   ├── RedisMgr.cpp
    │   ├── config.example.ini
    │   └── vcxproj
    └── StatusServer                 # 状态 / 路由 / Token 校验
        ├── StatusServiceImpl.cpp
        ├── StatusServer.cpp
        ├── MysqlDao.cpp
        ├── RedisMgr.cpp
        ├── DistLock.cpp
        ├── config.example.ini
        └── vcxproj
```

## 架构
```mermaid
flowchart LR
    A[Qt Client] -->|HTTP| B[GateServer]
    A -->|TCP 长连接| B
    B -->|gRPC| C[VerifyServer]
    B -->|gRPC| D[StatusServer]
    B -->|SQL / Redis| E[MySQL / Redis]
    D -->|SQL / Redis| E
    D -->|gRPC| F[ChatServer]
    F -->|SQL / Redis| E
```
- GateServer 负责 HTTP 注册、登录、验证码、重置密码，以及 TCP 消息接入
- StatusServer 负责获取 ChatServer 地址、Token 校验、在线用户路由
- ChatServer 负责好友、聊天消息、在线会话管理
- VerifyServer 负责邮箱验证码生成与发送

## 环境要求
- Windows 10/11
- Qt 6 + Qt Creator
- Visual Studio 2022
- Node.js
- MySQL
- Redis

## 准备配置
项目根目录已忽略真实配置，请按下列步骤复制示例文件：
```bash
# 服务端通用配置
cp zhaiyuchat_server/GateServer/config.example.ini zhaiyuchat_server/GateServer/config.ini
cp zhaiyuchat_server/ChatServer/config.example.ini zhaiyuchat_server/ChatServer/config.ini
cp zhaiyuchat_server/StatusServer/config.example.ini zhaiyuchat_server/StatusServer/config.ini

# Node.js 验证服务配置
cp zhaiyuchat_server/VerifyServer/config.example.json zhaiyuchat_server/VerifyServer/config.json

# 客户端配置
cp zhaiyuchat_client/config.example.ini zhaiyuchat_client/config.ini
```
请确保所有配置文件里的 MySQL、Redis、服务端口地址都改成你本机环境。

## 本地启动步骤
1. 启动 MySQL，创建对应业务库后检查连接信息。
2. 启动 Redis，确认端口和密码与配置文件一致。
3. 进入 `zhaiyuchat_server/VerifyServer`，安装依赖并启动 Node 服务：
   ```bash
   cd zhaiyuchat_server/VerifyServer
   npm install
   npm run serve
   ```
4. 用 Visual Studio 2022 打开并运行：
   - `zhaiyuchat_server/GateServer`
   - `zhaiyuchat_server/StatusServer`
   - `zhaiyuchat_server/ChatServer`
5. 用 Qt Creator 打开 `zhaiyuchat_client/zhaiyuchat.pro`，配置运行目录为 `zhaiyuchat_client`，然后运行客户端。

## 客户端配置说明
客户端通过 `config.ini` 连接网关，默认示例如下：
```ini
[GateServer]
host=localhost
port=8080
```
登录成功后，客户端会使用 StatusServer 返回的 ChatServer 地址建立 TCP 长连接，后续聊天消息通过该长连接收发。

## 注意事项
- 本项目为学习项目，不建议直接暴露到公网使用。
- 请勿将真实配置、数据库密码、邮箱账号、Token 策略等敏感信息提交到版本库。
- 仓库中的图片和部分依赖二进制文件受 Git LFS 管理，克隆时请确保 Git LFS 已安装并拉取完成。
- 若你只需要本地运行，建议先复制一份 `config.example.*` 后再修改配置，不要把真实配置写成 `config.example.*`。

## 常见问题
- **启动客户端后连接失败**：先确认 GateServer、StatusServer、ChatServer、VerifyServer 是否都已启动，再检查 `config.ini` 里的端口和 IP。
- **注册时收不到验证码**：检查 VerifyServer 的邮件配置和 Redis 连接是否正常。
- **聊天异常断开**：查看 ChatServer 日志，确认 Token 是否失效、用户是否被踢下线。
