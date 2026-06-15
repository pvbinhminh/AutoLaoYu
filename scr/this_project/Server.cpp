#include <WinSock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")

#include <iostream>
#include <mutex>

#include "ToolChina/ToolChinaLaoYu.h"
#include "Server.h"
#include "../libs/Json/json.hpp"
#include "../libs/SimpleHelpers/StringHelpers.h"

bool isToolChinaSuccess = 0;
static ToolChina toolChinaController(L"", L"WTWindow", isToolChinaSuccess);
static std::mutex g_toolMutex;

nlohmann::json HandleAddListProxy(const nlohmann::json& param) {
    std::lock_guard<std::mutex> lock(g_toolMutex);

    if (!param.is_array()) {
        return { {"code", 0}, {"msg", "param must be array"} };
    }

    for (const auto& item : param) {
        if (!item.is_string()) {
            return { {"code", 0}, {"msg", "all items in param must be strings"} };
        }
    }

    std::vector<std::string> proxies;
    try {
        proxies = param.get<std::vector<std::string>>();
    }
    catch (const std::exception& e) {
        return { {"code", 0}, {"msg", std::string("Invalid proxy list: ") + e.what()} };
    }

    if (!isToolChinaSuccess) {
        return { {"code", 0}, {"msg", "ToolChina not initialized"} };
    }

    bool ok = toolChinaController.AddListProxy(proxies);
    return { {"code", ok ? 1 : 0}, {"msg", ok ? "Added successfully" : "Addition failed"} };
}

nlohmann::json HandleDeleteAllProxy(const nlohmann::json& param) {
    std::lock_guard<std::mutex> lock(g_toolMutex);
    bool ok = toolChinaController.DeleteAllProxy();
    return { {"code", ok ? 1 : 0}, {"msg", ok ? "Deleted successfully" : "Deletion failed"} };
}

nlohmann::json HandleDeleteErrProxyCount(const nlohmann::json& param) {
    std::lock_guard<std::mutex> lock(g_toolMutex);
    int number=0;
    bool ok = toolChinaController.GetNumBerAndDeleteErrProxy(number);
    return { {"code", ok ? 1 : 0}, {"msg", ok ? "Has "+std::to_string(number)+" err proxy" : "Check failed"}};
}

nlohmann::json HandleRefreshProxy(const nlohmann::json& param) {
    std::lock_guard<std::mutex> lock(g_toolMutex);
    bool ok = toolChinaController.RefreshProxy();
    return { {"code", ok ? 1 : 0}, {"msg", ok ? "Refresh successfully" : "Refresh failed"} };
}

nlohmann::json ProcessRequest(const std::string& data) {
    nlohmann::json jsonReq;
    nlohmann::json jsonRes;

    try {
        jsonReq = nlohmann::json::parse(data);
    }
    catch (const std::exception& e) {
        return { {"code", 0}, {"msg", std::string("Invalid JSON: ") + e.what()} };
    }

    if (!jsonReq.contains("route")) {
        return { {"code", 0}, {"msg", "Missing 'route'"} };
    }

    std::string route = jsonReq["route"].get<std::string>();

    if (route == "api/add_list_proxy") {
        jsonRes = HandleAddListProxy(jsonReq["param"]);
    }
    else if (route == "api/delete_all_proxy") {
        jsonRes = HandleDeleteAllProxy(jsonReq["param"]);
    }
    else if (route == "api/delete_err_proxy_count")
    {
        jsonRes = HandleDeleteErrProxyCount(jsonReq["param"]);
    }
    else if (route == "api/refresh_proxy")
    {
        jsonRes = HandleRefreshProxy(jsonReq["param"]);
    }
    else {
        jsonRes = { {"code", 0}, {"msg", "Unknown route"} };
    }

    return jsonRes;
}


//req:{route:"api/abc",param:abc}
//res:{code:1||0(thành công hoặc thất bại) , msg:"abc"}

//test python test.py hoặc bất kỳ ngôn ngữ nào hỗ trợ socket tcp
//nếu muốn test nhanh dùng cmd :
//echo {^"route^":^"api/add_list_proxy^",^"param^":[^"ip:port:user:pass^",^"ip:port:user:pass^"]} | nc 127.0.0.1 8888
//echo {^"route^":^"api/delete_all_proxy^",^"param^":""} | nc 127.0.0.1 8888
//echo {^"route^":^"api/delete_err_proxy_count^",^"param^":""} | nc 127.0.0.1 8888
//echo {^"route^":^"api/refresh_proxy^",^"param^":""} | nc 127.0.0.1 8888

bool Server::StartNonHttpSocketServer(const int&port) {
    if (!isToolChinaSuccess)
    {
        MessageBox(GetConsoleWindow(), L"Lỗi khởi tạo! (Không tìm thấy cửa sổ)", L"Lỗi", MB_ICONWARNING);
        return false;
    }

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return false;
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) return false;
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        closesocket(serverSocket);
        WSACleanup();
        return false;
    }

    listen(serverSocket, SOMAXCONN);


    while (true) {
        sockaddr_in clientAddr{};
        int clientSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientSize);

        char buffer[4096];
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived > 0) {
            std::string data(buffer, bytesReceived);
            nlohmann::json res = ProcessRequest(data);
            std::string response = res.dump();
            send(clientSocket, response.c_str(), (int)response.size(), 0);
        }
        closesocket(clientSocket);
    }
    closesocket(serverSocket);
    WSACleanup();
    return true;
}

//test bằng bất kỳ ngôn ngữ nào hỗ trợ request http
//nếu muốn test nhanh dùng cmd :
//curl http://127.0.0.1:9999/api/delete_all_proxy
//# 1. GET /api/delete_all_proxy
//curl -X GET "http://localhost:9999/api/delete_all_proxy"
//
//# 2. POST /api/add_list_proxy
//curl -X POST http://127.0.0.1:9999/api/add_list_proxy -H "Content-Type: application/json" -d "[\"ip:port:user:pass\",\"ip:port:user:pass\"]"
//
//# 3. DELETE /api/delete_err_proxy_count
//curl -X DELETE "http://localhost:9999/api/delete_err_proxy_count"
//
//# 4. GET /api/refresh_proxy
//curl -X GET "http://localhost:9999/api/refresh_proxy"

bool Server::StartHttpAPIServer(const int& port) {
    if (!isToolChinaSuccess) {
        MessageBox(GetConsoleWindow(), L"Lỗi khởi tạo! (Không tìm thấy cửa sổ)", L"Lỗi", MB_ICONWARNING);
        return false;
    }

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return false;

    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) return false;

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        closesocket(listenSocket);
        WSACleanup();
        return false;
    }

    listen(listenSocket, SOMAXCONN);


    while (true) {
        sockaddr_in clientAddr{};
        int clientAddrSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);
        if (clientSocket == INVALID_SOCKET) continue;

        char buffer[8192];
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::string request(buffer);
            std::string method, path;
            size_t methodEnd = request.find(' ');
            method = request.substr(0, methodEnd);
            size_t pathEnd = request.find(' ', methodEnd + 1);
            path = request.substr(methodEnd + 1, pathEnd - methodEnd - 1);
            std::string body;
            size_t headerEnd = request.find("\r\n\r\n");
            if (headerEnd != std::string::npos)
                body = request.substr(headerEnd + 4);

            nlohmann::json res;

            try {
                if (method == "GET" && path == "/api/delete_all_proxy") {
                    res = HandleDeleteAllProxy({});
                }
                else if (method == "POST" && path == "/api/add_list_proxy") {
                    nlohmann::json param = nlohmann::json::parse(body);
                    res = HandleAddListProxy(param);
                }
                else if (method == "DELETE" && path == "/api/delete_err_proxy_count") {
                    res = HandleDeleteErrProxyCount({});
                }
                else if (method == "GET" && path == "/api/refresh_proxy") {
                    res = HandleRefreshProxy({});
                }
                else {
                    res = { {"code", 0}, {"msg", "Unknown API"} };
                }
            }
            catch (const std::exception& e) {
                res = { {"code", 0}, {"msg", std::string("Error: ") + e.what()} };
            }
            std::string jsonStr = res.dump();
            std::string httpResponse =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n"
                "Content-Length: " + std::to_string(jsonStr.size()) + "\r\n"
                "Connection: close\r\n\r\n" +
                jsonStr;

            send(clientSocket, httpResponse.c_str(), (int)httpResponse.size(), 0);
        }
        closesocket(clientSocket);
    }

    closesocket(listenSocket);
    WSACleanup();
    return true;
}
