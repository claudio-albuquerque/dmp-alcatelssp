#include "StdAfx.h"
#include "TTKCDRFinalizer.h"

#include "./Source_DMP/cdr/CDR_GenericDB.h"
#include "CDR_AlcatelSSP.h"
#include "CDR_DBAlcatelSSP.h"
#include "SSPS12InterpreterDefs.h"


#include "TTKCDRFinalizer.cpp.tmh"


CTTKCDRFinalizer::CTTKCDRFinalizer(void):
    m_dtFirstCall(COleDateTime::GetCurrentTime()),
    m_dtLastCall()
{
}

CTTKCDRFinalizer::~CTTKCDRFinalizer(void)
{
}


void CTTKCDRFinalizer::Initialize (const FrameworkDMP::Finalizer::CDRFinalizerConfigData& ref_config )
{
    m_mapTableNames = ref_config.TableNames;
}


bool CTTKCDRFinalizer::Execute(const uint32_t un_cdr_type , const uint32_t ,shared_buffer<BYTE>&  buffer)
{
    using namespace CDR::Alcatel_SSPS12;

    using CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_DetailedBilling_V70;

    COleDateTime dtCDRCall;

    switch(un_cdr_type)
    {

        case CDR_TOLL_TICKETING:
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

void CTTKCDRFinalizer::BuildDBMapping (FrameworkUtils::OLEDB::mapStringW_vecDBType& mapTableName_DBTypes) const
{
    using namespace FrameworkUtils::OLEDB;

    vecDBType vecDBTypes;    

    {
        CDR::Alcatel_SSPS12::DB::DBRepository_AlcatelSSP_DetailedBilling_V70 sTable;
        sTable.BuildDBMapping(vecDBTypes);

        mapStringT2StringT::const_iterator it = m_mapTableNames.find(TABLE_ALCATEL_SSP_TTK);

        if ( it == m_mapTableNames.end() ) {
            DoTraceMessage(LogFatal,"Could not find table name in map");
            throw TExitException();
        }

        mapTableName_DBTypes.insert(mapStringW_vecDBType::value_type( (*it).second ,vecDBTypes) );
    }


    return;
}

bool CTTKCDRFinalizer::GetTableName(const uint32_t un_cdr_type, const uint32_t ,stringT& rstrTableName)
{
    using namespace CDR::Alcatel_SSPS12;

    switch(un_cdr_type)
    {

        case CDR_TOLL_TICKETING:
        {         
            rstrTableName = m_mapTableNames[TABLE_ALCATEL_SSP_TTK];
            break;
        }

    default:
        return false;

    }

    return true;

}



bool CTTKCDRFinalizer::FinalizerSP(HRESULT , finalizer_stored_procedure& rfinalizer_sp)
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

