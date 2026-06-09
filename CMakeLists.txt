cmake_minimum_required(VERSION 3.15)
project(QuickMate VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_executable(QuickMate WIN32
    src/main.cpp
    src/OpenSSLHttpClient.cpp
    src/Win7Compat.cpp
    app.rc
)

target_compile_definitions(QuickMate PRIVATE
    _WIN32_WINNT=0x0601
    WINVER=0x0601
    UNICODE
    _UNICODE
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
)

target_include_directories(QuickMate PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/openssl-1.1.1w-msvc-static/include
)

target_link_directories(QuickMate PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/openssl-1.1.1w-msvc-static/lib
)

target_link_libraries(QuickMate PRIVATE
    libssl
    libcrypto
    user32
    gdi32
    shell32
    comctl32
    ole32
    gdiplus
    d3d11
    dxgi
    shlwapi
    imm32
    msimg32
    comdlg32
    uxtheme
    ws2_32
    advapi32
    crypt32
)

if(MSVC)
    target_compile_options(QuickMate PRIVATE /W3 /utf-8)
    target_link_options(QuickMate PRIVATE /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF)
endif()
