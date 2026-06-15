#pragma once
#include <vector>
#include <string>

#include "../../libs/WinAPIHelpers/WinAPIHelpers.h"

class ToolChina
{
private:
	HWND mainWindowHandle;
public:
	ToolChina(const wchar_t* windowName, const wchar_t* windowClass , bool&isinitSuccess);
	bool AddListProxy(const std::vector<std::string>&proxyList);
	bool DeleteAllProxy();
	bool RefreshProxy();
	bool GetNumBerAndDeleteErrProxy(int& out);
};