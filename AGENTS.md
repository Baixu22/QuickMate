# AGENTS.md

AI 协作者使用本项目的指南。

## 项目概述

QuickMate 是一个 Win32 C++17 桌面应用，核心功能：截图 → 发送 LLM API → 显示/粘贴结果。

## 构建命令

```bat
cd QuickMate.Win32
build_win7_release.bat
```

- 编译器：MSVC (`D:\dev_c++\VC\Auxiliary\Build\vcvars64.bat`)
- 产物：`dist_win7_x64/QuickMate.exe`
- OpenSSL 静态库已预编译在 `third_party/openssl-1.1.1w-msvc-static/`

## 源代码结构

```
src/
├── main.cpp                 # 全部 UI + 业务逻辑 (~5200 行)
├── OpenSSLHttpClient.cpp    # HTTPS 客户端（TLS/SSL 握手、HTTP 请求）
└── Win7Compat.cpp           # Win7 兼容层
include/
└── OpenSSLHttpClient.h
```

**main.cpp 内部结构（按行号）：**

| 行号范围 | 模块 |
|---|---|
| 1-50 | 头文件、Magnification API 兼容 shim |
| 294-310 | `AppConfig` 结构体 + `kDefaultBaseUrl` / `kDefaultModel` 常量 |
| 409-476 | `LoadConfig()` — 从 `%AppData%/QuickMate/win7.ini` 读取 |
| 477-507 | `SaveConfig()` — 保存到 ini |
| 1260-1340 | 截图放大镜窗口 |
| 1600-1800 | 诊断日志 |
| 1800-2200 | 剪贴板 / 粘贴处理 |
| 2200-2440 | 虚拟桌面管理 |
| 2444-3650 | **设置面板**（SettingsControls、解锁对话框、保存逻辑） |
| 3650-4000 | 设置面板窗口过程 |
| 4000-4500 | 截图窗口（区域选择） |
| 4500-5000 | 悬浮球 + 结果窗口 |
| 5000-5195 | WinMain 入口、托盘图标、消息循环 |

## 修改指南

### 修改默认 API 地址 / 默认模型

编辑 `src/main.cpp` 顶部常量：

```cpp
static const char* kDefaultBaseUrl = "https://ark.cn-beijing.volces.com/api/v3";
static const char* kDefaultModel = "doubao-seed-2-0-lite-260215";
```

整个项目中引用默认值的地方全部使用这两个常量，无需逐处修改。

### 修改 API Key 预设解锁密码

编辑 `src/main.cpp` 中 `GetUnlockApiKeyForPassword()` 函数（约第 2476 行）：

```cpp
static const char* GetUnlockApiKeyForPassword(const wchar_t* password) {
    if (wcscmp(password, L"你的密码") == 0) return "你的-api-key";
    // 添加更多密码...
    return nullptr;  // 密码错误返回 nullptr
}
```

### 修改热键

在设置面板 UI 中修改，或编辑 `AppConfig` 结构体中的默认值。

### 添加新的配置项

1. 在 `AppConfig` 结构体中添加字段
2. 在 `LoadConfig()` 中添加解析逻辑
3. 在 `SaveConfig()` 中添加写入逻辑
4. 如需 UI，在设置面板创建函数中添加控件

## 架构约定

- **纯 Win32 API**：无第三方 UI 库（无 Qt、无 wxWidgets、无 ImGui）
- **配置格式**：INI 风格 (`key=value`)，存储在 `%AppData%/QuickMate/win7.ini`
- **日志**：`%LocalAppData%/QuickMate/` 目录，通过 `AppLog()` 函数
- **网络**：HTTP/1.1 over OpenSSL TLS，接口对标 OpenAI `/v1/chat/completions`
- **窗口类**：注册名以 `QuickMate` 为前缀（`QuickMate`、`QuickMateSettings`、`QuickMateScreenshot` 等）
- **单实例**：通过 Mutex (`Local\QuickMate.Win32.SingleInstance`) + Lock 文件保证

## 注意

- 不要引入额外 UI 框架依赖
- 域名逻辑保持在 `src/` 中，不要在 `include/` 中放业务代码
- 编译产物 (`build_msvc/`、`dist_win7_x64/`) 在 `.gitignore` 中
- `third_party/openssl-1.1.1w-msvc-static/` 是编译产物，不要手动修改
