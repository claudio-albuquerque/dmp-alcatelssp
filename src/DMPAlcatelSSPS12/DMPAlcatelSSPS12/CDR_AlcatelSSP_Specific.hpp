

#pragma once

#include "./Source_DMP/CDR/CDR_ClearValuePolicies.h"
#include "./Source_DMP/CDR/CDR_GenericDB.h"

#include "./Source_DMP/CDR/CDR_BinaryFields.h"
#include "./Source_DMP/CDR/CDR_BinaryDataHelpers.h"
#include "./Source_DMP/CDR/CDR_BCDFields.h"
#include "./Source_DMP/Cache/NumberingPlanData.h"
#include "./Source_DMP/Cache/WorldNumberingPlanData.h"

#include "./Source_Utils/Data/DataVeneers.h"

#include "CDR_AlcatelSSP_Specific.hpp.tmh"

//////////////////////////////////////////////////////////////////////////
//
//                          Alcatel SSP S12 CDRs - Specific
//
//////////////////////////////////////////////////////////////////////////

#define     MAX_SAC_STRING_SIZE             4

namespace CDR { namespace Alcatel_SSPS12 { namespace Specific {

        using namespace FrameworkDMP::CDR;

        /* SACs
          E44 » Chamadas enviadas para plataforma IN 
          E45 » Chamadas vindas das operadoras para a plataforma IN 
          E47 » Numeros verdes
        */
        static const TCHAR chServiceAccessCodes[][MAX_SAC_STRING_SIZE] = {_T("e44"),_T("e45"),_T("e47")};
        static const size_t NumberOfServiceAccessCodes = sizeof(chServiceAccessCodes) / (sizeof(wchar_t) * MAX_SAC_STRING_SIZE);
        //String Size of SACs
        static const size_t SACStringSize = 3;


        struct DBPhoneNumberClassifiedEx: public FrameworkDMP::CDR::GenericDB::DBPhoneNumberClassified
        {  
            TCHAR               tchSAC[6];

            BEGIN_SUB_DB_MAPPING(DBPhoneNumberClassifiedEx)
                GET_BASECLASS_SUB_DB_MAPPING(FrameworkDMP::CDR::GenericDB::DBPhoneNumberClassified)
                COLUMN_DB_MAP(tchSAC)
            END_SUB_DB_MAPPING

        };
        

        template <size_t _TByteSize>    
        struct PartyNumber
        { 
            
            typedef         TCHAR           db_value_type[(_TByteSize*2)+1];

            Binary::UFld_Sz1<>              Length;
            
            BCD::Fld_String<_TByteSize*2>   Digits; 
            

            template<class _TString>
            void    Get(_TString& rstr)  throw()
            {
                Digits.Get(rstr)
            };
            
            void operator >> (DBPhoneNumberClassifiedEx& ref)
            {
                Get(ref);
            }

            void Get(DBPhoneNumberClassifiedEx& ref)
            {
                using FrameworkUtils::DataVenners::TStringArray;
                using FrameworkSingleton::DMPCache::ClassifyNumberInWorldNumberingPlan;
                using FrameworkSingleton::DMPCache::ClassifyNumberInOrigDest;
                
                stringT_stack<32>::type strTmpNumber(_T(""));  
                uint8_t unDigitsLength;
                

                Length.Get (unDigitsLength);                              
                Digits.Get(strTmpNumber,unDigitsLength );

                sint32_t nSACIndex = -1;
                if (MAX_SAC_STRING_SIZE < strTmpNumber.length() )
                {
                    for (sint32_t unCount=0; unCount < NumberOfServiceAccessCodes; ++unCount) {

                        if (strTmpNumber.compare(0,SACStringSize,chServiceAccessCodes[unCount]) == 0 ) {
                            nSACIndex = unCount;
                            break;
                        }
                    }
                }
                
                if (nSACIndex != -1) {
                    wcscpy_s (ref.tchSAC,chServiceAccessCodes[nSACIndex]);
                    wcscpy_s (ref.tchNumber,&strTmpNumber[SACStringSize]);
                } else {
                    TStringArray<TCHAR> strNumber(ref.tchNumber);
                    strNumber = strTmpNumber;
                }

                ClassifyNumberInOrigDest(ref.tchNumber,ref.tchPhoneCC,ref.tchPhoneNDC,ref.tchOrigDest);

            };
            
                      
        };             

//////////////////////////////////////////////////////////////////////////
//
//  IN Composed Field
//
        struct DBINServiceSpecificInfo
        {
            uint8_t                     EventType;
            TCHAR                       SubscriberID[12];
            TCHAR                       ScratchCardID[12];
            TCHAR                       Balance[12];

            BEGIN_SUB_DB_MAPPING(DBINServiceSpecificInfo)
                COLUMN_DB_MAP(EventType)
                COLUMN_DB_MAP(SubscriberID)
                COLUMN_DB_MAP(ScratchCardID)
                COLUMN_DB_MAP(Balance)
            END_SUB_DB_MAPPING            
        };


        struct INServiceSpecificInfo
        {
        public:
            typedef     DBINServiceSpecificInfo         db_value_type;

        public:
            uint8_t                         EventType;
            uint8_t                         Filler0;
            union {
                struct 
                {
                    uint8_t                 SubscriberID[3];
                } TCC;                

                struct 
                {
                    uint8_t                 SubscriberSize;            
                    uint8_t                 SubscriberID[5];                       
                } PPT;
            } ;
            BCD::Fld_String<10>             ScratchCardID;  
            uint8_t                         Filler1;
            uint8_t                         BalanceSize;
            BCD::Fld_String<10>             Balance;  


        public:
            void operator >> (db_value_type& ref) throw()
            {
                Get(ref);
            }

            void Get (db_value_type& ref) throw()
            {    
                using FrameworkUtils::DataVenners::TStringArray;                

                ref.EventType = EventType;

                TStringArray<TCHAR> strSubscriberID(ref.SubscriberID);

                switch (EventType)
                {
                    case '2': 
                    {                      
                        BCD::Fld_String<6>   *pSubscriberID = reinterpret_cast<BCD::Fld_String<6>*> (&TCC.SubscriberID);
                        pSubscriberID->Get(strSubscriberID);
                        break;
                    }

                    case '1':
                    default:
                    {                        
                        BCD::Fld_String<10>   *pSubscriberID = reinterpret_cast<BCD::Fld_String<10>*> (&PPT.SubscriberID);
                        
                        pSubscriberID->Get(strSubscriberID,PPT.SubscriberSize & 0x0F);
                        break;
                    }
                }

                TStringArray<TCHAR> strScratchCardID(ref.ScratchCardID);
                ScratchCardID.Get(strScratchCardID);
                               
                TStringArray<TCHAR> strBalance(ref.Balance);
                Balance.Get(strBalance,BalanceSize & 0x0F);
        
            }
        };



//////////////////////////////////////////////////////////////////////////

        struct DurationInformation
        {
            typedef     int                                           value_type;
            typedef     int                                           db_value_type;

            BCD::Fld_Sz2<Policy::ClearEValue>                         Time_Hour;
            BCD::Fld_Sz2<Policy::ClearEValue>                         Time_Minute;
            BCD::Fld_Sz2<Policy::ClearEValue>                         Time_Second;

            void operator >> (value_type& ref)
            {
                Get(ref);
            }

            void Get (db_value_type& ref)
            {  
                uint8_t unHour;
                uint8_t unMinute;
                uint8_t unSecond;

                Time_Hour.Get(unHour);
                Time_Minute.Get(unMinute);
                Time_Second.Get(unSecond);

                ref = (unHour*3600) + (unMinute*60) + (unSecond);
            }


        };

        struct DateTimeInformation
        {
            typedef     DBTIMESTAMP                                    db_value_type;
                        
            BCD::Fld_Sz2<Policy::ClearEValue>                          Date_Day;
            BCD::Fld_Sz2<Policy::ClearEValue>                          Date_Month;
            BCD::Fld_Sz2<Policy::ClearEValue>                          Date_Year;

            BCD::Fld_Sz2<Policy::ClearEValue>                          Time_Hour;
            BCD::Fld_Sz2<Policy::ClearEValue>                          Time_Minute;
            BCD::Fld_Sz2<Policy::ClearEValue>                          Time_Second;

            void operator >> (FrameworkDMP::CDR::GenericDB::DBDateTimeClassified& ref)
            {
                Get(ref);
            }

            void Get(FrameworkDMP::CDR::GenericDB::DBDateTimeClassified& ref)
            {
                using FrameworkSingleton::DMPCache::ClassifyDate;

                Get(ref.dt);
                ClassifyDate(ref.dt,ref.tchTipoDia);
            };
            

            void Get (db_value_type& ref)
            {    
                uint8_t unDay;
                uint8_t unMonth;
                uint8_t unTmpYear;
                uint16_t unYear;
                uint8_t unHour;
                uint8_t unMinute;
                uint8_t unSecond;

                Date_Day.Get(unDay);
                Date_Month.Get(unMonth);
                Date_Year.Get(unTmpYear); 

                unYear = unTmpYear + 2000;                                 

                Time_Hour.Get(unHour);
                Time_Minute.Get(unMinute);
                Time_Second.Get(unSecond);
                 
                

                if ( unDay>=00 && unDay<=31 && unMonth>=1 && unMonth<=12 &&
                    unHour>=00 && unHour<=23 && unMinute>=00 && unMinute<=59 && unSecond>=00 && unSecond<=59 )
                {

                    COleDateTime    cDate(unYear,unMonth,unDay,unHour,unMinute,unSecond);

                    cDate.GetAsDBTIMESTAMP(ref);

                } else {
                    
                    COleDateTime cDBTime(1900,01,01,00,00,00);
                    cDBTime.GetAsDBTIMESTAMP(ref);
                } 
            }
        };


//////////////////////////////////////////////////////////////////////////
//
// TIME Information

        struct DBTimeInformation
        {
            DBTIMESTAMP                                                                         CallDateTime;
            TCHAR                                                                               CallDateTime_TipoDia[2];

            BEGIN_SUB_DB_MAPPING(DBTimeInformation)
                COLUMN_DB_MAP(CallDateTime)
                COLUMN_DB_MAP(CallDateTime_TipoDia)
            END_SUB_DB_MAPPING            
        };


        struct CDRTimeInformation
        {

            Binary::Fld_ASCIIString<2>      Time_Hour;
            Binary::Fld_ASCIIString<2>      Time_Min;
            Binary::Fld_ASCIIString<2>      Time_Sec;

            void operator >> (DBTIME& ref) throw()
            {
                Get(ref);
            }

            void Get (DBTIME& ref) throw()
            {    
                stringA_stack<8>::type strHour("");
                stringA_stack<8>::type strMin("");
                stringA_stack<8>::type strSec("");
                
                
                Time_Hour.Get(strHour);
                ConversionShims::CConverter::FromString(strHour,ref.hour);

                Time_Min.Get(strMin);
                ConversionShims::CConverter::FromString(strMin,ref.minute);
                
                Time_Sec.Get(strSec);
                ConversionShims::CConverter::FromString(strSec,ref.second);
                
            }
        };

}}}; //End Namespace