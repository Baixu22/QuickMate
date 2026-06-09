#include <winsock2.h>
#include <windows.h>
#include <windowsx.h>
#include <tchar.h>
#include <shellapi.h>
#include <commctrl.h>
#include <shlobj.h>
#include <gdiplus.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <uxtheme.h>

// MinGW magnification.h compatibility shim.
#ifndef MAG_DLL_LOADED
#define MAG_DLL_LOADED
#ifndef WC_MAGNIFIER
#define WC_MAGNIFIER L"Magnifier"
#endif
typedef struct { float v[3][3]; } MAGTRANSFORM_T;
typedef struct { UINT width; UINT height; void* format; UINT stride; UINT offset; size_t cbSize; } MAGIMAGEHEADER_T;
typedef BOOL (CALLBACK* MAGCALLBACK)(HWND,void*,MAGIMAGEHEADER_T,void*,MAGIMAGEHEADER_T,RECT,RECT,HRGN);
static HMODULE s_magModule = nullptr;
static BOOL (WINAPI* s_MagInitialize)(void) = nullptr;
static BOOL (WINAPI* s_MagUninitialize)(void) = nullptr;
static BOOL (WINAPI* s_MagSetWindowSource)(HWND,RECT) = nullptr;
static BOOL (WINAPI* s_MagSetWindowTransform)(HWND,MAGTRANSFORM_T*) = nullptr;
static BOOL (WINAPI* s_MagSetImageScalingCallback)(HWND,MAGCALLBACK) = nullptr;
static void LoadMagnificationApi() {
    if (s_magModule) return;
    s_magModule = LoadLibraryW(L"Magnification.dll");
    if (!s_magModule) return;
    *(void**)&s_MagInitialize = (void*)GetProcAddress(s_magModule, "MagInitialize");
    *(void**)&s_MagUninitialize = (void*)GetProcAddress(s_magModule, "MagUninitialize");
    *(void**)&s_MagSetWindowSource = (void*)GetProcAddress(s_magModule, "MagSetWindowSource");
    *(void**)&s_MagSetWindowTransform = (void*)GetProcAddress(s_magModule, "MagSetWindowTransform");
    *(void**)&s_MagSetImageScalingCallback = (void*)GetProcAddress(s_magModule, "MagSetImageScalingCallback");
}
#define MagInitialize() (LoadMagnificationApi(), s_MagInitialize ? s_MagInitialize() : FALSE)
#define MagUninitialize() (s_MagUninitialize ? s_MagUninitialize() : FALSE)
#define MagSetWindowSource(h,r) (s_MagSetWindowSource ? s_MagSetWindowSource(h,r) : FALSE)
#define MagSetWindowTransform(h,t) (s_MagSetWindowTransform ? s_MagSetWindowTransform(h,t) : FALSE)
#define MagSetImageScalingCallback(h,c) (s_MagSetImageScalingCallback ? s_MagSetImageScalingCallback(h,(MAGCALLBACK)c) : FALSE)
#endif
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <cctype>
#include <cstring>
#include <cstdio>
#include <cwchar>
#include <ctime>
#include <climits>
#include <cfloat>
#include <cassert>
#include <exception>
#include <stdexcept>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <queue>
#include <stack>
#include <list>
#include <deque>
#include <array>
#include <tuple>
#include <utility>
#include <iterator>
#include <numeric>
#include <iosfwd>
#include <ios>
#include <istream>
#include <ostream>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <streambuf>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cwchar>
#include <clocale>
#include <codecvt>
#include <regex>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <future>
#include <condition_variable>
#include <ratio>
#include <ctime>
#include <initializer_list>
#include <type_traits>
#include <typeinfo>
#include <typeindex>
#include <memory>
#include <scoped_allocator>
#include <new>
#include <limits>
#include <exception>
#include <stdexcept>
#include <system_error>
#include <cassert>
#include <cerrno>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cinttypes>
#include <cuchar>
#include <cwctype>
#include <clocale>
#include <cmath>
#include <complex>
#include <valarray>
#include <numeric>
#include <random>
#include <ratio>
#include <cfenv>
#include <cstring>
#include <cuchar>
#include <cwchar>
#include <cwctype>
#include <algorithm>
#include <functional>
#include <vector>
#include <list>
#include <deque>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <bitset>
#include <array>
#include <tuple>
#include <utility>
#include <iterator>
#include <initializer_list>
#include <type_traits>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include <future>
#include <condition_variable>
#include <ratio>
#include <random>
#include <complex>
#include <valarray>
#include <numeric>
#include <cfenv>
#include <cmath>
#include <iosfwd>
#include <ios>
#include <istream>
#include <ostream>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <streambuf>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cwchar>
#include <clocale>
#include <codecvt>
#include <regex>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <future>
#include <condition_variable>
#include <ratio>
#include <ctime>
#include <initializer_list>
#include <type_traits>
#include <typeinfo>
#include <typeindex>
#include <memory>
#include <scoped_allocator>
#include <new>
#include <limits>
#include <exception>
#include <stdexcept>
#include <system_error>
#include <cassert>
#include <cerrno>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cinttypes>
#include <cuchar>
#include <cwctype>
#include <clocale>
#include <cmath>
#include <complex>
#include <valarray>
#include <numeric>
#include <random>
#include <ratio>
#include <cfenv>
#include <cstring>
#include <cuchar>
#include <cwchar>
#include <cwctype>
#include <algorithm>
#include <functional>
#include <vector>
#include <list>
#include <deque>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <bitset>
#include <array>
#include <tuple>
#include <utility>
#include <iterator>
#include <initializer_list>
#include <type_traits>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include <future>
#include <condition_variable>
#include <ratio>
#include <random>
#include <complex>
#include <valarray>
#include <numeric>
#include <cfenv>
#include <cmath>
#include "OpenSSLHttpClient.h"
#include <algorithm>
#include <mutex>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstdio>

// Win7 鍏煎璁℃椂鍣細QueryPerformanceCounter 鏇夸唬 std::chrono::steady_clock
// 鍥犱负 MSVC 鐨?steady_clock 搴曞眰鍙兘璋冪敤 Win8+ 鐨?GetSystemTimePreciseAsFileTime
struct Win7Timer {
    LARGE_INTEGER start;
    static LARGE_INTEGER freq;
    Win7Timer() { QueryPerformanceCounter(&start); }
    long elapsed_ms() const {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        return (long)((now.QuadPart - start.QuadPart) * 1000 / freq.QuadPart);
    }
};
LARGE_INTEGER Win7Timer::freq = []() { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "imm32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "uxtheme.lib")

// ==================== 閰嶇疆绠＄悊 ====================
static const char* kDefaultBaseUrl = "https://ark.cn-beijing.volces.com/api/v3";
static const char* kDefaultModel = "doubao-seed-2-0-lite-260215";

enum class PasteMode { AutoDetect = 0, Clipboard = 1, SimulateInput = 2 };

struct AppConfig {
    std::string apiKey;
    std::string baseUrl = kDefaultBaseUrl;
    std::string model = kDefaultModel;
    int screenshotKey = '1';
    int screenshotModifiers = MOD_CONTROL;
    int forcePasteKey = '2';
    int forcePasteModifiers = MOD_CONTROL;
    PasteMode forcePasteMode = PasteMode::SimulateInput;
    int desktopHotkeyModifier = MOD_ALT; // Ctrl, Alt, or Shift.
    int desktopHotkeyKeySet = 0; // 0=1/2/3/4, 1=F1/F2/F3/F4.
};

struct SaveConfigResult {
    bool ok = false;
    std::string path;
    std::string error;
};

// ==================== 鍏ㄥ眬鍙橀噺 ====================
static HWND g_hwnd = nullptr;
static AppConfig g_config;
static HICON g_hIcon = nullptr;
static NOTIFYICONDATAW g_nid = {0};
static HANDLE g_singleInstanceMutex = nullptr;
static HANDLE g_singleInstanceLockFile = INVALID_HANDLE_VALUE;
static bool g_settingsOpen = false;
static HWND g_settingsHwnd = nullptr;
static std::string g_lastResult;
static std::string g_lastError;
static std::string g_lastTiming;
static bool g_isProcessing = false;
static std::mutex g_resultMutex;
static ULONG_PTR g_gdiplusToken = 0;

// AI 缁撴灉
static std::string g_aiResultText;
static std::string g_aiTimingSummary;
static bool g_aiIsError = false;
static HWND g_resultWindowHwnd = nullptr;
static HWND g_floatingBallHwnd = nullptr;
static std::atomic<bool> g_aiStreaming{false};
static std::mutex g_aiStreamMutex;
static std::string g_aiStreamText;
static bool g_aiStreamComplete = false;

// Native Win32 desktop switching. Desktop 0 is always the user's original desktop.
static const int kVirtualDesktopCount = 4;
static HDESK g_virtualDesktops[kVirtualDesktopCount] = {nullptr};
static HANDLE g_virtualExplorers[kVirtualDesktopCount] = {nullptr};
static int g_currentVirtualDesktop = 0;
static bool g_virtualDesktopsInitialized = false;

static const int kVirtualDesktopHotkeyBase = 101;
static const int kTrayDesktopBase = 5100;

static UINT GetDesktopHotkeyKey(int index, int keySet) {
    return VK_F1 + index;
}

static std::wstring GetDesktopHotkeyLabel(const AppConfig& config) {
    return L"F1/F2/F3/F4";
}

// DX11 鍙橀噺
// 鎴浘鐩稿叧
static HWND g_screenshotHwnd = nullptr;
static HBITMAP g_screenshotBmp = nullptr;
static bool g_selecting = false;
static POINT g_selectStart = {0, 0};
static RECT g_selectRect = {0, 0, 0, 0};
static bool g_showToolbar = false;
static bool g_showingCaptureBlockedMessage = false;

static void AppLog(const std::string& source, const std::string& message);

static void EnableDpiAwareness() {
    HMODULE shcore = LoadLibraryW(L"shcore.dll");
    if (shcore) {
        enum ProcessDpiAwarenessLocal {
            ProcessDpiUnaware = 0,
            ProcessSystemDpiAware = 1,
            ProcessPerMonitorDpiAware = 2
        };
        typedef HRESULT (WINAPI *SetProcessDpiAwarenessFunc)(int);
        auto setProcessDpiAwareness = (SetProcessDpiAwarenessFunc)GetProcAddress(shcore, "SetProcessDpiAwareness");
        if (setProcessDpiAwareness && SUCCEEDED(setProcessDpiAwareness(ProcessPerMonitorDpiAware))) {
            FreeLibrary(shcore);
            return;
        }
        FreeLibrary(shcore);
    }

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        typedef BOOL (WINAPI *SetProcessDPIAwareFunc)();
        auto setProcessDPIAware = (SetProcessDPIAwareFunc)GetProcAddress(user32, "SetProcessDPIAware");
        if (setProcessDPIAware) {
            setProcessDPIAware();
        }
    }
}

static std::string GetConfigDir() {
    wchar_t path[MAX_PATH];
    HRESULT hr = SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, path);
    if (FAILED(hr)) return "";
    
    std::wstring wpath = path;
    wpath += L"\\QuickMate";
    CreateDirectoryW(wpath.c_str(), nullptr);
    
    int size = WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), (int)wpath.length(), nullptr, 0, nullptr, nullptr);
    std::string result(size + 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), (int)wpath.length(), &result[0], size, nullptr, nullptr);
    result.resize(size);
    return result;
}

static std::string GetConfigPath() {
    std::string dir = GetConfigDir();
    if (dir.empty()) return "";
    return dir + "\\win7.ini";
}

static std::string Trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static AppConfig LoadConfig() {
    AppConfig config;
    auto path = GetConfigPath();
    std::ifstream file(path);
    if (!file.is_open()) return config;
    
    std::string line;
    while (std::getline(file, line)) {
        line = Trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        
        std::string key = Trim(line.substr(0, eq));
        std::string value = Trim(line.substr(eq + 1));
        
        if (key == "apiKey") config.apiKey = value;
        else if (key == "baseUrl") {
            if (value.empty() || value.find("deepseek") != std::string::npos)
                config.baseUrl = kDefaultBaseUrl;
            else {
                while (!value.empty() && value.back() == '/')
                    value.pop_back();
                config.baseUrl = value;
            }
        }
        else if (key == "model") {
            if (value.empty() || value.find("deepseek") != std::string::npos || value.find("glm") != std::string::npos)
                config.model = kDefaultModel;
            else config.model = value;
        }
        else if (key == "screenshotKey") { try { config.screenshotKey = std::stoi(value); } catch (...) {} }
        else if (key == "screenshotModifiers") { try { config.screenshotModifiers = std::stoi(value); } catch (...) {} }
        else if (key == "forcePasteKey") { try { config.forcePasteKey = std::stoi(value); } catch (...) {} }
        else if (key == "forcePasteModifiers") { try { config.forcePasteModifiers = std::stoi(value); } catch (...) {} }
        else if (key == "forcePasteMode") { try { config.forcePasteMode = (PasteMode)std::stoi(value); } catch (...) {} }
        else if (key == "desktopHotkeyModifier") { try { config.desktopHotkeyModifier = std::stoi(value); } catch (...) {} }
        else if (key == "desktopHotkeyKeySet") { try { config.desktopHotkeyKeySet = std::stoi(value); } catch (...) {} }
    }
    if (config.desktopHotkeyKeySet != 0 && config.desktopHotkeyKeySet != 1) {
        config.desktopHotkeyKeySet = 1;
    }
    return config;
}

static SaveConfigResult SaveConfig(const AppConfig& config) {
    SaveConfigResult result;
    auto path = GetConfigPath();
    result.path = path;
    if (path.empty()) {
        result.error = "鏃犳硶鑾峰彇 AppData 閰嶇疆鐩綍";
        return result;
    }

    std::ofstream file(path);
    if (!file.is_open()) {
        result.error = "鏃犳硶鎵撳紑閰嶇疆鏂囦欢鍐欏叆";
        return result;
    }
    
    file << "apiKey=" << config.apiKey << "\n";
    file << "baseUrl=" << config.baseUrl << "\n";
    file << "model=" << config.model << "\n";
    file << "screenshotKey=" << config.screenshotKey << "\n";
    file << "screenshotModifiers=" << config.screenshotModifiers << "\n";
    file << "forcePasteKey=" << config.forcePasteKey << "\n";
    file << "forcePasteModifiers=" << config.forcePasteModifiers << "\n";
    file << "forcePasteMode=" << (int)config.forcePasteMode << "\n";
    file << "desktopHotkeyModifier=" << config.desktopHotkeyModifier << "\n";
    file << "desktopHotkeyKeySet=" << config.desktopHotkeyKeySet << "\n";
    file.flush();

    if (!file.good()) {
        result.error = "鍐欏叆閰嶇疆鏂囦欢澶辫触";
        return result;
    }

    result.ok = true;
    return result;
}

// ==================== Base64 缂栫爜 ====================
static const char* base64_chars = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static std::string Base64Encode(const unsigned char* data, size_t len) {
    std::string ret;
    int i = 0, j = 0;
    unsigned char char_array_3[3], char_array_4[4];
    
    while (len--) {
        char_array_3[i++] = *(data++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;
            for (i = 0; i < 4; i++) ret += base64_chars[char_array_4[i]];
            i = 0;
        }
    }
    
    if (i) {
        for (j = i; j < 3; j++) char_array_3[j] = '\0';
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;
        for (j = 0; j < i + 1; j++) ret += base64_chars[char_array_4[j]];
        while (i++ < 3) ret += '=';
    }
    return ret;
}

// ==================== 瀛楃涓茶浆鎹?====================
static std::string WStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return "";
    int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.length(), nullptr, 0, nullptr, nullptr);
    std::string result(size, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.length(), &result[0], size, nullptr, nullptr);
    return result;
}

static std::wstring StringToWString(const std::string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.length(), nullptr, 0);
    std::wstring result(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.length(), &result[0], size);
    return result;
}

// ==================== HTTP 瀹㈡埛绔?====================
static HttpResponse HttpPost(const std::string& url, const std::string& body, const std::string& authToken, int timeoutMs) {
    HttpResponse resp;
    resp = OpenSSLHttpClient_Post(url, body, authToken, timeoutMs);
    
    if (!resp.success) {
        AppLog("HTTP", "OpenSSL request failed: status=" + std::to_string(resp.statusCode) +
            "; body_length=" + std::to_string(body.length()) +
            "; error=" + resp.error);
    }
    
    return resp;
}

// ==================== JSON 瑙ｆ瀽 ====================
static int HexDigitValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool ReadJsonHex4(const std::string& s, size_t pos, unsigned int* value) {
    if (!value || pos + 4 > s.length()) return false;
    unsigned int result = 0;
    for (size_t i = 0; i < 4; ++i) {
        int digit = HexDigitValue(s[pos + i]);
        if (digit < 0) return false;
        result = (result << 4) | (unsigned int)digit;
    }
    *value = result;
    return true;
}

static void AppendUtf8CodePoint(std::string& out, unsigned int cp) {
    if (cp <= 0x7F) {
        out.push_back((char)cp);
    } else if (cp <= 0x7FF) {
        out.push_back((char)(0xC0 | (cp >> 6)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    } else if (cp <= 0xFFFF) {
        out.push_back((char)(0xE0 | (cp >> 12)));
        out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    } else if (cp <= 0x10FFFF) {
        out.push_back((char)(0xF0 | (cp >> 18)));
        out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back((char)(0x80 | (cp & 0x3F)));
    }
}

static std::string JsonUnescapeString(const std::string& val) {
    std::string result;
    for (size_t i = 0; i < val.length(); ++i) {
        if (val[i] != '\\' || i + 1 >= val.length()) {
            result += val[i];
            continue;
        }

        char esc = val[++i];
        switch (esc) {
            case 'n': result += '\n'; break;
            case 'r': result += '\r'; break;
            case 't': result += '\t'; break;
            case 'b': result += '\b'; break;
            case 'f': result += '\f'; break;
            case '"': result += '"'; break;
            case '\\': result += '\\'; break;
            case '/': result += '/'; break;
            case 'u': {
                unsigned int cp = 0;
                if (ReadJsonHex4(val, i + 1, &cp)) {
                    i += 4;
                    if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 < val.length() && val[i + 1] == '\\' && val[i + 2] == 'u') {
                        unsigned int low = 0;
                        if (ReadJsonHex4(val, i + 3, &low) && low >= 0xDC00 && low <= 0xDFFF) {
                            cp = 0x10000 + (((cp - 0xD800) << 10) | (low - 0xDC00));
                            i += 6;
                        }
                    }
                    AppendUtf8CodePoint(result, cp);
                } else {
                    result += "\\u";
                }
                break;
            }
            default:
                result += esc;
                break;
        }
    }
    return result;
}

static std::string JsonExtract(const std::string& json, const std::string& key) {
    std::string k = "\"" + key + "\"";
    auto pos = json.find(k);
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos);
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) return "";
    size_t end = pos + 1;
    bool escaped = false;
    for (; end < json.length(); ++end) {
        char c = json[end];
        if (escaped) {
            escaped = false;
            continue;
        }
        if (c == '\\') {
            escaped = true;
            continue;
        }
        if (c == '"') break;
    }
    if (end == std::string::npos || end >= json.length()) return "";
    
    std::string val = json.substr(pos + 1, end - pos - 1);
    return JsonUnescapeString(val);
}

static std::string ExtractChatCompletionsText(const std::string& body) {
    auto choices = body.find("\"choices\"");
    if (choices == std::string::npos) return "";
    auto message = body.find("\"message\"", choices);
    if (message == std::string::npos) return "";
    return JsonExtract(body, "content");
}

// ==================== 鍥剧墖澶勭悊 ====================
static bool GetEncoderClsid(const WCHAR* format, CLSID* pClsid) {
    UINT num = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0) return false;
    
    Gdiplus::ImageCodecInfo* pCodecInfo = (Gdiplus::ImageCodecInfo*)malloc(size);
    if (!pCodecInfo) return false;
    
    Gdiplus::GetImageEncoders(num, size, pCodecInfo);
    for (UINT j = 0; j < num; j++) {
        if (wcscmp(pCodecInfo[j].MimeType, format) == 0) {
            *pClsid = pCodecInfo[j].Clsid;
            free(pCodecInfo);
            return true;
        }
    }
    free(pCodecInfo);
    return false;
}

static std::string EncodeJpeg(HBITMAP hBitmap, int maxLongEdge = 1280, int quality = 78) {
    if (!hBitmap) return "";
    
    BITMAP bm;
    GetObject(hBitmap, sizeof(bm), &bm);
    int w = bm.bmWidth, h = bm.bmHeight;
    
    if (w > maxLongEdge || h > maxLongEdge) {
        double scale = (double)maxLongEdge / std::max(w, h);
        w = std::max(1, (int)(w * scale));
        h = std::max(1, (int)(h * scale));
    }
    
    Gdiplus::Bitmap* bmp = Gdiplus::Bitmap::FromHBITMAP(hBitmap, nullptr);
    if (!bmp) return "";
    
    Gdiplus::Bitmap* resized = new Gdiplus::Bitmap(w, h, bmp->GetPixelFormat());
    Gdiplus::Graphics g(resized);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.DrawImage(bmp, 0, 0, w, h);
    
    IStream* stream = nullptr;
    CreateStreamOnHGlobal(nullptr, TRUE, &stream);
    
    CLSID clsid;
    if (GetEncoderClsid(L"image/jpeg", &clsid)) {
        Gdiplus::EncoderParameters ep;
        ep.Count = 1;
        ep.Parameter[0].Guid = Gdiplus::EncoderQuality;
        ep.Parameter[0].Type = Gdiplus::EncoderParameterValueTypeLong;
        ep.Parameter[0].NumberOfValues = 1;
        ULONG q = quality;
        ep.Parameter[0].Value = &q;
        resized->Save(stream, &clsid, &ep);
    }
    
    LARGE_INTEGER liZero = {0};
    ULARGE_INTEGER ulSize;
    stream->Seek(liZero, STREAM_SEEK_END, &ulSize);
    stream->Seek(liZero, STREAM_SEEK_SET, nullptr);
    
    std::vector<BYTE> buf(ulSize.LowPart);
    stream->Read(buf.data(), ulSize.LowPart, nullptr);
    stream->Release();
    
    delete resized;
    delete bmp;
    
    return Base64Encode(buf.data(), buf.size());
}

static std::string RectToLogString(const RECT& rc) {
    return "(" + std::to_string(rc.left) + "," + std::to_string(rc.top) + ")-("
        + std::to_string(rc.right) + "," + std::to_string(rc.bottom) + ") "
        + std::to_string(rc.right - rc.left) + "x" + std::to_string(rc.bottom - rc.top);
}

static void LogForegroundWindowForScreenshot() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) {
        AppLog("Screenshot", "Foreground window: null");
        return;
    }
    wchar_t cls[256] = {};
    wchar_t title[256] = {};
    GetClassNameW(hwnd, cls, 256);
    GetWindowTextW(hwnd, title, 256);
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    AppLog("Screenshot", "Foreground window: hwnd=" + std::to_string((long long)(intptr_t)hwnd)
        + ", tid=" + std::to_string(tid)
        + ", pid=" + std::to_string(pid)
        + ", class=" + WStringToString(cls)
        + ", title=" + WStringToString(title));
}

static HWND GetCaptureRootWindow(HWND hwnd) {
    if (!hwnd) return nullptr;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    return root ? root : hwnd;
}

static std::string AnalyzeBitmapForLog(HBITMAP hBmp, const std::string& tag) {
    if (!hBmp) return tag + ": bitmap=null";

    BITMAP bm{};
    if (!GetObject(hBmp, sizeof(bm), &bm)) {
        return tag + ": GetObject failed, error=" + std::to_string(GetLastError());
    }
    if (bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        return tag + ": invalid size " + std::to_string(bm.bmWidth) + "x" + std::to_string(bm.bmHeight);
    }

    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) return tag + ": CreateCompatibleDC failed, error=" + std::to_string(GetLastError());
    HGDIOBJ old = SelectObject(hdc, hBmp);

    const int gridX = std::min<int>(64, std::max<int>(1, bm.bmWidth));
    const int gridY = std::min<int>(36, std::max<int>(1, bm.bmHeight));
    long long samples = 0;
    long long black = 0;
    long long veryDark = 0;
    long long invalid = 0;
    long long lumSum = 0;
    int minLum = 255;
    int maxLum = 0;

    for (int gy = 0; gy < gridY; ++gy) {
        int py = (gridY == 1) ? 0 : (gy * (bm.bmHeight - 1) / (gridY - 1));
        for (int gx = 0; gx < gridX; ++gx) {
            int px = (gridX == 1) ? 0 : (gx * (bm.bmWidth - 1) / (gridX - 1));
            COLORREF c = GetPixel(hdc, px, py);
            if (c == CLR_INVALID) {
                invalid++;
                continue;
            }
            int r = GetRValue(c);
            int g = GetGValue(c);
            int b = GetBValue(c);
            int lum = (r * 299 + g * 587 + b * 114) / 1000;
            minLum = std::min(minLum, lum);
            maxLum = std::max(maxLum, lum);
            lumSum += lum;
            samples++;
            if (lum <= 3) black++;
            if (lum <= 20) veryDark++;
        }
    }

    SelectObject(hdc, old);
    DeleteDC(hdc);

    double avg = samples > 0 ? (double)lumSum / (double)samples : 0.0;
    int blackPct = samples > 0 ? (int)((black * 100) / samples) : 0;
    int darkPct = samples > 0 ? (int)((veryDark * 100) / samples) : 0;
    std::string status = "OK";
    if (samples == 0 || blackPct >= 98) status = "BLACK";
    else if (darkPct >= 95 || avg < 12.0) status = "VERY_DARK";

    char avgBuf[32];
    sprintf_s(avgBuf, "%.1f", avg);
    return tag + ": size=" + std::to_string(bm.bmWidth) + "x" + std::to_string(bm.bmHeight)
        + ", samples=" + std::to_string(samples)
        + ", invalid=" + std::to_string(invalid)
        + ", avgLum=" + avgBuf
        + ", minLum=" + std::to_string(minLum)
        + ", maxLum=" + std::to_string(maxLum)
        + ", blackPct=" + std::to_string(blackPct)
        + ", darkPct=" + std::to_string(darkPct)
        + ", status=" + status;
}

static bool BitmapLooksBlack(HBITMAP hBmp) {
    std::string analysis = AnalyzeBitmapForLog(hBmp, "check");
    return analysis.find("status=BLACK") != std::string::npos;
}

static HBITMAP CreateHBitmapFromBGRA(const BYTE* pixels, int width, int height, int pitch) {
    if (!pixels || width <= 0 || height <= 0 || pitch <= 0) return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hBmp || !bits) return hBmp;

    BYTE* dst = (BYTE*)bits;
    int dstPitch = width * 4;
    for (int row = 0; row < height; ++row) {
        memcpy(dst + row * dstPitch, pixels + row * pitch, dstPitch);
    }
    return hBmp;
}

static HBITMAP CaptureScreenWithDisplayDC(int x, int y, int w, int h) {
    AppLog("Screenshot", "DisplayDC fallback begin");
    HDC hDisplayDC = CreateDCW(L"DISPLAY", nullptr, nullptr, nullptr);
    if (!hDisplayDC) {
        AppLog("Screenshot", "CreateDC(DISPLAY) failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }

    HDC hMemDC = CreateCompatibleDC(hDisplayDC);
    if (!hMemDC) {
        AppLog("Screenshot", "DisplayDC CreateCompatibleDC failed, error=" + std::to_string(GetLastError()));
        DeleteDC(hDisplayDC);
        return nullptr;
    }

    HBITMAP hBmp = CreateCompatibleBitmap(hDisplayDC, w, h);
    if (!hBmp) {
        AppLog("Screenshot", "DisplayDC CreateCompatibleBitmap failed, error=" + std::to_string(GetLastError()));
        DeleteDC(hMemDC);
        DeleteDC(hDisplayDC);
        return nullptr;
    }

    HGDIOBJ old = SelectObject(hMemDC, hBmp);
    SetLastError(0);
    BOOL ok = BitBlt(hMemDC, 0, 0, w, h, hDisplayDC, x, y, SRCCOPY | CAPTUREBLT);
    DWORD err = GetLastError();
    SelectObject(hMemDC, old);
    DeleteDC(hMemDC);
    DeleteDC(hDisplayDC);

    AppLog("Screenshot", "DisplayDC BitBlt result=" + std::string(ok ? "ok" : "failed")
        + ", error=" + std::to_string(err));
    if (!ok) {
        DeleteObject(hBmp);
        return nullptr;
    }
    AppLog("Screenshot", AnalyzeBitmapForLog(hBmp, "displaydc-capture"));
    return hBmp;
}

static HBITMAP CaptureScreenDxgi(int x, int y, int w, int h) {
    AppLog("Screenshot", "DXGI fallback begin: src=(" + std::to_string(x) + "," + std::to_string(y)
        + "), size=" + std::to_string(w) + "x" + std::to_string(h));

    ID3D11Device* device = nullptr;
    ID3D11DeviceContext* context = nullptr;
    D3D_FEATURE_LEVEL featureLevel{};
    D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, &device, &featureLevel, &context);
    if (FAILED(hr)) {
        AppLog("Screenshot", "DXGI D3D11CreateDevice failed, hr=" + std::to_string((long)hr));
        return nullptr;
    }

    IDXGIDevice* dxgiDevice = nullptr;
    IDXGIAdapter* adapter = nullptr;
    IDXGIOutput* output = nullptr;
    IDXGIOutput1* output1 = nullptr;
    IDXGIOutputDuplication* duplication = nullptr;
    ID3D11Texture2D* frameTex = nullptr;
    ID3D11Texture2D* staging = nullptr;
    IDXGIResource* desktopResource = nullptr;
    HBITMAP result = nullptr;

    do {
        hr = device->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgiDevice);
        if (FAILED(hr)) { AppLog("Screenshot", "DXGI Query IDXGIDevice failed, hr=" + std::to_string((long)hr)); break; }
        hr = dxgiDevice->GetAdapter(&adapter);
        if (FAILED(hr)) { AppLog("Screenshot", "DXGI GetAdapter failed, hr=" + std::to_string((long)hr)); break; }
        hr = adapter->EnumOutputs(0, &output);
        if (FAILED(hr)) { AppLog("Screenshot", "DXGI EnumOutputs(0) failed, hr=" + std::to_string((long)hr)); break; }
        hr = output->QueryInterface(__uuidof(IDXGIOutput1), (void**)&output1);
        if (FAILED(hr)) { AppLog("Screenshot", "DXGI Query IDXGIOutput1 failed, hr=" + std::to_string((long)hr)); break; }
        hr = output1->DuplicateOutput(device, &duplication);
        if (FAILED(hr)) { AppLog("Screenshot", "DXGI DuplicateOutput failed, hr=" + std::to_string((long)hr)); break; }

        for (int attempt = 1; attempt <= 5; ++attempt) {
            DXGI_OUTDUPL_FRAME_INFO frameInfo{};
            hr = duplication->AcquireNextFrame(700, &frameInfo, &desktopResource);
            if (FAILED(hr)) {
                AppLog("Screenshot", "DXGI AcquireNextFrame attempt=" + std::to_string(attempt)
                    + " failed, hr=" + std::to_string((long)hr));
                Sleep(80);
                continue;
            }

            hr = desktopResource->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&frameTex);
            if (FAILED(hr)) {
                AppLog("Screenshot", "DXGI frame Query texture failed, hr=" + std::to_string((long)hr));
                duplication->ReleaseFrame();
                desktopResource->Release();
                desktopResource = nullptr;
                break;
            }

            D3D11_TEXTURE2D_DESC desc{};
            frameTex->GetDesc(&desc);
            AppLog("Screenshot", "DXGI frame attempt=" + std::to_string(attempt)
                + ", LastPresentTime=" + std::to_string((long long)frameInfo.LastPresentTime.QuadPart)
                + ", AccumulatedFrames=" + std::to_string(frameInfo.AccumulatedFrames)
                + ", size=" + std::to_string(desc.Width) + "x" + std::to_string(desc.Height)
                + ", format=" + std::to_string(desc.Format));

            D3D11_TEXTURE2D_DESC stagingDesc = desc;
            stagingDesc.Usage = D3D11_USAGE_STAGING;
            stagingDesc.BindFlags = 0;
            stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            stagingDesc.MiscFlags = 0;
            hr = device->CreateTexture2D(&stagingDesc, nullptr, &staging);
            if (FAILED(hr)) {
                AppLog("Screenshot", "DXGI Create staging texture failed, hr=" + std::to_string((long)hr));
                frameTex->Release();
                frameTex = nullptr;
                duplication->ReleaseFrame();
                desktopResource->Release();
                desktopResource = nullptr;
                break;
            }

            context->CopyResource(staging, frameTex);
            D3D11_MAPPED_SUBRESOURCE mapped{};
            hr = context->Map(staging, 0, D3D11_MAP_READ, 0, &mapped);
            if (FAILED(hr)) {
                AppLog("Screenshot", "DXGI Map staging failed, hr=" + std::to_string((long)hr));
            } else {
                int copyW = std::min<int>(w, (int)desc.Width);
                int copyH = std::min<int>(h, (int)desc.Height);
                HBITMAP candidate = CreateHBitmapFromBGRA((const BYTE*)mapped.pData, copyW, copyH, (int)mapped.RowPitch);
                context->Unmap(staging, 0);
                if (candidate) {
                    AppLog("Screenshot", AnalyzeBitmapForLog(candidate, "dxgi-capture-attempt-" + std::to_string(attempt)));
                    if (!BitmapLooksBlack(candidate)) {
                        if (result) DeleteObject(result);
                        result = candidate;
                        candidate = nullptr;
                    } else if (!result) {
                        result = candidate;
                        candidate = nullptr;
                    }
                    if (candidate) DeleteObject(candidate);
                }
            }

            staging->Release();
            staging = nullptr;
            frameTex->Release();
            frameTex = nullptr;
            duplication->ReleaseFrame();
            desktopResource->Release();
            desktopResource = nullptr;

            if (result && !BitmapLooksBlack(result)) break;
            Sleep(120);
        }
    } while (false);

    if (duplication && desktopResource) duplication->ReleaseFrame();
    if (desktopResource) desktopResource->Release();
    if (staging) staging->Release();
    if (frameTex) frameTex->Release();
    if (duplication) duplication->Release();
    if (output1) output1->Release();
    if (output) output->Release();
    if (adapter) adapter->Release();
    if (dxgiDevice) dxgiDevice->Release();
    if (context) context->Release();
    if (device) device->Release();

    return result;
}

static HBITMAP CaptureForegroundWindowFallback(int screenX, int screenY, int screenW, int screenH) {
    HWND fg = GetForegroundWindow();
    HWND target = GetCaptureRootWindow(fg);
    if (!target || !IsWindow(target) || !IsWindowVisible(target)) {
        AppLog("Screenshot", "PrintWindow fallback skipped: no visible foreground root");
        return nullptr;
    }

    RECT wr{};
    if (!GetWindowRect(target, &wr)) {
        AppLog("Screenshot", "PrintWindow fallback GetWindowRect failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }
    int ww = wr.right - wr.left;
    int wh = wr.bottom - wr.top;
    if (ww <= 0 || wh <= 0) {
        AppLog("Screenshot", "PrintWindow fallback skipped: invalid window rect=" + RectToLogString(wr));
        return nullptr;
    }

    wchar_t cls[256] = {};
    wchar_t title[256] = {};
    GetClassNameW(target, cls, 256);
    GetWindowTextW(target, title, 256);
    AppLog("Screenshot", "PrintWindow fallback begin: target=" + std::to_string((long long)(intptr_t)target)
        + ", class=" + WStringToString(cls)
        + ", title=" + WStringToString(title)
        + ", rect=" + RectToLogString(wr));

    HDC screenDC = GetDC(nullptr);
    HDC winDC = CreateCompatibleDC(screenDC);
    HBITMAP winBmp = CreateCompatibleBitmap(screenDC, ww, wh);
    if (!winDC || !winBmp) {
        AppLog("Screenshot", "PrintWindow fallback bitmap setup failed, error=" + std::to_string(GetLastError()));
        if (winBmp) DeleteObject(winBmp);
        if (winDC) DeleteDC(winDC);
        ReleaseDC(nullptr, screenDC);
        return nullptr;
    }

    HGDIOBJ oldWin = SelectObject(winDC, winBmp);
    RECT fillRect{0, 0, ww, wh};
    FillRect(winDC, &fillRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
    SetLastError(0);
    BOOL pwOk = PrintWindow(target, winDC, 0x00000002);
    DWORD pwErr = GetLastError();
    AppLog("Screenshot", "PrintWindow result=" + std::string(pwOk ? "ok" : "failed")
        + ", error=" + std::to_string(pwErr));
    if (!pwOk || BitmapLooksBlack(winBmp)) {
        SetLastError(0);
        pwOk = PrintWindow(target, winDC, 0x00000003);
        pwErr = GetLastError();
        AppLog("Screenshot", "PrintWindow client+full result=" + std::string(pwOk ? "ok" : "failed")
            + ", error=" + std::to_string(pwErr));
    }
    if (!pwOk || BitmapLooksBlack(winBmp)) {
        SetLastError(0);
        pwOk = PrintWindow(target, winDC, 0);
        pwErr = GetLastError();
        AppLog("Screenshot", "PrintWindow legacy result=" + std::string(pwOk ? "ok" : "failed")
            + ", error=" + std::to_string(pwErr));
    }
    AppLog("Screenshot", AnalyzeBitmapForLog(winBmp, "printwindow-window"));

    HDC fullDC = CreateCompatibleDC(screenDC);
    HBITMAP fullBmp = CreateCompatibleBitmap(screenDC, screenW, screenH);
    if (!fullDC || !fullBmp) {
        AppLog("Screenshot", "PrintWindow fallback full bitmap setup failed, error=" + std::to_string(GetLastError()));
        if (fullBmp) DeleteObject(fullBmp);
        if (fullDC) DeleteDC(fullDC);
        SelectObject(winDC, oldWin);
        DeleteObject(winBmp);
        DeleteDC(winDC);
        ReleaseDC(nullptr, screenDC);
        return nullptr;
    }

    HGDIOBJ oldFull = SelectObject(fullDC, fullBmp);
    RECT fullFill{0, 0, screenW, screenH};
    FillRect(fullDC, &fullFill, (HBRUSH)GetStockObject(BLACK_BRUSH));
    int destX = wr.left - screenX;
    int destY = wr.top - screenY;
    BitBlt(fullDC, destX, destY, ww, wh, winDC, 0, 0, SRCCOPY);

    SelectObject(fullDC, oldFull);
    DeleteDC(fullDC);
    SelectObject(winDC, oldWin);
    DeleteObject(winBmp);
    DeleteDC(winDC);
    ReleaseDC(nullptr, screenDC);

    AppLog("Screenshot", AnalyzeBitmapForLog(fullBmp, "printwindow-composited"));
    return fullBmp;
}

static HBITMAP CaptureForegroundWindowDcFallback(int screenX, int screenY, int screenW, int screenH) {
    HWND fg = GetForegroundWindow();
    HWND target = GetCaptureRootWindow(fg);
    if (!target || !IsWindow(target) || !IsWindowVisible(target)) {
        AppLog("Screenshot", "WindowDC fallback skipped: no visible foreground root");
        return nullptr;
    }

    RECT wr{};
    if (!GetWindowRect(target, &wr)) {
        AppLog("Screenshot", "WindowDC fallback GetWindowRect failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }
    int ww = wr.right - wr.left;
    int wh = wr.bottom - wr.top;
    if (ww <= 0 || wh <= 0) {
        AppLog("Screenshot", "WindowDC fallback skipped: invalid window rect=" + RectToLogString(wr));
        return nullptr;
    }

    wchar_t cls[256] = {};
    wchar_t title[256] = {};
    GetClassNameW(target, cls, 256);
    GetWindowTextW(target, title, 256);
    AppLog("Screenshot", "WindowDC fallback begin: target=" + std::to_string((long long)(intptr_t)target)
        + ", class=" + WStringToString(cls)
        + ", title=" + WStringToString(title)
        + ", rect=" + RectToLogString(wr));

    HDC screenDC = GetDC(nullptr);
    HDC windowDC = GetWindowDC(target);
    if (!screenDC || !windowDC) {
        AppLog("Screenshot", "WindowDC fallback GetWindowDC failed, error=" + std::to_string(GetLastError()));
        if (windowDC) ReleaseDC(target, windowDC);
        if (screenDC) ReleaseDC(nullptr, screenDC);
        return nullptr;
    }

    HDC fullDC = CreateCompatibleDC(screenDC);
    HBITMAP fullBmp = CreateCompatibleBitmap(screenDC, screenW, screenH);
    if (!fullDC || !fullBmp) {
        AppLog("Screenshot", "WindowDC fallback bitmap setup failed, error=" + std::to_string(GetLastError()));
        if (fullBmp) DeleteObject(fullBmp);
        if (fullDC) DeleteDC(fullDC);
        ReleaseDC(target, windowDC);
        ReleaseDC(nullptr, screenDC);
        return nullptr;
    }

    HGDIOBJ oldFull = SelectObject(fullDC, fullBmp);
    RECT fullFill{0, 0, screenW, screenH};
    FillRect(fullDC, &fullFill, (HBRUSH)GetStockObject(BLACK_BRUSH));
    SetLastError(0);
    BOOL ok = BitBlt(fullDC, wr.left - screenX, wr.top - screenY, ww, wh, windowDC, 0, 0, SRCCOPY | CAPTUREBLT);
    DWORD err = GetLastError();
    AppLog("Screenshot", "WindowDC BitBlt result=" + std::string(ok ? "ok" : "failed")
        + ", error=" + std::to_string(err));

    SelectObject(fullDC, oldFull);
    DeleteDC(fullDC);
    ReleaseDC(target, windowDC);
    ReleaseDC(nullptr, screenDC);

    if (!ok) {
        DeleteObject(fullBmp);
        return nullptr;
    }

    AppLog("Screenshot", AnalyzeBitmapForLog(fullBmp, "windowdc-composited"));
    return fullBmp;
}

static HBITMAP g_magCaptureBmp = nullptr;
static int g_magCaptureWidth = 0;
static int g_magCaptureHeight = 0;

static BOOL CALLBACK MagCaptureCallback(HWND, void* srcdata, MAGIMAGEHEADER_T srcheader, void*, MAGIMAGEHEADER_T, RECT, RECT, HRGN) {
    if (!srcdata || srcheader.width <= 0 || srcheader.height <= 0) return TRUE;
    AppLog("Screenshot", "Magnification callback: size=" + std::to_string(srcheader.width)
        + "x" + std::to_string(srcheader.height)
        + ", stride=" + std::to_string(srcheader.stride));

    if (g_magCaptureBmp) {
        DeleteObject(g_magCaptureBmp);
        g_magCaptureBmp = nullptr;
    }
    g_magCaptureBmp = CreateHBitmapFromBGRA((const BYTE*)srcdata, srcheader.width, srcheader.height, srcheader.stride);
    g_magCaptureWidth = srcheader.width;
    g_magCaptureHeight = srcheader.height;
    return TRUE;
}

static HBITMAP CaptureScreenMagnification(int x, int y, int w, int h) {
    AppLog("Screenshot", "Magnification fallback begin: src=(" + std::to_string(x) + "," + std::to_string(y)
        + "), size=" + std::to_string(w) + "x" + std::to_string(h));

    g_magCaptureBmp = nullptr;
    g_magCaptureWidth = 0;
    g_magCaptureHeight = 0;

    if (!MagInitialize()) {
        AppLog("Screenshot", "MagInitialize failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }

    static const wchar_t* kMagHostClass = L"QuickMateMagHost";
    static bool registered = false;
    HINSTANCE inst = GetModuleHandle(nullptr);
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = inst;
        wc.lpszClassName = kMagHostClass;
        RegisterClassExW(&wc);
        registered = true;
    }

    HWND host = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kMagHostClass, L"", WS_POPUP, x, y, w, h, nullptr, nullptr, inst, nullptr);
    if (!host) {
        AppLog("Screenshot", "Magnification host CreateWindowEx failed, error=" + std::to_string(GetLastError()));
        MagUninitialize();
        return nullptr;
    }
    SetLayeredWindowAttributes(host, 0, 1, LWA_ALPHA);

    HWND mag = CreateWindowW(WC_MAGNIFIER, L"", WS_CHILD | WS_VISIBLE,
        0, 0, w, h, host, nullptr, inst, nullptr);
    if (!mag) {
        AppLog("Screenshot", "Magnifier CreateWindow failed, error=" + std::to_string(GetLastError()));
        DestroyWindow(host);
        MagUninitialize();
        return nullptr;
    }

    MAGTRANSFORM_T transform{};
    transform.v[0][0] = 1.0f;
    transform.v[1][1] = 1.0f;
    transform.v[2][2] = 1.0f;
    MagSetWindowTransform(mag, &transform);
    MagSetImageScalingCallback(mag, MagCaptureCallback);

    RECT srcRect{x, y, x + w, y + h};
    BOOL ok = MagSetWindowSource(mag, srcRect);
    AppLog("Screenshot", "MagSetWindowSource result=" + std::string(ok ? "ok" : "failed")
        + ", error=" + std::to_string(GetLastError()));
    ShowWindow(host, SW_SHOWNOACTIVATE);
    UpdateWindow(host);
    RedrawWindow(mag, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);

    for (int i = 0; i < 10 && !g_magCaptureBmp; ++i) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        Sleep(50);
        RedrawWindow(mag, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    }

    HBITMAP result = g_magCaptureBmp;
    g_magCaptureBmp = nullptr;
    if (result) {
        AppLog("Screenshot", AnalyzeBitmapForLog(result, "magnification-capture"));
    } else {
        AppLog("Screenshot", "Magnification callback did not provide bitmap");
    }

    DestroyWindow(mag);
    DestroyWindow(host);
    MagUninitialize();
    return result;
}

static HBITMAP CaptureScreen(int x, int y, int w, int h) {
    AppLog("Screenshot", "CaptureScreen begin: src=(" + std::to_string(x) + "," + std::to_string(y)
        + "), size=" + std::to_string(w) + "x" + std::to_string(h)
        + ", virtual=(" + std::to_string(GetSystemMetrics(SM_XVIRTUALSCREEN)) + "," + std::to_string(GetSystemMetrics(SM_YVIRTUALSCREEN))
        + "), virtualSize=" + std::to_string(GetSystemMetrics(SM_CXVIRTUALSCREEN)) + "x" + std::to_string(GetSystemMetrics(SM_CYVIRTUALSCREEN))
        + ", primary=" + std::to_string(GetSystemMetrics(SM_CXSCREEN)) + "x" + std::to_string(GetSystemMetrics(SM_CYSCREEN)));

    if (w <= 0 || h <= 0) {
        AppLog("Screenshot", "CaptureScreen aborted: invalid size");
        return nullptr;
    }

    HDC hScreenDC = GetDC(nullptr);
    if (!hScreenDC) {
        AppLog("Screenshot", "GetDC(nullptr) failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }

    HDC hMemDC = CreateCompatibleDC(hScreenDC);
    if (!hMemDC) {
        AppLog("Screenshot", "CreateCompatibleDC failed, error=" + std::to_string(GetLastError()));
        ReleaseDC(nullptr, hScreenDC);
        return nullptr;
    }

    HBITMAP hBmp = CreateCompatibleBitmap(hScreenDC, w, h);
    if (!hBmp) {
        AppLog("Screenshot", "CreateCompatibleBitmap failed, error=" + std::to_string(GetLastError()));
        DeleteDC(hMemDC);
        ReleaseDC(nullptr, hScreenDC);
        return nullptr;
    }

    HGDIOBJ hOld = SelectObject(hMemDC, hBmp);
    SetLastError(0);
    BOOL ok = BitBlt(hMemDC, 0, 0, w, h, hScreenDC, x, y, SRCCOPY | CAPTUREBLT);
    DWORD bitbltErr = GetLastError();
    AppLog("Screenshot", "BitBlt full result=" + std::string(ok ? "ok" : "failed")
        + ", error=" + std::to_string(bitbltErr));
    SelectObject(hMemDC, hOld);
    DeleteDC(hMemDC);
    ReleaseDC(nullptr, hScreenDC);

    if (!ok) {
        DeleteObject(hBmp);
        return nullptr;
    }

    AppLog("Screenshot", AnalyzeBitmapForLog(hBmp, "full-capture"));
    if (BitmapLooksBlack(hBmp)) {
        AppLog("Screenshot", "GDI capture appears black; trying DisplayDC fallback");
        HBITMAP displayBmp = CaptureScreenWithDisplayDC(x, y, w, h);
        if (displayBmp && !BitmapLooksBlack(displayBmp)) {
            AppLog("Screenshot", "DisplayDC fallback accepted");
            DeleteObject(hBmp);
            return displayBmp;
        }
        if (displayBmp) {
            AppLog("Screenshot", "DisplayDC fallback also black");
            DeleteObject(displayBmp);
        } else {
            AppLog("Screenshot", "DisplayDC fallback returned null");
        }

        AppLog("Screenshot", "GDI capture appears black; trying DXGI fallback");
        HBITMAP dxgiBmp = CaptureScreenDxgi(x, y, w, h);
        if (dxgiBmp && !BitmapLooksBlack(dxgiBmp)) {
            AppLog("Screenshot", "DXGI fallback accepted");
            DeleteObject(hBmp);
            return dxgiBmp;
        }
        if (dxgiBmp) {
            AppLog("Screenshot", "DXGI fallback also black; keeping GDI result for diagnostics");
            DeleteObject(dxgiBmp);
        } else {
            AppLog("Screenshot", "DXGI fallback returned null; keeping GDI result for diagnostics");
        }

        AppLog("Screenshot", "Trying foreground PrintWindow fallback");
        HBITMAP windowBmp = CaptureForegroundWindowFallback(x, y, w, h);
        if (windowBmp && !BitmapLooksBlack(windowBmp)) {
            AppLog("Screenshot", "PrintWindow fallback accepted");
            DeleteObject(hBmp);
            return windowBmp;
        }
        if (windowBmp) {
            AppLog("Screenshot", "PrintWindow fallback also black; keeping GDI result for diagnostics");
            DeleteObject(windowBmp);
        } else {
            AppLog("Screenshot", "PrintWindow fallback returned null; keeping GDI result for diagnostics");
        }

        AppLog("Screenshot", "Trying WindowDC fallback");
        HBITMAP windowDcBmp = CaptureForegroundWindowDcFallback(x, y, w, h);
        if (windowDcBmp && !BitmapLooksBlack(windowDcBmp)) {
            AppLog("Screenshot", "WindowDC fallback accepted");
            DeleteObject(hBmp);
            return windowDcBmp;
        }
        if (windowDcBmp) {
            AppLog("Screenshot", "WindowDC fallback also black; keeping GDI result for diagnostics");
            DeleteObject(windowDcBmp);
        } else {
            AppLog("Screenshot", "WindowDC fallback returned null; keeping GDI result for diagnostics");
        }

        AppLog("Screenshot", "Trying Magnification fallback");
        HBITMAP magBmp = CaptureScreenMagnification(x, y, w, h);
        if (magBmp && !BitmapLooksBlack(magBmp)) {
            AppLog("Screenshot", "Magnification fallback accepted");
            DeleteObject(hBmp);
            return magBmp;
        }
        if (magBmp) {
            AppLog("Screenshot", "Magnification fallback also black; keeping GDI result for diagnostics");
            DeleteObject(magBmp);
        } else {
            AppLog("Screenshot", "Magnification fallback returned null; keeping GDI result for diagnostics");
        }
    }
    return hBmp;
}

static HBITMAP CaptureFullScreen() {
    int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    AppLog("Screenshot", "CaptureFullScreen requested");
    return CaptureScreen(x, y, w, h);
}

static void AdjustContrast(HBITMAP hBitmap, float contrast) {
    if (!hBitmap) return;
    
    Gdiplus::Bitmap* bmp = Gdiplus::Bitmap::FromHBITMAP(hBitmap, nullptr);
    Gdiplus::Graphics g(bmp);
    
    float correction = (1.0f - contrast) / 2.0f;
    Gdiplus::ColorMatrix matrix = {
        contrast, 0, 0, 0, 0,
        0, contrast, 0, 0, 0,
        0, 0, contrast, 0, 0,
        0, 0, 0, 1, 0,
        correction, correction, correction, 0, 1
    };
    
    Gdiplus::ImageAttributes attr;
    attr.SetColorMatrix(&matrix);
    g.DrawImage(bmp, Gdiplus::Rect(0, 0, bmp->GetWidth(), bmp->GetHeight()),
        0, 0, bmp->GetWidth(), bmp->GetHeight(), Gdiplus::UnitPixel, &attr);
    
    delete bmp;
}

// ==================== AI 瀹㈡埛绔?====================
struct AiResult {
    std::string text;
    std::string timingSummary;
    std::string debugInfo;
    bool isError = false;
};

static std::string BuildPrompt() {
    std::string prompt;
    prompt += "浣犳槸鎴浘棰樼洰绛旀鍔╂墜銆傚彧鏍规嵁鐢ㄦ埛鎻愪緵鐨勬埅鍥句腑鍙鍐呭浣滅瓟锛屼笉浣跨敤澶栭儴璧勬枡锛屼笉鑱旀兂琛ュ叏锛屼笉鐚滄祴妯＄硦銆侀伄鎸°€佹埅鏂垨缂哄け淇℃伅銆俓n\n";
    prompt += "蹇呴』閫氳鏁村紶鎴浘锛屽洖绛旀墍鏈夊彲瑙佷笖鍙‘瀹氱殑棰樼洰銆傚拷鐣ュ箍鍛娿€佹寜閽€佸鑸爮銆佽亰澶╄褰曘€佹按鍗扮瓑闈為鐩唴瀹广€傞鐩『搴忔寜浠庝笂鍒颁笅銆佷粠宸﹀埌鍙筹紱鏈夐鍙蜂繚鐣欏師棰樺彿锛屾棤棰樺彿鎸夐『搴忕紪鍙枫€俓n\n";
    prompt += "杈撳嚭鍙厑璁稿寘鍚鍙峰拰绛旀锛屾瘡棰樹竴琛屻€備笉寰楄緭鍑鸿В鏋愩€佽鏄庛€佹爣棰樸€丮arkdown銆丩aTeX銆佷唬鐮佸潡鎴栨棤鍏冲唴瀹广€俓n\n";
    prompt += "浣滅瓟瑙勫垯锛歕n";
    prompt += "鍗曢€夐锛氶鍙? A\n";
    prompt += "澶氶€夐锛氶鍙? A,C\n";
    prompt += "鍒ゆ柇棰橈細棰樺彿. 姝ｇ‘ 鎴?棰樺彿. 閿欒\n";
    prompt += "濉┖棰橈細棰樺彿. 绛旀锛涘涓┖鐢?| 鍒嗛殧\n";
    prompt += "绠€绛旈锛氶鍙? 绠€娲佸畬鏁寸瓟妗圽n";
    prompt += "璁＄畻棰橈細淇濈暀鍏抽敭姝ラ鍜屾渶缁堢瓟妗堬紝浣嗗繀椤讳娇鐢ㄧ函鏂囨湰銆俓n\n";
    prompt += "璁＄畻棰樼姝娇鐢?LaTeX銆丮arkdown 鏁板鏍煎紡銆佹牴鍙风鍙枫€佷笂涓嬫爣銆佸垎寮忔帓鐗堛€傚彧鍏佽浣跨敤 + - * / ** ()銆傚箓鍐?**锛屽紑鏂瑰啓 sqrt()锛屽嚱鏁板啓 log()銆乪xp()銆乤bs()銆傛瘡涓€姝ュ崟鐙竴琛岋紝鏈€缁堝啓锛氱瓟妗堬細缁撴灉銆俓n\n";
    prompt += "濡傛灉棰樼洰銆侀€夐」銆佹潯浠躲€佸叧閿暟瀛楁垨鍥剧墖淇℃伅涓嶆竻妤氾紝杈撳嚭锛氶鍙? 鏃犳硶璇嗗埆\n";
    prompt += "濡傛灉鏁村紶鎴浘涓嶆槸棰樼洰鎴栨病鏈夊彲璇嗗埆棰樼洰锛屽彧杈撳嚭锛氭棤娉曡瘑鍒鐩甛n";
    prompt += "涓嶇‘瀹氭椂浼樺厛杈撳嚭鏃犳硶璇嗗埆銆俓n\n";
    prompt += "Please output only the plain answer according to the rules.";
    return prompt;
}

static std::string BuildRequestJson(const std::string& model, const std::string& base64) {
    std::string json = "{";
    json += "\"model\":\"" + model + "\",";
    json += "\"max_tokens\":4096,";
    json += "\"temperature\":0,";
    json += "\"reasoning_effort\":\"low\",";
    json += "\"messages\":[{";
    json += "\"role\":\"user\",";
    json += "\"content\":[";
    json += "{\"type\":\"image_url\",\"image_url\":{\"url\":\"data:image/jpeg;base64," + base64 + "\"}},";
    
    std::string prompt = BuildPrompt();
    json += "{\"type\":\"text\",\"text\":\"";
    for (char c : prompt) {
        if (c == '"') json += "\\\"";
        else if (c == '\\') json += "\\\\";
        else if (c == '\n') json += "\\n";
        else if (c == '\r') json += "\\r";
        else if (c == '\t') json += "\\t";
        else json += c;
    }
    json += "\"}";
    
    json += "]}]}";
    return json;
}

static AiResult AnalyzeImage(HBITMAP hBitmap, const AppConfig& config) {
    AiResult result;
    Win7Timer totalTimer;
    
    if (config.apiKey.empty()) {
        result.text = "[Error] API Key is not configured. Please configure it in settings.";
        result.isError = true;
        return result;
    }
    
    long encodeMs = 0, httpMs = 0, parseMs = 0;
    std::string debugInfo;
    std::string pipelineStatus;
    
    Win7Timer encodeTimer;
    std::string base64 = EncodeJpeg(hBitmap);
    encodeMs = encodeTimer.elapsed_ms();
    
    debugInfo = "鍥剧墖缂栫爜: " + std::to_string(encodeMs) + "ms, Base64闀垮害: " + std::to_string(base64.length());
    pipelineStatus = "[Flow] Screenshot captured and encoded.";
    
    std::string model = config.model.empty() ? "doubao-seed-2-0-lite-260428" : config.model;
    std::string baseUrl = config.baseUrl;
    while (!baseUrl.empty() && baseUrl.back() == '/') baseUrl.pop_back();
    
    baseUrl += "/chat/completions";
    
    debugInfo += "\n璇锋眰鍦板潃: " + baseUrl;
    debugInfo += "\n浣跨敤妯″瀷: " + model;
    
    std::string json = BuildRequestJson(model, base64);
    
    Win7Timer httpTimer;
    HttpResponse resp = HttpPost(baseUrl, json, "Bearer " + config.apiKey, 120000);
    httpMs = httpTimer.elapsed_ms();
    
    if (!resp.success) {
        result.text = "[閿欒] 璇锋眰澶辫触: " + resp.error + " (HTTP " + std::to_string(resp.statusCode) + ")";
        result.isError = true;
        result.timingSummary = "璇锋眰澶辫触";
        result.debugInfo = debugInfo;
        return result;
    }
    
    Win7Timer parseTimer;
    result.text = ExtractChatCompletionsText(resp.body);
    parseMs = parseTimer.elapsed_ms();
    
    if (result.text.empty()) {
        result.text = "[Unable to recognize] The model did not return valid content.";
        result.isError = true;
    }
    
    long totalTime = totalTimer.elapsed_ms();
    result.timingSummary = "鎬昏€楁椂: " + std::to_string(totalTime) + "ms | 缂栫爜: " + std::to_string(encodeMs) + "ms | 璇锋眰: " + std::to_string(httpMs) + "ms | 瑙ｆ瀽: " + std::to_string(parseMs) + "ms";
    result.debugInfo = debugInfo;
    
    return result;
}

// ==================== 鍚姩璇婃柇绯荤粺 ====================
static std::string GetDiagLogPath() {
    wchar_t path[MAX_PATH];
    HRESULT hr = SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, path);
    if (FAILED(hr)) {
        wchar_t tempPath[MAX_PATH];
        GetTempPathW(MAX_PATH, tempPath);
        return WStringToString(std::wstring(tempPath) + L"quickmate_diag.log");
    }
    std::wstring dir = std::wstring(path) + L"\\QuickMate";
    if (!CreateDirectoryW(dir.c_str(), nullptr)) {
        DWORD err = GetLastError();
        if (err != ERROR_ALREADY_EXISTS) {
            return "quickmate_diag.log";
        }
    }
    return WStringToString(dir) + "\\quickmate_diag.log";
}

struct DiagResult {
    std::string name;
    bool ok;
    std::string detail;
};
typedef DWORD (WINAPI* PFunc_GetTickCount64)(void);
typedef void* (WINAPI* PFunc_InitializeCriticalSectionEx)(LPCRITICAL_SECTION, DWORD, DWORD);

static std::string GetDllPath(const char* dllName) {
    HMODULE h = GetModuleHandleA(dllName);
    if (!h) return "not loaded";
    char path[MAX_PATH];
    if (GetModuleFileNameA(h, path, MAX_PATH))
        return std::string(path);
    return "loaded but path unknown";
}

static bool CheckFunc(FARPROC funcPtr, const char* funcName, std::vector<DiagResult>& results) {
    DiagResult r;
    r.name = funcName;
    if (funcPtr) {
        r.ok = true;
        r.detail = "available";
    } else {
        r.ok = false;
        r.detail = "NOT FOUND - may cause runtime error";
    }
    results.push_back(r);
    return r.ok;
}

static void RunDiagnostics() {
    std::vector<DiagResult> results;
    
    // OS Version
    OSVERSIONINFOEXW osvi = {0};
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    typedef LONG (WINAPI* PFunc_RtlGetVersion)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    PFunc_RtlGetVersion pRtlGetVersion = ntdll ? (PFunc_RtlGetVersion)GetProcAddress(ntdll, "RtlGetVersion") : nullptr;
    if (pRtlGetVersion) {
        pRtlGetVersion((PRTL_OSVERSIONINFOW)&osvi);
    }
    
    DiagResult osVer;
    osVer.name = "OS Version";
    osVer.ok = true;
    osVer.detail = "Windows " + std::to_string(osvi.dwMajorVersion) + "." + std::to_string(osvi.dwMinorVersion) +
                   " (Build " + std::to_string(osvi.dwBuildNumber) + ")";
    results.push_back(osVer);
    
    // Check critical DLLs
    const char* dlls[] = {"kernel32.dll", "user32.dll", "gdi32.dll", "shell32.dll",
                         "comctl32.dll", "ole32.dll", "gdiplus.dll",
                         "d3d11.dll", "dxgi.dll", "magnification.dll", "shlwapi.dll",
                         "uxtheme.dll", "comdlg32.dll", "msimg32.dll", "imm32.dll",
                         "d3dcompiler.dll"};
    for (const char* dll : dlls) {
        DiagResult r;
        r.name = dll;
        HMODULE h = GetModuleHandleA(dll);
        if (h) {
            r.ok = true;
            r.detail = GetDllPath(dll);
        } else {
            r.ok = false;
            r.detail = "NOT LOADED - this DLL is required";
        }
        results.push_back(r);
    }
    
    // Check critical functions
    HMODULE kernel32 = GetModuleHandleA("kernel32.dll");
    CheckFunc(kernel32 ? GetProcAddress(kernel32, "GetTickCount64") : nullptr,
              "kernel32!GetTickCount64", results);
    CheckFunc(kernel32 ? GetProcAddress(kernel32, "InitializeCriticalSectionEx") : nullptr,
              "kernel32!InitializeCriticalSectionEx", results);
    CheckFunc(kernel32 ? GetProcAddress(kernel32, "QueryPerformanceCounter") : nullptr,
              "kernel32!QueryPerformanceCounter", results);
    
    // Check DirectX
    HMODULE d3d11 = GetModuleHandleA("d3d11.dll");
    CheckFunc(d3d11 ? GetProcAddress(d3d11, "D3D11CreateDevice") : nullptr,
              "d3d11!D3D11CreateDevice", results);
    
    // Check GDI+
    HMODULE gdiplus = GetModuleHandleA("gdiplus.dll");
    CheckFunc(gdiplus ? GetProcAddress(gdiplus, "GdiplusStartup") : nullptr,
              "gdiplus!GdiplusStartup", results);
    
    // Write log
    std::string diagPath = GetDiagLogPath();
    FILE* f = nullptr;
    fopen_s(&f, diagPath.c_str(), "w");
    if (!f) return;
    
    fprintf(f, "========== QuickMate Diagnostics Report ==========\n");
    fprintf(f, "Generated: %s\n\n", __DATE__ " " __TIME__);
    
    int passCount = 0, failCount = 0;
    for (auto& r : results) {
        fprintf(f, "[%s] %s\n", r.ok ? "PASS" : "FAIL", r.name.c_str());
        fprintf(f, "       %s\n", r.detail.c_str());
        if (r.ok) passCount++; else failCount++;
    }
    
    fprintf(f, "\n========== Summary ==========\n");
    fprintf(f, "Passed: %d, Failed: %d\n", passCount, failCount);
    if (failCount > 0) {
        fprintf(f, "\nWARNING: Some components are missing!\n");
        fprintf(f, "The program may crash on this system if required functions are not available.\n");
    }
    fprintf(f, "\nDiagnostic log: %s\n", diagPath.c_str());
    fprintf(f, "========================================\n");
    
    fclose(f);
}

// ==================== 鏃ュ織绯荤粺 ====================
static std::mutex g_logMutex;
static std::string GetLogFilePath() {
    wchar_t path[MAX_PATH];
    HRESULT hr = SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, path);
    if (FAILED(hr)) {
        return "quickmate.log";
    }
    std::wstring dir = std::wstring(path) + L"\\QuickMate";
    
    if (!CreateDirectoryW(dir.c_str(), nullptr)) {
        DWORD err = GetLastError();
        if (err != ERROR_ALREADY_EXISTS) {
            return "quickmate.log";
        }
    }
    
    return WStringToString(dir) + "\\quickmate.log";
}

static void AppLog(const std::string& source, const std::string& message) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    // 浣跨敤GetLocalTime鏇夸唬chrono锛岄伩鍏岹etSystemTimePreciseAsFileTime
    SYSTEMTIME st;
    GetLocalTime(&st);
    char timeStr[64];
    snprintf(timeStr, sizeof(timeStr), "%04d-%02d-%02d %02d:%02d:%02d.%03d",
             st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    
    std::string line = std::string(timeStr) + " [" + source + "] " + message + "\n";
    std::string logPath = GetLogFilePath();
    FILE* f = nullptr;
    _wfopen_s(&f, StringToWString(logPath).c_str(), L"a");
    if (f) {
        fwrite(line.c_str(), 1, line.size(), f);
        fclose(f);
    }
}

// ==================== 閿洏妯℃嫙锛圲nicode 杈撳叆锛屼笉鍙楄緭鍏ユ硶闄愬埗锛?===================
static void ReleaseModifiers() {
    struct {
        WORD vk;
        const char* name;
    } mods[] = {
        {VK_CONTROL, "Ctrl"},
        {VK_SHIFT, "Shift"},
        {VK_MENU, "Alt"},
        {VK_LWIN, "LWin"},
        {VK_RWIN, "RWin"}
    };
    for (auto& m : mods) {
        if ((GetAsyncKeyState(m.vk) & 0x8000) != 0) {
            AppLog("Keyboard", std::string("Releasing modifier: ") + m.name);
            INPUT input = {};
            input.type = INPUT_KEYBOARD;
            input.ki.wVk = m.vk;
            input.ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(1, &input, sizeof(INPUT));
            Sleep(20);
        }
    }
}

static void SendUnicodeChar(wchar_t ch) {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wScan = ch;
    inputs[0].ki.dwFlags = KEYEVENTF_UNICODE;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wScan = ch;
    inputs[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

static void SendEnterKey() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_RETURN;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_RETURN;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

static void SendTabKey() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_TAB;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_TAB;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

static std::wstring NormalizeWindowsLineEndings(const std::wstring& text) {
    std::wstring result;
    result.reserve(text.length() + 8);
    for (size_t i = 0; i < text.length(); ++i) {
        wchar_t ch = text[i];
        if (ch == L'\r') {
            result.push_back(L'\r');
            if (i + 1 < text.length() && text[i + 1] == L'\n') {
                result.push_back(L'\n');
                ++i;
            } else {
                result.push_back(L'\n');
            }
        } else if (ch == L'\n') {
            result.push_back(L'\r');
            result.push_back(L'\n');
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

static std::string TrimTrailingLineEndings(std::string text) {
    while (!text.empty() && (text.back() == '\r' || text.back() == '\n')) {
        text.pop_back();
    }
    return text;
}

static std::string NormalizeLineEndingsToLf(const std::string& text) {
    std::string result;
    result.reserve(text.length());
    for (size_t i = 0; i < text.length(); ++i) {
        char ch = text[i];
        if (ch == '\r') {
            result.push_back('\n');
            if (i + 1 < text.length() && text[i + 1] == '\n') {
                ++i;
            }
        } else if (ch == '\n') {
            result.push_back('\n');
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

static bool SetClipboardTextRawLf(const std::string& text) {
    std::wstring wtext = StringToWString(text);
    if (!OpenClipboard(nullptr)) {
        AppLog("ForcePaste", "OpenClipboard failed, error=" + std::to_string(GetLastError()));
        return false;
    }
    EmptyClipboard();
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (wtext.length() + 1) * sizeof(wchar_t));
    if (!hMem) {
        CloseClipboard();
        AppLog("ForcePaste", "GlobalAlloc failed");
        return false;
    }
    wchar_t* pMem = (wchar_t*)GlobalLock(hMem);
    memcpy(pMem, wtext.c_str(), (wtext.length() + 1) * sizeof(wchar_t));
    GlobalUnlock(hMem);
    SetClipboardData(CF_UNICODETEXT, hMem);
    CloseClipboard();
    AppLog("ForcePaste", "Clipboard set raw LF, length=" + std::to_string(wtext.length()));
    return true;
}

static void SimulateKeyboardInput(const std::string& text) {
    std::wstring wtext = StringToWString(text);
    AppLog("Keyboard", "SimulateKeyboardInput start, length=" + std::to_string(wtext.length()));
    
    ReleaseModifiers();
    Sleep(20);
    
    for (size_t i = 0; i < wtext.length(); i++) {
        wchar_t ch = wtext[i];
        if (ch == L'\r') {
            if (i + 1 < wtext.length() && wtext[i + 1] == L'\n') {
                ++i;
            }
            SendEnterKey();
            AppLog("Keyboard", "Sent ENTER");
        } else if (ch == L'\n') {
            SendEnterKey();
            AppLog("Keyboard", "Sent ENTER");
        } else if (ch == L'\t') {
            SendUnicodeChar(L' ');
            AppLog("Keyboard", "Sent SPACE (replaced TAB)");
        } else if (ch >= 32) {
            SendUnicodeChar(ch);
        }
        
        Sleep(1);
    }
    AppLog("Keyboard", "SimulateKeyboardInput done");
}

// ==================== 寮哄埗绮樿创 ====================
static HWND g_lastTargetWindow = nullptr;

static bool IsIgnoredWindow(HWND hwnd) {
    if (!hwnd) return true;
    wchar_t className[256];
    GetClassNameW(hwnd, className, 256);
    std::wstring cls(className);
    return cls == L"Shell_TrayWnd"
        || cls == L"NotifyIconOverflowWindow"
        || cls == L"DV2ControlHost"
        || cls == L"WorkerW"
        || cls == L"Progman";
}

static void RememberForegroundWindow() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || IsIgnoredWindow(hwnd)) return;
    DWORD pid;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) return;
    g_lastTargetWindow = hwnd;
    AppLog("ForcePaste", "Remembered target window: " + std::to_string((long long)(intptr_t)hwnd));
}

static bool ForceForegroundWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) return false;
    
    try {
        HWND foreground = GetForegroundWindow();
        if (foreground == hwnd) return true;
        
        DWORD targetThread = GetWindowThreadProcessId(hwnd, nullptr);
        DWORD foregroundThread = foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0;
        DWORD currentThread = GetCurrentThreadId();
        
        bool ok = false;
        if (foregroundThread != 0 && targetThread != 0) {
            AttachThreadInput(currentThread, foregroundThread, TRUE);
            AttachThreadInput(currentThread, targetThread, TRUE);
            
            SetFocus(hwnd);
            ok = SetForegroundWindow(hwnd) != 0;
            
            AttachThreadInput(currentThread, targetThread, FALSE);
            AttachThreadInput(currentThread, foregroundThread, FALSE);
        } else {
            SetFocus(hwnd);
            ok = SetForegroundWindow(hwnd) != 0;
        }
        
        AppLog("ForcePaste", "ForceForegroundWindow result: " + std::string(ok ? "success" : "failed"));
        return ok;
    } catch (...) {
        AppLog("ForcePaste", "ForceForegroundWindow exception");
        return false;
    }
}

static HWND GetFocusedWindowOfForeground() {
    HWND foreground = GetForegroundWindow();
    if (!foreground) return nullptr;
    
    DWORD thread = GetWindowThreadProcessId(foreground, nullptr);
    GUITHREADINFO info = {};
    info.cbSize = sizeof(GUITHREADINFO);
    if (thread != 0 && GetGUIThreadInfo(thread, &info)) {
        if (info.hwndFocus) return info.hwndFocus;
        if (info.hwndCaret) return info.hwndCaret;
    }
    return foreground;
}

static bool TryPasteByMessage(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    wchar_t className[256];
    GetClassNameW(hwnd, className, 256);
    std::wstring cls(className);
    
    bool messageFriendly = cls.find(L"Edit") != std::wstring::npos
        || cls.find(L"RichEdit") != std::wstring::npos
        || cls.find(L"TextBox") != std::wstring::npos;
    
    if (messageFriendly) {
        LRESULT result = SendMessageW(hwnd, WM_PASTE, 0, 0);
        AppLog("ForcePaste", "WM_PASTE sent to " + WStringToString(cls) + ", result=" + std::to_string((long long)result));
        return true;
    }
    return false;
}

static uint32_t SendCtrlV() {
    INPUT inputs[4] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 'V';
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'V';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    return SendInput(4, inputs, sizeof(INPUT));
}

static bool SetClipboardText(const std::string& text) {
    std::wstring wtext = NormalizeWindowsLineEndings(StringToWString(text));
    if (!OpenClipboard(nullptr)) {
        AppLog("ForcePaste", "OpenClipboard failed, error=" + std::to_string(GetLastError()));
        return false;
    }
    EmptyClipboard();
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (wtext.length() + 1) * sizeof(wchar_t));
    if (!hMem) {
        CloseClipboard();
        AppLog("ForcePaste", "GlobalAlloc failed");
        return false;
    }
    wchar_t* pMem = (wchar_t*)GlobalLock(hMem);
    memcpy(pMem, wtext.c_str(), (wtext.length() + 1) * sizeof(wchar_t));
    GlobalUnlock(hMem);
    SetClipboardData(CF_UNICODETEXT, hMem);
    CloseClipboard();
    AppLog("ForcePaste", "Clipboard set, length=" + std::to_string(wtext.length()));
    return true;
}

static std::string GetClipboardText() {
    if (!OpenClipboard(nullptr)) return "";
    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    std::string result;
    if (hData) {
        wchar_t* wtext = (wchar_t*)GlobalLock(hData);
        if (wtext) {
            result = WStringToString(wtext);
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return result;
}

static void ForcePaste(PasteMode mode) {
    RememberForegroundWindow();
    std::string clipboardContent = GetClipboardText();
    
    if (clipboardContent.empty()) {
        AppLog("ForcePaste", "Clipboard has no text.");
        return;
    }
    
    std::string originalText = clipboardContent;
    clipboardContent = TrimTrailingLineEndings(NormalizeLineEndingsToLf(clipboardContent));
    if (clipboardContent.empty()) {
        AppLog("ForcePaste", "Clipboard only contains line endings.");
        return;
    }
    HWND target = g_lastTargetWindow;
    
    AppLog("ForcePaste", "Start. Mode=" + std::to_string((int)mode) + ", TextLength=" + std::to_string(clipboardContent.length()) + ", Target=" + std::to_string((long long)(intptr_t)target));
    
    ReleaseModifiers();
    Sleep(50);
    
    bool useSimulateInput = (mode == PasteMode::SimulateInput);
    if (mode == PasteMode::AutoDetect) {
        if (target) {
            wchar_t className[256];
            GetClassNameW(target, className, 256);
            std::wstring cls(className);
            bool isRestricted = cls.find(L"Password") != std::wstring::npos
                || cls.find(L"Secure") != std::wstring::npos
                || cls.find(L"Credential") != std::wstring::npos;
            if (isRestricted) useSimulateInput = true;
        }
    }
    
    if (useSimulateInput) {
        AppLog("ForcePaste", "Using SimulateInput mode");
        SimulateKeyboardInput(clipboardContent);
        Sleep(50);
    } else {
        AppLog("ForcePaste", "Using Clipboard mode");
        bool clipboardSet = SetClipboardTextRawLf(clipboardContent);
        AppLog("ForcePaste", "ClipboardSet=" + std::string(clipboardSet ? "true" : "false"));
        if (!clipboardSet) return;
        
        HWND pasteTarget = GetFocusedWindowOfForeground();
        bool pasteMessageSent = TryPasteByMessage(pasteTarget);
        AppLog("ForcePaste", "PasteTarget=" + std::to_string((long long)(intptr_t)pasteTarget) + ", WmPaste=" + std::string(pasteMessageSent ? "true" : "false"));
        
        uint32_t sent = 0;
        if (!pasteMessageSent) {
            sent = SendCtrlV();
            AppLog("ForcePaste", "CtrlV SendInput=" + std::to_string(sent) + ", LastError=" + std::to_string(GetLastError()));
        }
        Sleep(100);
        
        SetClipboardText(originalText);
    }
}

// ==================== 鎵樼洏鑿滃崟 ====================
static void ShowTrayMenu();
static void UpdateTrayIcon();
static void StartScreenshot();
static void ShowSettings();
static void ProcessSelectedRegionAndAnalyze(HBITMAP selectedBmp);
static void ShowResultWindow();
static void ShowFloatingBall();
static HBITMAP CaptureFullScreen();

struct VirtualExplorerThreadParam {
    int index;
    HDESK desktop;
    wchar_t desktopName[128];
};

static std::wstring GetLastErrorText(DWORD error) {
    wchar_t* buffer = nullptr;
    DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
    DWORD len = FormatMessageW(flags, nullptr, error, 0, (LPWSTR)&buffer, 0, nullptr);
    std::wstring text = (len && buffer) ? buffer : L"Unknown error";
    if (buffer) LocalFree(buffer);
    while (!text.empty() && (text.back() == L'\r' || text.back() == L'\n' || text.back() == L'.' || text.back() == L' ')) {
        text.pop_back();
    }
    return text;
}

static void VirtualDesktopLog(const std::string& message) {
    AppLog("Desktop", message);
}

static DWORD WINAPI VirtualExplorerThreadProc(LPVOID lpParam) {
    VirtualExplorerThreadParam* param = (VirtualExplorerThreadParam*)lpParam;
    if (!param) return 1;

    bool ok = false;
    if (SetThreadDesktop(param->desktop)) {
        STARTUPINFOW si = {0};
        si.cb = sizeof(si);
        si.lpDesktop = param->desktopName;
        si.dwFlags = STARTF_FORCEOFFFEEDBACK;

        PROCESS_INFORMATION pi = {0};
        wchar_t cmdLine[] = L"explorer.exe";
        if (CreateProcessW(nullptr, cmdLine, nullptr, nullptr, FALSE,
                CREATE_NEW_CONSOLE | CREATE_UNICODE_ENVIRONMENT, nullptr, nullptr, &si, &pi)) {
            g_virtualExplorers[param->index] = pi.hProcess;
            CloseHandle(pi.hThread);
            ok = true;
        } else {
            DWORD err = GetLastError();
            VirtualDesktopLog("CreateProcessW explorer failed for desktop " + std::to_string(param->index) +
                ", error=" + std::to_string(err));
        }
    } else {
        DWORD err = GetLastError();
        VirtualDesktopLog("SetThreadDesktop failed for desktop " + std::to_string(param->index) +
            ", error=" + std::to_string(err));
    }

    delete param;
    return ok ? 0 : 1;
}

static bool LaunchExplorerOnVirtualDesktop(int index) {
    if (index <= 0 || index >= kVirtualDesktopCount || !g_virtualDesktops[index]) return false;

    wchar_t desktopName[128] = {0};
    DWORD needed = 0;
    if (!GetUserObjectInformationW(g_virtualDesktops[index], UOI_NAME, desktopName, sizeof(desktopName), &needed)) {
        DWORD err = GetLastError();
        VirtualDesktopLog("GetUserObjectInformationW failed for desktop " + std::to_string(index) +
            ", error=" + std::to_string(err));
        return false;
    }

    VirtualExplorerThreadParam* param = new(std::nothrow) VirtualExplorerThreadParam();
    if (!param) return false;
    param->index = index;
    param->desktop = g_virtualDesktops[index];
    wcsncpy_s(param->desktopName, desktopName, _TRUNCATE);

    HANDLE thread = CreateThread(nullptr, 0, VirtualExplorerThreadProc, param, 0, nullptr);
    if (!thread) {
        DWORD err = GetLastError();
        delete param;
        VirtualDesktopLog("CreateThread explorer launcher failed for desktop " + std::to_string(index) +
            ", error=" + std::to_string(err));
        return false;
    }

    DWORD wait = WaitForSingleObject(thread, 10000);
    CloseHandle(thread);
    if (wait == WAIT_TIMEOUT) {
        VirtualDesktopLog("Explorer launcher timeout for desktop " + std::to_string(index));
    }
    return g_virtualExplorers[index] != nullptr;
}

static bool InitializeVirtualDesktops() {
    if (g_virtualDesktopsInitialized) return true;

    g_virtualDesktops[0] = GetThreadDesktop(GetCurrentThreadId());
    if (!g_virtualDesktops[0]) {
        DWORD err = GetLastError();
        VirtualDesktopLog("GetThreadDesktop failed, error=" + std::to_string(err));
        return false;
    }

    g_currentVirtualDesktop = 0;
    g_virtualDesktopsInitialized = true;
    VirtualDesktopLog("Virtual desktop base initialized");
    return true;
}

static const wchar_t* GetVirtualDesktopName(int index) {
    static const wchar_t* names[kVirtualDesktopCount] = {
        L"Default",
        L"QuickMateDesktop-1",
        L"QuickMateDesktop-2",
        L"QuickMateDesktop-3"
    };
    return (index >= 0 && index < kVirtualDesktopCount) ? names[index] : L"";
}

static bool EnsureVirtualDesktopReady(int index) {
    if (!g_virtualDesktopsInitialized && !InitializeVirtualDesktops()) return false;
    if (index == 0) return g_virtualDesktops[0] != nullptr;
    if (index < 0 || index >= kVirtualDesktopCount) return false;

    if (!g_virtualDesktops[index]) {
        const wchar_t* name = GetVirtualDesktopName(index);
        g_virtualDesktops[index] = CreateDesktopW(name, nullptr, nullptr, 0, GENERIC_ALL, nullptr);
        if (!g_virtualDesktops[index] && GetLastError() == ERROR_ALREADY_EXISTS) {
            g_virtualDesktops[index] = OpenDesktopW(name, 0, FALSE, GENERIC_ALL);
        }
        if (!g_virtualDesktops[index]) {
            DWORD err = GetLastError();
            VirtualDesktopLog("Create/Open desktop failed for index " + std::to_string(index) +
                ", error=" + std::to_string(err));
            return false;
        }
        VirtualDesktopLog("Desktop created lazily: " + std::to_string(index + 1));
    }

    bool explorerRunning = false;
    if (g_virtualExplorers[index]) {
        DWORD exitCode = 0;
        if (GetExitCodeProcess(g_virtualExplorers[index], &exitCode) && exitCode == STILL_ACTIVE) {
            explorerRunning = true;
        } else {
            CloseHandle(g_virtualExplorers[index]);
            g_virtualExplorers[index] = nullptr;
            VirtualDesktopLog("Explorer was not running, will relaunch: desktop=" + std::to_string(index + 1));
        }
    }
    if (!explorerRunning) {
        LaunchExplorerOnVirtualDesktop(index);
    }
    return true;
}

static bool SwitchToVirtualDesktop(int index) {
    if (index < 0 || index >= kVirtualDesktopCount) return false;
    if (!EnsureVirtualDesktopReady(index)) {
        MessageBoxW(g_hwnd, L"\u684c\u9762\u5207\u6362\u521d\u59cb\u5316\u5931\u8d25\uff0c\u8bf7\u67e5\u770b quickmate.log\u3002", L"\u5207\u5c4f\u5931\u8d25", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!g_virtualDesktops[index]) return false;
    if (index == g_currentVirtualDesktop) return true;

    if (!SwitchDesktop(g_virtualDesktops[index])) {
        DWORD err = GetLastError();
        VirtualDesktopLog("SwitchDesktop failed: target=" + std::to_string(index) +
            ", error=" + std::to_string(err));
        MessageBoxW(g_hwnd, L"\u5207\u6362\u684c\u9762\u5931\u8d25\uff0c\u8bf7\u67e5\u770b quickmate.log\u3002", L"\u5207\u5c4f\u5931\u8d25", MB_OK | MB_ICONWARNING);
        return false;
    }

    g_currentVirtualDesktop = index;
    VirtualDesktopLog("Switched to desktop " + std::to_string(index + 1));
    return true;
}

static void UnregisterVirtualDesktopHotkeys() {
    if (!g_hwnd) return;
    for (int i = 0; i < kVirtualDesktopCount; ++i) {
        UnregisterHotKey(g_hwnd, kVirtualDesktopHotkeyBase + i);
    }
}

static bool RegisterVirtualDesktopHotkeys();

static bool ProbeDesktopHotkeys(const AppConfig& config, std::wstring& message) {
    if (!g_hwnd) return true;
    UnregisterVirtualDesktopHotkeys();
    const int probeBase = 9100;
    std::vector<int> registered;
    for (int i = 0; i < kVirtualDesktopCount; ++i) {
        UINT key = GetDesktopHotkeyKey(i, config.desktopHotkeyKeySet);
        int id = probeBase + i;
        UnregisterHotKey(g_hwnd, id);
        if (!RegisterHotKey(g_hwnd, id, 0, key)) {
            DWORD err = GetLastError();
            for (int rid : registered) UnregisterHotKey(g_hwnd, rid);
            message = L"\u684c\u9762\u5207\u6362\u5feb\u6377\u952e F" + std::to_wstring(i + 1) + L" \u5df2\u88ab\u5360\u7528\uff0c\u8bf7\u5148\u89e3\u9664\u5360\u7528\u540e\u518d\u4fdd\u5b58\u3002";
            VirtualDesktopLog("Probe desktop hotkey failed: desktop=" + std::to_string(i + 1) +
                ", key=F" + std::to_string(i + 1) +
                ", error=" + std::to_string(err));
            RegisterVirtualDesktopHotkeys();
            return false;
        }
        registered.push_back(id);
    }
    for (int rid : registered) UnregisterHotKey(g_hwnd, rid);
    RegisterVirtualDesktopHotkeys();
    return true;
}

static bool RegisterVirtualDesktopHotkeys() {
    if (!g_hwnd) return false;
    UnregisterVirtualDesktopHotkeys();

    for (int i = 0; i < kVirtualDesktopCount; ++i) {
        UINT key = GetDesktopHotkeyKey(i, g_config.desktopHotkeyKeySet);
        if (!RegisterHotKey(g_hwnd, kVirtualDesktopHotkeyBase + i, 0, key)) {
            DWORD err = GetLastError();
            for (int j = 0; j < i; ++j) UnregisterHotKey(g_hwnd, kVirtualDesktopHotkeyBase + j);
            VirtualDesktopLog("Register desktop hotkey failed: desktop=" + std::to_string(i + 1) +
                ", key=F" + std::to_string(i + 1) +
                ", error=" + std::to_string(err));
            return false;
        }
    }
    VirtualDesktopLog("Desktop hotkeys registered (F1-F4)");
    return true;
}

static void CleanupVirtualDesktops() {
    UnregisterVirtualDesktopHotkeys();
    for (int i = 1; i < kVirtualDesktopCount; ++i) {
        if (g_virtualExplorers[i]) {
            TerminateProcess(g_virtualExplorers[i], 0);
            CloseHandle(g_virtualExplorers[i]);
            g_virtualExplorers[i] = nullptr;
        }
        if (g_virtualDesktops[i]) {
            CloseDesktop(g_virtualDesktops[i]);
            g_virtualDesktops[i] = nullptr;
        }
    }
    g_virtualDesktops[0] = nullptr;
    g_virtualDesktopsInitialized = false;
}

static void ShowTrayMenu() {
    POINT pt;
    GetCursorPos(&pt);
    
    HMENU hMenu = CreatePopupMenu();
    AppendMenuW(hMenu, MF_STRING, 1, L"\u533a\u57df\u622a\u56fe AI");
    AppendMenuW(hMenu, MF_STRING, 2, L"\u5f3a\u5236\u7c98\u8d34");
    AppendMenuW(hMenu, MF_STRING, 3, L"\u8bbe\u7f6e");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, kTrayDesktopBase + 0, L"\u5207\u6362\u5230\u684c\u9762 1");
    AppendMenuW(hMenu, MF_STRING, kTrayDesktopBase + 1, L"\u5207\u6362\u5230\u684c\u9762 2");
    AppendMenuW(hMenu, MF_STRING, kTrayDesktopBase + 2, L"\u5207\u6362\u5230\u684c\u9762 3");
    AppendMenuW(hMenu, MF_STRING, kTrayDesktopBase + 3, L"\u5207\u6362\u5230\u684c\u9762 4");
    std::wstring desktopHotkeyText = L"\u5f53\u524d\u5207\u5c4f\uff1a" + GetDesktopHotkeyLabel(g_config);
    AppendMenuW(hMenu, MF_STRING | MF_GRAYED, 0, desktopHotkeyText.c_str());
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, 4, L"\u9000\u51fa");
    
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD, pt.x, pt.y, 0, g_hwnd, nullptr);
    DestroyMenu(hMenu);
    
    switch (cmd) {
        case 1: StartScreenshot(); break;
        case 2: ForcePaste(g_config.forcePasteMode); break;
        case 3: ShowSettings(); break;
        case kTrayDesktopBase + 0: SwitchToVirtualDesktop(0); break;
        case kTrayDesktopBase + 1: SwitchToVirtualDesktop(1); break;
        case kTrayDesktopBase + 2: SwitchToVirtualDesktop(2); break;
        case kTrayDesktopBase + 3: SwitchToVirtualDesktop(3); break;
        case 4: PostQuitMessage(0); break;
    }
}

static void UpdateTrayIcon() {
    g_nid.cbSize = sizeof(NOTIFYICONDATAW);
    g_nid.hWnd = g_hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
    g_nid.uCallbackMessage = WM_USER + 1;
    g_nid.hIcon = g_hIcon;
    wcsncpy_s(g_nid.szTip, L"QuickMate", _TRUNCATE);
    Shell_NotifyIconW(NIM_ADD, &g_nid);
}

// ==================== 璁剧疆绐楀彛 (鍙傝€?QuickMate.Win7.SettingsForm) ====================
struct SettingsControls {
    HWND hApiKey;
    HWND hBaseUrl;
    HWND hModel;
    HWND hScreenshotKey;
    HWND hScreenshotModifiers;
    HWND hPasteKey;
    HWND hPasteModifiers;
    HWND hPasteMode;
    HWND hDesktopModifier;
    HWND hDesktopKeySet;
    HWND hDesktopHint;
    HWND hHotkeyError;
    HWND hTestButton;
    HWND hSaveButton;
    HWND hCancelButton;
    HWND hUnlockButton;
    HWND hViewApiButton;
    AppConfig config;
    bool validated;
    bool isUnlocked;
    bool apiKeyVisible;
    int scrollY;
    int contentHeight;
};

struct UnlockDialogState {
    bool success = false;
    std::string apiKey;
};

static const char* GetUnlockApiKeyForPassword(const wchar_t* password) {
    // Preset unlock entries. Replace these with your own password -> API key mappings.
    // Example: if (wcscmp(password, L"your_password") == 0) return "your-api-key";
    return nullptr;
}

static SettingsControls* GetSettingsControls(HWND hwnd) {
    return (SettingsControls*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
}

static int ClampInt(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static int GetSettingsMaxScroll(HWND hWnd, SettingsControls* ctrl) {
    if (!ctrl) return 0;
    RECT rc{};
    GetClientRect(hWnd, &rc);
    int clientHeight = rc.bottom - rc.top;
    return std::max(0, ctrl->contentHeight - clientHeight);
}

static void UpdateSettingsScrollBar(HWND hWnd) {
    SettingsControls* ctrl = GetSettingsControls(hWnd);
    if (!ctrl) return;
    RECT rc{};
    GetClientRect(hWnd, &rc);
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = std::max(0, ctrl->contentHeight - 1);
    si.nPage = std::max(1, (int)(rc.bottom - rc.top));
    si.nPos = ctrl->scrollY;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
}

static void SetSettingsScroll(HWND hWnd, int targetY) {
    SettingsControls* ctrl = GetSettingsControls(hWnd);
    if (!ctrl) return;
    int maxScroll = GetSettingsMaxScroll(hWnd, ctrl);
    targetY = ClampInt(targetY, 0, maxScroll);
    int dy = ctrl->scrollY - targetY;
    if (dy != 0) {
        ctrl->scrollY = targetY;
        ScrollWindowEx(hWnd, 0, dy, nullptr, nullptr, nullptr, nullptr,
            SW_INVALIDATE | SW_ERASE | SW_SCROLLCHILDREN);
        UpdateWindow(hWnd);
    }
    UpdateSettingsScrollBar(hWnd);
}

// ==================== 璁剧疆绐楀彛鏍峰紡 ====================
static HBRUSH g_settingsBgBrush = nullptr;
static HBRUSH g_settingsCardBrush = nullptr;
static HBRUSH g_settingsInputBrush = nullptr;
static HBRUSH g_settingsPrimaryBtnBrush = nullptr;
static HBRUSH g_settingsSecondaryBtnBrush = nullptr;
static HPEN g_settingsCardBorderPen = nullptr;
static HPEN g_settingsInputBorderPen = nullptr;

static void InitSettingsBrushes() {
    if (!g_settingsBgBrush) {
        g_settingsBgBrush = CreateSolidBrush(RGB(247, 248, 250));
        g_settingsCardBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_settingsInputBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_settingsPrimaryBtnBrush = CreateSolidBrush(RGB(31, 95, 160));
        g_settingsSecondaryBtnBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_settingsCardBorderPen = CreatePen(PS_SOLID, 1, RGB(220, 226, 235));
        g_settingsInputBorderPen = CreatePen(PS_SOLID, 1, RGB(200, 209, 222));
    }
}

static void CleanupSettingsBrushes() {
    if (g_settingsBgBrush) { DeleteObject(g_settingsBgBrush); g_settingsBgBrush = nullptr; }
    if (g_settingsCardBrush) { DeleteObject(g_settingsCardBrush); g_settingsCardBrush = nullptr; }
    if (g_settingsInputBrush) { DeleteObject(g_settingsInputBrush); g_settingsInputBrush = nullptr; }
    if (g_settingsPrimaryBtnBrush) { DeleteObject(g_settingsPrimaryBtnBrush); g_settingsPrimaryBtnBrush = nullptr; }
    if (g_settingsSecondaryBtnBrush) { DeleteObject(g_settingsSecondaryBtnBrush); g_settingsSecondaryBtnBrush = nullptr; }
    if (g_settingsCardBorderPen) { DeleteObject(g_settingsCardBorderPen); g_settingsCardBorderPen = nullptr; }
    if (g_settingsInputBorderPen) { DeleteObject(g_settingsInputBorderPen); g_settingsInputBorderPen = nullptr; }
}

static HFONT CreateSettingsFont(int size, bool bold = false) {
    return CreateFontW(-size, 0, 0, 0, bold ? FW_SEMIBOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Microsoft YaHei UI");
}

static void StyleEdit(HWND hwnd) {
    SetWindowTheme(hwnd, L"Explorer", nullptr);
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(14), TRUE);
    SendMessage(hwnd, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELONG(10, 10));
}

static void StyleCombo(HWND hwnd) {
    SetWindowTheme(hwnd, L"Explorer", nullptr);
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(14), TRUE);
    SendMessage(hwnd, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    SendMessage(hwnd, CB_SETITEMHEIGHT, 0, 22);
}

static void StyleButton(HWND hwnd, bool primary = false) {
    SetWindowTheme(hwnd, nullptr, nullptr);
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(14, true), TRUE);
    SetWindowLongPtr(hwnd, GWLP_USERDATA, primary ? 1 : 0);
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    SetWindowLongPtr(hwnd, GWL_STYLE, style | BS_OWNERDRAW);
}

static void StyleLabel(HWND hwnd, bool bold = true, int size = 15) {
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(size, bold), TRUE);
}

static void StyleTitleLabel(HWND hwnd) {
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(22, true), TRUE);
}

static void StyleSectionLabel(HWND hwnd) {
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(14, true), TRUE);
}

static void StyleHintLabel(HWND hwnd) {
    SendMessage(hwnd, WM_SETFONT, (WPARAM)CreateSettingsFont(12, false), TRUE);
}

// 缁樺埗鍦嗚鐭╁舰
static void DrawRoundRect(HDC hdc, RECT rect, int radius, HBRUSH brush, HPEN pen) {
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
}

static const wchar_t* g_hotkeyNames[] = {
    L"0", L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9",
    L"F1", L"F2", L"F3", L"F4", L"F5", L"F6", L"F7", L"F8", L"F9", L"F10", L"F11", L"F12",
    L"A"
};

static const int g_hotkeyValues[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    VK_F1, VK_F2, VK_F3, VK_F4, VK_F5, VK_F6, VK_F7, VK_F8, VK_F9, VK_F10, VK_F11, VK_F12,
    'A'
};

static const int g_hotkeyCount = sizeof(g_hotkeyValues) / sizeof(g_hotkeyValues[0]);

static int FindHotkeyIndex(int key, int fallbackKey) {
    int fallbackIndex = 0;
    for (int i = 0; i < g_hotkeyCount; ++i) {
        if (g_hotkeyValues[i] == fallbackKey) fallbackIndex = i;
        if (g_hotkeyValues[i] == key) return i;
    }
    return fallbackIndex;
}

static bool IsInvalidHotkey(int key, int modifiers) {
    return key == 0 || modifiers == 0;
}

static bool ValidateHotkeys(HWND owner, int screenshotKey, int screenshotModifiers, int pasteKey, int pasteModifiers, bool showMessage) {
    const wchar_t* message = nullptr;
    if (IsInvalidHotkey(screenshotKey, screenshotModifiers)) {
        message = L"\u622a\u56fe\u8bc6\u522b\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    } else if (IsInvalidHotkey(pasteKey, pasteModifiers)) {
        message = L"\u5feb\u901f\u7c98\u8d34\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    } else if (screenshotKey == pasteKey && screenshotModifiers == pasteModifiers) {
        message = L"\u5feb\u6377\u952e\u51b2\u7a81\uff1a\u622a\u56fe\u8bc6\u522b\u548c\u5feb\u901f\u7c98\u8d34\u4e0d\u80fd\u4f7f\u7528\u540c\u4e00\u7ec4\u5408\u3002";
    }

    if (message) {
        if (showMessage) MessageBoxW(owner, message, L"\u5feb\u6377\u952e\u9519\u8bef", MB_OK | MB_ICONWARNING);
        return false;
    }
    return true;
}

static std::wstring GetHotkeyValidationMessage(int screenshotKey, int screenshotModifiers, int pasteKey, int pasteModifiers) {
    if (IsInvalidHotkey(screenshotKey, screenshotModifiers)) {
        return L"\u622a\u56fe\u8bc6\u522b\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    }
    if (IsInvalidHotkey(pasteKey, pasteModifiers)) {
        return L"\u5feb\u901f\u7c98\u8d34\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    }
    if (screenshotKey == pasteKey && screenshotModifiers == pasteModifiers) {
        return L"\u5feb\u6377\u952e\u51b2\u7a81\uff1a\u622a\u56fe\u8bc6\u522b\u548c\u5feb\u901f\u7c98\u8d34\u4e0d\u80fd\u4f7f\u7528\u540c\u4e00\u7ec4\u5408\u3002";
    }
    return L"";
}

static bool TryRegisterHotkeyProbe(int modifiers, int key) {
    if (!g_hwnd) return true;
    const int probeId = 9001;
    UnregisterHotKey(g_hwnd, probeId);
    BOOL ok = RegisterHotKey(g_hwnd, probeId, modifiers, key);
    if (ok) UnregisterHotKey(g_hwnd, probeId);
    return ok ? true : false;
}

static std::wstring GetStrictHotkeyValidationMessage(int screenshotKey, int screenshotModifiers, int pasteKey, int pasteModifiers, bool checkSystemConflict) {
    if (IsInvalidHotkey(screenshotKey, screenshotModifiers)) {
        return L"\u622a\u56fe\u8bc6\u522b\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    }
    if (IsInvalidHotkey(pasteKey, pasteModifiers)) {
        return L"\u5feb\u901f\u7c98\u8d34\u5feb\u6377\u952e\u65e0\u6548\uff1a\u8bf7\u9009\u62e9 Control/Alt/Shift \u4e4b\u4e00\u6216\u7ec4\u5408\u952e\u3002";
    }
    if (screenshotKey == pasteKey && screenshotModifiers == pasteModifiers) {
        return L"\u5feb\u6377\u952e\u51b2\u7a81\uff1a\u622a\u56fe\u8bc6\u522b\u548c\u5feb\u901f\u7c98\u8d34\u4e0d\u80fd\u4f7f\u7528\u540c\u4e00\u7ec4\u5408\u3002";
    }
    bool screenshotUnchanged = (screenshotKey == g_config.screenshotKey && screenshotModifiers == g_config.screenshotModifiers);
    bool pasteUnchanged = (pasteKey == g_config.forcePasteKey && pasteModifiers == g_config.forcePasteModifiers);
    if (checkSystemConflict && !screenshotUnchanged && !TryRegisterHotkeyProbe(screenshotModifiers, screenshotKey)) {
        return L"\u5feb\u6377\u952e\u51b2\u7a81\uff1a\u622a\u56fe\u8bc6\u522b\u5feb\u6377\u952e\u5df2\u88ab\u7cfb\u7edf\u6216\u5176\u4ed6\u7a0b\u5e8f\u5360\u7528\uff0c\u8bf7\u66f4\u6362\u540e\u518d\u4fdd\u5b58\u3002";
    }
    if (checkSystemConflict && !pasteUnchanged && !TryRegisterHotkeyProbe(pasteModifiers, pasteKey)) {
        return L"\u5feb\u6377\u952e\u51b2\u7a81\uff1a\u5feb\u901f\u7c98\u8d34\u5feb\u6377\u952e\u5df2\u88ab\u7cfb\u7edf\u6216\u5176\u4ed6\u7a0b\u5e8f\u5360\u7528\uff0c\u8bf7\u66f4\u6362\u540e\u518d\u4fdd\u5b58\u3002";
    }
    return L"";
}

static bool ValidateHotkeysStrict(HWND owner, int screenshotKey, int screenshotModifiers, int pasteKey, int pasteModifiers, bool showMessage, bool checkSystemConflict) {
    std::wstring message = GetStrictHotkeyValidationMessage(screenshotKey, screenshotModifiers, pasteKey, pasteModifiers, checkSystemConflict);
    if (!message.empty()) {
        if (showMessage) MessageBoxW(owner, message.c_str(), L"\u5feb\u6377\u952e\u9519\u8bef", MB_OK | MB_ICONWARNING);
        return false;
    }
    return true;
}

static bool ReadSettingsHotkeys(SettingsControls* ctrl, int& screenshotKey, int& screenshotModifiers, int& pasteKey, int& pasteModifiers) {
    if (!ctrl) return false;
    int modVals[] = {0, MOD_CONTROL, MOD_ALT, MOD_SHIFT, MOD_CONTROL | MOD_ALT, MOD_CONTROL | MOD_SHIFT, MOD_ALT | MOD_SHIFT};

    int idx = (int)SendMessage(ctrl->hScreenshotKey, CB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= g_hotkeyCount) idx = FindHotkeyIndex('1', '1');
    screenshotKey = g_hotkeyValues[idx];

    idx = (int)SendMessage(ctrl->hPasteKey, CB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= g_hotkeyCount) idx = FindHotkeyIndex('2', '2');
    pasteKey = g_hotkeyValues[idx];

    idx = (int)SendMessage(ctrl->hScreenshotModifiers, CB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= 7) idx = 1;
    screenshotModifiers = modVals[idx];

    idx = (int)SendMessage(ctrl->hPasteModifiers, CB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= 7) idx = 1;
    pasteModifiers = modVals[idx];
    return true;
}

static void UpdateHotkeyError(HWND hWnd) {
    SettingsControls* ctrl = GetSettingsControls(hWnd);
    if (!ctrl || !ctrl->hHotkeyError) return;

    int screenshotKey = 0, screenshotModifiers = 0, pasteKey = 0, pasteModifiers = 0;
    ReadSettingsHotkeys(ctrl, screenshotKey, screenshotModifiers, pasteKey, pasteModifiers);
    std::wstring message = GetStrictHotkeyValidationMessage(screenshotKey, screenshotModifiers, pasteKey, pasteModifiers, true);
    SetWindowTextW(ctrl->hHotkeyError, message.c_str());
    ShowWindow(ctrl->hHotkeyError, message.empty() ? SW_HIDE : SW_SHOW);
}

static void RegisterConfiguredHotkeys() {
    UnregisterHotKey(g_hwnd, 1);
    UnregisterHotKey(g_hwnd, 2);
    if (!ValidateHotkeys(g_hwnd, g_config.screenshotKey, g_config.screenshotModifiers, g_config.forcePasteKey, g_config.forcePasteModifiers, false)) {
        AppLog("Hotkey", "Skipped invalid or conflicting hotkeys");
        return;
    }
    BOOL screenshotOk = RegisterHotKey(g_hwnd, 1, g_config.screenshotModifiers, g_config.screenshotKey);
    DWORD screenshotErr = screenshotOk ? 0 : GetLastError();
    BOOL pasteOk = RegisterHotKey(g_hwnd, 2, g_config.forcePasteModifiers, g_config.forcePasteKey);
    DWORD pasteErr = pasteOk ? 0 : GetLastError();
    if (!screenshotOk || !pasteOk) {
        AppLog("Hotkey", "Register failed: screenshot=" + std::string(screenshotOk ? "ok" : "failed") +
            ", screenshotErr=" + std::to_string(screenshotErr) +
            ", paste=" + std::string(pasteOk ? "ok" : "failed") +
            ", pasteErr=" + std::to_string(pasteErr));
    }
}

#if 0
static void AddLabeledInput(HWND parent, int y, const wchar_t* label, const wchar_t* hint, HWND* outEdit, AppConfig& config, const std::string& value) {
    // 鏍囩
    HWND hLabel = CreateWindowW(L"STATIC", label, WS_CHILD | WS_VISIBLE,
        40, y, 700, 26, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 17);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10); // 鏍囪涓烘繁鑹叉爣绛?    
    // 杈撳叆妗嗗鍣紙鐧借壊鑳屾櫙锛?    HWND hInputFrame = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOTIFY,
        40, y + 30, 700, 46, parent, nullptr, nullptr, nullptr);
    SetWindowLongPtr(hInputFrame, GWLP_USERDATA, 1); // 鏍囪涓鸿緭鍏ユ瀹瑰櫒
    
    // 杈撳叆妗?    *outEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", 
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        10, 7, 680, 32, hInputFrame, nullptr, nullptr, nullptr);
    StyleEdit(*outEdit);
    SetWindowLongPtr(*outEdit, GWLP_USERDATA, 2); // 鏍囪涓鸿緭鍏ユ
    
    std::wstring wvalue = StringToWString(value);
    SendMessage(*outEdit, WM_SETTEXT, 0, (LPARAM)wvalue.c_str());
    
    // 鎻愮ず鏂囧瓧
    HWND hHint = CreateWindowW(L"STATIC", hint, WS_CHILD | WS_VISIBLE | SS_LEFT,
        40, y + 80, 700, 32, parent, nullptr, nullptr, nullptr);
    StyleHintLabel(hHint);
    SetWindowLongPtr(hHint, GWLP_USERDATA, 11); // 鏍囪涓虹伆鑹叉彁绀?}

static void AddHotkeyRow(HWND parent, int y, const wchar_t* label, HWND* outKey, HWND* outModifiers) {
    HWND hLabel = CreateWindowW(L"STATIC", label, WS_CHILD | WS_VISIBLE,
        40, y + 7, 140, 30, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 17);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10); // 鏍囪涓烘繁鑹叉爣绛?    
    *outKey = CreateWindowW(L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        190, y, 200, 240, parent, nullptr, nullptr, nullptr);
    StyleCombo(*outKey);
    
    *outModifiers = CreateWindowW(L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        410, y, 220, 240, parent, nullptr, nullptr, nullptr);
    StyleCombo(*outModifiers);
}

static void AddDesktopHotkeyRow(HWND parent, int y, HWND* outModifier, HWND* outKeySet) {
    HWND hLabel = CreateWindowW(L"STATIC", L"\u684c\u9762\u5207\u6362", WS_CHILD | WS_VISIBLE,
        36, y + 6, 140, 24, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 13);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10);

    HWND hHint = CreateWindowW(L"STATIC", L"F1 / F2 / F3 / F4", WS_CHILD | WS_VISIBLE,
        190, y + 6, 300, 24, parent, nullptr, nullptr, nullptr);
    StyleLabel(hHint, false, 13);
    SetWindowLongPtr(hHint, GWLP_USERDATA, 10);

    *outModifier = nullptr;
    *outKeySet = nullptr;
}

#endif

static void AddDesktopHotkeyRow(HWND parent, int y, HWND* outModifier, HWND* outKeySet) {
    HWND hLabel = CreateWindowW(L"STATIC", L"\u684c\u9762\u5207\u6362", WS_CHILD | WS_VISIBLE,
        36, y + 6, 140, 24, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 13);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10);

    HWND hHint = CreateWindowW(L"STATIC", L"F1 / F2 / F3 / F4", WS_CHILD | WS_VISIBLE,
        190, y + 6, 300, 24, parent, nullptr, nullptr, nullptr);
    StyleLabel(hHint, false, 13);
    SetWindowLongPtr(hHint, GWLP_USERDATA, 10);

    *outModifier = nullptr;
    *outKeySet = nullptr;
}

static void AddLabeledInput(HWND parent, int y, const wchar_t* label, const wchar_t* hint, HWND* outEdit, AppConfig& config, const std::string& value) {
    HWND hLabel = CreateWindowW(L"STATIC", label, WS_CHILD | WS_VISIBLE,
        36, y, 760, 22, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 13);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10);

    HWND hInputFrame = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOTIFY,
        36, y + 26, 748, 42, parent, nullptr, nullptr, nullptr);
    SetWindowLongPtr(hInputFrame, GWLP_USERDATA, 1);

    *outEdit = CreateWindowExW(0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        12, 7, 724, 28, hInputFrame, nullptr, nullptr, nullptr);
    StyleEdit(*outEdit);
    SetWindowLongPtr(*outEdit, GWLP_USERDATA, 2);

    std::wstring wvalue = StringToWString(value);
    SendMessage(*outEdit, WM_SETTEXT, 0, (LPARAM)wvalue.c_str());

    HWND hHint = CreateWindowW(L"STATIC", hint, WS_CHILD | WS_VISIBLE | SS_LEFT,
        36, y + 74, 748, 24, parent, nullptr, nullptr, nullptr);
    StyleHintLabel(hHint);
    SetWindowLongPtr(hHint, GWLP_USERDATA, 11);
}

static void AddHotkeyRow(HWND parent, int y, const wchar_t* label, HWND* outKey, HWND* outModifiers) {
    HWND hLabel = CreateWindowW(L"STATIC", label, WS_CHILD | WS_VISIBLE,
        36, y + 6, 140, 24, parent, nullptr, nullptr, nullptr);
    StyleLabel(hLabel, true, 13);
    SetWindowLongPtr(hLabel, GWLP_USERDATA, 10);

    *outKey = CreateWindowW(L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        190, y, 190, 240, parent, nullptr, nullptr, nullptr);
    StyleCombo(*outKey);

    *outModifiers = CreateWindowW(L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
        412, y, 220, 240, parent, nullptr, nullptr, nullptr);
    StyleCombo(*outModifiers);
}

static LRESULT CALLBACK SettingsWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    SettingsControls* ctrl = GetSettingsControls(hWnd);
    
    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
        ctrl = new SettingsControls();
        ctrl->config = *(AppConfig*)cs->lpCreateParams;
        ctrl->validated = false;
        ctrl->isUnlocked = false;
        ctrl->apiKeyVisible = false;
        ctrl->scrollY = 0;
        ctrl->contentHeight = 720;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)ctrl);
        
        InitSettingsBrushes();
        
        SetWindowPos(hWnd, nullptr, 0, 0, 820, 640, SWP_NOMOVE | SWP_NOZORDER);
        
        // 鏍囬
        HWND hTitle = CreateWindowW(L"STATIC", L"QuickMate", WS_CHILD | WS_VISIBLE,
            28, 20, 400, 34, hWnd, nullptr, nullptr, nullptr);
        StyleTitleLabel(hTitle);
        SetWindowLongPtr(hTitle, GWLP_USERDATA, 12);
        
        // AI 鏈嶅姟鍖哄煙鏍囬
        HWND hAiSection = CreateWindowW(L"STATIC", L"\u8bc6\u56fe\u670d\u52a1", WS_CHILD | WS_VISIBLE,
            36, 76, 400, 22, hWnd, nullptr, nullptr, nullptr);
        StyleSectionLabel(hAiSection);
        SetWindowLongPtr(hAiSection, GWLP_USERDATA, 13);
        
        AddLabeledInput(hWnd, 104, L"\u670d\u52a1\u5bc6\u94a5",
            L"\u7c98\u8d34\u706b\u5c71\u65b9\u821f API Key\u3002\u5bc6\u94a5\u53ea\u4fdd\u5b58\u5728\u672c\u673a\uff0c\u7528\u4e8e\u8c03\u7528\u8bc6\u56fe\u6a21\u578b\u3002",
            &ctrl->hApiKey, ctrl->config, ctrl->config.apiKey);
        SendMessage(ctrl->hApiKey, EM_SETPASSWORDCHAR, (WPARAM)L'\u25cf', 0);
        
        AddLabeledInput(hWnd, 202, L"\u670d\u52a1\u5730\u5740",
            L"\u901a\u5e38\u4fdd\u6301\u9ed8\u8ba4\u5373\u53ef\uff1b\u53ea\u6709\u4f7f\u7528\u81ea\u5b9a\u4e49\u7f51\u5173\u6216\u4ee3\u7406\u5730\u5740\u65f6\u624d\u9700\u8981\u4fee\u6539\u3002",
            &ctrl->hBaseUrl, ctrl->config, ctrl->config.baseUrl);
        
        AddLabeledInput(hWnd, 300, L"\u8bc6\u56fe\u6a21\u578b",
            L"\u9ed8\u8ba4\u4f7f\u7528\u8f7b\u91cf\u6a21\u578b\uff1b\u63a5\u53e3\u4e0d\u652f\u6301\u65f6\uff0c\u7a0b\u5e8f\u4f1a\u81ea\u52a8\u5c1d\u8bd5\u5907\u7528\u6a21\u578b\u3002",
            &ctrl->hModel, ctrl->config, ctrl->config.model);
        
        HWND hHotkeySection = CreateWindowW(L"STATIC", L"\u5feb\u6377\u952e", WS_CHILD | WS_VISIBLE,
            36, 410, 400, 22, hWnd, nullptr, nullptr, nullptr);
        StyleSectionLabel(hHotkeySection);
        SetWindowLongPtr(hHotkeySection, GWLP_USERDATA, 13);
        
        AddHotkeyRow(hWnd, 442, L"\u622a\u56fe\u8bc6\u522b", &ctrl->hScreenshotKey, &ctrl->hScreenshotModifiers);
        AddHotkeyRow(hWnd, 486, L"\u5feb\u901f\u7c98\u8d34", &ctrl->hPasteKey, &ctrl->hPasteModifiers);
        ctrl->hHotkeyError = CreateWindowW(L"STATIC", L"", WS_CHILD | SS_LEFT,
            36, 526, 748, 24, hWnd, nullptr, nullptr, nullptr);
        StyleHintLabel(ctrl->hHotkeyError);
        SetWindowLongPtr(ctrl->hHotkeyError, GWLP_USERDATA, 14);

        HWND hDesktopSection = CreateWindowW(L"STATIC", L"\u684c\u9762\u5207\u6362", WS_CHILD | WS_VISIBLE,
            36, 558, 400, 22, hWnd, nullptr, nullptr, nullptr);
        StyleSectionLabel(hDesktopSection);
        SetWindowLongPtr(hDesktopSection, GWLP_USERDATA, 13);

        AddDesktopHotkeyRow(hWnd, 590, &ctrl->hDesktopModifier, &ctrl->hDesktopKeySet);
        ctrl->hDesktopHint = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_LEFT,
            36, 630, 748, 24, hWnd, nullptr, nullptr, nullptr);
        StyleHintLabel(ctrl->hDesktopHint);
        SetWindowLongPtr(ctrl->hDesktopHint, GWLP_USERDATA, 11);
        
        for (int i = 0; i < g_hotkeyCount; i++) {
            SendMessage(ctrl->hScreenshotKey, CB_ADDSTRING, 0, (LPARAM)g_hotkeyNames[i]);
            SendMessage(ctrl->hPasteKey, CB_ADDSTRING, 0, (LPARAM)g_hotkeyNames[i]);
        }
        
        const wchar_t* modifiers[] = {L"None", L"Control", L"Alt", L"Shift", L"Control+Alt", L"Control+Shift", L"Alt+Shift"};
        int modVals[] = {0, MOD_CONTROL, MOD_ALT, MOD_SHIFT, MOD_CONTROL | MOD_ALT, MOD_CONTROL | MOD_SHIFT, MOD_ALT | MOD_SHIFT};
        
        for (int i = 0; i < 7; i++) {
            SendMessage(ctrl->hScreenshotModifiers, CB_ADDSTRING, 0, (LPARAM)modifiers[i]);
            SendMessage(ctrl->hPasteModifiers, CB_ADDSTRING, 0, (LPARAM)modifiers[i]);
        }

        int keyIdx = FindHotkeyIndex(ctrl->config.screenshotKey, '1');
        SendMessage(ctrl->hScreenshotKey, CB_SETCURSEL, keyIdx, 0);
        
        keyIdx = FindHotkeyIndex(ctrl->config.forcePasteKey, '2');
        SendMessage(ctrl->hPasteKey, CB_SETCURSEL, keyIdx, 0);
        
        int modIdx = 1;
        for (int i = 0; i < 7; i++) {
            if (modVals[i] == ctrl->config.screenshotModifiers) { modIdx = i; break; }
        }
        SendMessage(ctrl->hScreenshotModifiers, CB_SETCURSEL, modIdx, 0);
        
        modIdx = 1;
        for (int i = 0; i < 7; i++) {
            if (modVals[i] == ctrl->config.forcePasteModifiers) { modIdx = i; break; }
        }
        SendMessage(ctrl->hPasteModifiers, CB_SETCURSEL, modIdx, 0);
        std::wstring desktopHint = L"\u5f53\u524d\uff1a" + GetDesktopHotkeyLabel(ctrl->config);
        SetWindowTextW(ctrl->hDesktopHint, desktopHint.c_str());
        UpdateHotkeyError(hWnd);
        
        // 鎸夐挳
        ctrl->hSaveButton = CreateWindowW(L"BUTTON", L"\u4fdd\u5b58", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            664, 668, 112, 38, hWnd, nullptr, nullptr, nullptr);
        StyleButton(ctrl->hSaveButton, true);
        
        ctrl->hCancelButton = CreateWindowW(L"BUTTON", L"\u53d6\u6d88", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            536, 668, 112, 38, hWnd, nullptr, nullptr, nullptr);
        StyleButton(ctrl->hCancelButton, false);
        
        ctrl->hTestButton = CreateWindowW(L"BUTTON", L"\u6d4b\u8bd5\u8bc6\u56fe", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            376, 668, 136, 38, hWnd, nullptr, nullptr, nullptr);
        StyleButton(ctrl->hTestButton, false);

        ctrl->hUnlockButton = CreateWindowW(L"BUTTON", L"\u89e3\u9501 API", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            232, 668, 120, 38, hWnd, nullptr, nullptr, nullptr);
        StyleButton(ctrl->hUnlockButton, false);

        ctrl->hViewApiButton = CreateWindowW(L"BUTTON", L"\u67e5\u770b API", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            88, 668, 120, 38, hWnd, nullptr, nullptr, nullptr);
        StyleButton(ctrl->hViewApiButton, false);

        UpdateSettingsScrollBar(hWnd);
        
        break;
    }
    case WM_SIZE:
        UpdateSettingsScrollBar(hWnd);
        SetSettingsScroll(hWnd, ctrl ? ctrl->scrollY : 0);
        break;
    case WM_MOUSEWHEEL:
        if (ctrl) {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            SetSettingsScroll(hWnd, ctrl->scrollY - (delta / WHEEL_DELTA) * 60);
            return 0;
        }
        break;
    case WM_VSCROLL:
        if (ctrl) {
            SCROLLINFO si{};
            si.cbSize = sizeof(si);
            si.fMask = SIF_ALL;
            GetScrollInfo(hWnd, SB_VERT, &si);

            int next = ctrl->scrollY;
            switch (LOWORD(wParam)) {
            case SB_LINEUP: next -= 32; break;
            case SB_LINEDOWN: next += 32; break;
            case SB_PAGEUP: next -= (int)si.nPage; break;
            case SB_PAGEDOWN: next += (int)si.nPage; break;
            case SB_THUMBTRACK:
            case SB_THUMBPOSITION: next = si.nTrackPos; break;
            case SB_TOP: next = 0; break;
            case SB_BOTTOM: next = GetSettingsMaxScroll(hWnd, ctrl); break;
            default: break;
            }

            SetSettingsScroll(hWnd, next);
            return 0;
        }
        break;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wParam;
        HWND hwndCtrl = (HWND)lParam;
        
        LONG_PTR userData = GetWindowLongPtr(hwndCtrl, GWLP_USERDATA);
        
        // 杈撳叆妗嗗鍣?- 缁樺埗鍦嗚杈规
        if (userData == 1) {
            RECT rc;
            GetClientRect(hwndCtrl, &rc);
            HBRUSH hBgBrush = CreateSolidBrush(RGB(255, 255, 255));
            HPEN hBorderPen = CreatePen(PS_SOLID, 1, RGB(198, 209, 224));
            HPEN hOldPen = (HPEN)SelectObject(hdc, hBorderPen);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBgBrush);
            RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 12, 12);
            SelectObject(hdc, hOldPen);
            SelectObject(hdc, hOldBrush);
            DeleteObject(hBorderPen);
            DeleteObject(hBgBrush);
            return (LRESULT)g_settingsInputBrush;
        }
        
        if (userData == 2) {
            SetBkColor(hdc, RGB(255, 255, 255));
            SetTextColor(hdc, RGB(24, 31, 42));
            return (LRESULT)g_settingsInputBrush;
        }
        
        if (userData == 10) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(31, 41, 55));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        
        if (userData == 11) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(104, 116, 131));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        
        if (userData == 12) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(17, 24, 39));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        
        if (userData == 13) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(41, 53, 72));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }

        if (userData == 14) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(185, 47, 47));
            return (LRESULT)GetStockObject(NULL_BRUSH);
        }
        
        SetBkMode(hdc, TRANSPARENT);
        return (LRESULT)GetStockObject(NULL_BRUSH);
    }
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT* dis = (DRAWITEMSTRUCT*)lParam;
        if (dis->CtlType == ODT_BUTTON) {
            HDC hdc = dis->hDC;
            RECT rc = dis->rcItem;
            bool isPrimary = (GetWindowLongPtr(dis->hwndItem, GWLP_USERDATA) == 1);
            bool isPressed = (dis->itemState & ODS_SELECTED) != 0;
            bool isDisabled = (dis->itemState & ODS_DISABLED) != 0;

            COLORREF bgCol, borderCol, textCol;
            if (isPrimary) {
                bgCol = isPressed ? RGB(24, 78, 137) : RGB(31, 95, 160);
                borderCol = RGB(24, 78, 137);
                textCol = isDisabled ? RGB(180, 200, 230) : RGB(255, 255, 255);
            } else {
                bgCol = isPressed ? RGB(232, 237, 244) : RGB(255, 255, 255);
                borderCol = RGB(202, 212, 225);
                textCol = isDisabled ? RGB(156, 163, 175) : RGB(45, 55, 72);
            }

            HBRUSH hBrush = CreateSolidBrush(bgCol);
            HPEN hPen = CreatePen(PS_SOLID, 1, borderCol);
            HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

            int r = 10;
            RoundRect(hdc, rc.left, rc.top, rc.right - 1, rc.bottom - 1, r, r);

            SelectObject(hdc, hOldPen);
            SelectObject(hdc, hOldBrush);
            DeleteObject(hPen);
            DeleteObject(hBrush);

            wchar_t text[256] = {0};
            GetWindowTextW(dis->hwndItem, text, 256);

            HFONT hFont = (HFONT)SendMessage(dis->hwndItem, WM_GETFONT, 0, 0);
            HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, textCol);

            UINT fmt = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP;
            DrawTextW(hdc, text, -1, &rc, fmt);

            SelectObject(hdc, hOldFont);
            return TRUE;
        }
        break;
    }
    case WM_COMMAND: {
        if (!ctrl) break;
        HWND hCtrl = (HWND)lParam;
        WORD code = HIWORD(wParam);

        if (code == CBN_SELCHANGE &&
            (hCtrl == ctrl->hScreenshotKey || hCtrl == ctrl->hScreenshotModifiers ||
             hCtrl == ctrl->hPasteKey || hCtrl == ctrl->hPasteModifiers)) {
            UpdateHotkeyError(hWnd);
            return 0;
        }

        if (code == CBN_SELCHANGE &&
            (hCtrl == ctrl->hDesktopModifier || hCtrl == ctrl->hDesktopKeySet)) {
            AppConfig preview = ctrl->config;
            int modIdx = (int)SendMessage(ctrl->hDesktopModifier, CB_GETCURSEL, 0, 0);
            preview.desktopHotkeyModifier = (modIdx == 0) ? MOD_CONTROL : ((modIdx == 2) ? MOD_SHIFT : MOD_ALT);
            int keySetIdx = (int)SendMessage(ctrl->hDesktopKeySet, CB_GETCURSEL, 0, 0);
            preview.desktopHotkeyKeySet = keySetIdx == 1 ? 1 : 0;
            std::wstring desktopHint = L"\u5f53\u524d\uff1a" + GetDesktopHotkeyLabel(preview);
            SetWindowTextW(ctrl->hDesktopHint, desktopHint.c_str());
            SetWindowLongPtr(ctrl->hDesktopHint, GWLP_USERDATA, 11);
            InvalidateRect(ctrl->hDesktopHint, nullptr, TRUE);
            return 0;
        }
        
        if (hCtrl == ctrl->hSaveButton && code == BN_CLICKED) {
            wchar_t buf[512];
            GetWindowTextW(ctrl->hApiKey, buf, 512);
            ctrl->config.apiKey = WStringToString(buf);
            
            GetWindowTextW(ctrl->hBaseUrl, buf, 512);
            std::string url = WStringToString(buf);
            if (url.empty()) url = kDefaultBaseUrl;
            while (!url.empty() && url.back() == '/') url.pop_back();
            ctrl->config.baseUrl = url;
            
            GetWindowTextW(ctrl->hModel, buf, 512);
            std::string model = WStringToString(buf);
            if (model.empty()) model = "doubao-seed-2-0-lite-260428";
            ctrl->config.model = model;
            
            int screenshotKey = 0, screenshotModifiers = 0, pasteKey = 0, pasteModifiers = 0;
            ReadSettingsHotkeys(ctrl, screenshotKey, screenshotModifiers, pasteKey, pasteModifiers);
            ctrl->config.screenshotKey = screenshotKey;
            ctrl->config.screenshotModifiers = screenshotModifiers;
            ctrl->config.forcePasteKey = pasteKey;
            ctrl->config.forcePasteModifiers = pasteModifiers;
            ctrl->config.desktopHotkeyModifier = 0;
            ctrl->config.desktopHotkeyKeySet = 1;

            std::wstring allErrors;
            
            std::wstring hotkeyValidationMsg = GetStrictHotkeyValidationMessage(
                ctrl->config.screenshotKey, ctrl->config.screenshotModifiers,
                ctrl->config.forcePasteKey, ctrl->config.forcePasteModifiers, true);
            if (!hotkeyValidationMsg.empty()) {
                allErrors += hotkeyValidationMsg + L"\n\n";
            }

            std::wstring desktopHotkeyMessage;
            if (!ProbeDesktopHotkeys(ctrl->config, desktopHotkeyMessage)) {
                allErrors += desktopHotkeyMessage;
            }

            if (!allErrors.empty()) {
                SetWindowTextW(ctrl->hDesktopHint, desktopHotkeyMessage.c_str());
                SetWindowLongPtr(ctrl->hDesktopHint, GWLP_USERDATA, 14);
                InvalidateRect(ctrl->hDesktopHint, nullptr, TRUE);
                UpdateHotkeyError(hWnd);
                MessageBoxW(hWnd, allErrors.c_str(), L"\u5feb\u6377\u952e\u51b2\u7a81", MB_OK | MB_ICONWARNING);
                return 0;
            }
            
            SaveConfigResult saveResult = SaveConfig(ctrl->config);
            if (!saveResult.ok) {
                std::wstring msg = L"\u914d\u7f6e\u4fdd\u5b58\u5931\u8d25\uff0c\u8bbe\u7f6e\u672a\u5199\u5165\u3002\n";
                msg += L"\u8def\u5f84\uff1a" + StringToWString(saveResult.path.empty() ? "(empty)" : saveResult.path) + L"\n";
                msg += L"\u539f\u56e0\uff1a" + StringToWString(saveResult.error);
                MessageBoxW(hWnd, msg.c_str(), L"\u4fdd\u5b58\u5931\u8d25", MB_OK | MB_ICONERROR);
                AppLog("Config", "Save failed: " + saveResult.error + "; path=" + saveResult.path);
                return 0;
            }
            g_config = ctrl->config;
            
            RegisterConfiguredHotkeys();
            RegisterVirtualDesktopHotkeys();
            
            ctrl->validated = true;
            DestroyWindow(hWnd);
        }
        else if (hCtrl == ctrl->hCancelButton && code == BN_CLICKED) {
            ctrl->validated = false;
            DestroyWindow(hWnd);
        }
        else if (hCtrl == ctrl->hViewApiButton && code == BN_CLICKED) {
            ctrl->apiKeyVisible = !ctrl->apiKeyVisible;
            SendMessage(ctrl->hApiKey, EM_SETPASSWORDCHAR, ctrl->apiKeyVisible ? 0 : (WPARAM)L'\u25cf', 0);
            SetWindowTextW(ctrl->hViewApiButton, ctrl->apiKeyVisible ? L"\u9690\u85cf API" : L"\u67e5\u770b API");
            InvalidateRect(ctrl->hApiKey, nullptr, TRUE);
            return 0;
        }
        else if (hCtrl == ctrl->hUnlockButton && code == BN_CLICKED) {
            if (ctrl->isUnlocked) {
                MessageBoxW(hWnd, L"\u5df2\u89e3\u9501\uff0c\u65e0\u9700\u91cd\u590d\u89e3\u9501\u3002", L"\u63d0\u793a", MB_OK | MB_ICONINFORMATION);
                return 0;
            }
            
            UnlockDialogState unlockState;
            
            HWND hParent = hWnd;
            EnableWindow(hParent, FALSE);
            
            static const wchar_t* kPwdDlgClass = L"QuickMatePwdDlg";
            static bool registered = false;
            if (!registered) {
                WNDCLASSEXW wc = {0};
                wc.cbSize = sizeof(WNDCLASSEXW);
                wc.lpfnWndProc = [](HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) -> LRESULT {
                    if (msg == WM_CREATE) {
                        CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
                        UnlockDialogState* state = (UnlockDialogState*)cs->lpCreateParams;
                        SetWindowLongPtr(hDlg, GWLP_USERDATA, (LONG_PTR)state);
                        
                        HFONT hTitleFont = CreateFontW(-15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Microsoft YaHei UI");
                        HFONT hEditFont = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Microsoft YaHei UI");
                        HFONT hBtnFont = CreateFontW(-15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Microsoft YaHei UI");
                        SetPropW(hDlg, L"hTitleFont", hTitleFont);
                        SetPropW(hDlg, L"hEditFont", hEditFont);
                        SetPropW(hDlg, L"hBtnFont", hBtnFont);
                        
                        HWND hEditFrame = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_NOTIFY,
                            30, 52, 280, 44, hDlg, nullptr, nullptr, nullptr);
                        SetWindowLongPtr(hEditFrame, GWLP_USERDATA, 1);
                        
                        HWND hEdit = CreateWindowExW(0, L"EDIT", L"",
                            WS_CHILD | WS_VISIBLE | ES_PASSWORD | WS_TABSTOP | ES_CENTER,
                            12, 8, 256, 28, hEditFrame, nullptr, nullptr, nullptr);
                        SendMessage(hEdit, WM_SETFONT, (WPARAM)hEditFont, TRUE);
                        SetPropW(hDlg, L"hEdit", hEdit);
                        SetPropW(hDlg, L"hEditFrame", hEditFrame);
                        
                        HWND hOkBtn = CreateWindowW(L"BUTTON", L"\u786e\u5b9a", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON | BS_OWNERDRAW,
                            50, 112, 100, 38, hDlg, (HMENU)1, nullptr, nullptr);
                        SendMessage(hOkBtn, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
                        SetWindowLongPtr(hOkBtn, GWLP_USERDATA, 1);
                        
                        HWND hCancelBtn = CreateWindowW(L"BUTTON", L"\u53d6\u6d88", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                            190, 112, 100, 38, hDlg, (HMENU)2, nullptr, nullptr);
                        SendMessage(hCancelBtn, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
                        SetWindowLongPtr(hCancelBtn, GWLP_USERDATA, 0);
                        
                        SetFocus(hEdit);
                        return 0;
                    }
                    if (msg == WM_CTLCOLORSTATIC) {
                        HDC hdc = (HDC)wParam;
                        HWND hwndCtrl = (HWND)lParam;
                        LONG_PTR userData = GetWindowLongPtr(hwndCtrl, GWLP_USERDATA);
                        
                        if (userData == 1) {
                            RECT rc;
                            GetClientRect(hwndCtrl, &rc);
                            HBRUSH hBgBrush = CreateSolidBrush(RGB(248, 250, 252));
                            HPEN hBorderPen = CreatePen(PS_SOLID, 1, RGB(209, 213, 219));
                            HPEN hOldPen = (HPEN)SelectObject(hdc, hBorderPen);
                            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBgBrush);
                            RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 10, 10);
                            SelectObject(hdc, hOldPen);
                            SelectObject(hdc, hOldBrush);
                            DeleteObject(hBorderPen);
                            DeleteObject(hBgBrush);
                            return (LRESULT)CreateSolidBrush(RGB(248, 250, 252));
                        }
                        
                        SetBkMode(hdc, TRANSPARENT);
                        SetTextColor(hdc, RGB(30, 37, 48));
                        return (LRESULT)GetStockObject(NULL_BRUSH);
                    }
                    if (msg == WM_CTLCOLOREDIT) {
                        HDC hdc = (HDC)wParam;
                        SetBkColor(hdc, RGB(248, 250, 252));
                        SetTextColor(hdc, RGB(30, 37, 48));
                        return (LRESULT)CreateSolidBrush(RGB(248, 250, 252));
                    }
                    if (msg == WM_DRAWITEM) {
                        DRAWITEMSTRUCT* dis = (DRAWITEMSTRUCT*)lParam;
                        if (dis->CtlType == ODT_BUTTON) {
                            HDC hdc = dis->hDC;
                            RECT rc = dis->rcItem;
                            bool isPrimary = (GetWindowLongPtr(dis->hwndItem, GWLP_USERDATA) == 1);
                            bool isPressed = (dis->itemState & ODS_SELECTED) != 0;
                            
                            COLORREF bgCol, borderCol, textCol;
                            if (isPrimary) {
                                bgCol = isPressed ? RGB(29, 78, 216) : RGB(37, 99, 235);
                                borderCol = RGB(29, 78, 216);
                                textCol = RGB(255, 255, 255);
                            } else {
                                bgCol = isPressed ? RGB(229, 231, 235) : RGB(243, 244, 246);
                                borderCol = RGB(209, 213, 219);
                                textCol = RGB(55, 65, 81);
                            }
                            
                            HBRUSH hBrush = CreateSolidBrush(bgCol);
                            HPEN hPen = CreatePen(PS_SOLID, 1, borderCol);
                            HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
                            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
                            RoundRect(hdc, rc.left, rc.top, rc.right - 1, rc.bottom - 1, 8, 8);
                            SelectObject(hdc, hOldPen);
                            SelectObject(hdc, hOldBrush);
                            DeleteObject(hPen);
                            DeleteObject(hBrush);
                            
                            wchar_t text[256] = {0};
                            GetWindowTextW(dis->hwndItem, text, 256);
                            HFONT hFont = (HFONT)SendMessage(dis->hwndItem, WM_GETFONT, 0, 0);
                            HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
                            SetBkMode(hdc, TRANSPARENT);
                            SetTextColor(hdc, textCol);
                            UINT fmt = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP;
                            DrawTextW(hdc, text, -1, &rc, fmt);
                            SelectObject(hdc, hOldFont);
                            return TRUE;
                        }
                    }
                    if (msg == WM_COMMAND) {
                        if (LOWORD(wParam) == 1) {
                            HWND hEdit = (HWND)GetPropW(hDlg, L"hEdit");
                            UnlockDialogState* state = (UnlockDialogState*)GetWindowLongPtr(hDlg, GWLP_USERDATA);
                            wchar_t pwd[64] = {0};
                            GetWindowTextW(hEdit, pwd, 64);
                            const char* apiKey = GetUnlockApiKeyForPassword(pwd);
                            if (apiKey) {
                                state->success = true;
                                state->apiKey = apiKey;
                            } else {
                                MessageBoxW(hDlg, L"\u5bc6\u7801\u9519\u8bef\uff01", L"\u89e3\u9501\u5931\u8d25", MB_OK | MB_ICONERROR);
                                return 0;
                            }
                            DestroyWindow(hDlg);
                        } else if (LOWORD(wParam) == 2) {
                            DestroyWindow(hDlg);
                        }
                    }
                    if (msg == WM_CLOSE) {
                        DestroyWindow(hDlg);
                        return 0;
                    }
                    if (msg == WM_DESTROY) {
                        HFONT hTitleFont = (HFONT)GetPropW(hDlg, L"hTitleFont");
                        HFONT hEditFont = (HFONT)GetPropW(hDlg, L"hEditFont");
                        HFONT hBtnFont = (HFONT)GetPropW(hDlg, L"hBtnFont");
                        if (hTitleFont) DeleteObject(hTitleFont);
                        if (hEditFont) DeleteObject(hEditFont);
                        if (hBtnFont) DeleteObject(hBtnFont);
                        RemovePropW(hDlg, L"hTitleFont");
                        RemovePropW(hDlg, L"hEditFont");
                        RemovePropW(hDlg, L"hBtnFont");
                        RemovePropW(hDlg, L"hEdit");
                        return 0;
                    }
                    return DefWindowProcW(hDlg, msg, wParam, lParam);
                };
                wc.hInstance = GetModuleHandle(nullptr);
                wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
                wc.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(255, 255, 255));
                wc.lpszClassName = kPwdDlgClass;
                RegisterClassExW(&wc);
                registered = true;
            }
            
            RECT btnRect;
            GetWindowRect(ctrl->hUnlockButton, &btnRect);
            int dlgW = 340, dlgH = 190;
            int dlgX = btnRect.left + (btnRect.right - btnRect.left - dlgW) / 2;
            int dlgY = btnRect.top - dlgH - 8;
            
            HWND hPwdDlg = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPwdDlgClass, L"\u89e3\u9501 API",
                WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME,
                dlgX, dlgY, dlgW, dlgH, hParent, nullptr, GetModuleHandle(nullptr), &unlockState);
            
            if (hPwdDlg) {
                ShowWindow(hPwdDlg, SW_SHOW);
                UpdateWindow(hPwdDlg);
                SetForegroundWindow(hPwdDlg);
                
                MSG msg;
                BOOL bRet;
                while ((bRet = GetMessage(&msg, nullptr, 0, 0)) != 0) {
                    if (bRet == -1) break;
                    if (!IsWindow(hPwdDlg) || !IsDialogMessage(hPwdDlg, &msg)) {
                        TranslateMessage(&msg);
                        DispatchMessage(&msg);
                    }
                    if (!IsWindow(hPwdDlg)) break;
                }
                
                EnableWindow(hParent, TRUE);
                SetForegroundWindow(hParent);
            }
            
            if (unlockState.success) {
                ctrl->isUnlocked = true;
                std::string unlockApiKey = unlockState.apiKey;
                SendMessageW(ctrl->hApiKey, WM_SETTEXT, 0, (LPARAM)StringToWString(unlockApiKey).c_str());
                ctrl->config.apiKey = unlockApiKey;

                wchar_t buf[512] = {0};
                GetWindowTextW(ctrl->hBaseUrl, buf, 512);
                std::string url = WStringToString(buf);
                if (url.empty()) url = kDefaultBaseUrl;
                while (!url.empty() && url.back() == '/') url.pop_back();
                ctrl->config.baseUrl = url;

                GetWindowTextW(ctrl->hModel, buf, 512);
                std::string model = WStringToString(buf);
                if (model.empty()) model = "doubao-seed-2-0-lite-260428";
                ctrl->config.model = model;

                int screenshotKey = 0, screenshotModifiers = 0, pasteKey = 0, pasteModifiers = 0;
                ReadSettingsHotkeys(ctrl, screenshotKey, screenshotModifiers, pasteKey, pasteModifiers);
                ctrl->config.screenshotKey = screenshotKey;
                ctrl->config.screenshotModifiers = screenshotModifiers;
                ctrl->config.forcePasteKey = pasteKey;
                ctrl->config.forcePasteModifiers = pasteModifiers;
                ctrl->config.desktopHotkeyModifier = 0;
                ctrl->config.desktopHotkeyKeySet = 1;

                std::wstring allErrors;
                
                std::wstring hotkeyValidationMsg = GetStrictHotkeyValidationMessage(
                    ctrl->config.screenshotKey, ctrl->config.screenshotModifiers,
                    ctrl->config.forcePasteKey, ctrl->config.forcePasteModifiers, true);
                if (!hotkeyValidationMsg.empty()) {
                    allErrors += hotkeyValidationMsg + L"\n\n";
                }

                std::wstring desktopHotkeyMessage;
                if (!ProbeDesktopHotkeys(ctrl->config, desktopHotkeyMessage)) {
                    allErrors += desktopHotkeyMessage;
                }

                if (!allErrors.empty()) {
                    SetWindowTextW(ctrl->hDesktopHint, desktopHotkeyMessage.c_str());
                    SetWindowLongPtr(ctrl->hDesktopHint, GWLP_USERDATA, 14);
                    InvalidateRect(ctrl->hDesktopHint, nullptr, TRUE);
                    UpdateHotkeyError(hWnd);
                    MessageBoxW(hWnd, allErrors.c_str(), L"\u5feb\u6377\u952e\u51b2\u7a81", MB_OK | MB_ICONWARNING);
                    return 0;
                }

                SaveConfigResult saveResult = SaveConfig(ctrl->config);
                if (!saveResult.ok) {
                    std::wstring msg = L"\u89e3\u9501\u6210\u529f\uff0c\u4f46\u914d\u7f6e\u4fdd\u5b58\u5931\u8d25\u3002\n";
                    msg += L"\u8def\u5f84\uff1a" + StringToWString(saveResult.path.empty() ? "(empty)" : saveResult.path) + L"\n";
                    msg += L"\u539f\u56e0\uff1a" + StringToWString(saveResult.error);
                    MessageBoxW(hWnd, msg.c_str(), L"\u4fdd\u5b58\u5931\u8d25", MB_OK | MB_ICONERROR);
                    AppLog("Config", "Unlock save failed: " + saveResult.error + "; path=" + saveResult.path);
                    return 0;
                }
                g_config = ctrl->config;
                RegisterConfiguredHotkeys();
                RegisterVirtualDesktopHotkeys();

                SetWindowTextW(ctrl->hUnlockButton, L"\u5df2\u89e3\u9501");
                EnableWindow(ctrl->hUnlockButton, FALSE);
                MessageBoxW(hWnd, L"\u89e3\u9501\u6210\u529f\uff01API Key \u5df2\u81ea\u52a8\u586b\u5165\u5e76\u4fdd\u5b58\u3002", L"\u6210\u529f", MB_OK | MB_ICONINFORMATION);
            }
            
            return 0;
        }
        else if (hCtrl == ctrl->hTestButton && code == BN_CLICKED) {
            wchar_t apiKey[256] = {0};
            GetWindowTextW(ctrl->hApiKey, apiKey, 256);
            if (wcslen(apiKey) == 0) {
                MessageBoxW(hWnd, L"\u8bf7\u5148\u586b\u5199 API Key", L"\u63d0\u793a", MB_OK | MB_ICONWARNING);
                return 0;
            }
            
            HBITMAP testBmp = CaptureFullScreen();
            if (!testBmp) {
                MessageBoxW(hWnd, L"\u622a\u56fe\u5931\u8d25", L"\u9519\u8bef", MB_OK | MB_ICONERROR);
                return 0;
            }
            
            wchar_t baseUrl[512] = {0};
            wchar_t model[128] = {0};
            GetWindowTextW(ctrl->hBaseUrl, baseUrl, 512);
            GetWindowTextW(ctrl->hModel, model, 128);
            
            AppConfig testConfig = ctrl->config;
            
            SetWindowTextW(ctrl->hTestButton, L"\u6d4b\u8bd5\u4e2d...");
            EnableWindow(ctrl->hTestButton, FALSE);
            
            g_aiStreaming = true;
            g_aiStreamText = "";
            g_aiStreamComplete = false;
            g_aiIsError = false;
            
            std::thread([testBmp, testConfig, hWnd]() {
                Win7Timer totalTimer;
                
                std::string base64 = EncodeJpeg(testBmp);
                DeleteObject(testBmp);
                
                long encodeMs = totalTimer.elapsed_ms();
                
                std::string reqJson = BuildRequestJson(testConfig.model, base64);
                std::string url = testConfig.baseUrl;
                while (!url.empty() && url.back() == '/') url.pop_back();
                url += "/chat/completions";
                std::string token = "Bearer " + testConfig.apiKey;
                
                Win7Timer httpTimer;
                HttpResponse resp = HttpPost(url, reqJson, token, 120000);
                long httpMs = httpTimer.elapsed_ms();
                
                if (!resp.success) {
                    std::lock_guard<std::mutex> lock(g_aiStreamMutex);
                    g_aiStreamText = u8"[\u9519\u8bef] HTTP " + std::to_string(resp.statusCode) + ": " + resp.error;
                    g_aiIsError = true;
                    g_aiStreamComplete = true;
                    g_aiStreaming = false;
                    PostMessage(g_hwnd, WM_USER + 21, 0, 0);
                    if (hWnd) PostMessage(hWnd, WM_USER + 30, 0, 0);
                    return;
                }
                
                std::string text = ExtractChatCompletionsText(resp.body);
                long parseMs = totalTimer.elapsed_ms() - encodeMs - httpMs;
                if (parseMs < 0) parseMs = 0;
                
                if (text.empty()) {
                    text = "[\u65e0\u6cd5\u8bc6\u522b] \u6a21\u578b\u672a\u8fd4\u56de\u6709\u6548\u5185\u5bb9\u3002";
                    g_aiIsError = true;
                }
                
                {
                    std::lock_guard<std::mutex> lock(g_aiStreamMutex);
                    g_aiStreamText = text;
                    g_aiTimingSummary = u8"\u7f16\u7801:" + std::to_string(encodeMs) + "ms " + u8"\u8bf7\u6c42:" + std::to_string(httpMs) + "ms " + u8"\u89e3\u6790:" + std::to_string(parseMs) + "ms";
                    g_aiStreamComplete = true;
                    g_aiStreaming = false;
                }
                
                PostMessage(g_hwnd, WM_USER + 21, 0, 0);
                if (hWnd) PostMessage(hWnd, WM_USER + 30, 0, 0);
            }).detach();
        }
        break;
    }
    case WM_CLOSE: {
        if (ctrl) {
            ctrl->validated = false;
        }
        DestroyWindow(hWnd);
        break;
    }
    case WM_USER + 30: {
        if (ctrl && ctrl->hTestButton) {
            SetWindowTextW(ctrl->hTestButton, L"\u6d4b\u8bd5\u8bc6\u56fe");
            EnableWindow(ctrl->hTestButton, TRUE);
        }
        break;
    }
    case WM_DESTROY: {
        if (ctrl) {
            g_settingsOpen = false;
            g_settingsHwnd = nullptr;
            delete ctrl;
            SetWindowLongPtr(hWnd, GWLP_USERDATA, 0);
        }
        CleanupSettingsBrushes();
        break;
    }
    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

static void ShowSettings() {
    if (g_settingsHwnd && IsWindow(g_settingsHwnd)) {
        SetForegroundWindow(g_settingsHwnd);
        ShowWindow(g_settingsHwnd, SW_RESTORE);
        return;
    }
    
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = SettingsWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(245, 247, 250));
    wc.lpszClassName = L"QuickMateSettings";
    wc.hIcon = g_hIcon;
    wc.hIconSm = g_hIcon;
    RegisterClassExW(&wc);
    
    g_settingsHwnd = CreateWindowW(L"QuickMateSettings", L"QuickMate \u8bbe\u7f6e",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VSCROLL,
        CW_USEDEFAULT, CW_USEDEFAULT, 900, 780,
        nullptr, nullptr, GetModuleHandle(nullptr), &g_config);
    
    if (g_settingsHwnd) {
        g_settingsOpen = true;
        ShowWindow(g_settingsHwnd, SW_SHOW);
        UpdateWindow(g_settingsHwnd);
        SetForegroundWindow(g_settingsHwnd);
    }
}

// ==================== 鎴浘绐楀彛 ====================
static HBITMAP g_darkScreenshotBmp = nullptr;
static bool g_darkBitmapReady = false;
static RECT g_saveBtnRect = {0, 0, 0, 0};
static RECT g_copyBtnRect = {0, 0, 0, 0};
static RECT g_aiBtnRect = {0, 0, 0, 0};
static int g_hoverBtn = -1;
static const int BTN_SIZE = 48;
static bool g_aiRequested = false;
static HBITMAP g_croppedBmp = nullptr;

static void CreateDarkScreenshot(HBITMAP srcBmp) {
    if (g_darkBitmapReady) return;
    g_darkBitmapReady = true;
    AppLog("Screenshot", "CreateDarkScreenshot begin");
    AppLog("Screenshot", AnalyzeBitmapForLog(srcBmp, "dark-source"));
    
    Gdiplus::Bitmap* srcImg = Gdiplus::Bitmap::FromHBITMAP(srcBmp, nullptr);
    if (!srcImg) {
        AppLog("Screenshot", "CreateDarkScreenshot failed: FromHBITMAP returned null");
        return;
    }
    
    int w = srcImg->GetWidth();
    int h = srcImg->GetHeight();
    
    Gdiplus::Bitmap* darkImg = new Gdiplus::Bitmap(w, h, PixelFormat32bppPARGB);
    Gdiplus::Graphics g(darkImg);
    g.DrawImage(srcImg, 0, 0, w, h);
    
    Gdiplus::SolidBrush overlay(Gdiplus::Color(120, 0, 0, 0));
    g.FillRectangle(&overlay, 0, 0, w, h);
    
    HBITMAP hBmp = nullptr;
    darkImg->GetHBITMAP(Gdiplus::Color(0, 0, 0, 0), &hBmp);
    
    g_darkScreenshotBmp = hBmp;
    AppLog("Screenshot", AnalyzeBitmapForLog(g_darkScreenshotBmp, "dark-overlay"));
    
    delete darkImg;
    delete srcImg;
}

static void GdiPlusFillRoundedRect(Gdiplus::Graphics* g, Gdiplus::Rect rect, int radius, Gdiplus::Color fillColor, Gdiplus::Color borderColor, bool drawBorder = true) {
    Gdiplus::GraphicsPath path;
    int d = radius * 2;
    path.AddArc(rect.X, rect.Y, d, d, 180, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90, 90);
    path.CloseFigure();
    
    Gdiplus::SolidBrush brush(fillColor);
    g->FillPath(&brush, &path);
    
    if (drawBorder) {
        Gdiplus::Pen pen(borderColor, 1.0f);
        g->DrawPath(&pen, &path);
    }
}

struct SvgIconPath {
    const wchar_t* paths[10];
    int count;
};

static const SvgIconPath ICON_SAVE = {
    {L"M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4", L"M7 10l5 5 5-5", L"M12 15V3"}, 3
};
static const SvgIconPath ICON_COPY = {
    {L"M16 4h2a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h2", L"M9 14h6", L"M12 11v6", L"M15 4H9a1 1 0 0 0 0 2h6a1 1 0 0 0 0-2z"}, 4
};
static const SvgIconPath ICON_AI = {
    {L"M12 2l2.4 7.2L22 12l-7.6 2.8L12 22l-2.4-7.2L2 12l7.6-2.8z"}, 1
};

static void DrawSvgIconGdiPlus(Gdiplus::Graphics* g, Gdiplus::RectF bounds, const SvgIconPath& icon, Gdiplus::Color color) {
    float scale = (bounds.Width / 24.0f < bounds.Height / 24.0f) ? (bounds.Width / 24.0f) : (bounds.Height / 24.0f);
    float ox = bounds.X + (bounds.Width - 24.0f * scale) / 2.0f;
    float oy = bounds.Y + (bounds.Height - 24.0f * scale) / 2.0f;
    
    Gdiplus::Pen pen(color, 1.4f * scale);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    
    Gdiplus::GraphicsState state = g->Save();
    g->TranslateTransform(ox, oy);
    g->ScaleTransform(scale, scale);
    
    for (int i = 0; i < icon.count; i++) {
        const wchar_t* d = icon.paths[i];
        float curX = 0, curY = 0;
        
        Gdiplus::GraphicsPath path;
        wchar_t cmd = 0;
        const wchar_t* p = d;
        
        while (*p) {
            while (*p && (*p == L' ' || *p == L',')) p++;
            if (!*p) break;
            if (iswalpha(*p)) { cmd = *p; p++; continue; }
            
            wchar_t* end;
            float val = wcstof(p, &end);
            if (end == p) { p++; continue; }
            p = end;
            
            switch (cmd) {
                case L'M':
                case L'm': {
                    while (*p && (*p == L' ' || *p == L',')) p++;
                    float y = wcstof(p, &end);
                    if (end == p) break;
                    p = end;
                    curX = (cmd == L'm') ? curX + val : val;
                    curY = (cmd == L'm') ? curY + y : y;
                    path.StartFigure();
                    cmd = (cmd == L'm') ? L'l' : L'L';
                    break;
                }
                case L'L':
                case L'l': {
                    while (*p && (*p == L' ' || *p == L',')) p++;
                    float y = wcstof(p, &end);
                    if (end == p) break;
                    p = end;
                    float nextX = (cmd == L'l') ? curX + val : val;
                    float nextY = (cmd == L'l') ? curY + y : y;
                    path.AddLine(curX, curY, nextX, nextY);
                    curX = nextX;
                    curY = nextY;
                    break;
                }
                case L'H':
                case L'h': {
                    float nextX = (cmd == L'h') ? curX + val : val;
                    path.AddLine(curX, curY, nextX, curY);
                    curX = nextX;
                    break;
                }
                case L'V':
                case L'v': {
                    float nextY = (cmd == L'v') ? curY + val : val;
                    path.AddLine(curX, curY, curX, nextY);
                    curY = nextY;
                    break;
                }
            }
        }
        
        if (path.GetPointCount() > 0) {
            g->DrawPath(&pen, &path);
        }
    }
    
    g->Restore(state);
}

static void DrawToolbarButtonGdiPlus(Gdiplus::Graphics* g, RECT btnRect, bool hover, const SvgIconPath& icon, const wchar_t* tooltip) {
    Gdiplus::Rect rect(btnRect.left, btnRect.top, btnRect.right - btnRect.left, btnRect.bottom - btnRect.top);
    
    Gdiplus::Color bgColor = hover ? Gdiplus::Color(232, 255, 255, 255) : Gdiplus::Color(58, 255, 255, 255);
    Gdiplus::Color borderColor = hover ? Gdiplus::Color(170, 210, 220, 235) : Gdiplus::Color(70, 255, 255, 255);
    GdiPlusFillRoundedRect(g, rect, 8, bgColor, borderColor, true);
    
    Gdiplus::RectF iconRect((float)(btnRect.left + 6), (float)(btnRect.top + 6), 
                            (float)(btnRect.right - btnRect.left - 12), (float)(btnRect.bottom - btnRect.top - 12));
    Gdiplus::Color iconColor = hover ? Gdiplus::Color(255, 28, 38, 54) : Gdiplus::Color(225, 237, 242, 248);
    DrawSvgIconGdiPlus(g, iconRect, icon, iconColor);
    
    if (hover && tooltip) {
        HFONT hTipFont = CreateFontW(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        HDC hdc = g->GetHDC();
        HGDIOBJ oldFont = SelectObject(hdc, hTipFont);
        
        SIZE textSize;
        GetTextExtentPoint32W(hdc, tooltip, lstrlenW(tooltip), &textSize);
        
        int labelX = btnRect.left + (btnRect.right - btnRect.left - textSize.cx) / 2;
        int labelY = btnRect.bottom + 4;
        RECT tipRect = {labelX - 6, labelY - 2, labelX + textSize.cx + 6, labelY + textSize.cy + 2};
        
        SelectObject(hdc, oldFont);
        DeleteObject(hTipFont);
        g->ReleaseHDC(hdc);
        
        Gdiplus::Rect gpTipRect(tipRect.left, tipRect.top, tipRect.right - tipRect.left, tipRect.bottom - tipRect.top);
        GdiPlusFillRoundedRect(g, gpTipRect, 4, Gdiplus::Color(220, 28, 35, 48), Gdiplus::Color(0, 0, 0, 0), false);
        
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255));
        Gdiplus::Font tipFont(L"Segoe UI", 9.0f);
        Gdiplus::StringFormat sf;
        sf.SetAlignment(Gdiplus::StringAlignmentCenter);
        sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        g->DrawString(tooltip, -1, &tipFont, Gdiplus::RectF((float)tipRect.left, (float)tipRect.top, (float)(tipRect.right - tipRect.left), (float)(tipRect.bottom - tipRect.top)), &sf, &textBrush);
    }
}

static void DrawSizeLabelGdiPlus(Gdiplus::Graphics* g, RECT selRect, int screenWidth, int screenHeight) {
    wchar_t sizeText[64];
    wsprintfW(sizeText, L"%d \u00d7 %d", selRect.right - selRect.left, selRect.bottom - selRect.top);
    
    int labelX = selRect.left;
    int labelY = selRect.bottom + 6;
    if (labelY + 24 > screenHeight) labelY = selRect.top - 28;
    
    Gdiplus::Rect labelRect(labelX, labelY, 120, 24);
    GdiPlusFillRoundedRect(g, labelRect, 5, Gdiplus::Color(215, 28, 35, 48), Gdiplus::Color(0, 0, 0, 0), false);
    
    Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255));
    Gdiplus::Font font(L"Segoe UI", 10.0f);
    g->DrawString(sizeText, -1, &font, Gdiplus::PointF((float)(labelX + 8), (float)(labelY + 2)), &textBrush);
}

static void DrawToolbarGdiPlus(Gdiplus::Graphics* g, RECT selRect, int screenWidth, int screenHeight) {
    int gap = 8;
    int padding = 10;
    int totalW = BTN_SIZE * 3 + gap * 2 + padding * 2;
    
    int toolbarX = selRect.right - totalW;
    int toolbarY = selRect.bottom + 10;
    if (toolbarX < 8) toolbarX = 8;
    if (toolbarX + totalW > screenWidth) toolbarX = screenWidth - totalW - 8;
    if (toolbarY + BTN_SIZE + padding * 2 > screenHeight) toolbarY = selRect.top - BTN_SIZE - padding * 2 - 10;
    if (toolbarY < 8) toolbarY = 8;
    
    int toolbarH = BTN_SIZE + padding * 2;
    Gdiplus::Rect toolbarGPRect(toolbarX, toolbarY, totalW, toolbarH);
    GdiPlusFillRoundedRect(g, toolbarGPRect, 8, Gdiplus::Color(232, 26, 32, 44), Gdiplus::Color(110, 255, 255, 255));
    
    int cx = toolbarX + padding;
    g_saveBtnRect = {cx, toolbarY + padding, cx + BTN_SIZE, toolbarY + padding + BTN_SIZE};
    DrawToolbarButtonGdiPlus(g, g_saveBtnRect, g_hoverBtn == 0, ICON_SAVE, L"\u4fdd\u5b58");
    cx += BTN_SIZE + gap;
    
    g_copyBtnRect = {cx, toolbarY + padding, cx + BTN_SIZE, toolbarY + padding + BTN_SIZE};
    DrawToolbarButtonGdiPlus(g, g_copyBtnRect, g_hoverBtn == 1, ICON_COPY, L"\u590d\u5236");
    cx += BTN_SIZE + gap;
    
    g_aiBtnRect = {cx, toolbarY + padding, cx + BTN_SIZE, toolbarY + padding + BTN_SIZE};
    DrawToolbarButtonGdiPlus(g, g_aiBtnRect, g_hoverBtn == 2, ICON_AI, L"AI\u8bc6\u522b");
}

static bool PtInRect(POINT pt, RECT rc) {
    return pt.x >= rc.left && pt.x < rc.right && pt.y >= rc.top && pt.y < rc.bottom;
}

static HBITMAP CaptureSelectedRegion(HBITMAP fullBmp, const RECT& rect);

static void SaveCroppedImage(HBITMAP bmp) {
    OPENFILENAMEW ofn = {0};
    wchar_t szFile[MAX_PATH] = L"screenshot.png";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"PNG\u56fe\u50cf\0*.png\0JPEG\u56fe\u50cf\0*.jpg\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = nullptr;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = nullptr;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    
    if (GetSaveFileNameW(&ofn)) {
        Gdiplus::Bitmap* bitmap = Gdiplus::Bitmap::FromHBITMAP(bmp, nullptr);
        if (bitmap) {
            CLSID encoderClsid;
            if (wcsstr(szFile, L".png") || wcsstr(szFile, L".PNG")) {
                GetEncoderClsid(L"image/png", &encoderClsid);
            } else {
                GetEncoderClsid(L"image/jpeg", &encoderClsid);
            }
            bitmap->Save(szFile, &encoderClsid, nullptr);
            delete bitmap;
        }
    }
}

static void CopyCroppedImageToClipboard(HBITMAP bmp) {
    if (!bmp) return;

    BITMAP bm{};
    if (!GetObject(bmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        AppLog("Screenshot", "CopyCroppedImageToClipboard: invalid bitmap");
        return;
    }

    int w = bm.bmWidth;
    int h = bm.bmHeight;
    AppLog("Screenshot", "CopyCroppedImageToClipboard: " + std::to_string(w) + "x" + std::to_string(h)
        + ", bmBitsPixel=" + std::to_string(bm.bmBitsPixel));

    HDC hScreenDC = GetDC(nullptr);
    HDC hMemDC = CreateCompatibleDC(hScreenDC);
    HBITMAP hDdb = CreateCompatibleBitmap(hScreenDC, w, h);
    HGDIOBJ old = SelectObject(hMemDC, hDdb);

    HDC hSrcDC = CreateCompatibleDC(hScreenDC);
    HGDIOBJ oldSrc = SelectObject(hSrcDC, bmp);
    BitBlt(hMemDC, 0, 0, w, h, hSrcDC, 0, 0, SRCCOPY);
    SelectObject(hSrcDC, oldSrc);
    DeleteDC(hSrcDC);
    SelectObject(hMemDC, old);
    DeleteDC(hMemDC);
    ReleaseDC(nullptr, hScreenDC);

    int dibStride = ((w * 3 + 3) / 4) * 4;
    int dibDataSize = dibStride * h;
    int dibTotalSize = sizeof(BITMAPINFOHEADER) + dibDataSize;

    HGLOBAL hDib = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, dibTotalSize);
    if (!hDib) {
        DeleteObject(hDdb);
        AppLog("Screenshot", "CopyCroppedImageToClipboard: GlobalAlloc failed");
        return;
    }

    BITMAPINFOHEADER* pHeader = (BITMAPINFOHEADER*)GlobalLock(hDib);
    pHeader->biSize = sizeof(BITMAPINFOHEADER);
    pHeader->biWidth = w;
    pHeader->biHeight = h;
    pHeader->biPlanes = 1;
    pHeader->biBitCount = 24;
    pHeader->biCompression = BI_RGB;
    pHeader->biSizeImage = dibDataSize;

    BYTE* pPixels = (BYTE*)(pHeader + 1);
    HDC hdc = GetDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biCompression = BI_RGB;

    int lines = GetDIBits(hdc, hDdb, 0, h, pPixels, &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, hdc);
    GlobalUnlock(hDib);

    AppLog("Screenshot", "CopyCroppedImageToClipboard: GetDIBits lines=" + std::to_string(lines));

    if (!OpenClipboard(nullptr)) {
        GlobalFree(hDib);
        DeleteObject(hDdb);
        AppLog("Screenshot", "OpenClipboard failed, error=" + std::to_string(GetLastError()));
        return;
    }
    EmptyClipboard();

    SetClipboardData(CF_BITMAP, hDdb);
    SetClipboardData(CF_DIB, hDib);
    CloseClipboard();

    AppLog("Screenshot", "Clipboard set successfully (CF_BITMAP + CF_DIB 24bit)");
}

static LRESULT CALLBACK ScreenshotWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        SetCursor(LoadCursor(nullptr, IDC_CROSS));
        break;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN: {
        if (g_showToolbar) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (PtInRect(pt, g_saveBtnRect)) {
                HBITMAP selectedBmp = CaptureSelectedRegion(g_screenshotBmp, g_selectRect);
                if (selectedBmp) {
                    SaveCroppedImage(selectedBmp);
                    DeleteObject(selectedBmp);
                }
                DestroyWindow(hWnd);
                return 0;
            }
            if (PtInRect(pt, g_copyBtnRect)) {
                HBITMAP selectedBmp = CaptureSelectedRegion(g_screenshotBmp, g_selectRect);
                if (selectedBmp) {
                    CopyCroppedImageToClipboard(selectedBmp);
                    DeleteObject(selectedBmp);
                }
                DestroyWindow(hWnd);
                return 0;
            }
            if (PtInRect(pt, g_aiBtnRect)) {
                g_aiRequested = true;
                DestroyWindow(hWnd);
                return 0;
            }
            g_showToolbar = false;
            g_selectRect = {0, 0, 0, 0};
            SetCursor(LoadCursor(nullptr, IDC_CROSS));
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        
        g_selecting = true;
        g_selectStart.x = GET_X_LPARAM(lParam);
        g_selectStart.y = GET_Y_LPARAM(lParam);
        g_selectRect = {0, 0, 0, 0};
        g_showToolbar = false;
        break;
    }
    case WM_MOUSEMOVE: {
        if (g_selecting) {
            LONG x = GET_X_LPARAM(lParam);
            LONG y = GET_Y_LPARAM(lParam);
            g_selectRect.left = std::min<LONG>(g_selectStart.x, x);
            g_selectRect.top = std::min<LONG>(g_selectStart.y, y);
            g_selectRect.right = std::max<LONG>(g_selectStart.x, x);
            g_selectRect.bottom = std::max<LONG>(g_selectStart.y, y);
            InvalidateRect(hWnd, nullptr, FALSE);
        } else if (g_showToolbar) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int newHover = -1;
            if (PtInRect(pt, g_saveBtnRect)) newHover = 0;
            else if (PtInRect(pt, g_copyBtnRect)) newHover = 1;
            else if (PtInRect(pt, g_aiBtnRect)) newHover = 2;
            
            if (newHover != g_hoverBtn) {
                g_hoverBtn = newHover;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            SetCursor(LoadCursor(nullptr, newHover >= 0 ? IDC_HAND : IDC_ARROW));
        }
        break;
    }
    case WM_LBUTTONUP: {
        if (g_selecting) {
            g_selecting = false;
            int w = g_selectRect.right - g_selectRect.left;
            int h = g_selectRect.bottom - g_selectRect.top;
            if (w > 5 && h > 5) {
                g_showToolbar = true;
                SetCursor(LoadCursor(nullptr, IDC_ARROW));
                InvalidateRect(hWnd, nullptr, FALSE);
            } else {
                g_selectRect = {0, 0, 0, 0};
                InvalidateRect(hWnd, nullptr, FALSE);
            }
        }
        break;
    }
    case WM_RBUTTONDOWN: {
        g_selectRect = {0, 0, 0, 0};
        g_selecting = false;
        g_showToolbar = false;
        g_aiRequested = false;
        DestroyWindow(hWnd);
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        
        RECT clientRc;
        GetClientRect(hWnd, &clientRc);
        int screenWidth = clientRc.right;
        int screenHeight = clientRc.bottom;

        HDC backDC = CreateCompatibleDC(hdc);
        HBITMAP backBmp = CreateCompatibleBitmap(hdc, screenWidth, screenHeight);
        HGDIOBJ oldBackBmp = SelectObject(backDC, backBmp);

        HBITMAP baseBmp = g_darkScreenshotBmp ? g_darkScreenshotBmp : g_screenshotBmp;
        HDC memDC = CreateCompatibleDC(backDC);
        HGDIOBJ oldMemBmp = SelectObject(memDC, baseBmp);
        BOOL paintDarkOk = BitBlt(backDC, 0, 0, screenWidth, screenHeight, memDC, 0, 0, SRCCOPY);
        if (!paintDarkOk) {
            AppLog("Screenshot", "WM_PAINT dark BitBlt failed, error=" + std::to_string(GetLastError()));
        }
        SelectObject(memDC, oldMemBmp);
        DeleteDC(memDC);
        
        if (g_selectRect.right > g_selectRect.left && g_selectRect.bottom > g_selectRect.top) {
            HDC srcDC = CreateCompatibleDC(backDC);
            HGDIOBJ oldSrcBmp = SelectObject(srcDC, g_screenshotBmp);
            BOOL paintSelectionOk = BitBlt(backDC, g_selectRect.left, g_selectRect.top,
                   g_selectRect.right - g_selectRect.left, g_selectRect.bottom - g_selectRect.top,
                   srcDC, g_selectRect.left, g_selectRect.top, SRCCOPY);
            if (!paintSelectionOk) {
                AppLog("Screenshot", "WM_PAINT selection BitBlt failed, error=" + std::to_string(GetLastError())
                    + ", rect=" + RectToLogString(g_selectRect));
            }
            SelectObject(srcDC, oldSrcBmp);
            DeleteDC(srcDC);
            
            Gdiplus::Graphics g(backDC);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            
            Gdiplus::Pen pen(Gdiplus::Color(255, 41, 151, 255), 2.0f);
            INT rw = (INT)(g_selectRect.right - g_selectRect.left - 1);
            INT rh = (INT)(g_selectRect.bottom - g_selectRect.top - 1);
            g.DrawRectangle(&pen, (INT)g_selectRect.left, (INT)g_selectRect.top, rw, rh);
            
            DrawSizeLabelGdiPlus(&g, g_selectRect, screenWidth, screenHeight);
            
            if (g_showToolbar) {
                DrawToolbarGdiPlus(&g, g_selectRect, screenWidth, screenHeight);
            }
        }

        BitBlt(hdc, 0, 0, screenWidth, screenHeight, backDC, 0, 0, SRCCOPY);
        SelectObject(backDC, oldBackBmp);
        DeleteObject(backBmp);
        DeleteDC(backDC);
        
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_KEYDOWN: {
        if (wParam == VK_ESCAPE) {
            g_selectRect = {0, 0, 0, 0};
            g_selecting = false;
            g_showToolbar = false;
            g_aiRequested = false;
            DestroyWindow(hWnd);
        } else if (wParam == VK_RETURN) {
            if (g_selectRect.right > g_selectRect.left && g_selectRect.bottom > g_selectRect.top) {
                g_aiRequested = true;
                DestroyWindow(hWnd);
            }
        }
        break;
    }
    case WM_DESTROY: {
        AppLog("Screenshot", "Screenshot window destroy: aiRequested=" + std::string(g_aiRequested ? "true" : "false")
            + ", selectRect=" + RectToLogString(g_selectRect));
        if (g_darkScreenshotBmp) {
            DeleteObject(g_darkScreenshotBmp);
            g_darkScreenshotBmp = nullptr;
            g_darkBitmapReady = false;
        }
        
        if (g_aiRequested && g_screenshotBmp) {
            HBITMAP selectedBmp = CaptureSelectedRegion(g_screenshotBmp, g_selectRect);
            if (selectedBmp) {
                if (g_croppedBmp) DeleteObject(g_croppedBmp);
                g_croppedBmp = selectedBmp;
                PostMessage(g_hwnd, WM_USER + 20, 0, 0);
            }
        }
        
        if (g_screenshotBmp) {
            DeleteObject(g_screenshotBmp);
            g_screenshotBmp = nullptr;
        }
        
        g_screenshotHwnd = nullptr;
        g_selectRect = {0, 0, 0, 0};
        g_selecting = false;
        g_showToolbar = false;
        g_hoverBtn = -1;
        g_aiRequested = false;
        break;
    }
    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

static HBITMAP CaptureSelectedRegion(HBITMAP fullBmp, const RECT& rect) {
    AppLog("Screenshot", "CaptureSelectedRegion requested: rect=" + RectToLogString(rect));
    AppLog("Screenshot", AnalyzeBitmapForLog(fullBmp, "crop-source"));
    if (!fullBmp) return nullptr;
    int w = rect.right - rect.left;
    int h = rect.bottom - rect.top;
    if (w <= 0 || h <= 0) {
        AppLog("Screenshot", "CaptureSelectedRegion aborted: invalid rect");
        return nullptr;
    }

    BITMAP fullInfo = {0};
    if (!GetObject(fullBmp, sizeof(fullInfo), &fullInfo)) {
        AppLog("Screenshot", "CaptureSelectedRegion GetObject failed, error=" + std::to_string(GetLastError()));
        return nullptr;
    }
    int srcX = std::max<int>(0, (int)rect.left);
    int srcY = std::max<int>(0, (int)rect.top);
    if (srcX >= fullInfo.bmWidth || srcY >= fullInfo.bmHeight) {
        AppLog("Screenshot", "CaptureSelectedRegion aborted: source outside bitmap");
        return nullptr;
    }

    w = std::min<int>(w, (int)fullInfo.bmWidth - srcX);
    h = std::min<int>(h, (int)fullInfo.bmHeight - srcY);
    if (w <= 0 || h <= 0) {
        AppLog("Screenshot", "CaptureSelectedRegion aborted: clipped size invalid");
        return nullptr;
    }
    AppLog("Screenshot", "CaptureSelectedRegion clipped: src=(" + std::to_string(srcX) + "," + std::to_string(srcY)
        + "), size=" + std::to_string(w) + "x" + std::to_string(h)
        + ", full=" + std::to_string(fullInfo.bmWidth) + "x" + std::to_string(fullInfo.bmHeight));

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcFull = CreateCompatibleDC(hdcScreen);
    HGDIOBJ oldBmp = SelectObject(hdcFull, fullBmp);

    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, w, h);
    HGDIOBJ oldSel = SelectObject(hdcMem, hBmp);

    SetLastError(0);
    BOOL ok = BitBlt(hdcMem, 0, 0, w, h, hdcFull, srcX, srcY, SRCCOPY);
    DWORD err = GetLastError();
    AppLog("Screenshot", "BitBlt crop result=" + std::string(ok ? "ok" : "failed")
        + ", error=" + std::to_string(err));
    
    SelectObject(hdcMem, oldSel);
    DeleteDC(hdcMem);
    SelectObject(hdcFull, oldBmp);
    DeleteDC(hdcFull);
    ReleaseDC(nullptr, hdcScreen);
    
    if (!ok) {
        DeleteObject(hBmp);
        return nullptr;
    }

    AppLog("Screenshot", AnalyzeBitmapForLog(hBmp, "crop-result"));
    return hBmp;
}

static void ProcessSelectedRegionAndAnalyze(HBITMAP selectedBmp) {
    if (!selectedBmp) return;
    
    AppLog("AI", "=== AI ANALYSIS START ===");
    AppLog("AI", "Starting analysis on selected region");
    AppLog("Screenshot", AnalyzeBitmapForLog(selectedBmp, "ai-selected-input"));
    
    g_aiStreaming = true;
    g_aiStreamText = "";
    g_aiStreamComplete = false;
    g_aiIsError = false;
    
    std::thread([selectedBmp]() {
        try {
            Win7Timer totalTimer;
            AppLog("AI", "[1/7] Encode selected image begin");
            
            if (g_config.apiKey.empty()) {
                AppLog("AI", "ERROR: API Key is empty");
                std::lock_guard<std::mutex> lock(g_aiStreamMutex);
                g_aiStreamText = "[Error] API Key is not configured. Please configure it in settings.";
                g_aiIsError = true;
                g_aiStreamComplete = true;
                g_aiStreaming = false;
                PostMessage(g_hwnd, WM_USER + 21, 0, 0);
                DeleteObject(selectedBmp);
                return;
            }
            AppLog("AI", "API Key exists, length=" + std::to_string(g_config.apiKey.length()));

            std::string base64 = EncodeJpeg(selectedBmp);
            AppLog("AI", "[2/7] Encode selected image done, base64Length=" + std::to_string(base64.length()));
            DeleteObject(selectedBmp);
            
            if (base64.empty()) {
                AppLog("AI", "ERROR: Base64 encoding returned empty");
                std::lock_guard<std::mutex> lock(g_aiStreamMutex);
                g_aiStreamText = "[Error] Image encoding failed. Please try again.";
                g_aiIsError = true;
                g_aiStreamComplete = true;
                g_aiStreaming = false;
                PostMessage(g_hwnd, WM_USER + 21, 0, 0);
                return;
            }
            
            long encodeMs = totalTimer.elapsed_ms();
            AppLog("AI", "Encode time: " + std::to_string(encodeMs) + "ms");
            
            std::string model = g_config.model.empty() ? "doubao-seed-2-0-lite-260428" : g_config.model;
            std::string url = g_config.baseUrl;
            while (!url.empty() && url.back() == '/') url.pop_back();
            
            std::string fullUrl = url + "/chat/completions";
            std::string token = "Bearer " + g_config.apiKey;
            
            AppLog("AI", "[3/7] Building request");
            AppLog("AI", "  Model: " + model);
            AppLog("AI", "  Base URL: " + url);
            AppLog("AI", "  Full URL: " + fullUrl);
            AppLog("AI", "  Token prefix: Bearer " + (g_config.apiKey.length() > 10 ? g_config.apiKey.substr(0, 10) + "..." : "too_short"));
            
            std::string reqJson = BuildRequestJson(model, base64);
            AppLog("AI", "  Request JSON length: " + std::to_string(reqJson.length()));
            
            AppLog("AI", "[4/7] Starting HTTP request (timeout=120s)");
            Win7Timer httpTimer;
            HttpResponse resp = HttpPost(fullUrl, reqJson, token, 120000);
            long httpMs = httpTimer.elapsed_ms();
            AppLog("AI", "[5/7] HTTP response received");
            AppLog("AI", "  HTTP time: " + std::to_string(httpMs) + "ms");
            AppLog("AI", "  HTTP status code: " + std::to_string(resp.statusCode));
            AppLog("AI", "  HTTP success: " + std::string(resp.success ? "true" : "false"));
            AppLog("AI", "  HTTP error: " + (resp.error.empty() ? "(none)" : resp.error));
            AppLog("AI", "  Response body length: " + std::to_string(resp.body.length()));
            
            if (!resp.body.empty() && resp.body.length() < 2000) {
                AppLog("AI", "  Response body (first 2000 chars): " + resp.body);
            } else if (!resp.body.empty()) {
                AppLog("AI", "  Response body (first 500 chars): " + resp.body.substr(0, 500));
            }
        
        if (!resp.success) {
            AppLog("AI", "ERROR: HTTP request failed");
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            g_aiStreamText = u8"[\u9519\u8bef] HTTP " + std::to_string(resp.statusCode) + ": " + resp.error;
            g_aiIsError = true;
            g_aiStreamComplete = true;
            g_aiStreaming = false;
            PostMessage(g_hwnd, WM_USER + 21, 0, 0);
            return;
        }
        
        AppLog("AI", "[6/7] Parsing response");
        std::string text = ExtractChatCompletionsText(resp.body);
        long parseMs = totalTimer.elapsed_ms() - encodeMs - httpMs;
        if (parseMs < 0) parseMs = 0;
        AppLog("AI", "  Parsed text length: " + std::to_string(text.length()));
        AppLog("AI", "  Parse time: " + std::to_string(parseMs) + "ms");
        
        bool isError = false;
        if (text.empty()) {
            AppLog("AI", "WARNING: Extracted text is empty");
            AppLog("AI", "  Response body sample for debugging: " + resp.body.substr(0, std::min((size_t)500, resp.body.length())));
            text = "[Unable to recognize] The model did not return valid content.";
            isError = true;
        }

        AppLog("AI", "[7/7] Finalizing result");
        {
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            g_aiStreamText = text;
            g_aiTimingSummary = u8"\u7f16\u7801:" + std::to_string(encodeMs) + "ms " + u8"\u8bf7\u6c42:" + std::to_string(httpMs) + "ms " + u8"\u89e3\u6790:" + std::to_string(parseMs) + "ms";
            g_aiIsError = isError;
            g_aiStreamComplete = true;
            g_aiStreaming = false;
        }

        if (!isError) {
            AppLog("AI", "Setting clipboard text, length=" + std::to_string(text.length()));
            SetClipboardText(text);
        }
        
        long totalTime = totalTimer.elapsed_ms();
        AppLog("AI", "=== AI ANALYSIS COMPLETE === Total time: " + std::to_string(totalTime) + "ms");
        PostMessage(g_hwnd, WM_USER + 21, 0, 0);
        } catch (const std::exception& e) {
            AppLog("AI", "=== AI ANALYSIS FAILED ===");
            AppLog("AI", "Exception in analysis: " + std::string(e.what()));
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            g_aiStreamText = u8"[\u9519\u8bef] \u610f\u5916\u9519\u8bef: " + std::string(e.what());
            g_aiIsError = true;
            g_aiStreamComplete = true;
            g_aiStreaming = false;
            PostMessage(g_hwnd, WM_USER + 21, 0, 0);
        } catch (...) {
            AppLog("AI", "=== AI ANALYSIS FAILED ===");
            AppLog("AI", "Unknown exception in analysis");
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            g_aiStreamText = "[Error] Unknown unexpected error.";
            g_aiIsError = true;
            g_aiStreamComplete = true;
            g_aiStreaming = false;
            PostMessage(g_hwnd, WM_USER + 21, 0, 0);
        }
    }).detach();
}

static void StartScreenshot() {
    if (g_showingCaptureBlockedMessage) {
        AppLog("Screenshot", "StartScreenshot ignored: capture-blocked message is active");
        return;
    }
    if (g_screenshotHwnd && IsWindow(g_screenshotHwnd)) {
        AppLog("Screenshot", "StartScreenshot ignored: screenshot window already exists");
        SetForegroundWindow(g_screenshotHwnd);
        return;
    }
    AppLog("Screenshot", "StartScreenshot begin");
    LogForegroundWindowForScreenshot();
    
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    AppLog("Screenshot", "Virtual screen: origin=(" + std::to_string(vx) + "," + std::to_string(vy)
        + "), size=" + std::to_string(vw) + "x" + std::to_string(vh));
    
    HBITMAP fullBmp = CaptureScreen(vx, vy, vw, vh);
    if (!fullBmp) {
        AppLog("Screenshot", "StartScreenshot aborted: CaptureScreen returned null");
        return;
    }
    if (BitmapLooksBlack(fullBmp)) {
        AppLog("Screenshot", "StartScreenshot aborted: all capture methods returned black. This window/environment blocks screen capture.");
        DeleteObject(fullBmp);
        g_showingCaptureBlockedMessage = true;
        MessageBoxW(nullptr,
            L"\u5f53\u524d\u7a97\u53e3\u6216\u7cfb\u7edf\u73af\u5883\u7981\u6b62\u622a\u56fe\uff0c\u6240\u6709\u622a\u56fe\u901a\u9053\u90fd\u8fd4\u56de\u9ed1\u5c4f\u3002\n\n\u8bf7\u5c1d\u8bd5\u5173\u95ed\u76ee\u6807\u5e94\u7528\u7684\u786c\u4ef6\u52a0\u901f/\u5b89\u5168\u622a\u56fe\u4fdd\u62a4\uff0c\u6216\u6362\u7528\u4e0d\u53d7\u4fdd\u62a4\u7684\u7a97\u53e3\u540e\u518d\u622a\u56fe\u3002",
            L"QuickMate \u622a\u56fe\u88ab\u963b\u6b62",
            MB_OK | MB_ICONWARNING | MB_TOPMOST);
        g_showingCaptureBlockedMessage = false;
        return;
    }
    
    if (g_darkScreenshotBmp) {
        DeleteObject(g_darkScreenshotBmp);
        g_darkScreenshotBmp = nullptr;
    }
    g_darkBitmapReady = false;
    CreateDarkScreenshot(fullBmp);

    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW), 0, ScreenshotWndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"QuickMateScreenshot", nullptr };
    RegisterClassExW(&wc);
    
    g_screenshotBmp = fullBmp;
    g_screenshotHwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"QuickMateScreenshot", L"", WS_POPUP,
        vx, vy, vw, vh, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    
    if (g_screenshotHwnd) {
        AppLog("Screenshot", "Screenshot overlay window created: hwnd=" + std::to_string((long long)(intptr_t)g_screenshotHwnd));
        ShowWindow(g_screenshotHwnd, SW_SHOW);
        UpdateWindow(g_screenshotHwnd);
        SetForegroundWindow(g_screenshotHwnd);
        SetFocus(g_screenshotHwnd);
    } else {
        AppLog("Screenshot", "CreateWindowEx QuickMateScreenshot failed, error=" + std::to_string(GetLastError()));
        DeleteObject(fullBmp);
        g_screenshotBmp = nullptr;
    }
}

// ==================== 鎮诞鐞冪獥鍙?====================
static float g_ballOpacity = 0.0f;
static bool g_ballPulseUp = true;
static UINT_PTR g_ballTimerId = 0;
static bool g_ballHover = false;
static bool g_ballDragging = false;
static bool g_ballTrackingMouse = false;
static POINT g_ballDragStart = {0};
static POINT g_ballFormStart = {0};

static void UpdateBallRegion(HWND hWnd) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    HRGN hRgn = CreateEllipticRgn(3, 3, w - 3, h - 3);
    if (hRgn) {
        SetWindowRgn(hWnd, hRgn, TRUE);
        DeleteObject(hRgn);
    }
}

static LRESULT CALLBACK FloatingBallWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_ballOpacity = 0.0f;
        g_ballPulseUp = true;
        g_ballHover = false;
        g_ballDragging = false;
        g_ballTrackingMouse = false;
        g_ballTimerId = SetTimer(hWnd, 1, 30, nullptr);
        SetLayeredWindowAttributes(hWnd, RGB(255, 0, 255), 0, LWA_COLORKEY | LWA_ALPHA);
        break;
    }
    case WM_TIMER: {
        if (wParam == 1) {
            if (g_ballPulseUp) {
                g_ballOpacity += 0.06f;
                if (g_ballOpacity >= (g_ballHover ? 0.42f : 0.22f)) {
                    g_ballOpacity = g_ballHover ? 0.42f : 0.22f;
                    g_ballPulseUp = false;
                    KillTimer(hWnd, 1);
                }
            }
            SetLayeredWindowAttributes(hWnd, RGB(255, 0, 255), (BYTE)(g_ballOpacity * 255), LWA_COLORKEY | LWA_ALPHA);
        }
        break;
    }
    case WM_USER + 10: {
        InvalidateRect(hWnd, nullptr, FALSE);
        break;
    }
    case WM_MOUSEMOVE: {
        if (!g_ballTrackingMouse) {
            TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, hWnd, 0 };
            g_ballTrackingMouse = TrackMouseEvent(&tme) == TRUE;
        }
        if (g_ballDragging) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hWnd, &pt);
            int dx = pt.x - g_ballDragStart.x;
            int dy = pt.y - g_ballDragStart.y;
            SetWindowPos(hWnd, nullptr, g_ballFormStart.x + dx, g_ballFormStart.y + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
        } else {
            if (!g_ballHover) {
                g_ballHover = true;
                g_ballOpacity = 0.42f;
                SetLayeredWindowAttributes(hWnd, RGB(255, 0, 255), (BYTE)(g_ballOpacity * 255), LWA_COLORKEY | LWA_ALPHA);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
        }
        break;
    }
    case WM_MOUSELEAVE: {
        g_ballTrackingMouse = false;
        g_ballHover = false;
        g_ballOpacity = 0.22f;
        SetLayeredWindowAttributes(hWnd, RGB(255, 0, 255), (BYTE)(g_ballOpacity * 255), LWA_COLORKEY | LWA_ALPHA);
        InvalidateRect(hWnd, nullptr, FALSE);
        break;
    }
    case WM_LBUTTONDOWN: {
        g_ballDragging = true;
        g_ballDragStart = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        ClientToScreen(hWnd, &g_ballDragStart);
        RECT rc;
        GetWindowRect(hWnd, &rc);
        g_ballFormStart = {rc.left, rc.top};
        SetCapture(hWnd);
        break;
    }
    case WM_LBUTTONUP: {
        if (g_ballDragging) {
            g_ballDragging = false;
            ReleaseCapture();
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hWnd, &pt);
            if (abs(pt.x - g_ballDragStart.x) < 5 && abs(pt.y - g_ballDragStart.y) < 5) {
                bool isComplete;
                {
                    std::lock_guard<std::mutex> lock(g_aiStreamMutex);
                    isComplete = g_aiStreamComplete;
                }
                if (isComplete) {
                    ShowResultWindow();
                    DestroyWindow(hWnd);
                }
            }
        }
        break;
    }
    case WM_RBUTTONDOWN: {
        DestroyWindow(hWnd);
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        
        RECT rc;
        GetClientRect(hWnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        
        bool isComplete;
        bool isError;
        {
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            isComplete = g_aiStreamComplete;
            isError = g_aiIsError;
        }
        
        Gdiplus::Graphics g(hdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(Gdiplus::Color(255, 0, 255));
        
        Gdiplus::GraphicsPath ellipsePath;
        ellipsePath.AddEllipse(3, 3, w - 6, h - 6);
        
        Gdiplus::Color bgColor = Gdiplus::Color(255, 255, 255);
        Gdiplus::SolidBrush bgBrush(bgColor);
        g.FillPath(&bgBrush, &ellipsePath);
        
        Gdiplus::Color borderColor;
        if (isComplete) {
            if (isError) {
                borderColor = g_ballHover ? Gdiplus::Color(185, 47, 47) : Gdiplus::Color(220, 120, 120);
            } else {
                borderColor = g_ballHover ? Gdiplus::Color(31, 95, 160) : Gdiplus::Color(120, 150, 180);
            }
        } else {
            borderColor = g_ballHover ? Gdiplus::Color(31, 95, 160) : Gdiplus::Color(160, 172, 188);
        }
        Gdiplus::Pen borderPen(borderColor, g_ballHover ? 1.4f : 1.0f);
        g.DrawEllipse(&borderPen, 3, 3, w - 6, h - 6);
        
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_DESTROY: {
        if (g_ballTimerId) { KillTimer(hWnd, 1); g_ballTimerId = 0; }
        g_floatingBallHwnd = nullptr;
        break;
    }
    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

static void ShowFloatingBall() {
    if (g_floatingBallHwnd && IsWindow(g_floatingBallHwnd)) {
        DestroyWindow(g_floatingBallHwnd);
        g_floatingBallHwnd = nullptr;
    }
    
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW wc = { sizeof(WNDCLASSEXW), CS_HREDRAW | CS_VREDRAW, FloatingBallWndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"QuickMateBall", nullptr };
        RegisterClassExW(&wc);
        registered = true;
    }
    
    int ballSize = 34;
    int margin = 22;
    RECT workArea;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &workArea, 0);
    int x = workArea.right - ballSize - margin;
    int y = workArea.bottom - ballSize - margin;
    
    g_floatingBallHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
        L"QuickMateBall", L"",
        WS_POPUP | WS_VISIBLE,
        x, y, ballSize, ballSize,
        nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    
    if (g_floatingBallHwnd) {
        UpdateBallRegion(g_floatingBallHwnd);
        SetLayeredWindowAttributes(g_floatingBallHwnd, RGB(255, 0, 255), 0, LWA_COLORKEY | LWA_ALPHA);
        ShowWindow(g_floatingBallHwnd, SW_SHOW);
    }
}

// ==================== 缁撴灉绐楀彛 ====================
static bool g_resultHoverCopy = false;
static RECT g_resultCopyBtnRect = {0, 0, 0, 0};
static int g_resultScrollY = 0;
static int g_resultContentHeight = 0;

static int GetResultMaxScroll(HWND hWnd) {
    RECT rc{};
    GetClientRect(hWnd, &rc);
    int clientHeight = rc.bottom - rc.top;
    return std::max(0, g_resultContentHeight - clientHeight);
}

static void UpdateResultScrollBar(HWND hWnd) {
    RECT rc{};
    GetClientRect(hWnd, &rc);
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = std::max(0, g_resultContentHeight - 1);
    si.nPage = std::max(1, (int)(rc.bottom - rc.top));
    si.nPos = g_resultScrollY;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
}

static void SetResultScroll(HWND hWnd, int targetY) {
    int maxScroll = GetResultMaxScroll(hWnd);
    targetY = std::max(0, std::min(targetY, maxScroll));
    int dy = g_resultScrollY - targetY;
    if (dy != 0) {
        g_resultScrollY = targetY;
        ScrollWindowEx(hWnd, 0, dy, nullptr, nullptr, nullptr, nullptr, SW_INVALIDATE | SW_ERASE | SW_SCROLLCHILDREN);
        UpdateWindow(hWnd);
    }
    UpdateResultScrollBar(hWnd);
}

static LRESULT CALLBACK ResultWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_resultScrollY = 0;
        g_resultContentHeight = 0;
        break;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_USER + 10: {
        InvalidateRect(hWnd, nullptr, TRUE);
        break;
    }
    case WM_SIZE:
        UpdateResultScrollBar(hWnd);
        SetResultScroll(hWnd, g_resultScrollY);
        break;
    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        SetResultScroll(hWnd, g_resultScrollY - (delta / WHEEL_DELTA) * 40);
        return 0;
    }
    case WM_VSCROLL: {
        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_ALL;
        GetScrollInfo(hWnd, SB_VERT, &si);

        int next = g_resultScrollY;
        switch (LOWORD(wParam)) {
        case SB_LINEUP: next -= 32; break;
        case SB_LINEDOWN: next += 32; break;
        case SB_PAGEUP: next -= (int)si.nPage; break;
        case SB_PAGEDOWN: next += (int)si.nPage; break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION: next = si.nTrackPos; break;
        case SB_TOP: next = 0; break;
        case SB_BOTTOM: next = GetResultMaxScroll(hWnd); break;
        default: break;
        }

        SetResultScroll(hWnd, next);
        return 0;
    }
    case WM_MOUSEMOVE: {
        POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        bool newHover = PtInRect(pt, g_resultCopyBtnRect);
        if (newHover != g_resultHoverCopy) {
            g_resultHoverCopy = newHover;
            InvalidateRect(hWnd, &g_resultCopyBtnRect, FALSE);
        }
        break;
    }
    case WM_LBUTTONDOWN: {
        POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        pt.y += g_resultScrollY;
        if (PtInRect(pt, g_resultCopyBtnRect)) {
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            if (!g_aiStreamText.empty()) {
                SetClipboardText(g_aiStreamText);
            }
        }
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        
        RECT rect;
        GetClientRect(hWnd, &rect);
        int winW = rect.right - rect.left;
        int winH = rect.bottom - rect.top;
        
        std::string currentText;
        bool isComplete;
        bool isError;
        std::string timing;
        {
            std::lock_guard<std::mutex> lock(g_aiStreamMutex);
            currentText = g_aiStreamText;
            isComplete = g_aiStreamComplete;
            isError = g_aiIsError;
            timing = g_aiTimingSummary;
        }
        
        Gdiplus::Graphics g(hdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetCompositingMode(Gdiplus::CompositingModeSourceOver);
        g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
        
        Gdiplus::SolidBrush bgBrush(Gdiplus::Color(255, 247, 248, 250));
        g.FillRectangle(&bgBrush, 0.0f, 0.0f, (float)winW, (float)winH);
        Gdiplus::SolidBrush titleBrush(Gdiplus::Color(255, 20, 28, 39));
        Gdiplus::Font titleFont(L"Microsoft YaHei UI", 15.0f, Gdiplus::FontStyleBold);
        g.DrawString(isError ? L"\u8bc6\u522b\u5f02\u5e38" : (isComplete ? L"\u8bc6\u522b\u7ed3\u679c" : L"\u6b63\u5728\u8bc6\u522b"), -1,
            &titleFont, Gdiplus::PointF(24.0f, 16.0f), &titleBrush);
        
        int margin = 20;
        int cardX = margin;
        int cardW = winW - margin * 2;
        int headerH = 50;
        int footerH = 60;
        int cardY = headerH;
        int cardH = winH - headerH - footerH;
        
        if (cardH < 100) cardH = 100;
        if (cardW < 200) cardW = 200;
        
        Gdiplus::Rect cardRect(cardX, cardY, cardW, cardH);
        GdiPlusFillRoundedRect(&g, cardRect, 8, Gdiplus::Color(255, 255, 255), Gdiplus::Color(255, 218, 225, 235));
        
        int textPadding = 16;
        Gdiplus::RectF textRectF(
            (float)(cardRect.X + textPadding), 
            (float)(cardRect.Y + textPadding), 
            (float)(cardRect.Width - textPadding * 2), 
            (float)(cardRect.Height - textPadding * 2)
        );
        
        if (!currentText.empty()) {
            std::wstring wtext = StringToWString(currentText);
            Gdiplus::Color textColor = isError ? Gdiplus::Color(255, 185, 47, 47) : Gdiplus::Color(255, 24, 31, 42);
            Gdiplus::SolidBrush textBrush(textColor);
            Gdiplus::Font textFont(L"Microsoft YaHei UI", 14.0f);
            Gdiplus::StringFormat sf;
            sf.SetTrimming(Gdiplus::StringTrimmingEllipsisWord);
            sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoClip);
            sf.SetAlignment(Gdiplus::StringAlignmentNear);
            sf.SetLineAlignment(Gdiplus::StringAlignmentNear);
            
            Gdiplus::RectF measuredRectF;
            g.MeasureString(wtext.c_str(), (INT)wtext.length(), &textFont, textRectF, &sf, &measuredRectF);
            
            g_resultContentHeight = (int)measuredRectF.Height + textPadding * 2;
            UpdateResultScrollBar(hWnd);
            
            g.TranslateTransform(0, (float)-g_resultScrollY);
            Gdiplus::RectF drawRectF = textRectF;
            drawRectF.Height = (float)g_resultContentHeight;
            g.DrawString(wtext.c_str(), (INT)wtext.length(), &textFont, drawRectF, &sf, &textBrush);
            g.ResetTransform();
            
        } else if (!isComplete) {
            Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 96, 108, 124));
            Gdiplus::Font textFont(L"Microsoft YaHei UI", 15.0f, Gdiplus::FontStyleRegular);
            Gdiplus::StringFormat sf;
            sf.SetAlignment(Gdiplus::StringAlignmentCenter);
            sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            g.DrawString(L"\u6b63\u5728\u8bc6\u522b...", -1, &textFont, textRectF, &sf, &textBrush);
        }
        
        int footerY = cardY + cardH + 15;
        
        if (isComplete && !timing.empty()) {
            std::wstring wtiming = StringToWString(timing);
            Gdiplus::SolidBrush timingBrush(Gdiplus::Color(255, 100, 112, 128));
            Gdiplus::Font timingFont(L"Microsoft YaHei UI", 12.0f);
            Gdiplus::RectF timingRectF((float)(cardX + 5), (float)footerY, (float)(cardW - 100), 20.0f);
            Gdiplus::StringFormat timingSF;
            timingSF.SetAlignment(Gdiplus::StringAlignmentNear);
            timingSF.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            g.DrawString(wtiming.c_str(), -1, &timingFont, timingRectF, &timingSF, &timingBrush);
        }
        
        int copyBtnW = 90, copyBtnH = 36;
        int copyBtnX = winW - margin - copyBtnW;
        int copyBtnY = footerY;
        
        g_resultCopyBtnRect = {copyBtnX, copyBtnY, copyBtnX + copyBtnW, copyBtnY + copyBtnH};
        
        Gdiplus::Rect copyBtnRect(copyBtnX, copyBtnY, copyBtnW, copyBtnH);
        Gdiplus::Color copyBtnColor = g_resultHoverCopy ? Gdiplus::Color(255, 24, 78, 137) : Gdiplus::Color(255, 31, 95, 160);
        GdiPlusFillRoundedRect(&g, copyBtnRect, 8, copyBtnColor, copyBtnColor);
        
        Gdiplus::SolidBrush copyTextBrush(Gdiplus::Color(255, 255, 255));
        Gdiplus::Font copyFont(L"Microsoft YaHei UI", 13.0f, Gdiplus::FontStyleBold);
        Gdiplus::StringFormat copySF;
        copySF.SetAlignment(Gdiplus::StringAlignmentCenter);
        copySF.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        Gdiplus::RectF copyBtnRectF((float)copyBtnX, (float)copyBtnY, (float)copyBtnW, (float)copyBtnH);
        g.DrawString(L"\u590d\u5236", -1, &copyFont, copyBtnRectF, &copySF, &copyTextBrush);
        
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_CLOSE: {
        DestroyWindow(hWnd);
        break;
    }
    case WM_DESTROY: {
        g_resultWindowHwnd = nullptr;
        break;
    }
    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

static void ShowResultWindow() {
    if (!g_resultWindowHwnd || !IsWindow(g_resultWindowHwnd)) {
        static bool registered = false;
        if (!registered) {
            WNDCLASSEXW wc = { sizeof(WNDCLASSEXW), CS_HREDRAW | CS_VREDRAW, ResultWndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"QuickMateResult", nullptr };
            RegisterClassExW(&wc);
            registered = true;
        }
        
        int screenW = GetSystemMetrics(SM_CXSCREEN);
        int screenH = GetSystemMetrics(SM_CYSCREEN);
        
        int winW = std::min(650, (int)(screenW * 0.7));
        int winH = std::min(500, (int)(screenH * 0.7));
        
        if (screenW <= 1024) {
            winW = std::min(550, screenW - 100);
            winH = std::min(450, screenH - 100);
        } else if (screenW <= 1366) {
            winW = std::min(600, (int)(screenW * 0.65));
            winH = std::min(480, (int)(screenH * 0.65));
        }
        
        winW = std::max(400, winW);
        winH = std::max(350, winH);
        
        int x = (screenW - winW) / 2;
        int y = (screenH - winH) / 2;
        
        g_resultWindowHwnd = CreateWindowExW(WS_EX_TOPMOST, L"QuickMateResult", L"QuickMate \u8bc6\u56fe\u7ed3\u679c",
            WS_OVERLAPPEDWINDOW, x, y, winW, winH,
            nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
        
        if (g_resultWindowHwnd) {
            ShowWindow(g_resultWindowHwnd, SW_SHOWNORMAL);
            SetWindowPos(g_resultWindowHwnd, HWND_TOPMOST, x, y, winW, winH,
                SWP_SHOWWINDOW);
            BringWindowToTop(g_resultWindowHwnd);
            SetForegroundWindow(g_resultWindowHwnd);
            UpdateWindow(g_resultWindowHwnd);
        }
    } else {
        ShowWindow(g_resultWindowHwnd, SW_SHOWNORMAL);
        SetWindowPos(g_resultWindowHwnd, HWND_TOPMOST, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        BringWindowToTop(g_resultWindowHwnd);
        SetForegroundWindow(g_resultWindowHwnd);
    }
    
    if (g_resultWindowHwnd) {
        InvalidateRect(g_resultWindowHwnd, nullptr, TRUE);
    }
}

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_USER + 1:
        if (lParam == WM_RBUTTONUP) {
            ShowTrayMenu();
        } else if (lParam == WM_LBUTTONDBLCLK) {
            ShowSettings();
        }
        break;
    case WM_HOTKEY: {
        int id = (int)wParam;
        if (id == 1) {
            StartScreenshot();
        } else if (id == 2) {
            ForcePaste(g_config.forcePasteMode);
        } else if (id >= kVirtualDesktopHotkeyBase && id < kVirtualDesktopHotkeyBase + kVirtualDesktopCount) {
            SwitchToVirtualDesktop(id - kVirtualDesktopHotkeyBase);
        }
        break;
    }
    case WM_USER + 20: {
        if (g_croppedBmp) {
            HBITMAP bmp = g_croppedBmp;
            g_croppedBmp = nullptr;
            ProcessSelectedRegionAndAnalyze(bmp);
        }
        break;
    }
    case WM_USER + 21: {
        ShowFloatingBall();
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }
    return 0;
}

// ==================== DX11 璁惧 ====================
// ==================== 杈呭姪鍑芥暟 ====================
static void ShowSettings();

static void CloseSingleInstanceHandles() {
    if (g_singleInstanceLockFile != INVALID_HANDLE_VALUE) {
        CloseHandle(g_singleInstanceLockFile);
        g_singleInstanceLockFile = INVALID_HANDLE_VALUE;
    }
    if (g_singleInstanceMutex) {
        CloseHandle(g_singleInstanceMutex);
        g_singleInstanceMutex = nullptr;
    }
}

static void ShowAlreadyRunningMessage() {
    MessageBoxW(nullptr,
        L"\u0051\u0075\u0069\u0063\u006b\u004d\u0061\u0074\u0065 \u5df2\u7ecf\u5728\u8fd0\u884c\uff0c\u8bf7\u4e0d\u8981\u91cd\u590d\u542f\u52a8\u3002",
        L"\u5df2\u5728\u8fd0\u884c",
        MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
}

static bool AcquireSingleInstanceLock() {
    g_singleInstanceMutex = CreateMutexW(nullptr, FALSE, L"Local\\QuickMate.Win32.SingleInstance");
    if (!g_singleInstanceMutex) return true;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        ShowAlreadyRunningMessage();
        CloseSingleInstanceHandles();
        return false;
    }

    wchar_t lockPath[MAX_PATH] = {0};
    if (GetModuleFileNameW(nullptr, lockPath, MAX_PATH) > 0) {
        wchar_t* lastSlash = wcsrchr(lockPath, L'\\');
        if (lastSlash) {
            wcscpy_s(lastSlash + 1, MAX_PATH - (lastSlash + 1 - lockPath), L"QuickMate.lock");
            g_singleInstanceLockFile = CreateFileW(lockPath,
                GENERIC_READ | GENERIC_WRITE,
                0,
                nullptr,
                OPEN_ALWAYS,
                FILE_ATTRIBUTE_HIDDEN,
                nullptr);
            if (g_singleInstanceLockFile == INVALID_HANDLE_VALUE) {
                DWORD err = GetLastError();
                if (err == ERROR_SHARING_VIOLATION || err == ERROR_LOCK_VIOLATION || err == ERROR_ACCESS_DENIED) {
                    ShowAlreadyRunningMessage();
                    CloseSingleInstanceHandles();
                    return false;
                }
            }
        }
    }
    return true;
}

// ==================== 涓诲嚱鏁?====================
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    if (!AcquireSingleInstanceLock()) return 0;

    RunDiagnostics();
    EnableDpiAwareness();

    AppLog("App", "Initializing OpenSSL...");
    if (!OpenSSLHttpClient_Initialize()) {
        AppLog("App", "OpenSSL initialization failed!");
    } else {
        AppLog("App", "OpenSSL initialized successfully");
    }

    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gsi, nullptr);
    
    g_config = LoadConfig();
    
    AppLog("App", "QuickMate Win32 starting...");
    AppLog("App", "Log file: " + GetLogFilePath());
    AppLog("Desktop", "Configured desktop hotkey: modifier=" + std::to_string(g_config.desktopHotkeyModifier) +
        ", keySet=" + std::to_string(g_config.desktopHotkeyKeySet));
    
    // 鍔犺浇鍥炬爣 - 浼樺厛浠?exe 鎻愬彇锛屽け璐ュ垯浠?app.ico 鍔犺浇
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    
    // 鏂规硶1锛氫粠 exe 鎻愬彇鍥炬爣
    g_hIcon = ExtractIconW(hInstance, exePath, 0);
    
    if (!g_hIcon || g_hIcon == (HICON)-1) {
        wchar_t icoPath[MAX_PATH];
        GetModuleFileNameW(nullptr, icoPath, MAX_PATH);
        wchar_t* lastSlash = wcsrchr(icoPath, L'\\');
        if (lastSlash) {
            wcscpy_s(lastSlash + 1, MAX_PATH - (lastSlash + 1 - icoPath), L"app.ico");
            g_hIcon = (HICON)LoadImageW(nullptr, icoPath, IMAGE_ICON, 0, 0, LR_DEFAULTSIZE | LR_LOADFROMFILE);
        }
    }
    
    if (!g_hIcon || g_hIcon == (HICON)-1) {
        g_hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    }
    
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"QuickMate";
    wc.hIcon = g_hIcon;
    wc.hIconSm = g_hIcon;
    RegisterClassExW(&wc);
    
    g_hwnd = CreateWindowW(wc.lpszClassName, L"QuickMate", WS_OVERLAPPEDWINDOW, 100, 100, 800, 600, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_hwnd) {
        CloseSingleInstanceHandles();
        return 1;
    }
    
    if (g_hIcon) {
        SendMessage(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_hIcon);
        SendMessage(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_hIcon);
    }
    
    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = NOTIFYICONDATAW_V2_SIZE;
    g_nid.hWnd = g_hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
    g_nid.uCallbackMessage = WM_USER + 1;
    g_nid.hIcon = g_hIcon;
    lstrcpynW(g_nid.szTip, L"QuickMate", 128);
    Shell_NotifyIconW(NIM_ADD, &g_nid);
    
    RegisterConfiguredHotkeys();
    bool desktopInitOk = InitializeVirtualDesktops();
    AppLog("Desktop", std::string("InitializeVirtualDesktops result=") + (desktopInitOk ? "ok" : "failed"));
    bool desktopHotkeysOk = RegisterVirtualDesktopHotkeys();
    AppLog("Desktop", std::string("RegisterVirtualDesktopHotkeys result=") + (desktopHotkeysOk ? "ok" : "failed"));
    
    ShowWindow(g_hwnd, SW_HIDE);
    UpdateWindow(g_hwnd);
    
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    
    UnregisterHotKey(g_hwnd, 1);
    UnregisterHotKey(g_hwnd, 2);
    CleanupVirtualDesktops();
    Shell_NotifyIconW(NIM_DELETE, &g_nid);
    Gdiplus::GdiplusShutdown(g_gdiplusToken);
    UnregisterClassW(wc.lpszClassName, hInstance);
    CloseSingleInstanceHandles();
    
    return 0;
}
