//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Data Conversion Helpers
//
// CREATED ON  : 03/09/2007 11:51:50
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <oledb.h>
        <atltime.h>
        <float.h>
        <math.h>
    <ATLComTime.h>
    <stlsoft/util/printf_traits.hpp>
*/
#include <oledb.h>
#include <atltime.h>
#include <float.h>
#include <math.h>
#include <ATLComTime.h>

#include <stlsoft/util/printf_traits.hpp>
//TraceLog Message Definition
#include "DataConversion.hpp.tmh"

//TODO: Refacture this
//#include "stlsoft-1.9.1/include/stlsoft/stlsoft.h"
//#include "stlsoft-1.9.1/include/winstl/winstl.h"
//#include "stlsoft-1.9.1/include/winstl/conversion/int_to_string.hpp"


namespace FrameworkUtils { namespace ConversionShims {



class CConverter
{
public:
    static const TCHAR Standard_DateTime_Format[];
    static const TCHAR Standard_Date_Format[];
    static const TCHAR Standard_Date_Hiffen_Format[];
    static const TCHAR Portuguese_Date_Format[];
    static const TCHAR Standard_Time_Format[];
    static const TCHAR Locale_DateTime_Format[];
    static const TCHAR Long_Locale_DateTime_Format[];
    static const TCHAR Locale_Time_Format[];
    static const TCHAR Locale_Date_Format[];
    static const TCHAR NoSpecialChars_Standard_DateTime_Format[];

    //
    // Note: If DBTIMESTAMP is not known to CTime, #include <oledb.h> or #include <atldbcli.h> before #include <atltime.h>
    //

    static inline CString ToString(const DBTIMESTAMP& dbtime,const TCHAR pch_formater[]=Standard_DateTime_Format)
    {
        COleDateTime cTime(dbtime);

        return cTime.Format(pch_formater);
    }

    static inline CString ToString(BYTE bt)
    {
        CString retVal;

        retVal.Format(_T("%d"),bt);
        return retVal;
    }

    static inline CString ToString(INT64 n64)
    {
        CString retVal;

        retVal.Format(_T("%I64d"),n64);
        return retVal;
    }

    static inline CString ToString(LONG l)
    {
        CString retVal;

        retVal.Format(_T("%d"),l);
        return retVal;
    }
    static inline CString ToString(INT n)
    {
        CString retVal;

        retVal.Format(_T("%d"),n);
        return retVal;
    }

    static inline CString ToString(unsigned int un)
    {
        CString retVal;

        retVal.Format(_T("%u"),un);
        return retVal;
    }

    static inline CString ToString(unsigned long ul)
    {
        CString retVal;

        retVal.Format(_T("%u"),ul);
        return retVal;
    }

    // Allow for Generic Programming
    static inline CString ToString(const CString& str)
    {        
        return str;
    }

#ifdef UNICODE
    static inline CString ToString(const CStringA& str)
    {
        CString retVal(str);

        return retVal;
    }
#else
    static inline CString ToString(const CStringW& str)
    {
        CString retVal(str);

        return retVal;
    }
#endif

    // TODO: Implement other string representations char*, wchar_t*, BSTR ....
public:
    template <typename _TStr>
    static inline bool FromString(const _TStr& str, sint64_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str, uint64_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str,long& retVal)
    {        
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static bool FromString(const _TStr& str, sint32_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline unsigned int FromString(const _TStr& str,uint32_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str, sint16_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str, uint16_t& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str, unsigned long& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }

    template <typename _TStr>
    static inline bool FromString(const _TStr& str, double& retVal)
    {
            //USING_STRING_ACCESS_SHIMS

            return FromString(c_str_ptr(str),retVal);
    }


private:
    //////////////////////////////////////////////////////////////////////////
    //
        // UNICODE
    static inline bool FromString(const wchar_t* str, sint64_t& retVal)
    {
            
            return swscanf_s(str,stlsoft::printf_traits<sint64_t>::format_w(),&retVal)==0?false:true;
    }

    static inline bool FromString(const wchar_t* str, uint64_t& retVal)
    {
            return swscanf_s(str,stlsoft::printf_traits<uint64_t>::format_w(),&retVal)==0?false:true;
    }
    
    static inline bool FromString(const wchar_t* str,long& retVal)
    {        
            return swscanf_s(str,stlsoft::printf_traits<long>::format_w(),&retVal)==0?false:true;         
        }

        static inline bool FromString(const wchar_t* str, unsigned long& retVal)
        {
            return swscanf_s(str,stlsoft::printf_traits<unsigned long>::format_w(),&retVal)==0?false:true;
    }

    static bool FromString(const wchar_t* str, sint32_t& retVal)
    {
            return swscanf_s(str,stlsoft::printf_traits<sint32_t>::format_w(),&retVal)==0?false:true;        
    }

    static inline unsigned int FromString(const wchar_t* str,uint32_t& retVal)
    {
            return swscanf_s(str,stlsoft::printf_traits<uint32_t>::format_w(),&retVal)==0?false:true;
    }

    static inline bool FromString(const wchar_t* str, sint16_t& retVal)
    {
            sint32_t tmpVal(0);

            bool    bRetVal = swscanf_s(str,stlsoft::printf_traits<sint16_t>::format_w(),&tmpVal)==0?false:true;

            retVal = (sint16_t) tmpVal;
            return bRetVal;
    }

    static inline bool FromString(const wchar_t* str, uint16_t& retVal)
    {
            uint32_t tmpVal(0);

            bool    bRetVal = swscanf_s(str,stlsoft::printf_traits<uint16_t>::format_w(),&tmpVal)==0?false:true;

            retVal = (uint16_t) tmpVal;
            return bRetVal;
    }

    //////////////////////////////////////////////////////////////////////////
    //
        // ANSI
    static inline bool FromString(const char* str, sint64_t& retVal)
    {

            return sscanf_s(str,stlsoft::printf_traits<sint64_t>::format_a(),&retVal)==0?false:true;
    }

    static inline bool FromString(const char* str, uint64_t& retVal)
    {
            return sscanf_s(str,stlsoft::printf_traits<uint64_t>::format_a(),&retVal)==0?false:true;
    }

    static inline bool FromString(const char* str,long& retVal)
    {        
            return sscanf_s(str,stlsoft::printf_traits<long>::format_a(),&retVal)==0?false:true;         
        }

        static inline bool FromString(const char* str, unsigned long& retVal)
        {
            return sscanf_s(str,stlsoft::printf_traits<unsigned long>::format_a(),&retVal)==0?false:true;
    }

    static bool FromString(const char* str, sint32_t& retVal)
    {
            return sscanf_s(str,stlsoft::printf_traits<sint32_t>::format_a(),&retVal)==0?false:true;        
    }

    static inline unsigned int FromString(const char* str,uint32_t& retVal)
    {
            return sscanf_s(str,stlsoft::printf_traits<uint32_t>::format_a(),&retVal)==0?false:true;
    }

    static inline bool FromString(const char* str, sint16_t& retVal)
    {
            sint32_t tmpVal(0);

            bool bRetVal = sscanf_s(str,stlsoft::printf_traits<sint16_t>::format_a(),&tmpVal)==0?false:true;

            retVal = (sint16_t) tmpVal;
            return bRetVal;
    }

    static inline bool FromString(const char* str, uint16_t& retVal)
    {
            uint32_t tmpVal(0);

            bool bRetVal = sscanf_s(str,stlsoft::printf_traits<uint16_t>::format_a(),&tmpVal)==0?false:true;

            retVal = (uint16_t) tmpVal;
            return bRetVal;
    }




	static inline bool FromString(const CString& str, double& retVal)
	{

        sint32_t    nPosSeparator(-1);
        CString     strInt(str);

        if  ( ( nPosSeparator = str.Find(_T('.')) ) != -1) {
            strInt.Replace(_T("."),_T(''));
        } else {
            if  ( ( nPosSeparator = str.Find(_T(',')) ) != -1) {
                strInt.Replace(_T(','),_T(''));
            }
        }

        sint32_t nTmp;
        if (_stscanf_s(strInt, _T("%d"), &nTmp)==0) return false;

        retVal=nTmp;

        if (nPosSeparator == -1) return true;

        uint32_t nFloatingPoint = str.GetLength()-nPosSeparator-1;

        //unsigned int  control_word_x87 = __control87_2(_PC_64 |_RC_UP , _MCW_RC |MCW_PC, &control_word_x87, 0);
        unsigned int control_word_x87;
        if ( 0 != _controlfp_s (&control_word_x87, _PC_64 |_RC_UP , _MCW_RC |MCW_PC ) ) return false;

        retVal /= pow(double(10.0),double(nFloatingPoint));

        //control_word_x87 = __control87_2( _CW_DEFAULT, 0xfffff, &control_word_x87, 0 );
        _controlfp_s (&control_word_x87, _CW_DEFAULT, 0xFFFFF );
	}


    //////////////////////////////////////////////////////////////////////////

    static inline bool FromHexString(const CString& str, UINT64& retVal)
    {
        return _stscanf_s(str,_T("%I64x"),&retVal)==0?false:true;
    }

    static inline bool FromHexString(const CString& str, UINT32& retVal)
    {
        return _stscanf_s(str,_T("%x"),&retVal)==0?false:true;
    }

};

__declspec(selectany) const TCHAR CConverter::Standard_DateTime_Format[]={_T("%Y/%m/%d  %H:%M:%S")};
__declspec(selectany) const TCHAR CConverter::Standard_Date_Format[]={_T("%Y/%m/%d")};
__declspec(selectany) const TCHAR CConverter::Standard_Date_Hiffen_Format[]={_T("%Y-%m-%d")};
__declspec(selectany) const TCHAR CConverter::Portuguese_Date_Format[]={_T("%d/%m/%Y")};
__declspec(selectany) const TCHAR CConverter::Standard_Time_Format[]={_T("%H:%M:%S")};

__declspec(selectany) const TCHAR CConverter::Locale_DateTime_Format[]={_T("%c")};
__declspec(selectany) const TCHAR CConverter::Long_Locale_DateTime_Format[]={_T("%#c")};
__declspec(selectany) const TCHAR CConverter::Locale_Time_Format[]={_T("%X")};
__declspec(selectany) const TCHAR CConverter::Locale_Date_Format[]={_T("%x")};

__declspec(selectany) const TCHAR CConverter::NoSpecialChars_Standard_DateTime_Format[]={_T("%Y%m%d_%H%M%S")};

class CDBConverter
{
private:
    /*
        DBSTATUS_S_OK	= 0,
        DBSTATUS_E_BADACCESSOR	= 1,
        DBSTATUS_E_CANTCONVERTVALUE	= 2,
        DBSTATUS_S_ISNULL	= 3,
        DBSTATUS_S_TRUNCATED	= 4,
        DBSTATUS_E_SIGNMISMATCH	= 5,
        DBSTATUS_E_DATAOVERFLOW	= 6,
        DBSTATUS_E_CANTCREATE	= 7,
        DBSTATUS_E_UNAVAILABLE	= 8,
        DBSTATUS_E_PERMISSIONDENIED	= 9,
        DBSTATUS_E_INTEGRITYVIOLATION	= 10,
        DBSTATUS_E_SCHEMAVIOLATION	= 11,
        DBSTATUS_E_BADSTATUS	= 12,
        DBSTATUS_S_DEFAULT	= 13
     */
    static inline bool IsDBStatusValid(const DBSTATUS& dbstatus)
    {
        switch (dbstatus)
        {
        case DBSTATUS_S_OK:
            return true;

        default:
            return false;
        }

        return false;

    }

public:
    static inline CString ToString(const DBTIMESTAMP& dbtime,const DBSTATUS& dbstatus,const TCHAR pch_formater[]=CConverter::Standard_DateTime_Format)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }
        
        return CConverter::ToString(dbtime,pch_formater);
    }

    static inline CString ToString(BYTE bt,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(bt);
    }

    static inline CString ToString(INT64 n64,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(n64);
    }

    static inline CString ToString(LONG l,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(l);
    }
    static inline CString ToString(INT n,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(n);
    }

    static inline CString ToString(unsigned int un,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(un);
    }

    static inline CString ToString(unsigned long ul,const DBSTATUS& dbstatus)
    {
        if (IsDBStatusValid(dbstatus)==false) {
            return _T("");
        }

        return CConverter::ToString(ul);
    }
    
};


}}; //END NAMESPACE

