

#pragma once

#include "stdafx.h"
#include "DBINInterpreter.h"



#include "DBINInterpreter.cpp.tmh"



DBINInterpreter::DBINInterpreter():             
    m_n64ID(0),
    m_nCDRID(0),
    m_unCDRIndex(0),
    m_unCDRCounter(0),
    m_pFileIDManager(NULL)
{
}

DBINInterpreter::~DBINInterpreter(void)
{

}

void DBINInterpreter::Initialize(FrameworkDMP::IDManager::IIDManager* file_id_manager, const stringT& instance_type )
{
    m_pFileIDManager = file_id_manager;
    m_strInstanceType = instance_type;
}

void DBINInterpreter::SetProcessingFlags(DWORD unProcessCDRsFlags)
{
    m_unProcessCDRsFlags=unProcessCDRsFlags;
}


void DBINInterpreter::SetBulkCDRFile(const FrameworkDMP::WorkManager::FileWorkItem& cdr_file)
{
    
    m_cBuffer = get_buffer(cdr_file);

    m_strFileName = get_filename(cdr_file);

    m_n64ID = m_pFileIDManager->GetNextID(m_strInstanceType);

    m_nCDRID=0;
    m_unCDRIndex=0;

    m_unCDRCounter=0;

    time(&m_tmStartDecodingTime);   
}


bool DBINInterpreter::GetNextSingleCDR(FrameworkDMP::WorkManager::CDRWorkItem& ref)
{
    using namespace CDR::Alcatel_SSPS12;
    using namespace FrameworkDMP::WorkManager;



    set_workgroupid(ref, m_n64ID);

    set_workitemid(ref,++m_nCDRID);

    reset_buffer(ref);

    if (NULL == m_cBuffer.get() ) {
        DoTraceMessage(LogInfo,"The file %!WSTR! was no CDRs is going to be stored",m_strFileName.c_str()); 

        set_start_decodetime(ref, m_tmStartDecodingTime);
        set_filename(ref, m_strFileName);

        return false;  
    }

 
 

    try {

      while(true == FindNextValidCDR())
      {

          CDR::Alcatel_SSPS12::CDRHeader* pCDRHeader=reinterpret_cast<CDR::Alcatel_SSPS12::CDRHeader*> (m_cBuffer.get() + m_unCDRIndex);

          if ( true == EvaluateCDRProcessingFlags(pCDRHeader) ) {

              change_buffer(ref, shared_buffer<BYTE> (m_cBuffer.get_shared_ptr(), DBIN_CDR_BYTE_SIZE, m_unCDRIndex) );

			  DoTraceMessage(LogDebug,"CDRs: %d  Start Index: %d  End Index: %d",m_unCDRCounter,m_unCDRIndex, m_unCDRIndex + DBIN_CDR_BYTE_SIZE);

              m_unCDRIndex+=DBIN_CDR_BYTE_SIZE ;

              m_unCDRCounter++;

              set_workitemtype(ref,pCDRHeader->get_cdrtype());

              //Let's Return the CDR so it's Processed
              return true;
          }         

      }//While

    } 
    catch (TSEHException& refException)
    {
      RUNTIME_ASSERT(FALSE);

      if (refException.GetExceptionCode().ExceptionRecord->ExceptionCode!=EXCEPTION_ACCESS_VIOLATION) {
          throw;
      }

      DoTraceMessage(LogError,"The file %!WSTR! is damaged and it could not be processed CDRs after %d",m_strFileName.c_str(),m_nCDRID); 
      
      
    }
    catch (CCDRValidityException& ) 
    {
       DoTraceMessage(LogError,"The file %!WSTR! is not valid and it could not be processed CDRs after %d",m_strFileName.c_str(),m_nCDRID); 
    }


    DoTraceMessage(LogInfo,"The file %!WSTR! was decoded with finalized. Total of CDRs: %d",m_strFileName.c_str(),m_unCDRCounter); 

    set_start_decodetime(ref, m_tmStartDecodingTime);
    set_filename(ref, m_strFileName);

    //Allow for file clean up
    m_cBuffer.reset();

    return false;  
}


// true - Valid CDR to process
// false - EOF
bool DBINInterpreter::FindNextValidCDR()
{
    using namespace CDR::Alcatel_SSPS12;

    BYTE* pbtBuffer = m_cBuffer.get();
     
    while(m_cBuffer.get_size() > (m_unCDRIndex + DBIN_CDR_BYTE_SIZE) )
    {
        if ( CDR_DB_SECTIONFILLER == pbtBuffer[m_unCDRIndex]) {

            while( m_cBuffer.get_size() > (m_unCDRIndex+sizeof(PROCSIZE_CDR_DB_SECTIONFILLER) ) && (* ((intptr_t*) (pbtBuffer+m_unCDRIndex)) ) == PROCSIZE_CDR_DB_SECTIONFILLER ) {
                m_unCDRIndex += sizeof(PROCSIZE_CDR_DB_SECTIONFILLER);
            }

            while( m_cBuffer.get_size() > m_unCDRIndex && pbtBuffer[m_unCDRIndex] == CDR_DB_SECTIONFILLER ) {
                m_unCDRIndex+=sizeof(CDR_DB_SECTIONFILLER);                        
            }

        } 

        if ( m_cBuffer.get_size() <= m_unCDRIndex) {
            return false;
        }

        return true;        

    }

    return false;
}


bool DBINInterpreter::EvaluateCDRProcessingFlags(CDR::Alcatel_SSPS12::CDRHeader* pCDRHeader)
{
    using namespace CDR::Alcatel_SSPS12;

    bool bRetVal = false;

    switch (pCDRHeader->get_cdrtype())
    {
    case CDR_DETAILED_BILLING_CHARGEDIN:
    case CDR_DETAILED_BILLING_NOA_UNKNOWN:
    case CDR_DETAILED_BILLING_NOA_INTERNATIONAL:
    case CDR_DETAILED_BILLING_NOA_NATIONAL:
    case CDR_DETAILED_BILLING_NOA_NOTUSED:
    case CDR_DETAILED_BILLING_NOA_SUBSCRIBER:
        bRetVal = true;
        break;

    case CDR_DETAILED_BILLING_NOA_INVALID:
        bRetVal = true;
        break;

    case CDR_DETAILED_BILLING_CHARGEFREEIN:
    case CDR_DETAILED_BILLING_CALLATTEMPTSIN:
    case CDR_DETAILED_BILLING_RETRIBUTION:
    case CDR_DETAILED_BILLING_PROFILEMANAGEMENT:
    case CDR_DETAILED_BILLING_INCOMPLETE:
        DoTraceMessage(LogWarn,"The CDR was decoded with success, the type is known, but the CDR format is not. CDRType: %d",pCDRHeader->get_cdrtype()); 
        bRetVal = true;
        break;

    default:
        DoTraceMessage(LogWarn,"The CDR was decoded with success, the type is UNKNOWN. CDRType: %d",pCDRHeader->get_cdrtype()); 
        bRetVal = false;
        break;

    }

    EvaluateCDRForProcessing(0);


    return bRetVal;
}

bool DBINInterpreter::EvaluateCDRForProcessing(DWORD )
{
    /*
    Headers::PCRecordHeader pCDRHeader=reinterpret_cast<Headers::PCRecordHeader> (m_pbtBuffer+m_unCDRIndex);

    BYTE btRecordCode;
    pCDRHeader->GetRecordCode(btRecordCode);

    switch (btRecordCode)
    {
    case DATA_RECORD:
    case AMA_RECORD:
        refAdvanceSize=sizeof(CBlockHeaderRecord);
        return false;

    case TRANSFER_RECORD_IN_EMERGENCY:
    case TRANSFER_RECORD_INCOMING:
    case TRANSFER_RECORD_OUTGOING:
        refAdvanceSize=sizeof(CTransferRecord);
        return false;

    case RESTART_RECORD:
        refAdvanceSize=sizeof(CRestartRecord);
        return false;

    case CLOCKCHANGE_RECORD:
        refAdvanceSize=sizeof(CClockChangeRecord);
        return false;

    case CDR_AMA:
        return true;

    }

    refAdvanceSize=1;
    //RUNTIME_ASSERT(FALSE);
    */
    return false;
}
