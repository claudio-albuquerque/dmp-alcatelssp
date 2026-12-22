#pragma once

#include "Source_DMP/WorkManager/FileWorkItem.h"
#include "Source_DMP/WorkManager/CDRWorkItem.h"

#include "SSPS12InterpreterDefs.h"

#include "Source_DMP/IDManager/IDManager.h"


class DBINInterpreter
{
public:
    typedef TException<CString,DWORD>                   CCDRValidityException; 


public:
    DBINInterpreter();
    
    ~DBINInterpreter(void);
    
    void Initialize(FrameworkDMP::IDManager::IIDManager*, const stringT& );

    void SetProcessingFlags(DWORD unProcessCDRsFlags);

    void SetBulkCDRFile(const FrameworkDMP::WorkManager::FileWorkItem& cdr_file);
    
    bool GetNextSingleCDR(FrameworkDMP::WorkManager::CDRWorkItem& ref);

private:

    // true - Valid CDR to process
    // false - EOF
    bool FindNextValidCDR();

    bool EvaluateCDRProcessingFlags(CDR::Alcatel_SSPS12::CDRHeader* pCDRHeader);

    bool EvaluateCDRForProcessing(DWORD refAdvanceSize);

private:
    
    Memory::shared_buffer<BYTE>     m_cBuffer;
    stringT                         m_strFileName;


    //Process Flags    
    DWORD                           m_unProcessCDRsFlags;

    bool                            m_bFirstActivity;

    //Processing States/Info
    INT64                           m_n64ID;
    DWORD                           m_nCDRID;
    DWORD                           m_unCDRIndex;

    unsigned int                    m_unCDRCounter;

    time_t                          m_tmStartDecodingTime;

    FrameworkDMP::IDManager::IIDManager*    m_pFileIDManager;
    stringT                                 m_strInstanceType;


};
