#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkService { namespace WMI {

//
// Attributed IDL for ServiceControl interface
//
//

[
    export,
    uuid("7D76DB82-FDD9-4951-B709-21DFF39DB23D")
]
struct  sServiceTable{
    BSTR    bstrServiceName;
    BSTR    bstrModule;
    BSTR    bstrOsService;
    DWORD   dwIndex;
};

[
    export,
    uuid("7D76DB83-FDD9-4951-B709-21DFF39DB23D")
]
enum  eServiceStatus{
    eUnknown,eStopped,eRunning,ePaused,eIdle
};

// IServiceControl
[
    object,
    uuid("C84B0747-8927-4474-852F-D8E467835A16"),
    helpstring("IServiceControl Interface"),
    pointer_default(unique)
]
__interface IServiceControl : IUnknown
{
    [helpstring("method GetAllServices")] HRESULT GetAllServices([out,satype(struct sServiceTable)] SAFEARRAY **pps_service_table);
    [helpstring("method PauseService")] HRESULT PauseService([in] DWORD dw_service_id);
    [helpstring("method ContinueService")] HRESULT ContinueService([in] DWORD dw_service_id);
    [helpstring("method PauseAllServices")] HRESULT PauseAllServices(void);
    [helpstring("method ContinueAllServices")] HRESULT ContinueAllServices(void);
    [helpstring("method GetServiceStatus")] HRESULT GetServiceStatus([in]DWORD dw_service_id,[out] eServiceStatus* e_status);
};

}}; //End namespace