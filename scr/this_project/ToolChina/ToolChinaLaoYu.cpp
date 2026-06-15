#include <iostream>

#include "ToolChinaLaoYu.h"
#include "../../libs/SimpleHelpers/StringHelpers.h"

ToolChina::ToolChina(const wchar_t* windowName, const wchar_t* windowClass , bool&isinitSuccess) 
{
	mainWindowHandle = WinAPIHelpers::FindWindowHandle(windowName, windowClass);
	if (!mainWindowHandle)
	{
		isinitSuccess = 0;
		return;
	}
	isinitSuccess = 1;
}

bool ToolChina::AddListProxy(const std::vector<std::string>& proxyList)
{
	if (!mainWindowHandle)
	{
		return 0;
	}

	HWND hButtonOpenTabAddProxy = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L">>  添加线路  <<", L"Button");
	if (!hButtonOpenTabAddProxy)
	{
		return 0;
	}

	SendMessage(hButtonOpenTabAddProxy, BM_CLICK, 0, 0);
	Sleep(100);
	HWND tabAddProxyWindowHandle = WinAPIHelpers::FindWindowHandle(L"线路添加 注意线路类型", L"WTWindow");
	HWND hSystemTabControl32 = WinAPIHelpers::FindWindowHandleExFromParent(tabAddProxyWindowHandle, nullptr, L"", L"SysTabControl32");
	HWND hEditBoxAddProxy = WinAPIHelpers::FindWindowHandleExFromParent(hSystemTabControl32, nullptr, nullptr, L"Edit");
	HWND hConFirmAddProxy = WinAPIHelpers::FindChildWindowByTextWithProc(hSystemTabControl32,L"批量导入线路", L"Button");
	if (!tabAddProxyWindowHandle || !hSystemTabControl32 || !hEditBoxAddProxy || !hConFirmAddProxy)
	{
		return 0;
	}

	std::wstring text;
	for (size_t i = 0; i < proxyList.size(); ++i)
	{
		std::wstring wline(proxyList[i].begin(), proxyList[i].end());
		text += wline;
		if (i + 1 < proxyList.size())
			text += L"\r\n";
	}

	WinAPIHelpers::SendTextToEditBox(hEditBoxAddProxy, text.c_str());
	
	Sleep(1000);
	SendMessage(hConFirmAddProxy, BM_CLICK, 0, 0);
	Sleep(1000);
	
	WinAPIHelpers::SendTextToEditBox(hEditBoxAddProxy, L"");
	return 1;
}

bool ToolChina::DeleteAllProxy()
{
	if (!mainWindowHandle)
	{
		return 0;
	}

	HWND hButtonCheckAll = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L"全选", L"Button");
	HWND hButtonDellAll = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L"删除勾选IP", L"Button");
	if (!hButtonCheckAll || !hButtonDellAll)
	{
		return 0;
	}

	SendMessage(hButtonCheckAll, BM_CLICK, 0, 0);
	Sleep(100);
	SendMessage(hButtonDellAll, BM_CLICK, 0, 0);
	Sleep(1000);

	HWND confirmWindowHandle = WinAPIHelpers::FindWindowHandle(L"信息：", L"#32770");
	HWND hYesButton = WinAPIHelpers::FindWindowHandleExFromParent(confirmWindowHandle,nullptr, L"&Yes", L"Button");
	if (!confirmWindowHandle || !hYesButton)
	{
		return 0;
	}

	SendMessage(hYesButton, BM_CLICK, 0, 0);
	Sleep(100);

	confirmWindowHandle = WinAPIHelpers::FindWindowHandle(L"完成", L"#32770");
	HWND hOkButton = WinAPIHelpers::FindWindowHandleExFromParent(confirmWindowHandle, nullptr, L"OK", L"Button");
	if (!confirmWindowHandle || !hOkButton)
	{
		return 0;
	}
	SendMessage(hOkButton, BM_CLICK, 0, 0);
	Sleep(100);

	return 1;
}

bool ToolChina::RefreshProxy()
{
	if (!mainWindowHandle)
	{
		return 0;
	}

	HWND hButtonRefreshAll = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L"验证所有IP", L"Button");
	if (!hButtonRefreshAll)
	{
		return 0;
	}

	SendMessage(hButtonRefreshAll, BM_CLICK, 0, 0);
	return 1;
}

inline int GetIntAfterColon(HWND control)
{
	if (!control) return 0;

	try
	{
		std::wstring wtext = WinAPIHelpers::GetControlText(control);
		size_t pos = wtext.find(L':');
		if (pos == std::wstring::npos) pos = wtext.find(L'：');
		if (pos != std::wstring::npos)
		{
			std::wstring numberPart = wtext.substr(pos + 1);
			numberPart.erase(0, numberPart.find_first_not_of(L" \t\r\n"));
			numberPart.erase(numberPart.find_last_not_of(L" \t\r\n") + 1);
			return std::stoi(numberPart);
		}
	}
	catch (...) {}

	return 0;
}

bool ToolChina::GetNumBerAndDeleteErrProxy(int& out)
{
	if (!mainWindowHandle) return false;

	auto hCheck = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L"选中不可用", L"Button");
	auto hDel = WinAPIHelpers::FindChildWindowByTextWithProc(mainWindowHandle, L"删除勾选IP", L"Button");
	if (!hCheck || !hDel) return false;

	SendMessage(hCheck, BM_CLICK, 0, 0);
	Sleep(100);
	SendMessage(hDel, BM_CLICK, 0, 0);
	Sleep(1000);

	auto hConfirm = WinAPIHelpers::FindWindowHandle(L"信息：", L"#32770");
	auto hYes = WinAPIHelpers::FindWindowHandleExFromParent(hConfirm, nullptr, L"&Yes", L"Button");
	if (!hConfirm || !hYes) return false;

	SendMessage(hYes, BM_CLICK, 0, 0);
	Sleep(100);

	hConfirm = WinAPIHelpers::FindWindowHandle(L"完成", L"#32770");
	auto hOkBtn = WinAPIHelpers::FindWindowHandleExFromParent(hConfirm, nullptr, L"OK", L"Button");
	auto hStatic = WinAPIHelpers::FindWindowHandleExFromParent(hConfirm, nullptr, nullptr, L"Static");
	if (!hOkBtn || !hStatic) return false;

	out = GetIntAfterColon(hStatic);

	SendMessage(hOkBtn, BM_CLICK, 0, 0);

	return true;
}