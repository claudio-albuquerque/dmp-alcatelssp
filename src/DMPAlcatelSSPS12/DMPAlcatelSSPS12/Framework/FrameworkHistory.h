#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkService {

//
// Definicões relativas a Shims, Venners, Bolt-Ins, Concepts encontram-se no ficheiro FrameworkConcepts.txt
//
//

extern const __declspec(selectany) wchar_t szFrameworkVersion[]		=   {_T("Framework Versao 5.0.1")};

/*

[===Acrescimos/Alteracões ===]

- Alteração do paremetro por defeito das classes de leitura Binary


[Framework-DMP]
- Adição de suporte para utilizar TON na classificação dos números telefónicos.
- Acréscimo de um Finalizer Extendido


[====Breaking Changes=====]

*/




/*
extern const __declspec(selectany) wchar_t szFrameworkVersion[]		=   {_T("Framework Versao 5.0.0")};



[===Acrescimos/Alteracões Externas===]

- Criação de data readers para o ASN1 - BER
- Reformulação/Uniformação das classes de leitura BCD e Binary
- Criação dos #defines helpers para de geração de código automática pelo preprocessador [Generic_Action_Maps.h]
- Criação da classe shared_buffer_view que faz uma view sobre um buffer fazendo uso da classe shared_ptr<>.
- Criação do functor ResourceRelease::FileMapping para permitir o libertar de um recurso do tipo File Map
- Adição do suporte para utilizar o FastFormat da STLSoft.
- Criação de uma classe RIIA que aglomera todas a initializações globais da framework (DMPSingletons, FastFormat init)

[Framework-DMP]
- Activities dos CDRWorkItems passam a ser geridas internamente.
- Buffer passa a ser gerido por shared_buffer<> para evitar alocações e cópias de memória desnecessárias.

[====Breaking Changes=====]
 - Eliminação dos deprecates introduzido na versão anterior.
 - Substituição do ZIP & UNZIP por uma Lib
 - Parte da Framework [FrameworkDMP] passa a depender de classes do TR1 do C++ (shared_ptr<>) [for VS2005 & VS2003 use Boost TR1 VC2008 use feature pack]


*/


/*
extern const __declspec(selectany) wchar_t szFrameworkVersion[]		=   {_T("Framework Versao 4.5.0")};
[===Acrescimos/Alteracões Externas===]

- Alteração das classes de criação de serviços com o objectivo de simplificar/uniformizar a forma de criar serviços com N tipos de instâncias. 
- Manutenção das classes antigas embora estejam marcadas como deprecated gerando desta forma multiplos Warnings
- Acréscimo de classe genérica para lidar com ficheiros FileListManager<>
- Acréscimo de classe genérica simples para lidar com strings com tokens StringList<>
- Alteração da Framework_DMP para permitir mais controlo sobre os parametros da SP na classe xxxxFinalizer
- Restruturação das directorias. Move de alguns ficheiros na Source para a directoria Source_Utils.
- Restruturação de dependencias para permitir o uso das classes utilitarias da Framework com minimos problemas. 
- Acréscimo dos seguintes defines:
    - USE_STLSOFT       - use stlsoft string shims globally
    - USE_LOKI          - define STATIC_ASSERT that's defined based on LOKI_STATIC_CHECK
    - USE_WINHOARD      - import winhoard library
    - USE_WINHARD       - import winhard library
- Acréscimo de um controlador genérico de IDs (global e ou local) [usado na Framework_DMP / FileID] 
- Suporte no Registry para MULTI_SZ
- Acréscimo da classe ConnectionString como helper para decifrar connection strings.

[====Breaking Changes=====]

- Método Initialize do Serviço passa a receber 4 parametros, tendo sido acrescentado o parametro referente ao tipo de instância.
  Ex: bool Initialize(DWORD dw_ID,const CString& str_ID,const CString& str_instance_type,const CString& str_reg_key)


*/
//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 4.0.0
//
//////////////////////////////////////////////////////////////////////////

/*
extern const __declspec(selectany) wchar_t szFrameworkVersion[]		=   {_T("Framework Versao 4.0.0")};

[====Bug Fix====]

- Implementacao de chamadas via "RAII" aos métodos EndOperation e OpFinalize, aonde as chamadas passam a serem sempre efectuadas.



[===Acrescimos/Alteracões Externas===]

- Adicao de namespace FrameworkTypes aonde sao definidos: 
    - Tipos simples usados na Framework (ex: sint8_t, uint_8_t, etc.).
    - Tipos compostos (ex: mapCString2CString, etc.).

- Adicao do método FrameworkUtils::ResolveServiceDirectory() para obtencao da directoria do servico.

- Adicao do método FrameworkUtils::ResolveServiceName() para obtencao do nome do servico mediante o PID.

- Adicao da classe FrameworkUtils::OLEDB::TScopedClass<classe_oledb> implementa os método Exec(...) que chama o Open/OpenAll
    da classe_oledb, no entanto implementado já retentativas. No caso de sucesso de execucao do método Exec(...) faz Close/Closeall no destructor

- Adicao da classe FrameworkUtils::DataVenners::TArray implementa um Venner sobre um array de C++. Implementado os operadores de concatenacao, 
    atribuicao e indexagem sobre o array, fazendo sempre validacao de limites criando uma excepcao out_of_range quando estes sao ultrapassados.

- Adicao da classe FrameworkUtils::DataVenners::TStringArray implementa um Venner sobre uma string de C++. Deriva publicamente do Venner TArray
    adicionando suporte para a class CString.


- Melhoramentos de algumas classes referentes ao SQL Fast Load Rowset   
    - TOLEDBType    - Classe aglutinada dentro do DBType
    - DBType        - Eliminacao de construtores genéricos, para evitar especificacao erradas. 
    - CGenericDirectAccessor & CGenericDirectAccessorMultiTable - Suporte genérico para o Concept implementado no ficheiro FastRowsetDBMapping.h    

- Criacao de helpers de definicao do mapeamento entre uma classe C++ e uma tabela da base de dados (FastRowsetDBMapping.h)

- Acrescimo de suporte para construcao de DMPs, levando à criacao do namespace FrameworkDMP e à adicao de :
    - classes referentes às SP de: 
        - Caching [CSP_Get_PhoneCache, CSP_Get_PlanoDeNumeracao, CSP_GetDateCache].
        - Finalizacao [CSP_ImporterFinalizer].
        - FileDescriptor [CSP_GetLastFileID].
    
    - classes genéricas de caching
        - Adicao da classe FrameworkUtils::Search::TStringTreeSearch<_TDataElement> que implementa um algoritmo de procura de strings, via especificidade.
        - Adicao das classes no namespace FrameworkDMP::Cache

    - classes especificas às diversas Caches
    
    - classe genérica de especificacao de CDRs
    - classe genérica de descodificacao
    - classe genérica de finalizacao   


- Alteracao da Framework para suportar as alteracões futuras, por exemplo:
    - SQLAnywhere no loop de execucao
    - Interfaces WMI

[====Breaking Changes=====]

- Organizacao das definicões de criacao de servicos da Framework, estando separadas pelos namespaces FrameworkPRV, FrameworkDMP e FrameworkRAW
- Na implementação de um serviço o StoreBulkData passa a receber o container [const DataContainer& _ref].
- Alteracao da estrutura de criacao de servicos para poder suportar os itens mencionados. Passando a se usar helpers 
    que estao criados na FrameworkService::ServiceDefinitions::{SingleService,BulkService}.
- Alteracao do namespace DataConversion para ConversionShims.
- Eliminacao da classe ThreadCreateEx, visto nao estar a ser usada nem haver previsões de utilizacao.
- Eliminacao dos Deprecrates das versões anteriores da Framework.

[===Acréscimos/Alteracões Internas====]

- Alteracões estéticas e organizacionais: 
    - Nomenclatura dos nomes das definicões dos servicos.
    - Organizacao das classes pelos namespaces.
    - Nome dos ficheiros passam a estar dividos entre .h e .hpp
        - .h    - Ficheiros de declaracoes e ou Código MUITO Simples, aonde nao é gerado log.
        - .hpp  - Ficheiros com declaracões e/ou implementacões aonde é gerado log.
    - Ficheiros comecam a estar divididos por subdirectorias.

- Integracao na Framework com novo Log (WPP + ETW).
- Método GetID() do ServiceData do servico passou a ser opcional, se existir é usado para logging.
- Implementacao da ideologia ServiceTraits que permite melhor espansibilidade à Framework aonde é utilizada para supportar Servicos Simples, Servicos Bulk e DMPs.
- Alteracao da Framework para suportar Servicos Bulk.
- TServiceHandler passou a ser uma classe pura Shim.



*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 3.5.0
//
//////////////////////////////////////////////////////////////////////////

//extern const __declspec(selectany) wchar_t szFrameworkVersion[]		=   {_T("Framework Versao 3.5.0")};

/*
- Adicao da condicao caso todos os comandos sejam executados com erro, entrar para o ciclo de pooling
- Adicao de standard simple types to the common definitions
- Adicao da #pragma deprecates ao código deprecated pelas implementacões do Loki.
- Definicao do novo global service type RawServiceSingleType.
    -MessageAndTimer
    -Message
    -ManagedMessageAndTimer
    -ManagedMessage

- Acréscimo da classe TAsyncNotifierHelper que implementa RAII na utilizacao de um TAsyncNotifier.
- Criacao da classe CInterlockedIntrinsic para encapsular as especifidades do uso do IntrinsicInterlock.
- Actualizacao das classes referentes à gestao do estado do servico (ServiceFramework::ServiceState) alteradas.
para usar o IntrinsicInterlock e criacao de threads via a classe Thread<>.
- Classe TException agora deriva sempre de std::exception; Implementacao do método virtual what() da std::exception.
- Adicao à classe CConverter das transformacões de CString(W/A) para CString, devido a programacao genérica.

[BUG-FIX] - Inicializacao do Provider de criptografia das classes THash<> & TCrypt3DES<>

*/


//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 3.0.0
//
//////////////////////////////////////////////////////////////////////////

//    extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 3.0.0")};

/*
- Adicao da Libraria Loki v 0.15 à Framework
- Adicao da #pragma deprecates ao código deprecated pelas implementacões do Loki
- Adicao do Memory Manager Hoard

- Alteracao da ThreadCreate para em vez de ter uma especializacao ter duas implementacões com nomes distintos
    - ThreadCreate
    - ThreadCreateEx
- Acréscimo de policies as classes ThreadCreate.. que permite correr código da policie na inicializacao e finalizacao da thread
- Policie por defeito do ThreadCreate.. cria uma Thread Local Heap e uma implementacao do Heap Manager para CString.

- Acréscimo à Framework de classes para permitirem realizar SQL Fast Load Rowset
    - CDataSourceEx - Extensao à classe CDataSource para permitir ser usado pelas classes CRowsetFastLoad & CRowsetFastLoadMultiTable
    - TOLEDBType    - Helper classe para permitir resolver um tipo para um DBType
    - CDBType       - Classe que permite uma representacao genérica de uma coluna de uma tabela
    - CGenericDirectAccessor & CGenericDirectAccessorMultiTable - Classe que realiza o bind dos campos aos elementos da tabela.
    - CRowsetFastLoad & CRowsetFastLoadMultiTable   - Classes que encapsulam o acesso à interface IRowsetFastLoad

*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 2.0.0
//
//////////////////////////////////////////////////////////////////////////

//    extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 2.0.0")};

/*
- Estruturacao das classes debaixo do namespace ServiceFramework por namespaces correspondentes com a finalidade destas

- Acréscimo do namespace FrameworkUtils::API::Syncronization, com o mapeamento para a API que permite 
utilizar as permitivas de sincronizacao referentes ao lock Multi Reader Single Writer (MRSW).
- Acréscimo de classes ao namespace FrameworkUtils::Syncronization para "gerir" locks MRSW
    - CMRSWAutoInit
    - CMRSWExclusiveLock
    - CMRSWSharedLock

- Acréscimo à Framework da directoria Source_XML mapeado para o namespace MarkupXML, com as classes que permitem lidar com XML 
    - CMarkup       - Uso das classes ATL/MFC (CString,...)
    - CMarkupSTL    - Uso das classes da STL (std::string,...)
    - CMarkupMSXML  - Interface com o component COM MSXML

- Acréscimo à Framework da directoria Source_ZIP mapeado para o namespace ZIPUtils, com as funcões que permitem lidar com ficheiros ZIP
    - zip.h / zip.cpp       - Funcões para realizar o ZIP a um ficheiro(s) ou conjunto de dados.
    - unzip.h / unzip.cpp   - Funcões para realizar o UNZIP a um ficheiro(s) ou conjunto de dados.

*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 1.2.0
//
//////////////////////////////////////////////////////////////////////////
//extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 1.2.0")};
/*
- Adicao do namespace FrameworkUtils::Threads e respectivamente da classe utilitária de criacao de Threads: Thread<>

- Classe TEncodeBase64 implementa as sua própria codificacao/descodificacao de BASE64, esta funcionalidade foi retirada do ATL 7.1.
  (Foi tomada esta opcao porque foi verificada que a versao das funcões que vêm com o ATL 8.0 apresentam problemas.)

- Retirada a funcao DumpRecords do namespace FrameworkUtils::OLEDB
- Melhorada a funcao TraceErrorRecords do namespace FrameworkUtils::OLEDB

- Criacao da classe CAutoLock<T,LockClass> no namespace FrameworkUtils::Synchronization. Criacao da ideologia da classe 
archtype de sincronizacao.
- Criacao da classe CInterlockedIntrinsicLock no namespace FrameworkUtils::Synchronization seguindo o archtype de 
sincronizacao requerido pela classe CAutoLock
- Alteracao da classe CCriticalSectionLock no namespace FrameworkUtils::Synchronization seguindo o archtype de 
sincronizacao requerido pela classe CAutoLock

- Acréscimo da classes genéricas de conversao de dados de e para string ao namespace FrameworkUtils::DataConvertion
    - CConverter - Classe com funcões utilitárias para conversao de tipos básicos
    - CDBConverter - Classe com funcões utilitárias para conversao de tipos básicos e tipos usados pela Base de Dados.
*/


//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 1.1.2
//
//////////////////////////////////////////////////////////////////////////
//extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 1.1.2")};
/*
- Alteracao da forma como os eventos de modificacao do registry sao tratados. 
    - Passa a existir uma classe estática que cria uma thread por tipo de evento de monitorizacao que recebe 
    os eventos e os dispara para as diversas classes derivadas.
*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 1.1.1
//
//////////////////////////////////////////////////////////////////////////
//extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 1.1.1")};
/*
- Correccao de um Bug na construcao de um "Dual Service"
*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 1.1.0
//
//////////////////////////////////////////////////////////////////////////
//extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 1.1")};
/*
- Novo namespace FrameworkUtils
- Exceptions
- Synchronization
- Threads
- Criacao de servicos com classes de dados diferentes
- Implementacao da encriptacao da To-Be
*/

//////////////////////////////////////////////////////////////////////////
//
//      Framework Versao 1.0.0
//
//////////////////////////////////////////////////////////////////////////
//extern const __declspec(selectany) TCHAR szFrameworkVersion[]		=   {_T("Framework Versao 1.0")};
/*
 - Criacao da Framework
*/

};