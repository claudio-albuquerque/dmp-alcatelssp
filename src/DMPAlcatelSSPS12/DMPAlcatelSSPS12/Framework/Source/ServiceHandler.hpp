//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Manages the service state [Pause, Continue, Stop, Run]
//
// CREATED ON  : 03/08/2007 18:11:28
//******************************************************************************

#pragma  once

#pragma warning (push)
#pragma warning (disable:6258) //TerminateThread() warning message

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        ConstFramework.hpp
        TypeTraits.h
*/



//#include <atlbase.h>

#include "ConstFramework.hpp"
#include "TypeTraits.h"

//TraceLog Message Definition
#include "ServiceHandler.hpp.tmh" 

namespace FrameworkService { namespace Shims {


//////////////////////////////////////////////////////////////////////////
//
// Regular service handler Shim that shims: 
//      - Time Events
//      - Message Events
//
//////////////////////////////////////////////////////////////////////////
    class TServiceHandler
    {
    public:

        template<class _TSrv> 
        static void RunEvent(typename TTypeTraits<_TSrv>::Ptr pService)
        {
            pService->RunOperation();
        }
        
        template<class _TSrv> 
        static bool MessageEvent(   const std::vector<typename TTypeTraits<_TSrv>::Ptr>& vecServiceList, 
                                    const MSG& msg, bool bRetVal)
        {
            switch(msg.message) 
            {

                //////////////////////////////////////////////////////////////////////////
            case WM_QUIT:
                {
                    DoTraceMessage(FrameworkDebug,"Recebido WM_QUIT (TMsgServiceHandler::MessageEvent)" );
                    vecHANDLE vecThreads;
                    for (unsigned n=0; n < vecServiceList.size(); ++n)
                    {
                        vecThreads.push_back(vecServiceList[n]->StopOperation());
                    }

                    DWORD dwRet=WaitForMultipleObjects((DWORD)vecThreads.size(),&vecThreads[0],TRUE,FrameworkRunningConfig::unTIME_TO_THREAD_DEATH*vecThreads.size());

                    if (dwRet==WAIT_TIMEOUT) {
                        for (vecHANDLE::iterator it=vecThreads.begin(), itEnd = vecThreads.end(); it != itEnd; ++it)
                        {
                            TerminateThread(*it,(DWORD)-9);
                        }
                    }
                    bRetVal=true;

                    return true;
                }

                //////////////////////////////////////////////////////////////////////////
            case ThreadMessages::unWM_RESTART_SERVICE:        //WM_RESTART_SERVICE:
                {	
                    DoTraceMessage(FrameworkDebug,"Recebido WM_RESTART_SERVICE (TMsgServiceHandler.MessageEvent)" );
                    vecHANDLE vecThreads;
                    for (unsigned n=0; n < vecServiceList.size(); ++n)
                    {
                        vecThreads.push_back(vecServiceList[n]->StopOperation());
                    }
                    DWORD dwRet=WaitForMultipleObjects((DWORD)vecThreads.size(),&vecThreads[0],TRUE,FrameworkRunningConfig::unTIME_TO_THREAD_DEATH*vecThreads.size());

                    if (dwRet==WAIT_TIMEOUT) {
                        for (vecHANDLE::iterator it = vecThreads.begin(), itEnd = vecThreads.end(); it != itEnd; ++it)
                        {
                            TerminateThread(*it,(DWORD)-9);
                        }
                    }

                    bRetVal=false;

                    return true;
                }

                //////////////////////////////////////////////////////////////////////////
            case ThreadMessages::unWM_PAUSE_SERVICE:          
                {
                    vecServiceList[msg.lParam]->PauseOperation();
                    PostThreadMessage((DWORD)msg.wParam,ThreadMessages::unWM_PAUSE_SERVICE,0,0);
                    break;

                }

                //////////////////////////////////////////////////////////////////////////
            case ThreadMessages::unWM_PAUSE_ALL_SERVICES:     
                {

                    for (unsigned n=0; n < vecServiceList.size(); ++n)
                    {
                        vecServiceList[n]->PauseOperation();
                    }

                    PostThreadMessage((DWORD)msg.wParam,ThreadMessages::unWM_PAUSE_ALL_SERVICES,0,0);
                    break;
                }
                //////////////////////////////////////////////////////////////////////////
            case ThreadMessages::unWM_CONTINUE_SERVICE:
                {
                    vecServiceList[msg.lParam]->ContinueOperation();
                    PostThreadMessage((DWORD)msg.wParam,ThreadMessages::unWM_CONTINUE_SERVICE,0,0);
                    break;
                }

                //////////////////////////////////////////////////////////////////////////
            case ThreadMessages::unWM_CONTINUE_ALL_SERVICES:  
                {
                    for (unsigned n=0; n < vecServiceList.size(); ++n)
                    {
                        vecServiceList[n]->ContinueOperation();
                    }
                    PostThreadMessage((DWORD)msg.wParam,ThreadMessages::unWM_CONTINUE_ALL_SERVICES,0,0);
                    break;
                }
            case ThreadMessages::unWM_GET_SERVICE_STATUS:     
                {
                    int nState=(int)vecServiceList[msg.wParam]->GetServiceState();
                    PostThreadMessage((DWORD)msg.lParam,ThreadMessages::unWM_GET_SERVICE_STATUS,(WPARAM)nState,0);
                    break;
                }

            default:
                break;
            }

            return false;
        }
    }; //end class

//////////////////////////////////////////////////////////////////////////
//
// Regular service handler: Handles Time Events and Message Events
//
//////////////////////////////////////////////////////////////////////////



}}; //END namespace


#pragma warning (pop)