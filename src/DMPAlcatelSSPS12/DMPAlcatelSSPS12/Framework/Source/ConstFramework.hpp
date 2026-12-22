//******************************************************************************
// SRC-MODULE  : Framework 
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Framework Const Definitions
//
// CREATED ON  : 03/01/2007 19:19:43
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#include "ConstFramework.hpp.tmh"

namespace FrameworkService {
   

    namespace ThreadMessages 
    {
        static  uint32_t const unWM_TIMER_CHANGED              =WM_USER                     +64;
        static  uint32_t const unWM_INIT_NOTIFICATION_MESSAGE  =unWM_TIMER_CHANGED          +1;

        static  uint32_t const unWM_PAUSE_SERVICE              =WM_USER                     +128;
        static  uint32_t const unWM_CONTINUE_SERVICE           =unWM_PAUSE_SERVICE          +1;
        static  uint32_t const unWM_PAUSE_ALL_SERVICES         =unWM_CONTINUE_SERVICE       +1;
        static  uint32_t const unWM_CONTINUE_ALL_SERVICES      =unWM_PAUSE_ALL_SERVICES     +1;

        static  uint32_t const unWM_GET_SERVICE_STATUS         =unWM_CONTINUE_ALL_SERVICES  +1;
        static  uint32_t const unWM_RESTART_SERVICE            =unWM_GET_SERVICE_STATUS     +1;
        
        static  uint32_t const unWM_STOP_OPERATION             =unWM_RESTART_SERVICE        +1;
        static  uint32_t const unWM_RUN_OPERATION              =unWM_STOP_OPERATION         +1;        




//******************************************************************************
//CLASS     
//FUNCTION  StopMessagesExist
/*!
 \brief     Checks Thread Message Queue for the existence of Stop Messages. 
            All "Unknown" Messages in the queue will be removed.
  
 \return    inline bool - true if stop messages exist in the queue, false otherwise
 
 \note      None
 
 \author    claudio.albuquerque
 \date      03/02/2007 18:03:15
*/
//******************************************************************************
        inline bool StopMessagesExist(void)
        {

            MSG msg;
            while (PeekMessage(&msg,NULL,0,0,PM_NOREMOVE)!=0)
            {
                switch(msg.message) 
                {
                    case unWM_STOP_OPERATION:
                    case WM_QUIT:
                        {
                            DoTraceMessage(FrameworkDebug,"Mensagem STOP_OPERATION ou WM_QUIT foi detectada" );                
                            return true;
                        }

                    case unWM_PAUSE_ALL_SERVICES:
                    case unWM_PAUSE_SERVICE:
                        {
                            DoTraceMessage(FrameworkDebug,"Mensagem WM_PAUSE_SERVICE foi detectada" );                
                            return true;
                        }

                    default:
                        {
                            GetMessage(&msg,NULL,0,0);
                            DoTraceMessage(FrameworkWarn,"Lida Mensagem desconhecida na Thread, que nao será processada %X",msg.message );
                        }
                }//switch

            } //while

            return false;
        }


  
    
    
    
    };



    /*! \TODO : Eliminar isto quando as interfaces do monitoring forem eliminadas da framework */
#ifdef NO_SERVICE_CONTROL_TLB   
    enum eServiceStatus {
        eUnknown = 0,
        eStopped = 1,
        eRunning = 2,
        ePaused = 3,
        eIdle = 4
    } ;
#endif

};