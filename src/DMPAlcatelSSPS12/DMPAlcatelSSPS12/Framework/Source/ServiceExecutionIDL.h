
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkService { namespace WMI {

//
// Attributed IDL for ServiceExecution
//

[
    object,
    uuid("E9826E42-16F6-45A1-B551-38F48C65F196"),
    dual,	helpstring("IServiceExecution Interface"),
    pointer_default(unique)
]
__interface IServiceExecution : IDispatch
{
    [id(1), helpstring("method ExecuteFromHistory")] HRESULT ExecuteFromHistory([in] DWORD dw_service_id, [in] DWORD dw_command_id);
};


}}; //End Namespace