#pragma once

#include "implicit_link.h"

extern "C" DWORD WINAPI LoadCrashSystemProtectionA(char *ch_service_name);
extern "C" DWORD WINAPI LoadCrashSystemProtectionW(wchar_t *wh_service_name);
extern "C" void  WINAPI BuildCrashDump(void);

#ifdef UNICODE
    #define LoadCrashSystemProtection LoadCrashSystemProtectionW
#else
    #define LoadCrashSystemProtection LoadCrashSystemProtectionA
#endif