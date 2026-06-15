
#include "WinAPIHelpers.h"

HWND WinAPIHelpers::FindWindowHandle(const wchar_t* windowName, const wchar_t* windowClass)
{
    return FindWindow(windowClass,windowName);
}

HWND WinAPIHelpers::FindWindowHandleExFromParent(HWND handleParent, HWND handleChildOfParentButParentOfThis,const wchar_t* windowName, const wchar_t* windowClass)
{
    return FindWindowEx(handleParent, handleChildOfParentButParentOfThis, windowClass ,windowName);
}

bool WinAPIHelpers::SendClickOnControlAtPosition(HWND handle, int x, int y)
{
    if (!handle) return 0;
    LPARAM coords = MAKELPARAM(x, y);
    SendMessage(handle, WM_LBUTTONDOWN, MK_LBUTTON, coords);
    SendMessage(handle, WM_LBUTTONUP, 0, coords);
    return 1;
}

bool WinAPIHelpers::SendTextToEditBox(HWND hEdit, const wchar_t* text)
{
    if (!hEdit) return 0;
    SendMessageW(hEdit, WM_SETTEXT, 0, (LPARAM)text);
    return 1;
}

std::wstring WinAPIHelpers::GetControlText(HWND handle)
{
    int length = GetWindowTextLengthW(handle);
    std::wstring text(length, L'\0');
    GetWindowTextW(handle, &text[0], length + 1);
    return text;
}

bool WinAPIHelpers::SendKeysToEdit(HWND hEdit, const wchar_t* text) {
    if (!hEdit) return 0;
    DWORD targetThread = GetWindowThreadProcessId(hEdit, NULL);
    DWORD currentThread = GetCurrentThreadId();
    AttachThreadInput(currentThread, targetThread, TRUE);
    SetFocus(hEdit);
    AttachThreadInput(currentThread, targetThread, FALSE);

    for (const wchar_t* p = text; *p; ++p) {
        SHORT vk = VkKeyScanW(*p);
        INPUT ip[2] = {};
        ip[0].type = INPUT_KEYBOARD;
        ip[0].ki.wVk = vk;
        ip[1].type = INPUT_KEYBOARD;
        ip[1].ki.wVk = vk;
        ip[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, ip, sizeof(INPUT));
    }
    return 1;
}


struct FindChildData
{
    std::wstring targetCaption;
    std::wstring targetClass;
    HWND* foundHandle;
};

static BOOL CALLBACK EnumChildProc(HWND hwnd, LPARAM lParam)
{
    FindChildData* data = reinterpret_cast<FindChildData*>(lParam);
    if (!data) return TRUE;

    wchar_t text[256] = { 0 };
    GetWindowTextW(hwnd, text, _countof(text));

    wchar_t className[256] = { 0 };
    GetClassNameW(hwnd, className, _countof(className));

    bool captionMatch = data->targetCaption.empty() || (wcscmp(text, data->targetCaption.c_str()) == 0);
    bool classMatch = data->targetClass.empty() || (wcscmp(className, data->targetClass.c_str()) == 0);

    if (captionMatch && classMatch)
    {
        *(data->foundHandle) = hwnd;
        return FALSE;
    }
    return TRUE; 
}

HWND WinAPIHelpers::FindChildWindowByTextWithProc(HWND hParent, const wchar_t* text, const wchar_t* className)
{
    HWND hFound = NULL;
    FindChildData data;
    data.targetCaption = text ? text : L"";
    data.targetClass = className ? className : L"";
    data.foundHandle = &hFound;

    EnumChildWindows(hParent, EnumChildProc, reinterpret_cast<LPARAM>(&data));

    return hFound;
}
