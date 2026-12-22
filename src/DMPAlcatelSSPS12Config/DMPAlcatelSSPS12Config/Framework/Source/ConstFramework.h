#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif


namespace ServiceFramework {


#ifdef NO_SERVICE_CONTROL_TLB   
    enum eServiceStatus {
        eUnknown = 0,
        eStopped = 1,
        eRunning = 2,
        ePaused = 3,
        eIdle = 4
    } ;
#endif

    namespace ThreadMessages 
    {
        extern  DWORD const dwWM_TIMER_CHANGED              =WM_USER+64;
        extern  DWORD const dwWM_INIT_NOTIFICATION_MESSAGE  =dwWM_TIMER_CHANGED+1;

        extern  DWORD const dwWM_PAUSE_SERVICE          =WM_USER+128;
        extern  DWORD const dwWM_CONTINUE_SERVICE       =dwWM_PAUSE_SERVICE+1;
        extern  DWORD const dwWM_PAUSE_ALL_SERVICES     =dwWM_CONTINUE_SERVICE+1;
        extern  DWORD const dwWM_CONTINUE_ALL_SERVICES  =dwWM_PAUSE_ALL_SERVICES+1;

        extern  DWORD const dwWM_GET_SERVICE_STATUS     =dwWM_CONTINUE_ALL_SERVICES+1;
        extern  DWORD const dwWM_RESTART_SERVICE        =dwWM_GET_SERVICE_STATUS+1;
        
        extern  DWORD const dwWM_STOP_OPERATION         =dwWM_RESTART_SERVICE+1;
        extern  DWORD const dwWM_RUN_OPERATION          =dwWM_STOP_OPERATION+1;
        
    };

    namespace RunningConfig
    {
        static DWORD const dwTIME_TO_THREAD_DEATH           = 10000;
        static DWORD const dwSERVICE_THREAD_REPLY_TIMEOUT   = 30000;
    }
};