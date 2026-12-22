// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently,
// but are changed infrequently

#pragma once

#ifndef _SECURE_ATL
#define _SECURE_ATL 1
#endif

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers
#endif

// Modify the following defines if you have to target a platform prior to the ones specified below.
// Refer to MSDN for the latest info on corresponding values for different platforms.
#ifndef WINVER				// Allow use of features specific to Windows XP or later.
#define WINVER 0x0501		// Change this to the appropriate value to target other versions of Windows.
#endif

#ifndef _WIN32_WINNT		// Allow use of features specific to Windows XP or later.                   
#define _WIN32_WINNT 0x0501	// Change this to the appropriate value to target other versions of Windows.
#endif						

#ifndef _WIN32_WINDOWS		// Allow use of features specific to Windows 98 or later.
#define _WIN32_WINDOWS 0x0410 // Change this to the appropriate value to target Windows Me or later.
#endif

#ifndef _WIN32_IE			// Allow use of features specific to IE 6.0 or later.
#define _WIN32_IE 0x0600	// Change this to the appropriate value to target other versions of IE.
#endif

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// some CString constructors will be explicit

// turns off MFC's hiding of some common and often safely ignored warning messages
#define _AFX_ALL_WARNINGS


#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT



#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_IA64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='ia64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif


using namespace std;

////////////////////////////////////////////////////////////////////////////////
// Includes
////////////////////////////////////////////////////////////////////////////////
#include ".\Shared\Source\RegistryEnumerator.h"
#include ".\Framework\Source\ConstFramework.h"
#include ".\Framework\Source\atlextensions.h"		// Para a Encriptação
#include ".\Framework\Source\RegistryMapper.h"		// Para a Encriptação
#include "Resource.h"

#include ".\Shared\Source\OXToolTip\OXToolTipCtrl.h"		// para tooltips

////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
#define		TITLEBANNER										_T("DMP Alcatel SSP S12 Config")
#define		CAPTIONBANNER									_T("Configuration of the Alcatel SSP S12 Service")


// Configuração do Config
#define HKEY_MY_CURRENT_USER								HKEY_CURRENT_USER
#define REGISTRY_LOCAL_CONFIG								_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12")


// Configuração do Serviço
#define HKEY_LOCATION_MACHINE								HKEY_LOCAL_MACHINE
// General
#define HKEY_LOCATION_STR_CACHE								_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\General\\Cache")
#define HKEY_LOCATION_STR_GLOBALFILEIDMANAGER				_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\General\\GlobalFileIDManager")
#define HKEY_LOCATION_STR_NUMBERINGPLAN						_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\General\\NumberingPlan")
// Log
#define HKEY_LOCATION_STR_LOG_SERVICE						_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\Log\\Service")


#define MAXTYPEINSTANCES									2
// A=Detailed_Billing
#define HKEY_STR_CENTRAL_TYPE_A								_T("Detailed_Billing")
#define INDEX_A												0
#define HKEY_LOCATION_STR_A									_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\Detailed_Billing\\")
#define HKEY_LOCATION_SUBPAGE_A_BD							_T("BD")
#define HKEY_LOCATION_SUBPAGE_A_FILES						_T("Files")

// B=Toll_Ticketing
#define HKEY_STR_CENTRAL_TYPE_B								_T("Toll_Ticketing")
#define INDEX_B												1
#define HKEY_LOCATION_STR_B									_T("SOFTWARE\\TO-BE\\DMPAlcatelSSPS12\\Toll_Ticketing\\")
#define HKEY_LOCATION_SUBPAGE_B_BD							_T("BD")
#define HKEY_LOCATION_SUBPAGE_B_FILES						_T("Files")





#define BASE_REGISTRY_KEY									_T("SOFTWARE\\To-Be\\DMPAlcatelSSPS12")
extern const __declspec(selectany) TCHAR szRegKey[]       = {BASE_REGISTRY_KEY};
typedef ServiceFramework::TRegistryConfigurator<szRegKey>   RegistryConfig; 



#define	PARAMETER_SEPARATOR_NEW_PATH		_T("-")
#define	PARAMETER_SEPARATOR					_T(";")




//////////////////////////////////////////////////////////////////////////
// Enums
////////////////////////////////////////////////////////////////////////////////

// Language
enum	LANGUAGES
{
	Default,								// 0
	Portuguese,								// 1
	English									// 2
};


//
enum EGlobalProcessador {
	eGlobal = 0,							// Numero threads especificado deve ser global
	eProcessador = 1						// Numero threads especificado deve ser por processador
};


//
enum EBDErrorType {
	eBDErrorType_OrigemDir = 0,				// Apenas renomear o ficheiro na directoria de origem
	eBDErrorType_ErrorDir = 1				// Armazenar na directoria de erro
};


// GlobalFileIDManager Supported
enum EGlobalFileIDManagerType {
	eGlobalFileIDManagerLocal = 0,			// Local
	eGlobalFileIDManagerTypeInstance = 1,	// Instance Type
	eGlobalFileIDManagerGlobal = 2			// Global
};




/*
////////////////////////////////////////////////////////////////////////////////
// CacheFlag Levels
////////////////////////////////////////////////////////////////////////////////
static TCHAR* pchCacheFlagsDesc[] = 
{
_T("Desligada"),						//this is 0
_T("Classificação de Telefone ON"),		//this is 1
_T("Tipo de dia ON"),					//this is 2
_T("Ambas ON")							//this is 3
};
#define NUM_CACHEFLAGS    4
*/


////////////////////////////////////////////////////////////////////////////////
// RenewCacheSCHEDULE Levels
////////////////////////////////////////////////////////////////////////////////
static TCHAR* pchRenewCacheSCHEDULEDesc[] = 
{
	_T("10 min"),						//this is 0		-		Milisegundos=10*60*1000=600000
	_T("30 min"),						//this is 1		-		Milisegundos=30*60*1000=1800000
	_T("1 hora"),						//this is 2		-		Milisegundos=60*60*1000=3600000
	_T("2 horas"),						//this is 3		-		Milisegundos=2*60*60*1000=7200000
	_T("5 horas"),						//this is 4		-		Milisegundos=5*60*60*1000=18000000
	_T("6 horas"),						//this is 5		-		Milisegundos=6*60*60*1000=21600000
	_T("8 horas"),						//this is 6		-		Milisegundos=8*60*60*1000=28800000
	_T("12 horas"),						//this is 7		-		Milisegundos=12*60*60*1000=43200000
	_T("24 horas"),						//this is 8		-		Milisegundos=24*60*60*1000=86400000
	_T("48 horas")						//this is 9		-		Milisegundos=48*60*60*1000=172800000
};
#define NUM_RENEWCACHESCHEDULE    10

