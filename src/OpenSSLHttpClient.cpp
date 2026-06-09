#include "OpenSSLHttpClient.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wincrypt.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/bio.h>
#include <openssl/x509.h>
#include <openssl/x509_vfy.h>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <map>
#include <climits>

static bool g_opensslInitialized = false;
static SSL_CTX* g_sslCtx = nullptr;

static std::string GetExecutableDir();
static void LoadPemRootsFromExeDir(SSL_CTX* ctx);
static void LoadWindowsCertStore(SSL_CTX* ctx, const wchar_t* storeName);

static void OpenSSLLog(const std::string& msg) {
    (void)msg;
}

static void OpenSSLFailureLog(const std::string& msg) {
    std::string path = GetExecutableDir() + "\\openssl_http_error.log";
    FILE* f = nullptr;
    fopen_s(&f, path.c_str(), "a");
    if (!f) return;

    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d.%03d %s\n",
        st.wYear, st.wMonth, st.wDay,
        st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
        msg.c_str());
    fclose(f);
}

static int VerifyCallback(int preverifyOk, X509_STORE_CTX* storeCtx) {
    (void)preverifyOk;
    (void)storeCtx;
    // Let the handshake finish so SSL_get_verify_result and the peer cert
    // can produce a precise, user-visible error. We still reject failures
    // immediately after SSL_connect.
    return 1;
}

bool OpenSSLHttpClient_Initialize() {
    if (g_opensslInitialized) return true;
    
    // Initialize Winsock
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        OpenSSLLog("WSAStartup failed: " + std::to_string(result));
        return false;
    }
    
    // Initialize OpenSSL (1.1.1 auto-initializes, but we call these for compatibility)
    OPENSSL_init_ssl(0, nullptr);
    OPENSSL_init_crypto(OPENSSL_INIT_ADD_ALL_CIPHERS | OPENSSL_INIT_ADD_ALL_DIGESTS | OPENSSL_INIT_LOAD_CONFIG, nullptr);
    
    // Create SSL context
    g_sslCtx = SSL_CTX_new(TLS_client_method());
    if (!g_sslCtx) {
        OpenSSLLog("SSL_CTX_new failed");
        return false;
    }
    
    // Set TLS options
    SSL_CTX_set_min_proto_version(g_sslCtx, TLS1_2_VERSION);
    SSL_CTX_set_mode(g_sslCtx, SSL_MODE_AUTO_RETRY);
    SSL_CTX_set_verify(g_sslCtx, SSL_VERIFY_PEER, VerifyCallback);
    SSL_CTX_set_default_verify_paths(g_sslCtx);
    LoadPemRootsFromExeDir(g_sslCtx);
    LoadWindowsCertStore(g_sslCtx, L"ROOT");
    LoadWindowsCertStore(g_sslCtx, L"CA");
    
    g_opensslInitialized = true;
    OpenSSLLog("OpenSSL client initialized");
    return true;
}

void OpenSSLHttpClient_Cleanup() {
    if (g_sslCtx) {
        SSL_CTX_free(g_sslCtx);
        g_sslCtx = nullptr;
    }
    if (g_opensslInitialized) {
        WSACleanup();
        g_opensslInitialized = false;
    }
}

static std::string GetErrorString(unsigned long err) {
    if (err == 0) return "no OpenSSL error queued";
    char buf[256];
    ERR_error_string_n(err, buf, sizeof(buf));
    return std::string(buf);
}

static std::string DrainOpenSSLErrors() {
    std::string out;
    unsigned long err = 0;
    while ((err = ERR_get_error()) != 0) {
        if (!out.empty()) out += " | ";
        out += GetErrorString(err);
    }
    return out.empty() ? "none" : out;
}

static std::string X509NameToString(X509_NAME* name) {
    if (!name) return "";
    char buf[512] = {0};
    X509_NAME_oneline(name, buf, sizeof(buf));
    return std::string(buf);
}

static void AppendVerifyDetails(SSL* ssl, std::string& error) {
    if (!ssl) return;

    long verifyResult = SSL_get_verify_result(ssl);
    error += "; verify=";
    error += X509_verify_cert_error_string(verifyResult);
    error += " (code=" + std::to_string(verifyResult) + ")";

    X509* peerCert = SSL_get_peer_certificate(ssl);
    if (peerCert) {
        error += "; subject=" + X509NameToString(X509_get_subject_name(peerCert));
        error += "; issuer=" + X509NameToString(X509_get_issuer_name(peerCert));
        X509_free(peerCert);
    } else {
        error += "; peer_cert=<none>";
    }
}

static std::string GetExecutableDir() {
    char path[MAX_PATH] = {0};
    DWORD len = GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return ".";
    std::string full(path, len);
    size_t slash = full.find_last_of("\\/");
    return slash == std::string::npos ? "." : full.substr(0, slash);
}

static void LoadPemRootsFromExeDir(SSL_CTX* ctx) {
    std::string certPath = GetExecutableDir() + "\\cacert.pem";
    if (GetFileAttributesA(certPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return;
    }

    int loaded = SSL_CTX_load_verify_locations(ctx, certPath.c_str(), nullptr);
    OpenSSLLog(std::string("Load PEM roots: path=") + certPath + " result=" + std::to_string(loaded));
    if (loaded != 1) {
        DrainOpenSSLErrors();
    }
}

static void LoadWindowsCertStore(SSL_CTX* ctx, const wchar_t* storeName) {
    X509_STORE* store = SSL_CTX_get_cert_store(ctx);
    if (!store) return;

    HCERTSTORE certStore = CertOpenSystemStoreW(0, storeName);
    if (!certStore) {
        OpenSSLLog("CertOpenSystemStoreW failed, wsa/last-error=" + std::to_string(GetLastError()));
        return;
    }

    int loadedCount = 0;
    PCCERT_CONTEXT certContext = nullptr;
    while ((certContext = CertEnumCertificatesInStore(certStore, certContext)) != nullptr) {
        const unsigned char* encoded = certContext->pbCertEncoded;
        X509* cert = d2i_X509(nullptr, &encoded, certContext->cbCertEncoded);
        if (!cert) continue;

        if (X509_STORE_add_cert(store, cert) != 1) {
            unsigned long err = ERR_peek_last_error();
            if (ERR_GET_REASON(err) == X509_R_CERT_ALREADY_IN_HASH_TABLE) {
                ERR_clear_error();
            }
        } else {
            loadedCount++;
        }
        X509_free(cert);
    }
    ERR_clear_error();

    CertCloseStore(certStore, 0);
    OpenSSLLog("Loaded Windows certificates: " + std::to_string(loadedCount));
}

static std::string ToLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) {
        return (char)std::tolower(ch);
    });
    return s;
}

static bool StartsWith(const std::string& value, const std::string& prefix) {
    return value.size() >= prefix.size() && value.compare(0, prefix.size(), prefix) == 0;
}

static std::string OneLine(std::string s) {
    for (char& ch : s) {
        if (ch == '\r' || ch == '\n' || ch == '\t') ch = ' ';
    }
    return s;
}

static std::string TruncateForLog(const std::string& s, size_t maxLen) {
    if (s.size() <= maxLen) return s;
    return s.substr(0, maxLen) + "...<truncated " + std::to_string(s.size() - maxLen) + " bytes>";
}

static std::string Trim(const std::string& s) {
    size_t begin = 0;
    while (begin < s.size() && std::isspace((unsigned char)s[begin])) begin++;
    size_t end = s.size();
    while (end > begin && std::isspace((unsigned char)s[end - 1])) end--;
    return s.substr(begin, end - begin);
}

static std::string DecodeChunkedBody(const std::string& body) {
    std::string decoded;
    size_t pos = 0;

    while (pos < body.size()) {
        size_t lineEnd = body.find("\r\n", pos);
        if (lineEnd == std::string::npos) return body;

        std::string sizeText = body.substr(pos, lineEnd - pos);
        size_t semicolon = sizeText.find(';');
        if (semicolon != std::string::npos) sizeText = sizeText.substr(0, semicolon);

        char* parseEnd = nullptr;
        unsigned long chunkSize = strtoul(sizeText.c_str(), &parseEnd, 16);
        if (parseEnd == sizeText.c_str()) return body;

        pos = lineEnd + 2;
        if (chunkSize == 0) break;
        if (pos + chunkSize > body.size()) return body;

        decoded.append(body, pos, chunkSize);
        pos += chunkSize;
        if (body.compare(pos, 2, "\r\n") == 0) pos += 2;
    }

    return decoded;
}

static bool ParseHttpResponse(const std::string& raw, HttpResponse& resp) {
    size_t headerEnd = raw.find("\r\n\r\n");
    if (headerEnd == std::string::npos) {
        resp.error = "Invalid HTTP response";
        return false;
    }

    std::string headersText = raw.substr(0, headerEnd);
    std::string body = raw.substr(headerEnd + 4);

    size_t statusLineEnd = headersText.find("\r\n");
    std::string statusLine = statusLineEnd == std::string::npos ? headersText : headersText.substr(0, statusLineEnd);
    size_t firstSpace = statusLine.find(' ');
    if (firstSpace == std::string::npos || firstSpace + 4 > statusLine.size()) {
        resp.error = "Invalid HTTP status line";
        return false;
    }

    resp.statusCode = atoi(statusLine.substr(firstSpace + 1, 3).c_str());

    std::map<std::string, std::string> headers;
    size_t lineStart = statusLineEnd == std::string::npos ? headersText.size() : statusLineEnd + 2;
    while (lineStart < headersText.size()) {
        size_t lineEnd = headersText.find("\r\n", lineStart);
        if (lineEnd == std::string::npos) lineEnd = headersText.size();
        std::string line = headersText.substr(lineStart, lineEnd - lineStart);
        size_t colon = line.find(':');
        if (colon != std::string::npos) {
            headers[ToLower(Trim(line.substr(0, colon)))] = Trim(line.substr(colon + 1));
        }
        lineStart = lineEnd + 2;
    }

    auto transferEncoding = headers.find("transfer-encoding");
    if (transferEncoding != headers.end() && ToLower(transferEncoding->second).find("chunked") != std::string::npos) {
        body = DecodeChunkedBody(body);
    }

    resp.body = body;
    resp.success = (resp.statusCode >= 200 && resp.statusCode < 300);
    return true;
}

static std::string ParseUrl(const std::string& url, std::string& host, std::string& path, int& port) {
    // Parse https://host:port/path
    size_t pos = url.find("://");
    if (pos == std::string::npos) return "Invalid URL format";
    
    std::string scheme = url.substr(0, pos);
    size_t hostStart = pos + 3;
    size_t pathPos = url.find('/', hostStart);
    
    if (pathPos == std::string::npos) {
        host = url.substr(hostStart);
        path = "/";
    } else {
        host = url.substr(hostStart, pathPos - hostStart);
        path = url.substr(pathPos);
    }
    
    // Extract port if present
    size_t colonPos = host.find(':');
    if (colonPos != std::string::npos) {
        port = std::stoi(host.substr(colonPos + 1));
        host = host.substr(0, colonPos);
    } else {
        port = (scheme == "https") ? 443 : 80;
    }
    
    return "";
}

static std::string ResolveHost(const std::string& hostname) {
    struct addrinfo hints = {0};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    
    struct addrinfo* result = nullptr;
    int ret = getaddrinfo(hostname.c_str(), nullptr, &hints, &result);
    if (ret != 0 || !result) {
        return "";
    }
    
    char ipstr[INET_ADDRSTRLEN];
    struct sockaddr_in* addr = (struct sockaddr_in*)result->ai_addr;
    inet_ntop(AF_INET, &addr->sin_addr, ipstr, sizeof(ipstr));
    
    freeaddrinfo(result);
    return std::string(ipstr);
}

HttpResponse OpenSSLHttpClient_Post(
    const std::string& url,
    const std::string& body,
    const std::string& authToken,
    int timeoutMs)
{
    HttpResponse resp;
    
    if (!g_opensslInitialized) {
        if (!OpenSSLHttpClient_Initialize()) {
            resp.error = "OpenSSL initialization failed";
            return resp;
        }
    }
    
    std::string host, path;
    int port = 443;
    std::string parseErr = ParseUrl(url, host, path, port);
    if (!parseErr.empty()) {
        resp.error = parseErr;
        return resp;
    }
    
    // Resolve host
    std::string ip = ResolveHost(host);
    if (ip.empty()) {
        resp.error = "DNS resolution failed for " + host;
        OpenSSLFailureLog(resp.error + "; WSAGetLastError=" + std::to_string(WSAGetLastError()));
        return resp;
    }
    
    // Create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        resp.error = "Socket creation failed; WSAGetLastError=" + std::to_string(WSAGetLastError());
        OpenSSLFailureLog(resp.error);
        return resp;
    }
    
    // Windows SO_RCVTIMEO/SO_SNDTIMEO expects a DWORD millisecond value.
    DWORD socketTimeoutMs = timeoutMs > 0 ? (DWORD)timeoutMs : 120000;
    int recvTimeoutResult = setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&socketTimeoutMs, sizeof(socketTimeoutMs));
    int sendTimeoutResult = setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&socketTimeoutMs, sizeof(socketTimeoutMs));
    (void)recvTimeoutResult;
    (void)sendTimeoutResult;
    
    // Connect
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
    
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) != 0) {
        resp.error = "Connection failed; WSAGetLastError=" + std::to_string(WSAGetLastError());
        OpenSSLFailureLog(resp.error);
        closesocket(sock);
        return resp;
    }
    
    // Create SSL connection
    SSL* ssl = SSL_new(g_sslCtx);
    if (!ssl) {
        resp.error = "SSL_new failed: " + DrainOpenSSLErrors();
        OpenSSLFailureLog(resp.error);
        closesocket(sock);
        return resp;
    }
    
    SSL_set_fd(ssl, (int)sock);
    
    // Set SNI
    SSL_set_tlsext_host_name(ssl, host.c_str());
    SSL_set1_host(ssl, host.c_str());
    
    // Perform handshake
    int connectResult = SSL_connect(ssl);
    if (connectResult <= 0) {
        int sslError = SSL_get_error(ssl, connectResult);
        resp.error = "SSL handshake failed: ssl_error=" + std::to_string(sslError) + "; errors=" + DrainOpenSSLErrors() + "; diag=v3";
        AppendVerifyDetails(ssl, resp.error);
        OpenSSLFailureLog(resp.error);
        SSL_free(ssl);
        closesocket(sock);
        return resp;
    }
    
    long verifyResult = SSL_get_verify_result(ssl);
    if (verifyResult != X509_V_OK) {
        resp.error = "TLS certificate verification failed; diag=v3";
        AppendVerifyDetails(ssl, resp.error);
        OpenSSLFailureLog(resp.error);
        SSL_free(ssl);
        closesocket(sock);
        return resp;
    }
    
    // Build HTTP request
    std::ostringstream request;
    request << "POST " << path << " HTTP/1.1\r\n";
    request << "Host: " << host << "\r\n";
    request << "User-Agent: QuickMate/1.0\r\n";
    request << "Accept: application/json\r\n";
    request << "Accept-Encoding: identity\r\n";
    request << "Content-Type: application/json\r\n";
    request << "Authorization: " << authToken << "\r\n";
    request << "Content-Length: " << body.length() << "\r\n";
    request << "Connection: close\r\n";
    request << "\r\n";
    request << body;
    
    std::string reqStr = request.str();
    // Send request
    size_t totalSent = 0;
    while (totalSent < reqStr.length()) {
        size_t remaining = reqStr.length() - totalSent;
        int chunkSize = remaining > (size_t)INT_MAX ? INT_MAX : (int)remaining;
        int sent = SSL_write(ssl, reqStr.c_str() + totalSent, chunkSize);
        if (sent <= 0) {
            int sslError = SSL_get_error(ssl, sent);
            resp.error = "SSL_write failed: ssl_error=" + std::to_string(sslError) + "; errors=" + DrainOpenSSLErrors() + "; WSAGetLastError=" + std::to_string(WSAGetLastError());
            OpenSSLFailureLog(resp.error + "; host=" + host + "; path=" + path + "; body_length=" + std::to_string(body.length()) + "; auth_has_bearer=" + std::string(StartsWith(authToken, "Bearer ") ? "true" : "false"));
            SSL_free(ssl);
            closesocket(sock);
            return resp;
        }
        totalSent += (size_t)sent;
    }
    
    // Read response
    std::string response;
    char buffer[4096];
    bool readFailed = false;
    for (;;) {
        int bytesRead = SSL_read(ssl, buffer, sizeof(buffer));
        if (bytesRead > 0) {
            response.append(buffer, bytesRead);
            continue;
        }

        int sslError = SSL_get_error(ssl, bytesRead);
        if (bytesRead == 0 && sslError == SSL_ERROR_ZERO_RETURN) {
            break;
        }

        if (sslError == SSL_ERROR_WANT_READ || sslError == SSL_ERROR_WANT_WRITE) {
            continue;
        }

        if (sslError == SSL_ERROR_SYSCALL) {
            std::string errors = DrainOpenSSLErrors();
            int wsaError = WSAGetLastError();
            if (!response.empty()) {
                break;
            }
            resp.error = "SSL_read failed: ssl_error=" + std::to_string(sslError) + "; errors=" + errors + "; WSAGetLastError=" + std::to_string(wsaError);
            OpenSSLFailureLog(resp.error + "; host=" + host + "; path=" + path + "; response_length=" + std::to_string(response.length()));
            readFailed = true;
            break;
        }

        resp.error = "SSL_read failed: ssl_error=" + std::to_string(sslError) + "; errors=" + DrainOpenSSLErrors() + "; WSAGetLastError=" + std::to_string(WSAGetLastError());
        OpenSSLFailureLog(resp.error + "; host=" + host + "; path=" + path + "; response_length=" + std::to_string(response.length()));
        readFailed = true;
        break;
    }
    
    if (readFailed) {
        SSL_free(ssl);
        closesocket(sock);
        return resp;
    }
    
    ParseHttpResponse(response, resp);
    if (!resp.success) {
        size_t headerEnd = response.find("\r\n\r\n");
        std::string headers = headerEnd != std::string::npos
            ? response.substr(0, headerEnd)
            : TruncateForLog(response, 512);
        OpenSSLFailureLog("HTTP request failed: status=" + std::to_string(resp.statusCode) +
            "; host=" + host +
            "; path=" + path +
            "; body_length=" + std::to_string(body.length()) +
            "; response_length=" + std::to_string(response.length()) +
            "; headers=" + OneLine(TruncateForLog(headers, 2048)) +
            "; response_body=" + OneLine(TruncateForLog(resp.body, 2048)) +
            "; error=" + (resp.error.empty() ? "none" : resp.error));
    }
    
    SSL_free(ssl);
    closesocket(sock);
    
    return resp;
}
