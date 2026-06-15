#pragma once

class Server
{
public:
	static bool StartNonHttpSocketServer(const int& port);
	static bool StartHttpAPIServer(const int& port);
};