//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Common Typedefs
//
// CREATED ON  : 04/12/2007 9:46:38
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


#include <string>
#include <vector>
#include <memory>
#include <set>
#include <map>
#include <hash_map>

#include <atlstr.h> //CString

#pragma warning (push)
#pragma warning( disable : 4100)
#include <stlsoft/string/static_string.hpp>
#pragma warning (pop)



namespace FrameworkTypes {
//
// Basic Types
//

    
// signed types
typedef signed __int8                       sint8_t;
typedef signed __int16                      sint16_t;
typedef signed __int32                      sint32_t;
typedef signed __int64                      sint64_t;

// #if defined(_IA64_) || defined(_AMD64_)
// typedef signed __int128                     sint128_t;
// #endif

// unsigned types
typedef unsigned __int8                     uint8_t;
typedef unsigned __int16                    uint16_t;
typedef unsigned __int32                    uint32_t;
typedef unsigned __int64                    uint64_t;

// #if defined(_IA64_) || defined(_AMD64_)
// typedef unsigned __int128                   uint128_t;
// #endif


#ifdef _MFC_VER 
    #define CDefaultString                  CString
    #define CDefaultStringA                 CStringA
    #define CDefaultStringW                 CStringW
#else
    #define CDefaultString                  ATL::CString
    #define CDefaultStringA                 ATL::CStringA
    #define CDefaultStringW                 ATL::CStringW
#endif

// basic_string typedefs for char,wchar_t and TCHAR
typedef std::basic_string<TCHAR>                     stringT;
typedef std::basic_string<char>                      stringA;
typedef std::basic_string<wchar_t>                   stringW;

// Vectors of std::string

typedef std::vector<stringT>			             vecStringT;
typedef std::vector<stringA>			             vecStringA;
typedef std::vector<stringW>			             vecStringW;

typedef std::vector<vecStringT>                      vecvecStringT;

typedef std::pair<stringT,stringT>                   pairStringT;
typedef std::vector<pairStringT>                     vecpairStringT;

typedef std::set<stringT>				             setStringT;
typedef std::set<stringA>				             setStringA;
typedef std::set<stringW>				             setStringW;

// Maps
typedef std::map<stringT,stringT>                    mapStringT2StringT;
typedef std::map<stringW,stringW>                    mapStringW2StringW;
typedef std::map<stringT,vecStringT>	             mapStringT2vecStringT;
typedef std::map<stringT,HANDLE>                     mapStringT2HANDLE;
typedef std::map<stringT,setStringT>                 mapStringT2setStringT;


// Vectors of ATL::CString
typedef std::vector<CDefaultString>			         vecCString;
typedef std::vector<CDefaultStringA>			     vecCStringA;
typedef std::vector<CDefaultStringW>			     vecCStringW;

typedef std::vector<std::pair<CDefaultString,CDefaultString>> vecpairCStrings;

//Vectors
typedef std::vector<HANDLE>				             vecHANDLE;
typedef std::vector<DWORD>				             vecDWORD;
typedef std::vector<HICON>				             vecHICON;
typedef std::vector<BYTE>                            vecBYTE;

// Sets
typedef std::set<DWORD>					             setDWORD;
typedef std::set<HANDLE>				             setHANDLE;

typedef std::set<CDefaultString>				     setCString;
typedef std::set<CDefaultStringA>				     setCStringA;
typedef std::set<CDefaultStringW>				     setCStringW;

// Maps
typedef std::map<HANDLE,CDefaultString>              mapHANDLE2CString;
typedef std::map<CDefaultString,HANDLE>              mapCString2HANDLE;
typedef std::map<CDefaultString,setCString>	         mapCString2setCString;
typedef std::map<CDefaultString,CDefaultString>      mapCString2CString;
typedef std::map<CDefaultString,vecCString>	         mapCString2vecCString;

// MultiMaps
typedef std::multimap<HANDLE,LPVOID>				 mmapHANDLE2LPVOID;

//
// Template typedef of CFixedStringT
// 
// Usage: CStringStack < numero de chars a alocar > Nome_Variavel;
//        CStringStack <2048> MyString;
//          
template <int n_tChars>
struct  CStringStack
{
    typedef    CFixedStringT<CDefaultString,n_tChars>   type;
};



//
// typedef for stlsoft::basic_static_string for TCHAR and 64 chars
//    

template <size_t _TSize = 64>
struct stringT_stack
{
    static const size_t         buffer_size           = _TSize;

    typedef     typename stlsoft::basic_static_string<TCHAR, _TSize>        type; 
};

template <size_t _TSize = 64>
struct stringA_stack
{
    static const size_t         buffer_size           = _TSize;

    typedef     typename stlsoft::basic_static_string<char, _TSize>        type; 
};

template <size_t _TSize = 64>
struct stringW_stack
{
    static const size_t         buffer_size           = _TSize;

    typedef     typename stlsoft::basic_static_string<wchar_t, _TSize>        type; 
};

};// End Namespace


/*
//
// Template typedef of hash_map to simply it's usage with CString class as Key
// 
// Usage: hash_map_cstring< CString / CStringW / CStringA, VALUE>::Type     Nome_Variavel;
//          
template <typename _Key, typename _Value>
struct hash_map_cstring
{
};

template <typename _Value>
struct hash_map_cstring<CDefaultStringW,_Value>
{    
    struct stringless: public std::binary_function<wchar_t*, wchar_t*, bool>
    {	// functor for operator<
        bool operator()(const wchar_t*& _Left, const wchar_t*& _Right) const
        {	// apply operator< to operands
            return StrCmp(_Left,_Right) < 0? true: false;
        }
    };

    typedef     typename stdext::hash_map<CDefaultStringW,_Value, ::stdext::hash_compare<const wchar_t *>,stringless >    type; 
};

template <typename _Value>
struct hash_map_cstring<CDefaultStringA, _Value>
{
    typedef     typename stdext::hash_map<CDefaultStringA,_Value, ::stdext::hash_compare<const char *> >        type; 
};
*/
