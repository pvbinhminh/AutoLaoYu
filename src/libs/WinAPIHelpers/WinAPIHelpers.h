#pragma once
#include <Windows.h>
#include <string>

class WinAPIHelpers
{
public:

	static HWND FindWindowHandle(const wchar_t* windowName, const wchar_t* windowClass);
	static HWND FindWindowHandleExFromParent(HWND handleParent, HWND handleChildOfParentButParentOfThis, const wchar_t* windowName, const wchar_t* windowClass);
	static HWND FindChildWindowByTextWithProc(HWND hParent, const wchar_t* text, const wchar_t* className);
	static bool SendClickOnControlAtPosition(HWND handle,int x,int y);
	static bool SendTextToEditBox(HWND hEdit, const wchar_t* text);
	static std::wstring GetControlText(HWND handle);
	static bool SendKeysToEdit(HWND hEdit, const wchar_t* text);
};