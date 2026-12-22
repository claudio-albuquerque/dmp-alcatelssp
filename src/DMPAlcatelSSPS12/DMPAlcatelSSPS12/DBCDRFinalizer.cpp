#include "StdAfx.h"
#include "DBCDRFinalizer.h"

#include "./Source_DMP/cdr/CDR_GenericDB.h"
#include "CDR_AlcatelSSP.h"
#include "CDR_DBAlcatelSSP.h"
#include "SSPS12InterpreterDefs.h"

#include "DBCDRFinalizer.cpp.tmh"

CDBCDRFinalizer::CDBCDRFinalizer(void):
    m_dtFirstCall(COleDateTime::GetCurrentTime()),
    m_dtLastCall()
{
}

CDBCDRFinalizer::~CDBCDRFinalizer(void)
{
}


void CDBCDRFinalizer::Initialize (const FrameworkDMP::Finalizer::CDRFinalizerConfigData& ref_config )
{
    m_mapTableNames = ref_config.TableNames;
}


bool CDBCDRFinalizer::Execute(const uint32_t un_cdr_type , const uint32_t ,shared_buffer<BYTE>&  buffer)
{
    using namespace CDR::Alcatel_SSPS12;

    using CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_INDetailedBilling;
    using CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_DetailedBilling_V70;

    COleDateTime dtCDRCall;

    switch(un_cdr_type)
    {

    case CDR_DETAILED_BILLING_CHARGEDIN:
    case CDR_DETAILED_BILLING_CHARGEFREEIN:
    case CDR_DETAILED_BILLING_CALLATTEMPTSIN:
    case CDR_DETAILED_BILLING_RETRIBUTION:
    case CDR_DETAILED_BILLING_PROFILEMANAGEMENT:
    case CDR_DETAILED_BILLING_INCOMPLETE:
        {         
            DBRepository_AlcatelSSP_INDetailedBilling* pRecord = reinterpret_cast<DBRepository_AlcatelSSP_INDetailedBilling*> (buffer.get());
            dtCDRCall = get_cdr_time(pRecord);
            break;
        }

    case CDR_DETAILED_BILLING_NOA_UNKNOWN:
    case CDR_DETAILED_BILLING_NOA_INTERNATIONAL:
    case CDR_DETAILED_BILLING_NOA_NATIONAL:
    case CDR_DETAILED_BILLING_NOA_NOTUSED:
    case CDR_DETAILED_BILLING_NOA_SUBSCRIBER:
    case CDR_DETAILED_BILLING_NOA_INVALID:
        {         
            DBRepository_AlcatelSSP_DetailedBilling_V70* pRecord=reinterpret_cast<DBRepository_AlcatelSSP_DetailedBilling_V70*> (buffer.get());
            dtCDRCall = get_cdr_time(pRecord);
            break;
        }

    default:
        RUNTIME_ASSERT(FALSE);
        return false;

    }

    if (dtCDRCall != COleDateTime(1900,01,01,00,00,00) ) {
        m_dtFirstCall=min(m_dtFirstCall,dtCDRCall);
    }


    m_dtLastCall=max(m_dtLastCall,dtCDRCall);

    return true;
}

void CDBCDRFinalizer::BuildDBMapping (FrameworkUtils::OLEDB::mapStringW_vecDBType& mapTableName_DBTypes) const
{
    using namespace FrameworkUtils::OLEDB;

    vecDBType vecDBTypes;    

    {
        CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_INDetailedBilling sTable;

        sTable.BuildDBMapping(vecDBTypes);

        mapStringT2StringT::const_iterator it = m_mapTableNames.find(TABLE_ALCATEL_SSP_DBIN);

        if ( it == m_mapTableNames.end() ) {
            DoTraceMessage(LogFatal,"Could not find table name in map");
            throw TExitException();
        }

        mapTableName_DBTypes.insert(mapStringW_vecDBType::value_type( (*it).second ,vecDBTypes) );
    }

    vecDBTypes.clear();
    {
        CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_DetailedBilling_V70 sTable;
        
        sTable.BuildDBMapping(vecDBTypes);

        mapStringT2StringT::const_iterator it = m_mapTableNames.find(TABLE_ALCATEL_SSP_DB);

        if ( it == m_mapTableNames.end() ) {
            DoTraceMessage(LogFatal,"Could not find table name in map");
            throw TExitException();
        }

        mapTableName_DBTypes.insert(mapStringW_vecDBType::value_type( (*it).second ,vecDBTypes) );
    }

    return;
}

bool CDBCDRFinalizer::GetTableName(const uint32_t un_cdr_type, const uint32_t ,stringT& rstrTableName)
{
    using namespace CDR::Alcatel_SSPS12;

    switch(un_cdr_type)
    {

        case CDR_DETAILED_BILLING_CHARGEDIN:
        case CDR_DETAILED_BILLING_CHARGEFREEIN:
        case CDR_DETAILED_BILLING_CALLATTEMPTSIN:
        case CDR_DETAILED_BILLING_RETRIBUTION:
        case CDR_DETAILED_BILLING_PROFILEMANAGEMENT:
        case CDR_DETAILED_BILLING_INCOMPLETE:
        {         
            rstrTableName = m_mapTableNames[TABLE_ALCATEL_SSP_DBIN];
            break;
        }

        case CDR_DETAILED_BILLING_NOA_UNKNOWN:
        case CDR_DETAILED_BILLING_NOA_INTERNATIONAL:
        case CDR_DETAILED_BILLING_NOA_NATIONAL:
        case CDR_DETAILED_BILLING_NOA_NOTUSED:
        case CDR_DETAILED_BILLING_NOA_SUBSCRIBER:
        case CDR_DETAILED_BILLING_NOA_INVALID:
        {         
            rstrTableName = m_mapTableNames[TABLE_ALCATEL_SSP_DB];
            break;
        }

    default:
        return false;

    }

    return true;

}



bool CDBCDRFinalizer::FinalizerSP(HRESULT , finalizer_stored_procedure& rfinalizer_sp)
{

    DBTIMESTAMP dtFirst;
    DBTIMESTAMP dtLast;

    m_dtFirstCall.GetAsDBTIMESTAMP(dtFirst);
    m_dtLastCall.GetAsDBTIMESTAMP(dtLast);

    set_firstcdr_timestamp(rfinalizer_sp,dtFirst);
    set_lastcdr_timestamp(rfinalizer_sp,dtLast);

    m_dtFirstCall = COleDateTime::GetCurrentTime();
    m_dtLastCall  = COleDateTime();

    return true;
}

