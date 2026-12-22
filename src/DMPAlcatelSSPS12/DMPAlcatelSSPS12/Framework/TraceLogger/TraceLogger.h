#pragma once

#include "implicit_link.h"

#include <vector>
#include <Wmistr.h>
#include <Evntrace.h>


#ifndef DECLTraceLogger
    #define DECLTraceLogger   
#endif

#define DEFAULT_TRACELOGGER_TRACE_FLAGS      0x00FFFFFF
   

namespace TraceLogger {

    DECLTraceLogger typedef std::vector<TRACE_GUID_PROPERTIES>  vecTraceGUIDProperties;

    //class DECLTraceLogger std::wstring;

    DECLTraceLogger  void     QueryRegisteredTraceGuids(OUT vecTraceGUIDProperties& vec_registered_guids);

    DECLTraceLogger  std::wstring  BuildStartBanner(IN LPCWSTR str_product_name);

    DECLTraceLogger  std::wstring  DumpTraceEventData(IN const PEVENT_TRACE_PROPERTIES pTraceProps);

    DECLTraceLogger  std::wstring  QueryTracingSession(IN LPCWSTR lpszSessionName);

    DECLTraceLogger  std::wstring  QueryKernelTracingSession();


    class TracingSession;

    class DECLTraceLogger ETLFile
    {
    public:
        ETLFile();
        ~ETLFile(void);

        enum FileCreation   {eDailly ,eWeekly/*TODO  eMonthly  */ };

// 
// 
//         struct ConfigData 
//         {
//             DWORD dwFlag;   EVENT_TRACE_FILE_MODE_APPEND, 
//                             EVENT_TRACE_FILE_MODE_CIRCULAR      MaximumBuffers, 
//                             EVENT_TRACE_FILE_MODE_NEWFILE       MaximumFileSize and filename with %d
//                             EVENT_TRACE_FILE_MODE_PREALLOCATE   Alocates  the MaximumFileSize,
//                             EVENT_TRACE_FILE_MODE_SEQUENTIAL    Stops when reaches  MaximumFileSize,
//                             BufferSize,
//                             FlushTimer,
//                             ClientContext,
// 
//             DWORD dwValue;
//         }
// 
//         vector<ConfigData> MakeCircularConfig(DWORD dw_max_file_size);
//         vector<ConfigData> MakeCircularConfig(DWORD dw_max_file_size);
//        bool Initialize(LPCWSTR sz_product_name,LPCWSTR sz_file_prefix,LPCWSTR sz_registry_key,vector<ConfigData> overide_config, 
       
        bool Initialize(const GUID guid_product_name,LPCWSTR sz_file_prefix, LPCWSTR sz_registry_key,FileCreation e_file_creation = eDailly);
        bool Initialize(LPCWSTR sz_product_name,LPCWSTR sz_file_prefix, LPCWSTR sz_registry_key,FileCreation e_file_creation = eDailly);
        bool Initialize(LPCWSTR sz_product_name,LPCWSTR sz_file_prefix, LPCWSTR sz_file_dir,ULONG un_validity_days, FileCreation e_file_creation = eDailly);
        bool Initialize(const GUID guid_provider,LPCWSTR sz_file_prefix,LPCWSTR sz_file_dir,ULONG un_validity_days, FileCreation e_file_creation = eDailly);
        bool Initialize(const GUID guid_provider);

        void Finalize();

        ULONG StartSession(LPCWSTR sz_session_name, LPCWSTR sz_registry_key = NULL,
                          ULONG log_file_mode = EVENT_TRACE_FILE_MODE_SEQUENTIAL | EVENT_TRACE_USE_LOCAL_SEQUENCE | EVENT_TRACE_PRIVATE_LOGGER_MODE | EVENT_TRACE_USE_PAGED_MEMORY);
        
        ULONG StartRTSession(LPCWSTR sz_session_name, ULONG trace_flags = 0x00FFFFFF);

        ULONG AddTrace(const GUID guid_provider, ULONG trace_flags = DEFAULT_TRACELOGGER_TRACE_FLAGS);

        void StopSession();


    private:
        bool    QueueTimedExecutions(FileCreation new_file_creation);
        ULONG   StartNewFile();
        ULONG   RemoveOldFiles();
        
        static VOID CALLBACK StartNewFileThreadShim(PVOID lpParameter,BOOLEAN TimerOrWaitFired);
        static VOID CALLBACK RemoveOldFilesThreadShim(PVOID lpParameter,BOOLEAN TimerOrWaitFired);

    private:        

        ULONG               m_unLogNDays;
        
        bool                m_bInitialized;
        GUID                m_guidProvider;

        CString             m_strFileName;
        CString             m_strFileDir;
        CString             m_strFileMask;
        CString             m_strLastFileName;
        //DWORD               m_unLastFileNameCount;

        HANDLE              m_hNewFileTimer;
        HANDLE              m_hOldFileTimer;
        HANDLE              m_hTimerQueue;
        TracingSession*     m_pLogger;
    };



};
