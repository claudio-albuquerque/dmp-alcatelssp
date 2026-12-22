
#pragma  once

#include "./Source_DMP/CDR/CDR_BinaryFields.h"
#include "./Source_DMP/CDR/CDR_BCDFields.h"
#include "./Source_DMP/CDR/CDR_ClearValuePolicies.h"

#include "./Source_DMP/CDR/CDR2BD_TypeMapHelpers.h"
#include "./Source_utils/Data/DataVeneers.h"

#include "CDR_AlcatelSSP_Specific.hpp"

namespace CDR { namespace Alcatel_SSPS12 {

    using Specific::DBPhoneNumberClassifiedEx;
    using FrameworkPatterns::Types::DualTypeMap;  

    using namespace FrameworkDMP::CDR::Binary;
    using namespace FrameworkDMP::CDR::GenericDB;
    using namespace FrameworkDMP::CDR::Policy;

    static const int CDRType      =   FrameworkPatterns::Types::FirstType;
    static const int BDType       =   FrameworkPatterns::Types::SecondType;

    //0xCA Choosen "Randomly"
    static const uint8_t RECORD_TYPE_FOR_SSP_TT_DB  = 0xCA;
    

//////////////////////////////////////////////////////////////////////////
//
//      Detailed Billing CDR - 130 Bytes
//
//////////////////////////////////////////////////////////////////////////


    template <int _TUseType>
    struct TypeMap_CDR2DB_INDetailedBilling
    {
        typedef   UFld_Sz2<FrameworkDMP::CDR::Policy::NoValidation,DataHelpers::BigEndian>          UFld_Sz2_BEndian;
        
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  RecordType;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CallingPartyNumber_NumberingPlanIndicator;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CallingPartyNumber_TypeOfNumber;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CallingPartyNumber_Nature;
        CDR2BD_TYPE_MAP_EX( _TUseType,  Specific::PartyNumber<8>,DBPhoneNumberClassifiedEx)       CallingPartyNumber;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CalledPartyNumber_NumberingPlanIndicator;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CalledPartyNumber_TypeOfNumber;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  CalledPartyNumber_Nature;
        CDR2BD_TYPE_MAP_EX( _TUseType,  Specific::PartyNumber<10>,DBPhoneNumberClassifiedEx)      CalledPartyNumber;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ConnectedPartyNumber_NumberingPlanIndicator;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ConnectedPartyNumber_TypeOfNumber;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ConnectedPartyNumber_Nature;
        CDR2BD_TYPE_MAP_EX( _TUseType,  Specific::PartyNumber<12>,DBPhoneNumberClassifiedEx)      ConnectedPartyNumber;

        //ISDNCallType        
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ISDNCallType_ConnectionType;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ISDNCallType_BearerService;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ISDNCallType_TeleService;

        CDR2BD_TYPE_MAP_EX( _TUseType,  Specific::DateTimeInformation, DBDateTimeClassified)      CallTimeInformation;
        CDR2BD_TYPE_MAP( _TUseType,  Specific::DurationInformation )                              Duration;
       

        //ChargingProfileInformation: 
        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz4<Policy::ClearEValue>)                                              ChargingProfileInfo_TariffRegimeCode;
        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz4<Policy::ClearEValue>)                                              ChargingProfileInfo_PulseRate;        
        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz6<Policy::ClearEValue>)                                              ChargingProfileInfo_Pulses;

        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz2<Policy::ClearEValue>)                                              ChargingProfileInfo_Surcharge;
        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz2<Policy::ClearEValue>)                                              ChargingProfileInfo_SetUpCharge;

        //Charging Exchange (SSP) information:
        CDR2BD_TYPE_MAP( _TUseType,  Fld_ASCIIString<9>)                                          ChargingExchangeInfo_IDExchange;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ChargingExchangeInfo_IDChargingParty;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz4<>)                                                  ChargingExchangeInfo_AdditionalBillingInfo;

        //CallEnd Reason
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ChargingExchangeInfo_CallEndReason;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ChargingExchangeInfo_CallEndReasonIndicator;

        CDR2BD_TYPE_MAP( _TUseType,  Fld_ASCIIString<7>)                                          ChargingExchangeInfo_SuppServiceDuringCall;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ChargingExchangeInfo_RecordInfo;

        //ISDN data volume charging:        
        CDR2BD_TYPE_MAP( _TUseType,  BCD::Fld_Sz6<Policy::ClearEValue>)                                              ISDNDataVolume;

        //IN routing information:
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  RoutingSelection;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ReRoutingCause;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  ReRoutingDestination;

        //IN service information:
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  INServiceID;
        CDR2BD_TYPE_MAP( _TUseType,  Specific::INServiceSpecificInfo)                             INServiceSpecificInfo;

        //Carrier identity:
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2_BEndian)                                            Trunks_IncomingGroup;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2<>)                                                  Trunks_IncomingTCE;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2<>)                                                  Trunks_OutgoingGroup;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2<>)                                                  Trunks_OutgoingTCE;

        //IN node (SCP) information:
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  INNode_INFuncEntity;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  INNode_INServiceSwVer;

        //IN additional charging information:
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                                  INAddChargeInfo_RateModulator;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2<>)                                                  INAddChargeInfo_Surcharge;
        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz2<>)                                                  INAddChargeInfo_CallRef;
    };

    inline void Transform(  TypeMap_CDR2DB_INDetailedBilling<CDRType>& CDR,
                            TypeMap_CDR2DB_INDetailedBilling<BDType>&  DBTable)
    {
        using FrameworkUtils::DataVenners::TStringArray;

        using FrameworkSingleton::DMPCache::ClassifyNumberInWorldNumberingPlan;
        using FrameworkSingleton::DMPCache::TypeOfNumber;

        
        CDR.RecordType                                      >> DBTable.RecordType;
        CDR.CallingPartyNumber_NumberingPlanIndicator       >> DBTable.CallingPartyNumber_NumberingPlanIndicator;
        //‘00’H unknown, - ‘01’H not applicable, - ‘02’H subscriber number, - ‘03’H national significant number, - ‘04’H international number, - ‘0B’H dialled digits. isto é de  
        CDR.CallingPartyNumber_TypeOfNumber                 >> DBTable.CallingPartyNumber_TypeOfNumber;
        CDR.CallingPartyNumber_Nature                       >> DBTable.CallingPartyNumber_Nature;        
        CDR.CallingPartyNumber                              >> DBTable.CallingPartyNumber;

        FrameworkSingleton::DMPCache::TypeOfNumber CallingNumberTON =  DBTable.CallingPartyNumber_TypeOfNumber == 4 ? FrameworkSingleton::DMPCache::eInternational : FrameworkSingleton::DMPCache::eNational ;
        DBTable.CallingPartyNumber.nWorldNumberingPlanID = ClassifyNumberInWorldNumberingPlan(CallingNumberTON, DBTable.CallingPartyNumber.tchNumber).get_NumberingPlanID();

        CDR.CalledPartyNumber_NumberingPlanIndicator        >> DBTable.CalledPartyNumber_NumberingPlanIndicator;
        //‘00’H unknown, - ‘01’H not applicable, - ‘02’H subscriber number, - ‘03’H national significant number, - ‘04’H international number, - ‘0B’H dialled digits. isto é de  
        CDR.CalledPartyNumber_TypeOfNumber                  >> DBTable.CalledPartyNumber_TypeOfNumber;
        CDR.CalledPartyNumber_Nature                        >> DBTable.CalledPartyNumber_Nature;
        CDR.CalledPartyNumber                               >> DBTable.CalledPartyNumber;

        FrameworkSingleton::DMPCache::TypeOfNumber CalledNumberTON =  DBTable.CalledPartyNumber_TypeOfNumber == 4 ? FrameworkSingleton::DMPCache::eInternational : FrameworkSingleton::DMPCache::eNational ;
        DBTable.CalledPartyNumber.nWorldNumberingPlanID = ClassifyNumberInWorldNumberingPlan(CalledNumberTON, DBTable.CalledPartyNumber.tchNumber).get_NumberingPlanID();

        CDR.ConnectedPartyNumber_NumberingPlanIndicator     >> DBTable.ConnectedPartyNumber_NumberingPlanIndicator;
        CDR.ConnectedPartyNumber_TypeOfNumber               >> DBTable.ConnectedPartyNumber_TypeOfNumber;
        CDR.ConnectedPartyNumber_Nature                     >> DBTable.ConnectedPartyNumber_Nature;
        CDR.ConnectedPartyNumber                            >> DBTable.ConnectedPartyNumber;

        CDR.ISDNCallType_ConnectionType                     >> DBTable.ISDNCallType_ConnectionType;
        CDR.ISDNCallType_BearerService                      >> DBTable.ISDNCallType_BearerService;
        CDR.ISDNCallType_TeleService                        >> DBTable.ISDNCallType_TeleService;
                                                            
        CDR.CallTimeInformation                             >> DBTable.CallTimeInformation;
        CDR.Duration                                        >> DBTable.Duration;
                                                    
        CDR.ChargingProfileInfo_TariffRegimeCode            >> DBTable.ChargingProfileInfo_TariffRegimeCode;
        CDR.ChargingProfileInfo_PulseRate                   >> DBTable.ChargingProfileInfo_PulseRate;
                                                            
        CDR.ChargingProfileInfo_Pulses                      >> DBTable.ChargingProfileInfo_Pulses;
                                                            
        CDR.ChargingProfileInfo_Surcharge                   >> DBTable.ChargingProfileInfo_Surcharge;
        CDR.ChargingProfileInfo_SetUpCharge                 >> DBTable.ChargingProfileInfo_SetUpCharge;
                                                            
        TStringArray<TCHAR> strChargingExchangeInfo_IDExchange(DBTable.ChargingExchangeInfo_IDExchange);
        CDR.ChargingExchangeInfo_IDExchange                 >> strChargingExchangeInfo_IDExchange;

        CDR.ChargingExchangeInfo_IDChargingParty            >> DBTable.ChargingExchangeInfo_IDChargingParty;
        CDR.ChargingExchangeInfo_AdditionalBillingInfo      >> DBTable.ChargingExchangeInfo_AdditionalBillingInfo;
        
        CDR.ChargingExchangeInfo_CallEndReason              >> DBTable.ChargingExchangeInfo_CallEndReason;
        CDR.ChargingExchangeInfo_CallEndReasonIndicator     >> DBTable.ChargingExchangeInfo_CallEndReasonIndicator;

        TStringArray<TCHAR> strChargingExchangeInfo_SuppServiceDuringCall(DBTable.ChargingExchangeInfo_SuppServiceDuringCall);
        CDR.ChargingExchangeInfo_SuppServiceDuringCall      >> strChargingExchangeInfo_SuppServiceDuringCall;

        CDR.ChargingExchangeInfo_RecordInfo                 >> DBTable.ChargingExchangeInfo_RecordInfo;
                                                            
                                                            
        CDR.ISDNDataVolume                                  >> DBTable.ISDNDataVolume;
                                                            
                                                            
        CDR.RoutingSelection                                >> DBTable.RoutingSelection;
        CDR.ReRoutingCause                                  >> DBTable.ReRoutingCause;
        CDR.ReRoutingDestination                            >> DBTable.ReRoutingDestination;
                                                            
                                                            
        CDR.INServiceID                                     >> DBTable.INServiceID;

        CDR.INServiceSpecificInfo                           >> DBTable.INServiceSpecificInfo;
                                                            
                                                            
        CDR.Trunks_IncomingGroup                            >> DBTable.Trunks_IncomingGroup;
        CDR.Trunks_IncomingTCE                              >> DBTable.Trunks_IncomingTCE;
        CDR.Trunks_OutgoingGroup                            >> DBTable.Trunks_OutgoingGroup;
        CDR.Trunks_OutgoingTCE                              >> DBTable.Trunks_OutgoingTCE;                                         
                                                            
        CDR.INNode_INServiceSwVer                           >> DBTable.INNode_INServiceSwVer;
                                                            
                                                            
        CDR.INAddChargeInfo_RateModulator                   >> DBTable.INAddChargeInfo_RateModulator;
        CDR.INAddChargeInfo_Surcharge                       >> DBTable.INAddChargeInfo_Surcharge;
        CDR.INAddChargeInfo_CallRef                         >> DBTable.INAddChargeInfo_CallRef;

    };


//////////////////////////////////////////////////////////////////////////
//
//      IN Detailed Billing CDR - 69 Bytes
//
//////////////////////////////////////////////////////////////////////////
    struct  ClearFAndSpaceValue:   public Policy::StdInvalidNumbers,
                                   public Policy::StdValidNumbers                                
    {
        typedef DBSTATUS    status_value_type;

        template<typename _TArg>
        static bool Valid(const _TArg& ref_value)             
        {
            if (ref_value == 0xF || ref_value == 0x20) return false;

            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg& ref_value1, const _TArg& ref_value2)             
        {
            if ( Valid(ref_value1) == false || Valid(ref_value2) == false ) return false;

            return true;
        };
    };

    
    template <int _TUseType>
    struct TypeMap_CDR2DB_DetailedBilling_V69
    {
        typedef BCD::Fld_String<16,ClearFAndSpaceValue,BCD::DataHelpers::Hex>       INDB_ANumber;
        typedef Fld_ASCIIString<18,ClearFAndSpaceValue>                             INDB_BNumber;

        CDR2BD_TYPE_MAP( _TUseType,  UFld_Sz1<>)                                             NatureOfAddress;
        
        CDR2BD_TYPE_MAP_EX(_TUseType, INDB_ANumber, DBPhoneNumberClassifiedEx)               CGNumber;
        CDR2BD_TYPE_MAP_EX(_TUseType, INDB_BNumber, DBPhoneNumberClassifiedEx)               CDNumber;

        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<4>)                                       IncommingTKG;
        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<4>)                                       IncommingNA;
        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<2>)                                       IncommingTN;

        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<4>)                                       OutgoingTKG;
        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<4>)                                       OutgoingNA;
        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<2>)                                       OutgoingTN;

        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<3>)                                       DayOfYear;
        CDR2BD_TYPE_MAP(_TUseType, Fld_ASCIIString<6>)                                       CallDuration;

        CDR2BD_TYPE_MAP_EX(_TUseType, Specific::CDRTimeInformation,Specific::DBTimeInformation) StartConvTime;

        CDR2BD_TYPE_MAP_EX(_TUseType, Specific::CDRTimeInformation,Specific::DBTimeInformation) EndConvTime;

        CDR2BD_TYPE_MAP(_TUseType, UFld_Sz1<>)                                               ReleaseCause;

    };



    inline void Transform( TypeMap_CDR2DB_DetailedBilling_V69<CDRType>& CDR,
                           TypeMap_CDR2DB_DetailedBilling_V69<BDType>&  DBTable)
    {
        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkSingleton::DMPCache::ClassifyNumberInWorldNumberingPlan;
        using FrameworkSingleton::DMPCache::ClassifyNumberInOrigDest;
        using FrameworkSingleton::DMPCache::ClassifyDate;
        using FrameworkSingleton::DMPCache::TypeOfNumber;

        /*    
            0 UNKNOWN 
            1 INTERNATIONAL 
            2 NATIONAL 
            3 NOT USED 
            4 SUBSCRIBER  
        */
        CDR.NatureOfAddress >> DBTable.NatureOfAddress;

        TStringArray<TCHAR> strCGNumber(DBTable.CGNumber.tchNumber);
        CDR.CGNumber        >> strCGNumber;
        DBTable.CGNumber.nWorldNumberingPlanID = ClassifyNumberInWorldNumberingPlan(FrameworkSingleton::DMPCache::eUnknown, DBTable.CGNumber.tchNumber).get_NumberingPlanID();
        ClassifyNumberInOrigDest(DBTable.CGNumber.tchNumber,DBTable.CGNumber.tchPhoneCC,DBTable.CGNumber.tchPhoneNDC,DBTable.CGNumber.tchOrigDest);

        TStringArray<TCHAR> strCDNumber(DBTable.CDNumber.tchNumber);
        CDR.CDNumber        >> strCDNumber;
        
        FrameworkSingleton::DMPCache::TypeOfNumber CDNumberTON =  DBTable.NatureOfAddress == 1 ? FrameworkSingleton::DMPCache::eInternational : FrameworkSingleton::DMPCache::eNational ;

        DBTable.CDNumber.nWorldNumberingPlanID = ClassifyNumberInWorldNumberingPlan( CDNumberTON, DBTable.CDNumber.tchNumber).get_NumberingPlanID();
        ClassifyNumberInOrigDest(DBTable.CDNumber.tchNumber,DBTable.CDNumber.tchPhoneCC,DBTable.CDNumber.tchPhoneNDC,DBTable.CDNumber.tchOrigDest);


        TStringArray<TCHAR> strIncommingTKG(DBTable.IncommingTKG);
        CDR.IncommingTKG    >> strIncommingTKG;

        TStringArray<TCHAR> strIncommingNA(DBTable.IncommingNA);            
        CDR.IncommingNA >> strIncommingNA;

        TStringArray<TCHAR> strIncommingTN(DBTable.IncommingTN);
        CDR.IncommingTN     >> strIncommingTN;

        TStringArray<TCHAR> strOutgoingTKG(DBTable.OutgoingTKG);
        CDR.OutgoingTKG     >> strOutgoingTKG;

        TStringArray<TCHAR> strOutgoingNA(DBTable.OutgoingNA);
        CDR.OutgoingNA      >> strOutgoingNA;

        TStringArray<TCHAR> strOutgoingTN(DBTable.OutgoingTN);
        CDR.OutgoingTN      >> strOutgoingTN;

        TStringArray<TCHAR> strDayOfYear(DBTable.DayOfYear);
        CDR.DayOfYear       >> strDayOfYear;

        TStringArray<TCHAR> strCallDuration(DBTable.CallDuration);
        CDR.CallDuration    >> strCallDuration;

        DBTIME StartConvTime;
        DBTIME EndConvTime;

        CDR.StartConvTime   >> StartConvTime; 
        
        CDR.EndConvTime     >> EndConvTime; 

        uint32_t unDayOfYear = _ttoi(DBTable.DayOfYear);   
        uint32_t unCallDuration = _ttoi(DBTable.CallDuration);   

        if (unDayOfYear > 0) {
        
            COleDateTime cCurrTime = COleDateTime::GetCurrentTime();

            //!Note: Decrement the day due to the necessity of the COleDateTime not considering a valid date something like COleDateTime(year,0,0,0,0,0)
            --unDayOfYear;
            COleDateTime cCallTime (cCurrTime.GetYear(),1,1,00,00,00);

            COleDateTimeSpan cStartTimeSpan(0,0,0,unCallDuration);            
            COleDateTimeSpan cEndTimeSpan(unDayOfYear,EndConvTime.hour,EndConvTime.minute,EndConvTime.second);
			COleDateTimeSpan cSecureTimeSpan(5,0,0,0);    

            cCallTime += cEndTimeSpan;
			if (cCallTime <= (cCurrTime+cSecureTimeSpan)) {
				cCallTime.GetAsDBTIMESTAMP(DBTable.EndConvTime.CallDateTime);
			} else {
				COleDateTime cTime (cCallTime.GetYear()-1,cCallTime.GetMonth(),cCallTime.GetDay(),cCallTime.GetHour(),cCallTime.GetMinute(),cCallTime.GetSecond() );
				cTime.GetAsDBTIMESTAMP(DBTable.EndConvTime.CallDateTime);
			}

            cCallTime -= cStartTimeSpan;
            
			if (cCallTime <= (cCurrTime+cSecureTimeSpan)) {
				cCallTime.GetAsDBTIMESTAMP(DBTable.StartConvTime.CallDateTime);
			} else {
				COleDateTime cTime (cCallTime.GetYear()-1,cCallTime.GetMonth(),cCallTime.GetDay(),cCallTime.GetHour(),cCallTime.GetMinute(),cCallTime.GetSecond() );				
				cTime.GetAsDBTIMESTAMP(DBTable.StartConvTime.CallDateTime);
			}
			

        } else {
            COleDateTime cInvalidDBTime(1900,01,01,00,00,00);
            cInvalidDBTime.GetAsDBTIMESTAMP(DBTable.StartConvTime.CallDateTime);
            cInvalidDBTime.GetAsDBTIMESTAMP(DBTable.EndConvTime.CallDateTime);
        }

        ClassifyDate(DBTable.StartConvTime.CallDateTime,DBTable.StartConvTime.CallDateTime_TipoDia);
        ClassifyDate(DBTable.EndConvTime.CallDateTime,DBTable.EndConvTime.CallDateTime_TipoDia);
        

        CDR.ReleaseCause    >> DBTable.ReleaseCause;
        
    };

//////////////////////////////////////////////////////////////////////////
//
//      IN Detailed Billing CDR / TOLL TICKETING- 70 Bytes
//
//////////////////////////////////////////////////////////////////////////
    template <int _TUseType>
    struct TypeMap_CDR2DB_DetailedBilling_V70
    {
        CDR2BD_TYPE_MAP(_TUseType, UFld_Sz1<>)                                              RecordType;

        TypeMap_CDR2DB_DetailedBilling_V69<_TUseType>                                     INDBv69;
    };

    inline void Transform( TypeMap_CDR2DB_DetailedBilling_V70<CDRType>& CDR,
                           TypeMap_CDR2DB_DetailedBilling_V70<BDType>&  DBTable)
    {
        CDR.RecordType >> DBTable.RecordType;

        Transform(CDR.INDBv69,DBTable.INDBv69);
    }

}} //End namespace

