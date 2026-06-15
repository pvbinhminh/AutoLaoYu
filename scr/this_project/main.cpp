#include <iostream>
#include <windows.h>
#include <thread>

#include "Server.h"

int main()
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	

    std::thread t1([] {
        try {
            Server::StartNonHttpSocketServer(8888);
        }
        catch (const std::exception& e) {
            std::cerr << "[Thread Crash] " << e.what() << "\n";
        }
        catch (...) {
            std::cerr << "[Thread Crash] Unknown exception\n";
        }
    });

    std::thread t2([] {
        try {
            Server::StartHttpAPIServer(9999);
        }
        catch (const std::exception& e) {
            std::cerr << "[Thread Crash] " << e.what() << "\n";
        }
        catch (...) {
            std::cerr << "[Thread Crash] Unknown exception\n";
        }
    });
    std::cout << "[HTTP] Running at http://localhost:" << 9999 << "\n";
    std::cout << "[TCP] Listening on " << 8888 << "\n";

    t1.join();
    t2.join();

	return 0;
}