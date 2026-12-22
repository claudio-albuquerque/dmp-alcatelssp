//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Worker - Finalizer Config Data
//
// CREATED ON  : 03/09/2007 11:51:50
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
*/


namespace FrameworkDMP { namespace Finalizer {

struct CDRFinalizerConfigData 
{

 

    PROPERTY((get = get_InstanceType, put = set_InstanceType))                                              stringT                 InstanceType;
    stringT get_InstanceType() const
    {
        return m_strInstanceType;
    }

    void set_InstanceType(const stringT& value) 
    {
        m_strInstanceType = value;
    }


    
    PROPERTY((get = get_DestinationDir, put = set_DestinationDir))                                          stringT                 DestinationDir;
    stringT get_DestinationDir() const
    {
        return m_strDestinationDir;
    }

    void set_DestinationDir(const stringT& value) 
    {
        m_strDestinationDir = value;
    }

    
    PROPERTY((get = get_ErrorDir, put = set_ErrorDir))                                                      stringT                 ErrorDir;
    stringT get_ErrorDir() const
    {
        return m_strErrorDir;
    }

    void set_ErrorDir(const stringT& value) 
    {
        m_strErrorDir = value;
    }

    
    PROPERTY((get = get_OnFailureMoveToError, put = set_OnFailureMoveToError))                              bool                    OnFailureMoveToError;
    bool get_OnFailureMoveToError() const
    {
        return m_bOnFailureMoveToError;
    }

    void set_OnFailureMoveToError(const bool& value) 
    {
        m_bOnFailureMoveToError = value;
    }

    
    PROPERTY((get = get_SPDBConnectionString, put = set_SPDBConnectionString))                              stringT                 SPDBConnectionString;
    stringT get_SPDBConnectionString() const
    {
        return m_strSPDBConnectionString;
    }

    void set_SPDBConnectionString(const stringT& value) 
    {
        m_strSPDBConnectionString = value;
    }


    
    PROPERTY((get = get_SPFinalizeCDR, put = set_SPFinalizeCDR))                                            stringT                 SPFinalizeCDR;    
    stringT get_SPFinalizeCDR() const
    {
        return m_strSPFinalizeCDR;
    }

    void set_SPFinalizeCDR(const stringT& value) 
    {
        m_strSPFinalizeCDR = value;
    }
    
    
    PROPERTY((get = get_UploadTablesDBConnectionString, put = set_UploadTablesDBConnectionString))          stringT                 UploadTablesDBConnectionString;
    stringT get_UploadTablesDBConnectionString() const
    {
        return m_strUploadTablesDBConnectionString;
    }

    void set_UploadTablesDBConnectionString(const stringT& value) 
    {
        m_strUploadTablesDBConnectionString = value;
    }

    
    PROPERTY((get = get_TableNames, put = set_TableNames))                                                  mapStringT2StringT      TableNames;
    const mapStringT2StringT& get_TableNames() const
    {
        return m_mapTableNames;
    }

    void set_TableNames(const mapStringT2StringT& value) 
    {
        m_mapTableNames = value;
    }


    
    PROPERTY((get = get_CallFinalizeSP, put = set_CallFinalizeSP))                                          bool                    CallFinalizeSP;
    bool get_CallFinalizeSP() const
    {
        return m_bCallFinalizeSP;
    }

    void set_CallFinalizeSP(const bool& value) 
    {
        m_bCallFinalizeSP = value;
    }
    
    PROPERTY((get = get_NumberOfRetries, put = set_NumberOfRetries))                                        DWORD                   NumberOfRetries;
    DWORD get_NumberOfRetries() const
    {
        return m_unNumberOfRetries;
    }

    void set_NumberOfRetries(const DWORD& value) 
    {
        m_unNumberOfRetries = value;
    }

    
    PROPERTY((get = get_SleepTime, put = set_SleepTime))                                                    DWORD                   SleepTime;
    DWORD get_SleepTime() const
    {
        return m_unSleepTime;
    }

    void set_SleepTime(const DWORD& value) 
    {
        m_unSleepTime = value;
    }
    

    void operator= (const CDRFinalizerConfigData& ref)
    {
        m_strDestinationDir = ref.m_strDestinationDir;
        //m_vecSourceDirs = ref.m_vecSourceDirs;
        m_strErrorDir = ref.m_strErrorDir;
        m_bOnFailureMoveToError = ref.m_bOnFailureMoveToError;

        m_strSPDBConnectionString = ref.m_strSPDBConnectionString;
        m_strSPFinalizeCDR = ref.m_strSPFinalizeCDR;
        m_strUploadTablesDBConnectionString = ref.m_strUploadTablesDBConnectionString;
        m_mapTableNames = ref.m_mapTableNames;
        m_bCallFinalizeSP = ref.m_bCallFinalizeSP;
        m_unNumberOfRetries = ref.m_unNumberOfRetries;
        m_unSleepTime = ref.m_unSleepTime;
    }

private:
    stringT                         m_strInstanceType;
    //File
    stringT                         m_strDestinationDir;
    stringT                         m_strErrorDir;
    bool                            m_bOnFailureMoveToError;  

    //BD
    stringT                         m_strSPDBConnectionString;
    stringT                         m_strSPFinalizeCDR;
    stringT                         m_strUploadTablesDBConnectionString;
    mapStringT2StringT              m_mapTableNames;
    bool                            m_bCallFinalizeSP;
    DWORD                           m_unNumberOfRetries;
    DWORD                           m_unSleepTime;    
        
};

}}; //End Namespace
