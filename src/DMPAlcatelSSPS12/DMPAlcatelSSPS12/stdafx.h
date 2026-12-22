                              // stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently,
// but are changed infrequently

#pragma once

#ifndef STRICT
#define STRICT
#endif

#ifndef WINVER				// Allow use of features specific to Windows XP or later.
#define WINVER 0x0501		// Change this to the appropriate value to target other versions of Windows.
#endif

#ifndef _WIN32_WINNT				// Allow use of features specific to Windows XP or later.
#define _WIN32_WINNT 0x0501		// Change this to the appropriate value to target other versions of Windows.
#endif

#ifndef _WIN32_WINDOWS		// Allow use of features specific to Windows 98 or later.
#define _WIN32_WINDOWS 0x0410 // Change this to the appropriate value to target Windows Me or later.
#endif

#ifndef _WIN32_IE			// Allow use of features specific to IE 6.0 or later.
#define _WIN32_IE 0x0600	// Change this to the appropriate value to target other versions of IE.
#endif

#define _ATL_FREE_THREADED
#define _ATL_NO_AUTOMATIC_NAMESPACE

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// some CString constructors will be explicit


#define USE_WINHOARD
#include "./FrameWork/Hoard/implicit_link.h"

//////////////////////////////////////////////////////////////////////////
//
//TraceLog Definitions
//
//////////////////////////////////////////////////////////////////////////

#include "./Framework/FrameworkWPPConfig.h"

#define WPP_CONTROL_GUIDS   WPP_FRAMEWORK_CONTROL_GUIDS((7485D96E,233E,42d0,AB79,6F64E7DCDCBF))

#include "./Framework/FrameworkWPPImpl.h"

//////////////////////////////////////////////////////////////////////////
//
//Standard Includes
//
//////////////////////////////////////////////////////////////////////////
#include <atlbase.h>
#include <atlcom.h>
#include <atlwin.h>
#include <atltypes.h>
#include <atlctl.h>
#include <atlhost.h>
//#include <strsafe.h>
//Use instrumentalized version
#include "./FrameWork/Source_ATLMFC/atldbcli8.hpp"


using namespace ATL;


//Do not permit that STLSoft Lib to include the <afx.h> file
#define STLSOFT_INCL_H_AFX
#pragma message ("---> WARNING: Defining STLSOFT_INCL_H_AFX to avoid inclusion of the file afx.h by STLSoft Library")    



//////////////////////////////////////////////////////////////////////////
//
//  Framework Begins
//
//////////////////////////////////////////////////////////////////////////
//#define PRINT_FILE_DETAILS_ON_COMPILATION


#define BASE_REGISTRY_KEY                                       _T("SOFTWARE\\To-Be\\DMPAlcatelSSPS12")

#define REGISTRY_LOCAL_LOGSERVICE	                            BASE_REGISTRY_KEY _T("\\Log\\Service")

#define REGISTRY_GENERAL_CACHE                                  BASE_REGISTRY_KEY _T("\\General\\Cache")

#define REGISTRY_GENERAL_NUMBERINGPLAN                          BASE_REGISTRY_KEY _T("\\General\\NumberingPlan")

//#define FILE_LOG_PREFIX				                            _T("NortelAMAMD")

extern const __declspec(selectany) TCHAR szRegKey[]				=   {BASE_REGISTRY_KEY};			
extern const __declspec(selectany) TCHAR szInstanceName[]		=   {_T("DMPAlcatelSSPS12Instance")};					
extern const __declspec(selectany) TCHAR szServiceName[]		=   {_T("DMPAlcatelSSPS12")};
extern const __declspec(selectany) TCHAR szServiceDescription[]	=   {_T("Servico de Descodificacao para a central Alcatel SSP S12")};						
extern const __declspec(selectany) TCHAR szModuleName[]			=   {_T("DMPAlcatelSSPS12")};

//Definicões relacionadas com as instâncias
//extern const __declspec(selectany) TCHAR szServiceDMP[]	        =   {_T("DMPAlcatelSSPS12")};
extern const __declspec(selectany) TCHAR szInstanceType_T1[]	=   {_T("Detailed_Billing")};
extern const __declspec(selectany) TCHAR szInstanceType_T2[]	=   {_T("Toll_Ticketing")};

extern const __declspec(selectany) TCHAR szRegScheduleKey[]		=   {_T("SCHEDULE")};




/*
Building a standard DMP so include:
    - All DMP Related Service Related Creation Classes
    - FrameworkUtils OleDB, ConversionShims and OleDBFastRowset
    - Thread Pools
    - Memory Pools
    - Loki
    - All DMP Caches (NumberingPlan, Date and PhoneInfo)
*/
#define     DMP_SERVICE
#define     FRAMEWORKDMP_SINGLETON_CACHE_ALL
#define     FRAMEWORKDMP_IDMANAGER_GLOBALFILEID
#define     FRAMEWORKDMP_SINGLETON_CACHE_ALL

#define     FRAMEWORK_REGISTRY_CONFIGURATOR           szRegKey

#include "FrameWork/FrameworkConfig.h"


using namespace FrameworkService;


//////////////////////////////////////////////////////////////////////////
//
// Framework Definitions Ends
//
//////////////////////////////////////////////////////////////////////////



typedef FrameworkUtils::Registry::TRegistryConfigurator<szRegKey>                                       RegistryConfig;



typedef FrameworkPatterns::Singleton::StaticImp<TRunTimeSystemGlobals<szServiceName,szModuleName> >     RunTimeGlobals;




// End Cache Definition
//////////////////////////////////////////////////////////////////////////

#define     TABLE_ALCATEL_SSP_DB                        L"Repository_Alcatel_SSP_DB"
#define     TABLE_ALCATEL_SSP_DBIN                      L"Repository_Alcatel_SSP_DBIN"
#define     TABLE_ALCATEL_SSP_TTK                       L"Repository_Alcatel_SSP_TTK"
