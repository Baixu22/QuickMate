# QuickMate

Windows 截图 + LLM 识图工具，支持 Win7 x64 及以上系统。

## 功能概览

| 功能 | 说明 |
|---|---|
| **截图发送 LLM** | `Ctrl+1` 截图，自动发送到配置的大模型 API 进行识图分析 |
| **LLM 地址切换** | 设置面板中自由修改 Base URL，适配任意 OpenAI 兼容 API |
| **模型选择** | 设置面板中自由修改模型名称 |
| **API Key 预设解锁** | 内置预设 API Key，通过密码对话框解锁，无需手动输入长 Key |
| **粘贴模式** | 自动检测 / 剪贴板 / 模拟输入 三种模式 |
| **虚拟桌面快捷键** | `Alt+1~4` 或 `Alt+F1~F4` 快速切换虚拟桌面 |
| **悬浮球** | 桌面悬浮球，快速触发功能 |
| **放大镜截图** | 截图时支持像素级放大镜精确定位 |

## 推荐 API 服务

本工具兼容 OpenAI `/v1/chat/completions` 接口规范，推荐使用：

**[火山引擎豆包大模型](https://www.volcengine.com/product/doubao)**

1. 访问 [火山引擎控制台](https://console.volcengine.com/ark) 注册账号
2. 开通模型服务，获取 API Key
3. 在 QuickMate 设置中填入 Base URL 和 API Key

默认使用火山引擎豆包模型，你也可以在设置面板切换为其他兼容服务。

## 构建

### 环境要求

- Visual Studio（需包含 MSVC C++ x64 工具链）
- 静态 OpenSSL 库（已预编译在 `third_party/openssl-1.1.1w-msvc-static/`）

构建脚本会自动查找 MSVC 安装位置（支持 VS 2017/2019/2022），无需手动配置路径。

### 编译

```bat
cd QuickMate.Win32
build_win7_release.bat
```

产物：`dist_win7_x64/QuickMate.exe`

### 重新编译 OpenSSL（通常不需要）

```bat
cd QuickMate.Win32
build_openssl_static_msvc.bat
```

## 项目结构

```
QuickMate.Win32/
├── src/
│   ├── main.cpp                 # 主程序：窗口、设置、截图、LLM 调用
│   ├── OpenSSLHttpClient.cpp    # 基于 OpenSSL 的 HTTPS 客户端
│   └── Win7Compat.cpp           # Win7 兼容层
├── include/
│   └── OpenSSLHttpClient.h
├── third_party/
│   └── openssl-1.1.1w-msvc-static/  # 静态 OpenSSL（编译产物）
├── app.ico / app.rc
├── CMakeLists.txt
├── build.bat / build_win7_release.bat
└── .gitignore
```

## 配置

配置文件保存在 `%AppData%/QuickMate/win7.ini`。

| 配置项 | 说明 | 默认值 |
|---|---|---|
| `apiKey` | API 密钥 | (空，可通过解锁按钮预设) |
| `baseUrl` | API 基础地址 | 火山引擎默认地址 |
| `model` | 模型名称 | 豆包 Lite 模型 |
| `screenshotKey` | 截图快捷键（虚拟键码） | `'1'` |
| `screenshotModifiers` | 截图修饰键 | `MOD_CONTROL` |
| `forcePasteKey` | 强制粘贴快捷键 | `'2'` |
| `forcePasteModifiers` | 强制粘贴修饰键 | `MOD_CONTROL` |
| `forcePasteMode` | 粘贴模式: 0=自动 1=剪贴板 2=模拟输入 | `2` |
| `desktopHotkeyModifier` | 桌面快捷键修饰键 | `MOD_ALT` |
| `desktopHotkeyKeySet` | 桌面快捷键组: 0=1/2/3/4 1=F1/F2/F3/F4 | `0` |

默认 Base URL 和 Model 定义在 `src/main.cpp` 顶部的 `kDefaultBaseUrl`、`kDefaultModel` 常量中。

## LLM 地址切换

在设置面板中直接修改 **Base URL** 即可切换 API 地址。支持任意 OpenAI 兼容接口。

## 模型选择

在设置面板中修改 **Model** 字段即可切换模型。

## API Key 预设解锁

程序内置了预设 API Key，用户无需手动输入长 Key：

1. 打开设置面板
2. 点击 **解锁 API** 按钮
3. 输入预设密码
4. API Key 自动填入并保存

如需修改预设 Key 或添加新密码，编辑 `src/main.cpp` 中的 `GetUnlockApiKeyForPassword` 函数。

## 技术栈

- **语言**: C++17
- **编译器**: MSVC (Visual Studio)
- **UI**: Win32 API (纯原生，无第三方 UI 库)
- **网络**: OpenSSL 1.1.1w (静态链接)
- **图形**: DirectX 11 / GDI+ / Magnification API
- **运行时**: /MT 静态链接，Win7 x64 安全导入
