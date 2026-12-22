//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR BCD Fields Data Helpers
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
*/

#define ERROR_BUILD_CHAR        _T('X')

namespace FrameworkDMP { namespace CDR { namespace BCD { namespace DataHelpers {

    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as String
    //

    template<uint8_t _TMIN_CHAR, uint8_t _TMAX_CHAR>
    struct BCDStringBuilder
    {
        static inline TCHAR  BuildChar(uint8_t n1) 
        {
            static const TCHAR szHexTranslationLookUp[]={_T('0'),_T('1'),_T('2'),_T('3'),_T('4'),_T('5'),_T('6'),_T('7'),_T('8'),_T('9'),_T('a'),_T('b'),_T('c'),_T('d'),_T('e'),_T('f')};

            RUNTIME_ASSERT(n1>=_TMIN_CHAR && n1<=_TMAX_CHAR);

            if (n1 < _TMIN_CHAR || n1 > _TMAX_CHAR) {
                return ERROR_BUILD_CHAR;
            }

            return szHexTranslationLookUp[n1];
        }
      
        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2 ) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            rstr += BuildChar(n1);
            rstr += BuildChar(n2);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2);
            rstr += BuildChar(n3);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2,n3);
            rstr += BuildChar(n4);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4, uint8_t n5) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2,n3,n4);
            rstr += BuildChar(n5);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4, uint8_t n5, uint8_t n6) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2,n3,n4,n5);
            rstr += BuildChar(n6);
        }
    };

    template<uint8_t _TMIN_CHAR, uint8_t _TMAX_CHAR>
    struct BCDReverseStringBuilder
    {
        static inline TCHAR  BuildChar(uint8_t n1) 
        {
            static const TCHAR szHexTranslationLookUp[]={_T('0'),_T('1'),_T('2'),_T('3'),_T('4'),_T('5'),_T('6'),_T('7'),_T('8'),_T('9'),_T('a'),_T('b'),_T('c'),_T('d'),_T('e'),_T('f')};

            RUNTIME_ASSERT(n1>=_TMIN_CHAR && n1<=_TMAX_CHAR);

            if (n1 < _TMIN_CHAR || n1 > _TMAX_CHAR) {
                return ERROR_BUILD_CHAR;
            }

            return szHexTranslationLookUp[n1];
        }
      
        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2 ) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            rstr += BuildChar(n2);
            rstr += BuildChar(n1);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2);
            rstr += BuildChar(n3);
        }

        template<class _TString>    
        static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);
            BuildString(rstr,n1,n2,n4);
            rstr += BuildChar(n3);
        }
// 
//         template<class _TString>    
//         static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4, uint8_t n5) throw()
//         {
//             STATIC_ASSERT_NOT_CLASS(_TString);
//             BuildString(rstr,n1,n2,n3,n4);
//             rstr += BuildChar(n5);
//         }
// 
//         template<class _TString>    
//         static inline void BuildString(_TString& rstr, uint8_t n1,uint8_t n2, uint8_t n3, uint8_t n4, uint8_t n5, uint8_t n6) throw()
//         {
//             STATIC_ASSERT_NOT_CLASS(_TString);
//             BuildString(rstr,n1,n2,n3,n4,n5);
//             rstr += BuildChar(n6);
//         }
    };

    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as Hexadecimal
    //
    struct BCDHexIntegerBuilder
    {

        static inline uint8_t BuildNumber(uint8_t n1)
        {
            RUNTIME_ASSERT(n1 & 0X0F);
            return n1;
        }
    
        static inline uint8_t BuildNumber(uint8_t n1,uint8_t n2)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);
            RUNTIME_ASSERT(n2 <= 0X0F);
            return (uint8_t)(n1<<4)|(n2);
        }

        static inline SHORT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (SHORT)(n1<<8)| BuildNumber(n2,n3);
        }

        static inline USHORT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (USHORT)(n1<<12)|BuildNumber(n2,n3,n4);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT)(n1<<16)|BuildNumber(n2,n3,n4,n5);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT)(n1<<20)|BuildNumber(n2,n3,n4,n5,n6);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT)(n1<<24)|BuildNumber(n2,n3,n4,n5,n6,n7);
        }

        static inline UINT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (UINT)(n1<<28)|BuildNumber(n2,n3,n4,n5,n6,n7,n8);
        }

        //////////////////////////////////////////////////////////////////////////
        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT64)( ((INT64) n1)<<32)|BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT64)(((INT64) n1)<<36)|BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT64)(((INT64) n1)<<40)|BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10,n11);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11,uint8_t n12)
        {
            RUNTIME_ASSERT(n1 <= 0X0F);

            return (INT64)(((INT64) n1)<<44)|BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10,n11,n12);
        }
    };


    


    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as Decimal
    //
    struct BCDDecIntegerBuilder
    {

        static inline uint8_t BuildNumber(uint8_t n1)
        {
//            RUNTIME_ASSERT(n1 <= 0x9);

            return n1;
        }

        static inline uint8_t BuildNumber(uint8_t n1,uint8_t n2)
        {
            RUNTIME_ASSERT(n1 <= 0x9);
            RUNTIME_ASSERT(n2 <= 0x9);

            return (uint8_t)(n1*10) + (n2);
        }

        static inline SHORT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (SHORT)(n1*100) + BuildNumber(n2,n3);
        }

        static inline USHORT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (USHORT)(n1*1000)+ BuildNumber(n2,n3,n4);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT)(n1*10000)+ BuildNumber(n2,n3,n4,n5);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT)(n1*100000)+ BuildNumber(n2,n3,n4,n5,n6);
        }

        static inline INT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT)(n1*1000000)+ BuildNumber(n2,n3,n4,n5,n6,n7);
        }

        static inline UINT BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8)
        {   
            RUNTIME_ASSERT(n1 <= 0x9);

            return (UINT)(n1*10000000)+ BuildNumber(n2,n3,n4,n5,n6,n7,n8);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9)
        {   
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT64)(n1*100000000)+ BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10)
        {
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT64)(n1*1000000000)+ BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11)
        {   
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT64)(n1*10000000000)+ BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10,n11);
        }

        static inline INT64 BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11,uint8_t n12)
        {   
            RUNTIME_ASSERT(n1 <= 0x9);

            return (INT64)(n1*100000000000)+ BuildNumber(n2,n3,n4,n5,n6,n7,n8,n9,n10,n11,n12);
        }    
    };



    //////////////////////////////////////////////////////////////////////////
    //
    // Compose Policies
    //

    struct Dec : public BCDDecIntegerBuilder,
                 public BCDStringBuilder<0,9>
    {};

    struct Hex :public BCDHexIntegerBuilder,
                public BCDStringBuilder<0,0xf>
    {};

    
    struct HexReversedStr:  public BCDHexIntegerBuilder,
                            public BCDReverseStringBuilder<0,0xf>
    {};


    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as Decimal
    //
    template <  const uint8_t   _TReadMask,
                class           _TDataReader = BCDDecIntegerBuilder
    >
    struct MaskReader
    {        

        // Don't implement the BuildNumber for full composition on purpose

        static inline uint8_t  BuildNumber(uint8_t n1)
        {
            return _TDataReader::BuildNumber(n1 & _TReadMask);
        }

        static inline uint8_t  BuildNumber(uint8_t n1,uint8_t n2)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask );
        }

        static inline sint16_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask );
        }

        static inline uint16_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask );
        }

        static inline sint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask);
        }

        static inline sint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask);
        }

        static inline sint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7)
        {
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask);
        }

        static inline uint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8)
        {                           
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask, n8 & _TReadMask);
        }

        static inline sint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9)
        {                
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask, 
                n8 & _TReadMask, n9 & _TReadMask);
        }

        static inline sint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10)
        {                     
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask, 
                n8 & _TReadMask, n9 & _TReadMask, n10 & _TReadMask);
        }

        static inline sint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11)
        {                     
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask, 
                n8 & _TReadMask, n9 & _TReadMask, n10 & _TReadMask, n11 & _TReadMask);
        }
        
        static inline sint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8,uint8_t n9,uint8_t n10,uint8_t n11,uint8_t n12)
        {                     
            return _TDataReader::BuildNumber( n1 & _TReadMask, n2 & _TReadMask, n3 & _TReadMask, n4 & _TReadMask, n5 & _TReadMask, n6 & _TReadMask, n7 & _TReadMask, 
                n8 & _TReadMask, n9 & _TReadMask, n10 & _TReadMask, n11 & _TReadMask, n12 & _TReadMask);
        }
    };
}}}}; //END NAMESPACE
