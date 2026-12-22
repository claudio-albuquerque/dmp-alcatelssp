//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Generic CDR WorkItem
//
// CREATED ON  : 03/09/2007 11:51:50
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
    Source_Wrappers/WRPwinstl_performance_counter.h
    Source_Utils/Memory/shared_buffer.h
*/

#include "Source_Wrappers/WRPwinstl_performance_counter.h"
#include "Source_Utils/Memory/shared_buffer.h"

#include "CDRDecoder.hpp.tmh"

namespace FrameworkDMP { namespace Decoder {

template<   typename    _TDecoder,
            typename    _TRequestType,   
            typename    _TDecoderTraits
>
class CDRDecoder
{
private:
    typedef typename _TDecoderTraits::InitConfig    InitData;
    typedef typename _TDecoderTraits::Config        ConfigData;

public:
    typedef _TRequestType RequestType;


public:
    CDRDecoder(void) throw()
    {
        CONCEPT_MUST_IMPLEMENT(_TDecoder::Initialize);
        CONCEPT_MUST_IMPLEMENT(_TDecoder::DecodeCDR);
    }

    ~CDRDecoder(void) throw()
    {
    }


    BOOL Initialize(void *pvParam) throw()
    {

        try {

            m_cDecodeInit=* (static_cast<InitData*> (pvParam));
            m_sConfigData = m_cDecodeInit.first->ReadData(); 

            m_cDecoder.Initialize( (const ConfigData&) m_sConfigData);

        }
        catch (std::exception e)
        {
            DoTraceMessage(FrameworkError,"Exception occurred during initialization...");
        	return FALSE;
        }
        return TRUE;
    }

    void Terminate(void* ) throw()
    {
    }

    void ExecuteTimeout(void * /*pvParam*/)
    {
        RUNTIME_ASSERT(FALSE);
        return;
    }

    void Execute(RequestType pRequestInfo,DWORD /*dwData*/, void * /*pvParam*/, OVERLAPPED * /*pOverlapped*/) throw()
    {
        using FrameworkUtils::Memory::shared_buffer;
        
        //m_cPerfCounter.start();

        if (NULL != get_buffer(pRequestInfo).get() ) {
           
            shared_buffer<BYTE> cBuffer = get_buffer(pRequestInfo);
            
            if (false == m_cDecoder.DecodeCDR (get_workitemtype(pRequestInfo), get_workitemsubtype(pRequestInfo), cBuffer ) ) {

                reset_buffer(pRequestInfo);
                
                DoTraceMessage(FrameworkError,"Unable to decode CDR, unknown or unsupported format Filename: %!WSTR! WorkGroup ID: %I64d WorkItem ID: %I64d",c_str_ptr(get_filename(pRequestInfo)),get_workgroupid(pRequestInfo),get_workitemid(pRequestInfo)); 
             
            } else {
                change_buffer (pRequestInfo, cBuffer );            
            }

        } else {
            //DoTraceMessage(FrameworkDebug,"Queued CDR has an invalid buffer");             
            
        }       

        m_cDecodeInit.second->CompletedDecoderWorkItem(pRequestInfo);

        
        //m_cPerfCounter.stop();        
        //DoTraceMessage(FrameworkInfo,"[Perf-Counter] Execute Decode of WorkGroup ID: %I64d WorkItem ID: %I64d in %I64d (ms)",get_workgroupid(pRequestInfo),get_workitemid(pRequestInfo),m_cPerfCounter.get_milliseconds() ); 

    }



private:
    InitData                                    m_cDecodeInit;
    ConfigData                                  m_sConfigData;
    _TDecoder                                   m_cDecoder;
    
    stlsoft::winstl_project::performance_counter    m_cPerfCounter;

};


}}; //END Namespace
