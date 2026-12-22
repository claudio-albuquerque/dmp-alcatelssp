

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkService { namespace WMI {
//
// Atributed IDL for ServiceHistory
//

[
    export,
    uuid("BBD01337-2480-4e29-B0B6-72A0BEB8383A")
]
struct  sCommandHistoryData
{
    long   ID;
    long   AccaoID;
    //BYTE   ServiceID[16];
    BSTR   MainKey;
    BSTR   Operacao;
    BSTR   Parametros;
    BSTR   Comando;
    BSTR   Resposta; 
	BSTR   Comentario;
    long   Estado;
    long   PrimeiraExecucao;
    long   UltimaExecucao;
    long   Rexecucoes;
    long   UserID;
    long   LastUpdate;
};

// ICommandsHistory
[
    object,
    uuid("6144AFC9-B048-4EC9-B798-CA3A46BD29BA"),
    helpstring("IServiceHistory Interface"),
    pointer_default(unique)
]
__interface IServiceHistory : IUnknown
{
    [id(1), helpstring("method GetCommandHistoryData")] HRESULT GetCommandHistoryData([in] DWORD dw_service_id,[in] DWORD dw_start_time, [in] DWORD dw_end_time, [out] DWORD* pdw_size, [out,size_is(,*pdw_size)] sCommandHistoryData** pps_data);
};

}}; //End Namespace