#ifndef OPENSSL_HTTP_CLIENT_H
#define OPENSSL_HTTP_CLIENT_H

#include <winsock2.h>
#include <windows.h>
#include <string>

// OpenSSL HTTP Client for Win7 compatibility
// Requires: libssl.lib, libcrypto.lib, libgdi32.a, libuser32.a, libadvapi32.a, libws2_32.a

struct HttpResponse {
    int statusCode = 0;
    std::string body;
    std::string error;
    bool success = false;
};

// Initialize OpenSSL (call once at startup)
bool OpenSSLHttpClient_Initialize();

// Cleanup OpenSSL (call at shutdown)
void OpenSSLHttpClient_Cleanup();

// Perform HTTPS POST request
HttpResponse OpenSSLHttpClient_Post(
    const std::string& url,
    const std::string& body,
    const std::string& authToken,
    int timeoutMs = 120000
);

#endif // OPENSSL_HTTP_CLIENT_H
