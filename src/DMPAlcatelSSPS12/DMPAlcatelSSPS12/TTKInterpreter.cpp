

#pragma once

#include "stdafx.h"
#include "TTKInterpreter.h"



#include "TTKInterpreter.cpp.tmh"



TTKInterpreter::TTKInterpreter():            
    m_n64ID(0),
    m_nCDRID(0),
    m_unCDRIndex(0),    
    m_unCDRCounter(0)    
{
}

TTKInterpreter::~TTKInterpreter(void)
{

}

void TTKInterpreter::Initialize(FrameworkDMP::IDManager::IIDManager*    file_id_manager, const stringT& instance_type )
{
    m_pFileIDManager = file_id_manager;
    m_strInstanceType = instance_type;
}

void TTKInterpreter::SetProcessingFlags(DWORD unProcessCDRsFlags)
{
    m_unProcessCDRsFlags=unProcessCDRsFlags;
}


void TTKInterpreter::SetBulkCDRFile(const FrameworkDMP::WorkManager::FileWorkItem& cdr_file )
{

    m_cBuffer = get_buffer(cdr_file);

    m_strFileName = get_filename(cdr_file);

    m_n64ID = m_pFileIDManager->GetNextID(m_strInstanceType);

    m_nCDRID=0;
    m_unCDRIndex=0;

    m_unCDRCounter=0;

    time(&m_tmStartDecodingTime);   

   
}


bool TTKInterpreter::GetNextSingleCDR(FrameworkDMP::WorkManager::CDRWorkItem& ref)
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

        while( true == FindNextValidCDR() )
        {

            CDR::Alcatel_SSPS12::CDRHeader* pCDRHeader=reinterpret_cast<CDR::Alcatel_SSPS12::CDRHeader*> (m_cBuffer.get() + m_unCDRIndex);

            if (true == EvaluateCDRProcessingFlags(pCDRHeader) ) {


                change_buffer(ref, shared_buffer<BYTE> (m_cBuffer.get_shared_ptr(), TTK_CDR_BYTE_SIZE, m_unCDRIndex) );

                m_unCDRIndex+=TTK_CDR_BYTE_SIZE ;

                m_unCDRCounter++;

                set_workitemtype(ref,pCDRHeader->get_cdrtype());

                //Let's Return the CDR so it's Processed
                return true;
            }         

        }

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
bool TTKInterpreter::FindNextValidCDR()
{
    using namespace CDR::Alcatel_SSPS12;

    BYTE* pbtBuffer = m_cBuffer.get();

    while(m_cBuffer.get_size()  > (m_unCDRIndex + TTK_CDR_BYTE_SIZE) )
    {
        if ( CDR_DB_SECTIONFILLER == pbtBuffer[m_unCDRIndex]) {

            while( m_cBuffer.get_size()  > (m_unCDRIndex+sizeof(PROCSIZE_CDR_DB_SECTIONFILLER) ) && (* ((intptr_t*) (pbtBuffer+m_unCDRIndex)) ) == PROCSIZE_CDR_DB_SECTIONFILLER ) {
                m_unCDRIndex += sizeof(PROCSIZE_CDR_DB_SECTIONFILLER);
            }

            while( m_cBuffer.get_size() >m_unCDRIndex && pbtBuffer[m_unCDRIndex] == CDR_DB_SECTIONFILLER ) {
                m_unCDRIndex+=sizeof(CDR_DB_SECTIONFILLER);                        
            }

        } 

        if ( m_cBuffer.get_size()  > m_unCDRIndex && CDR_DB_ZONEFILLER == pbtBuffer[m_unCDRIndex]) {

            while( m_cBuffer.get_size()  > (m_unCDRIndex+sizeof(PROCSIZE_CDR_DB_ZONEFILLER) ) && (* ((intptr_t*) (pbtBuffer+m_unCDRIndex)) ) == PROCSIZE_CDR_DB_ZONEFILLER ) {
                m_unCDRIndex += sizeof(PROCSIZE_CDR_DB_ZONEFILLER);
            }

            while( m_cBuffer.get_size() >m_unCDRIndex && pbtBuffer[m_unCDRIndex] == CDR_DB_ZONEFILLER ) {
                m_unCDRIndex+=sizeof(CDR_DB_ZONEFILLER);                        
            }

        } 

        if (m_cBuffer.get_size()  <= m_unCDRIndex) {
            return false;
        }

        return true;        

    }

    return false;
}


bool TTKInterpreter::EvaluateCDRProcessingFlags(CDR::Alcatel_SSPS12::CDRHeader* pCDRHeader)
{
    using namespace CDR::Alcatel_SSPS12;

    bool bRetVal = false;

    switch (pCDRHeader->get_cdrtype())
    {
    case CDR_TOLL_TICKETING:
        bRetVal = true;
        break;


    default:
        DoTraceMessage(LogWarn,"The CDR was decoded with success, the type is UNKNOWN. CDRType: %d",pCDRHeader->get_cdrtype()); 
        bRetVal = false;
        break;

    }

    //TODO: Evaluate Config Flags!


    return bRetVal;
}

bool TTKInterpreter::EvaluateCDRForProcessing(DWORD& )
{
    return false;
}
