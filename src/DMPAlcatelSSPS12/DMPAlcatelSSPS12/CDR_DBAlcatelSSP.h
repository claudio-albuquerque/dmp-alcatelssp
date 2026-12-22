#pragma once

#pragma pack (push) //Store pack
#pragma pack (1)

//
//  Warning DB Mapping uses auto ORDINAL ID so it's based on the sequence of declarations
//  of the corresponding structure and insertion into the vector
//
//
#include "CDR_Definitions.h"

#include "./Framework/Source_DMP/CDR/CDR_GenericDB.h"




namespace CDR { namespace Alcatel_SSPS12 { namespace DB {



    //using namespace ::CDR::Alcatel_SSPS12;    
    //using ::CDR::Alcatel_SSPS12::CDR_DetailedBilling;

    struct DBRepository_AlcatelSSP_INDetailedBilling
    {

        FrameworkDMP::CDR::GenericDB::CDBHeader     cHeader;
        
        TypeMap_CDR2DB_INDetailedBilling<BDType>      BD;

    
        BEGIN_DB_MAPPING(DBRepository_AlcatelSSP_INDetailedBilling)                
            GET_SUB_DB_MAPPING(cHeader)

            COLUMN_DB_MAP(BD.RecordType)
            
            COLUMN_DB_MAP(BD.CallingPartyNumber_NumberingPlanIndicator)
      
            COLUMN_DB_MAP(BD.CallingPartyNumber_TypeOfNumber)
            COLUMN_DB_MAP(BD.CallingPartyNumber_Nature)
            GET_SUB_DB_MAPPING(BD.CallingPartyNumber)

            COLUMN_DB_MAP(BD.CalledPartyNumber_NumberingPlanIndicator)
            COLUMN_DB_MAP(BD.CalledPartyNumber_TypeOfNumber)
            COLUMN_DB_MAP(BD.CalledPartyNumber_Nature)
            GET_SUB_DB_MAPPING(BD.CalledPartyNumber)

            COLUMN_DB_MAP(BD.ConnectedPartyNumber_NumberingPlanIndicator)
            COLUMN_DB_MAP(BD.ConnectedPartyNumber_TypeOfNumber)
            COLUMN_DB_MAP(BD.ConnectedPartyNumber_Nature)
            GET_SUB_DB_MAPPING(BD.ConnectedPartyNumber)

            COLUMN_DB_MAP(BD.ISDNCallType_ConnectionType)
            COLUMN_DB_MAP(BD.ISDNCallType_BearerService)
            COLUMN_DB_MAP(BD.ISDNCallType_TeleService)

            GET_SUB_DB_MAPPING(BD.CallTimeInformation)
            
            COLUMN_DB_MAP(BD.Duration)
            COLUMN_DB_MAP(BD.ChargingProfileInfo_TariffRegimeCode)
            COLUMN_DB_MAP(BD.ChargingProfileInfo_PulseRate)
            COLUMN_DB_MAP(BD.ChargingProfileInfo_Pulses)
            COLUMN_DB_MAP(BD.ChargingProfileInfo_Surcharge)
            COLUMN_DB_MAP(BD.ChargingProfileInfo_SetUpCharge)

            COLUMN_DB_MAP(BD.ChargingExchangeInfo_IDExchange)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_IDChargingParty)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_AdditionalBillingInfo)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_CallEndReason)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_CallEndReasonIndicator)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_SuppServiceDuringCall)
            COLUMN_DB_MAP(BD.ChargingExchangeInfo_RecordInfo)             
            COLUMN_DB_MAP(BD.ISDNDataVolume)
            COLUMN_DB_MAP(BD.RoutingSelection)
            COLUMN_DB_MAP(BD.ReRoutingCause)
            COLUMN_DB_MAP(BD.ReRoutingDestination)
            COLUMN_DB_MAP(BD.INServiceID)
            GET_SUB_DB_MAPPING(BD.INServiceSpecificInfo)

            COLUMN_DB_MAP(BD.Trunks_IncomingGroup)
            COLUMN_DB_MAP(BD.Trunks_IncomingTCE)
            COLUMN_DB_MAP(BD.Trunks_OutgoingGroup)
            COLUMN_DB_MAP(BD.Trunks_OutgoingTCE)
            COLUMN_DB_MAP(BD.INNode_INFuncEntity)
            COLUMN_DB_MAP(BD.INNode_INServiceSwVer)
            COLUMN_DB_MAP(BD.INAddChargeInfo_RateModulator)
            COLUMN_DB_MAP(BD.INAddChargeInfo_Surcharge)
            COLUMN_DB_MAP(BD.INAddChargeInfo_CallRef)            

        END_DB_MAPPING
       
    }; 

    inline DBTIMESTAMP get_cdr_time(const DBRepository_AlcatelSSP_INDetailedBilling* pTable)
    {
        return pTable->BD.CallTimeInformation.dt;
    }


    struct DBRepository_AlcatelSSP_DetailedBilling_V69 
    {
        FrameworkDMP::CDR::GenericDB::CDBHeader               cHeader;

        TypeMap_CDR2DB_DetailedBilling_V69<BDType>          BD;


        BEGIN_DB_MAPPING(DBRepository_AlcatelSSP_DetailedBilling_V69)                
            GET_SUB_DB_MAPPING(cHeader)

            COLUMN_DB_MAP(BD.NatureOfAddress)
            
            GET_SUB_DB_MAPPING(BD.CGNumber)
            GET_SUB_DB_MAPPING(BD.CDNumber)

            COLUMN_DB_MAP(BD.IncommingTKG)
            COLUMN_DB_MAP(BD.IncommingNA)
            COLUMN_DB_MAP(BD.IncommingTN)


            COLUMN_DB_MAP(BD.OutgoingTKG)
            COLUMN_DB_MAP(BD.OutgoingNA)
            COLUMN_DB_MAP(BD.OutgoingTN)
            COLUMN_DB_MAP(BD.DayOfYear)
            COLUMN_DB_MAP(BD.CallDuration)
            GET_SUB_DB_MAPPING(BD.StartConvTime)
            GET_SUB_DB_MAPPING(BD.EndConvTime)

            COLUMN_DB_MAP(BD.ReleaseCause)
            
        END_DB_MAPPING
    };

    inline DBTIMESTAMP get_cdr_time(const DBRepository_AlcatelSSP_DetailedBilling_V69* pTable)
    {
        return pTable->BD.StartConvTime.CallDateTime;
    }



    struct DBRepository_AlcatelSSP_DetailedBilling_V70 
    {
        FrameworkDMP::CDR::GenericDB::CDBHeader              cHeader;

        TypeMap_CDR2DB_DetailedBilling_V70<BDType>         BD;


        BEGIN_DB_MAPPING(DBRepository_AlcatelSSP_DetailedBilling_V70)
            GET_SUB_DB_MAPPING(cHeader)

            COLUMN_DB_MAP(BD.RecordType)
            COLUMN_DB_MAP(BD.INDBv69.NatureOfAddress)

            GET_SUB_DB_MAPPING(BD.INDBv69.CGNumber)
            GET_SUB_DB_MAPPING(BD.INDBv69.CDNumber)

            COLUMN_DB_MAP(BD.INDBv69.IncommingTKG)
            COLUMN_DB_MAP(BD.INDBv69.IncommingNA)
            COLUMN_DB_MAP(BD.INDBv69.IncommingTN)


            COLUMN_DB_MAP(BD.INDBv69.OutgoingTKG)
            COLUMN_DB_MAP(BD.INDBv69.OutgoingNA)
            COLUMN_DB_MAP(BD.INDBv69.OutgoingTN)
            COLUMN_DB_MAP(BD.INDBv69.DayOfYear)
            COLUMN_DB_MAP(BD.INDBv69.CallDuration)
            GET_SUB_DB_MAPPING(BD.INDBv69.StartConvTime)
            GET_SUB_DB_MAPPING(BD.INDBv69.EndConvTime)

            COLUMN_DB_MAP(BD.INDBv69.ReleaseCause)

        END_DB_MAPPING
    };


    inline DBTIMESTAMP get_cdr_time(const DBRepository_AlcatelSSP_DetailedBilling_V70* pTable)
    {
        return pTable->BD.INDBv69.StartConvTime.CallDateTime;
    }



}}}; //End Namespace




#pragma pack (pop)  //Restore pack