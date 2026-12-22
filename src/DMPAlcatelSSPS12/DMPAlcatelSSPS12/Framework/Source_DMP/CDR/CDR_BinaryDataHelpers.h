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

namespace FrameworkDMP { namespace CDR { namespace Binary { namespace DataHelpers {

    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as Little Endian
    //
    struct LittleEndian
    {
        static inline TCHAR  BuildChar(BYTE n1) 
        {
            static const TCHAR szHexTranslationLookUp[]={_T('0'),_T('1'),_T('2'),_T('3'),_T('4'),_T('5'),_T('6'),_T('7'),_T('8'),_T('9'),_T('a'),_T('b'),_T('c'),_T('d'),_T('e'),_T('f')};

            RUNTIME_ASSERT(n1>=0 && n1<=0xf);

            if (n1<0 || n1>0xf) {
                return ERROR_BUILD_CHAR;
            }

            return szHexTranslationLookUp[n1];
        }

                
        static inline uint16_t BuildNumber(uint8_t n1,uint8_t n2)
        {
            return (((uint16_t)(n1))<<8)|(n2);
        }

        static inline uint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3)
        {
            return (((uint32_t)(n1))<<16)| BuildNumber(n2,n3);
        }

        static inline uint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4)
        {
            return (((uint32_t)(n1))<<24)| BuildNumber(n2,n3,n4);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5)
        {
            return (((uint64_t)(n1))<<32)| BuildNumber(n2,n3,n4,n5);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6)
        {
            return (((uint64_t)(n1))<<40)| BuildNumber(n2,n3,n4,n5,n6);
        }
        
        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7)
        {
            return (((uint64_t)(n1))<<48)| BuildNumber(n2,n3,n4,n5,n6,n7);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8)
        {
            return (((uint64_t)(n1))<<56)| BuildNumber(n2,n3,n4,n5,n6,n7,n8);
        }

        static inline uint8_t BuildNumber(const uint8_t value)
        {
            return value;
        }

        static inline uint16_t BuildNumber(const uint16_t value)
        {
            return value;
        }

        static inline uint32_t BuildNumber(const uint32_t value)
        {
            return  value;
        }

        static inline uint64_t BuildNumber(const uint64_t value)
        {
            return value;
        }
    };

    //////////////////////////////////////////////////////////////////////////
    //
    // Read It as Big Endian
    //
    struct BigEndian 
    {
        static inline TCHAR  BuildChar(BYTE n1) 
        {
            static const TCHAR szHexTranslationLookUp[]={_T('0'),_T('1'),_T('2'),_T('3'),_T('4'),_T('5'),_T('6'),_T('7'),_T('8'),_T('9'),_T('a'),_T('b'),_T('c'),_T('d'),_T('e'),_T('f')};

            RUNTIME_ASSERT(n1>=0 && n1<=0xf);

            if (n1<0 || n1>0xf) {
                return ERROR_BUILD_CHAR;
            }

            return szHexTranslationLookUp[n1];
        }


        static inline uint16_t BuildNumber(uint8_t n1,uint8_t n2)
        {
            return (((uint16_t)(n2))<<8)|(n1);
        }

        static inline uint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3)
        {
            return (((uint32_t)(n3))<<16)| BuildNumber(n1,n2);
        }

        static inline uint32_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4)
        {
            return (((uint32_t)(n4))<<24)| BuildNumber(n1,n2,n3);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5)
        {
            return (((uint64_t)(n5))<<32)| BuildNumber(n1,n2,n3,n4);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6)
        {
            return (((uint64_t)(n6))<<40)| BuildNumber(n1,n2,n3,n4,n5);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7)
        {
            return (((uint64_t)(n7))<<48)| BuildNumber(n1,n2,n3,n4,n5,n6);
        }

        static inline uint64_t BuildNumber(uint8_t n1,uint8_t n2,uint8_t n3,uint8_t n4,uint8_t n5,uint8_t n6,uint8_t n7,uint8_t n8)
        {
            return (((uint64_t)(n8))<<56)| BuildNumber(n1,n2,n3,n4,n5,n6,n7);
        }


        static inline uint8_t BuildNumber(const uint8_t value)
        {
            return value;
        }

        static inline uint16_t BuildNumber(uint16_t value)
        {
            return _byteswap_ushort (value);
        }

        static inline uint32_t BuildNumber(uint32_t value)
        {
            return  _byteswap_ulong (value);
        }

        static inline uint64_t BuildNumber(uint64_t value)
        {
            return _byteswap_uint64 (value);
        }
    };



    
}}}}; //END NAMESPACE
