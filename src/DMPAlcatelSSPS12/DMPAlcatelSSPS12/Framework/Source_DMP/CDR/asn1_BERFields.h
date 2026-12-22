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
    "Source_Wrappers/WRPFastFormat.h"

    "Source_DMP/CDR/CDR_GenericPolicies.h"
    "Source_DMP/CDR/CDR_BinaryDataHelpers.h"
    "Source_DMP/CDR/CDR_BinaryFields.h"
    "Source_DMP/CDR/CDR_BCDFields.h"
    "Source_DMP/CDR/CDR2BD_TypeMapHelpers.h"

    <atltime.h>    //CTime
    <math.h>       //pow
*/

//#include "Source_Wrappers/WRPFastFormat.h"

#include "Source_DMP/CDR/CDR_GenericPolicies.h"
#include "Source_DMP/CDR/CDR_BinaryDataHelpers.h"
#include "Source_DMP/CDR/CDR_BinaryFields.h"
#include "Source_DMP/CDR/CDR_BCDFields.h"
#include "Source_DMP/CDR/CDR2BD_TypeMapHelpers.h"

#include <atltime.h>    //CTime
#include <math.h>       //pow

namespace FrameworkDMP { namespace CDR { namespace ASN1 {

    #define ASN1ALIGN __declspec(align(1))

    static const int CDRType      =   FrameworkPatterns::Types::FirstType;
    static const int BDType       =   FrameworkPatterns::Types::SecondType;


    /*
    ASN.1 Formal Description

    NULL

    An element with Data Type "NULL" has no variable part,
    that is, the Tag is used as an indicator and the 
    Length (L) has value 0. 

    */
    class ASNNULL
    {
    private:
    public:
        //DB_BOOL is coded has a DB_SHORT so force alignment of 2 so an extra byte is added
        //typedef __declspec(align(2)) bool                     db_value_type;
        typedef bool                     db_value_type;


        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {
            db = 1;
        }

    };



    /*
    ASN.1 Formal Description

    OCTET STRING (SIZE(1))

    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |                                       | octet 1
    \---------------------------------------/ 
    */
    class OctetString_Sz1
    {
    private:

    public: 

        typedef Binary::UFld_Sz1<>                          value_type;
        typedef Binary::UFld_Sz1<>::db_value_type           db_value_type;

        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {
            RUNTIME_ASSERT(1 == tlv.get_length());

            value_type& cdr = *(reinterpret_cast<value_type*> (tlv.get_pointer_to_data()));

            cdr >> db;
        }

    };

    /*
    ASN.1 Formal Description

    OCTET STRING (SIZE(2))

    |    |    |    |    |    |    |    |    |
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 |
    |    |    |    |    |    |    |    |    |
    /---------------------------------------\
    | MSB                                   |  octet 1
    +---------------------------------------+
    |                                   LSB |  octet 2
    \---------------------------------------/

    Note: OCTET STRING is coded as an unsigned integer.

    Value varies according to operator's definition.

    Value range: H'0 - H'FFFF 

    Value H'0: No tariff class is defined.

    */
    class OctetString_Sz2
    {
    private:
        typedef Binary::UFld_Sz2<FrameworkDMP::CDR::Policy::NoValidation, Binary::DataHelpers::BigEndian>       ValueReader;
    public:
        typedef ValueReader                                value_type;
        typedef ValueReader::db_value_type                 db_value_type;


        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {

            value_type& cdr = *(reinterpret_cast<value_type*> (tlv.get_pointer_to_data()));

            cdr >> db;
        }

    };

    /*

    ASN.1 Formal Description

    OCTET STRING (SIZE(3))

    |    |    |    |    |    |    |    |    |
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 |
    |    |    |    |    |    |    |    |    |
    /---------------------------------------\
    | MSB                                   |  octet 1
    +---------------------------------------+
    |                                       |  octet 2
    +---------------------------------------+
    |                                    LSB|  octet 3
    \---------------------------------------/

    */
    class OctetString_Sz3
    {
    private:
        typedef Binary::Fld_Sz3<FrameworkDMP::CDR::Policy::NoValidation, Binary::DataHelpers::BigEndian>       ValueReader;
        typedef Binary::Fld_Sz3<FrameworkDMP::CDR::Policy::NoValidation, Binary::DataHelpers::LittleEndian>    ValueReaderTeste;

    public:
        typedef ValueReader                                value_type;
        typedef ValueReader::db_value_type                 db_value_type;


        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {

            value_type& cdr = *(reinterpret_cast<value_type*> (tlv.get_pointer_to_data()));

            cdr >> db;
        }

    };

    /*

    ASN.1 Formal Description

    Counter ::= OCTET STRING (SIZE(1..4))

    |    |    |    |    |    |    |    |    |
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 |
    |    |    |    |    |    |    |    |    |
    /---------------------------------------\
    | MSB                                   | octet 1
    +---------------------------------------+
    |                                       | octet 2
    +---------------------------------------+
    |                                       | octet 3
    +---------------------------------------+
    |                                    LSB| octet 4
    \---------------------------------------/
    Value range 0 - H'FFFFFFFF (4 Octets)
    1 - H'F        (1 Octet )
    Note : The OCTET STRING is internally coded as
    an unsigned INTEGER.

    For WCDMA ETSI and GSM the number of octets is
    always 4 and for WCDMA Japan the number of octets
    is always 1.


    */
    class OctetString_Sz4
    {
    private:
        typedef Binary::UFld_Sz4<FrameworkDMP::CDR::Policy::NoValidation, Binary::DataHelpers::BigEndian>       ValueReader;

    public:
        typedef ValueReader                                 value_type;
        typedef ValueReader::db_value_type                  db_value_type;


        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {

            value_type& cdr = * ( reinterpret_cast<value_type*> (tlv.get_pointer_to_data()) );

            cdr >> db;
        }

    };


    /*
    ASN.1 Formal Description

    OCTET STRING (SIZE(1..8))


    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    | MSB                                   |  octet 1 
    +---------------------------------------+ 
    |                                       |  octet 2 
    \---------------------------------------/ 
    .
    .
    .
    /---------------------------------------\ 
    |                                    LSB|  octet n 
    \---------------------------------------/ 

    */
    template<   INT _MaxSize, 
    class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation
    >
    class OctetString
    {    

    public:        
        typedef     TCHAR       db_value_type[ (_MaxSize *2) + 1 ];

        template<class _TTLV, size_t _TSize>
        static void decode(const _TTLV& tlv, TCHAR (&arData)[_TSize])
        {
            STATIC_ASSERT (_TSize >= _MaxSize * 2, Size_of_Storage_Is_Smaller);

            DataVenners::TStringArray<TCHAR> strData(arData);
            decode(tlv,strData);
        }

        template<class _TTLV, class _TString>
        static void decode(const _TTLV& tlv, _TString& rstr)
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            Binary::UFld_Sz1<_TValidData>* strNumber = reinterpret_cast<Binary::UFld_Sz1<>*> (tlv.get_pointer_to_data());

            for (register uint32_t unCount=0; unCount < _MaxSize && unCount < tlv.get_length(); ++unCount)
            {
                strNumber[unCount].Get(rstr);
            }

        }

    };
    /*
    ASN.1 Formal Description

    TBCDString (SIZE(3..8))

    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |  MCC digit 2      |  MCC digit 1      | octet 1 
    +-------------------+-------------------+ 
    |  MNC digit 1      |  MCC digit 3      | octet 2 
    +-------------------+-------------------+ 
    |  MSIN digit 1     |  MNC digit 2      | octet 3 
    +-------------------+-------------------+ 
    |  MSIN digit 3     |  MSIN digit 2     | octet 4 
    \---------------------------------------/ 
    .
    .
    .
    /---------------------------------------\ 
    |  MSIN digit 2n-7  |  MSIN digit 2n-8  | octet n-1 
    +-------------------+-------------------+ 
    |  See note         |  MSIN digit 2n-6  | octet n 

    */
    template<   INT _MaxSize, 
                class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = BCD::DataHelpers::HexReversedStr >
    class TBCDString 
    {
    private:

        typedef BCD::Fld_String<_MaxSize * 2, _TValidData, _TDataReader>        StringReader;
    public:

        typedef     TCHAR       db_value_type[(_MaxSize * 2) + 1 ];

        template<class _TTLV, size_t _TSize>
        static void decode(const _TTLV& tlv, TCHAR (&arData)[_TSize])
        {
            STATIC_ASSERT ( (_TSize > (_MaxSize * 2)) , Size_of_Storage_Is_Smaller);
            //RUNTIME_ASSERT ( (_TSize < (_MaxSize * 2)) );

            DataVenners::TStringArray<TCHAR> strData(arData);

            decode(tlv,strData);
        }

        template<class _TTLV, class _TString>
        static void decode(const _TTLV& tlv, _TString& rstr)
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            StringReader* bcdNumber = reinterpret_cast<StringReader*> (tlv.get_pointer_to_data());

            RUNTIME_ASSERT(tlv.get_length() < ULONG_MAX );

            bcdNumber->Get(rstr, (uint32_t) tlv.get_length() * 2  );
        }
    };




    /*
    ASN.1 Formal Description

    IA5STRING (SIZE(1..15))

    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |  1st character                        | octet 1 
    \---------------------------------------/ 
    .
    .
    .
    /---------------------------------------\ 
    |  14th character                       | octet 14 
    +---------------------------------------+ 
    |  15th character                       | octet 15 
    \---------------------------------------/  
    */
    template<   INT _MaxSize, 
    class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation
    >
    class IA5STRING
    {
    private:
    public:
        typedef     TCHAR       db_value_type[_MaxSize + 1 ];

        template<class _TTLV, size_t _TSize>
        static void decode(const _TTLV& tlv, TCHAR (&arData)[_TSize])
        {
            STATIC_ASSERT (_TSize >= _MaxSize, Size_of_Storage_Is_Smaller);

            DataVenners::TStringArray<TCHAR> strData(arData);
            decode(tlv,strData);
        }

        template<class _TTLV, class _TString>
        static void decode(const _TTLV& tlv, _TString& rstr)
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            Binary::Fld_ASCIIString<_MaxSize>* strNumber = reinterpret_cast<Binary::Fld_ASCIIString<_MaxSize>*> (tlv.get_pointer_to_data());

            RUNTIME_ASSERT(tlv.get_length() < ULONG_MAX );

            strNumber->Get(rstr, (uint32_t) tlv.get_length() );
        }

    };


    /*
    Two digit (Year) format:


    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |                                       | octet 1 (Year) 
    +---------------------------------------+ 
    |                                       | octet 2 (Month) 
    +---------------------------------------+ 
    |                                       | octet 3 (Day) 
    \---------------------------------------/ 

    Year  (octet 1): Value range 0-99 (H'0 - H'63)
    Month (octet 2): Value range 1-12 (H'1 - H'C)
    Day   (octet 3): Value range 1-31 (H'1 - H'1F)


    Four digit (Year) format:


    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |                                       | octet 1 (Year) 
    +---------------------------------------+ 
    |                                       | octet 2 (Year) 
    +---------------------------------------+ 
    |                                       | octet 3 (Month)
    +---------------------------------------+ 
    |                                       | octet 4 (Day) 
    \---------------------------------------/ 


    Year  (octet 1): Value range 19 or 20 (H'13 or H'14)
    Year  (octet 2): Value range 0 - 99 (H'0 - H'63)
    Month (octet 3): Value range 1 - 12 (H'1 - H'C)
    Day   (octet 4): Value range 1 - 31 (H'1 - H'1F)
    */

    class Date     
    {
    private:

        static const uint32_t SIZE_OF_FULLDATE_IN_MEMORY = 4;
        struct ASN1ALIGN FullDateMemMap
        {
            Binary::UFld_Sz2<FrameworkDMP::CDR::Policy::NoValidation, Binary::DataHelpers::BigEndian>     Year;
            Binary::UFld_Sz1<>              Month;
            Binary::UFld_Sz1<>              Day;

        };


        static const uint32_t SIZE_OF_SMALLDATE_IN_MEMORY = 3;
        struct ASN1ALIGN SmallDateMemMap
        {
            Binary::UFld_Sz1<>              Year;
            Binary::UFld_Sz1<>              Month;
            Binary::UFld_Sz1<>              Day;
        };


        template <class _Date>
        static void decode_date( const _Date* p_read, DBTIMESTAMP& db, const uint32_t base_date = 0)
        {
            db.year =  base_date + p_read->Year.Get();
            db.month = p_read->Month.Get();
            db.day   = p_read->Day.Get();

        }

        static const uint32_t unBASE_DATE_FOR_SMALLDATE = 2000;

    public:
        typedef     DBTIMESTAMP                                   db_value_type;


        template<class _TTLV>
        static void decode(const _TTLV& tlv, db_value_type& date)
        {            


            switch( tlv.get_length() )
            {
            case SIZE_OF_FULLDATE_IN_MEMORY:
                {
                    FullDateMemMap* pFDate = reinterpret_cast<FullDateMemMap*> (tlv.get_pointer_to_data());

                    decode_date(pFDate, date);
                    break;
                }
            case SIZE_OF_SMALLDATE_IN_MEMORY:
                {
                    SmallDateMemMap* pSDate = reinterpret_cast<SmallDateMemMap*> (tlv.get_pointer_to_data());

                    decode_date(pSDate, date, unBASE_DATE_FOR_SMALLDATE);
                    break;
                }
            default:
                RUNTIME_ASSERT(FALSE);                
                break;
            }
        }
    };





    /*
    ASN.1 Formal Description
    const uint32_t SIZE_OF_FULLDATE_IN_MEMORY = 3;  
    Time ::= OCTET STRING (SIZE(3..4))

    |    |    |    |    |    |    |    |    | 
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 | 
    |    |    |    |    |    |    |    |    | 
    /---------------------------------------\ 
    |                                       | octet 1 (Hour)
    +---------------------------------------+ 
    |                                       | octet 2 (Minute)
    +---------------------------------------+ 
    |                                       | octet 3 (Second)
    +---------------------------------------+ 
    |                                       | octet 4 (10th of
    \---------------------------------------/          a second)

    Note: OCTET STRING is coded as an unsigned integer.

    Hour             (octet 1): value range  0-23 (H'0 - H'17)
    Minute           (octet 2): value range  0-59 (H'0 - H'3B)
    Second           (octet 3): value range  0-59 (H'0 - H'3B)
    10th of a second (octet 4): value range  0-9  (H'0 - H'9)

    Note: 10th of a second is only included for the
    parameter chargeableDuration and only used for
    WCDMA Japan.
    */


// 
// Reads the ASN1 Time Structure to DBTIMESTAMP
//
// Note: The 10th of a second is always Ignored.
    class Time
    {
    private:

        struct ASN1ALIGN TimeMemMap
        {
            Binary::UFld_Sz1<>              Hour;
            Binary::UFld_Sz1<>              Minute;
            Binary::UFld_Sz1<>              Second;
        };


    public:
        typedef     DBTIMESTAMP            db_value_type;


        template<class _TTLV>
        static void decode(const _TTLV& tlv, db_value_type& time)
        {            

            TimeMemMap* pTime = reinterpret_cast<TimeMemMap*> (tlv.get_pointer_to_data());

            if( sizeof(TimeMemMap) <= tlv.get_length() ) {

                time.hour = pTime->Hour.Get();
                time.minute = pTime->Minute.Get();
                time.second = pTime->Second.Get();

            } else {
                RUNTIME_ASSERT(FALSE);
                //TODO: return false;
            }

        }
    };


// 
// Reads the ASN1 Time Structure a computes the number of seconds [ Hour * 3600 + Minutes * 60 + Seconds ]
//
// Note: The 10th of a second is always Ignored.
    class TimeSpan
    {
    private:

        static const uint32_t HOUR_MULTIPLIER = 3600;
        static const uint32_t MINUTE_MULTIPLIER = 60;

        struct ASN1ALIGN TimeMemMap
        {
            Binary::UFld_Sz1<>              Hour;
            Binary::UFld_Sz1<>              Minute;
            Binary::UFld_Sz1<>              Second;
        };


    public:

        typedef sint32_t            db_value_type;


        template<class _TTLV>
        static void decode(const _TTLV& tlv, db_value_type& date)
        {            

            TimeMemMap* pTime = reinterpret_cast<TimeMemMap*> (tlv.get_pointer_to_data());

            if( sizeof(TimeMemMap) <= tlv.get_length() ) {

                date = (pTime->Hour.Get() * HOUR_MULTIPLIER) + (pTime->Minute.Get() * MINUTE_MULTIPLIER) + (pTime->Second.Get());

            } else {
                RUNTIME_ASSERT(FALSE);
                //TODO: return false;
            }

        }
    };

// 
// Reads the ASN1 Time Structure a builds a string representation
//
// Note: The 10th of a second is always Ignored.
//
    class TimeString
    {
    private:

        struct ASN1ALIGN TimeMemMap
        {
            Binary::UFld_Sz1<>              Hour;
            Binary::UFld_Sz1<>              Minute;
            Binary::UFld_Sz1<>              Second;
        };


    public:

        typedef TCHAR            db_value_type[10];


        template<class _TTLV, size_t _TStrSize>
        static void decode(const _TTLV& tlv, TCHAR (&str_time) [_TStrSize])
        {            
            //namespace ff = ::fastformat;

            TimeMemMap* pTime = reinterpret_cast<TimeMemMap*> (tlv.get_pointer_to_data());

            if( sizeof(TimeMemMap) <= tlv.get_length() ) {

                DataVenners::TStringArray<TCHAR> strDBValue(str_time);
                pTime->Hour.Get(strDBValue);
                strDBValue+=_T(':');
                pTime->Minute.Get(strDBValue);
                strDBValue+=_T(':');
                pTime->Second.Get(strDBValue);

                //ff::fmt(strDBValue, _T("{0}:{1}:{2}"), (uint32_t) pTime->Hour.Get(), (uint32_t) pTime->Minute.Get(), (uint32_t) pTime->Second.Get());
                
            } else {
                RUNTIME_ASSERT(FALSE);
                //TODO: return false;
            }

        }
    };






    /*
    ASN.1 Formal Description

    OCTET STRING (SIZE(2))


    |    |    |    |    |    |    |    |    |
    |  8 |  7 |  6 |  5 |  4 |  3 |  2 |  1 |
    |    |    |    |    |    |    |    |    |
    /---------------------------------------\
    |               Mantissa                |  octet 1
    +---------------------------------------+
    |               Exponent                |  octet 2
    \---------------------------------------/


    Note: The OCTET STRING is coded as an unsigned INTEGER.

    Value range:  0 - 9 for both octets.


    */
    class FloatOctetString_Sz2
    {
    private:

        struct ASN1ALIGN FloatMemMap
        {
            Binary::UFld_Sz1<>              Mantissa;
            Binary::UFld_Sz1<>              Exponent;
        };

    public:        
        typedef double                          db_value_type;


        template <class _TTLV> 
        static void decode(const _TTLV& tlv, db_value_type& db)
        {

            FloatMemMap& cdr = *(reinterpret_cast<FloatMemMap*> (tlv.get_pointer_to_data()));

            db = pow ( (double) cdr.Mantissa.Get(), cdr.Exponent.Get() );            
        }

    };



}}}; //END Namespace