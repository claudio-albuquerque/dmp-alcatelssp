
#pragma once

#pragma message( "Compiling " __FILE__  " Last modified on " __TIMESTAMP__ )

/*
namespace stdCommonDefs
{
*/

#include <string>
#include <vector>
#include <memory>
#include <set>
#include <map>

#include <atlstr.h> //CString


// basic_string typedefs for char,wchar_t and TCHAR
typedef std::basic_string<TCHAR>             stringT;
typedef std::basic_string<char>              stringA;
typedef std::basic_string<wchar_t>           stringW;

// Vectors of std::string
typedef std::vector<stringT>			     vecStringT;
typedef std::vector<stringA>			     vecStringA;
typedef std::vector<stringW>			     vecStringW;

// Vectors of CString
typedef std::vector<CString>			 vecCString;
typedef std::vector<CStringA>			 vecCStringA;
typedef std::vector<CStringW>			 vecCStringW;

//Vectors
typedef std::vector<int>					 vecINT;
typedef std::vector<HANDLE>				     vecHANDLE;
typedef std::vector<DWORD>				     vecDWORD;
typedef std::vector<HICON>				     vecHICON;

// Sets
typedef std::set<DWORD>					     setDWORD;
typedef std::set<HANDLE>				     setHANDLE;

typedef std::set<CString>				 setCString;
typedef std::set<CStringA>				 setCStringA;
typedef std::set<CStringW>				 setCStringW;

// Maps
typedef std::map<HANDLE,CString>        mapHANDLE2CString;
typedef std::map<CString,HANDLE>        mapCString2HANDLE;
typedef std::map<CString,setCString>	 mapCString2setCString;
typedef std::map<CString,CString>		 mapCString2CString;


//////////////////////////////////////////////////////////////////////////
// Structs
typedef struct _STRUCTCAPKEYVALUE
{
	CString strCaption;
	CString strRegKey;
	CString strRegValue;
} STRUCTCAPKEYVALUE;

// Vectors of STRUCTCAPKEYVALUE
typedef std::vector<STRUCTCAPKEYVALUE>			vecSTRUCTCAPKEYVALUE;


#ifndef interface 
    #define interface struct
#endif


/*
}; //end namespace

using namespace stdCommonDefs;
*/