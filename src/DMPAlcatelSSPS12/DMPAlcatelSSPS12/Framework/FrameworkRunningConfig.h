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


namespace FrameworkRunningConfig
{
//General Framework
    static uint32_t const unTIME_TO_THREAD_DEATH                             = 10000;
    static uint32_t const unSERVICE_THREAD_REPLY_TIMEOUT                     = 30000;
    static uint32_t const unDEFAULT_DATABASE_NUMBER_OF_RETRIES               = 3;
    static uint32_t const unDEFAULT_DATABASE_SLEEP_TIME                      = 2000;


    namespace DMP {        

        namespace Files {
            //! File Extensions [used in DMP service and class CDRFinalizer]
            static TCHAR const szIN_PROCESSING_ADD_EXTENSION[]              =   _T(".inproc");
            static TCHAR const szPROCESSED_ADD_EXTENSION[]                  =   _T(".done");
            static TCHAR const szERROR_ADD_EXTENSION[]                      =   _T(".error");
            static TCHAR const szREPORT_ADD_EXTENSION[]                     =   _T(".report");
        }

        namespace Cache {        
            //! Size of the Data Strings of the DMP Cache [used in class CNumberingPlanData, class CPhoneNumberData, Func ClassifyNumberInOrigDest]
            static size_t const unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE  =   16;
        }

        namespace Stages {
            static uint32_t const   unMAX_THREADS_PER_INSTANCE                =   256;
            static sint32_t const   unDEFAULT_NUMBER_OF_THREADS_INTERPRETER   =    -1;
            static sint32_t const   unDEFAULT_NUMBER_OF_THREADS_BD            =     1;

        }


    }


}

