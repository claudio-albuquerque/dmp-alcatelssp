
#pragma  once

//
//-----------------------------------------------------------------------------------------------------------------------------------
//  #define                                 Acccao
//-----------------------------------------------------------------------------------------------------------------------------------
//
// NO_SERVICE_CONTROL_TLB               - Nao definicao de interfaces de comunicacao com o servico (IServiceControl)
// NO_SERVICE_DEFINITIONS               - Nao inclusão das classes de serviços 

// PRV_SERVICE
// DMP_SERVICE
// RAW_SERVICE
//
// DEVELOPMENT_PATTERNS
//
// SRV_REGISTRATION_MANAGMENT_HELPER    - Classe utilitaria referente ao registro das Interfaces no Monitoring
// REGISTRY_MAPPER                      - Classes Referente à leitura de valores do registry 
// INSTANCE_MANAGER                     - Classes Referente ao gestor dinamico de instancias
// SERVICE_HANDLER                      - Classes Referente às classes base dos tipos de instancia
// FRAMEWORK_OLEDB_FASTROWSET           - Classes referentes ao SQL Rowset Fast Load
// 
// FRAMEWORK_UTILS                      - Classes utilitárias
//  - FRAMEWORK_UTILS_CLI                   - Classes utilitarias para CLI/C++
//  - FRAMEWORK_UTILS_THREADS               - Classes utilitarias para a criacao de threads 
//  - FRAMEWORK_UTILS_SYNCRONIZATION        - Classes utilitarias referentes a sincronizacao 
//  - FRAMEWORK_UTILS_POOL_THREAD           - Classes referentes a Pools de threads.
//  - FRAMEWORK_UTILS_POOL_MEMORY           - Classes referentes a Pools de memoria.
//  - FRAMEWORK_UTILS_EXCEPTION             - Classes genéricas para encapsular excepcões
//  - FRAMEWORK_UTILS_DATACONVERSION        - Classes utilitarias para a conversao de dados de e para CStrings
//  - 
//
// USE_WINHARD                          - Linkagem com a Hard Memory Manager directamente
//
// USE_WINHOARD                         - Linkagem com a Hoard Memory Manager directamente
//                                          Links directly with the libhoard DLL. This approach is simple, but only suitable for small applications, 
//                                          since it will not affect malloc calls in any other DLL you might load.  
//
// USE_LOKI                             - Fazer o #include dos ficheiros referentes ao Loki
//
// USE_STLSOFT                          - Fazer o #include dos ficheiros referentes à Libraria STLSoft
//
// USE_STLSOFT_FASTFORMAT               - Fazer o #include dos ficheiros referentes à Libraria STLSoft::FastFormat
//

//////////////////////////////////////////////////////////////////////////
//
//  Framework Minimum Requirements to compile against
//
//////////////////////////////////////////////////////////////////////////
#if _WIN32_WINNT < 0x0500
    #error Requisito Framework: Define _WIN32_WINNT tem que ser versao 0x0500 ou superior
#endif

#ifndef UNICODE
    #error Requisito Framework: Projecto tem que ser compilado em UNICODE
#endif

#ifdef FRAMEWORK_UNMANAGED 
    #ifdef _MANAGED
        #pragma managed(push, off)
    #endif
#endif

//////////////////////////////////////////////////////////////////////////
//
//  Solve issues that exists between VC 7.1 and VC 8.0
//
//////////////////////////////////////////////////////////////////////////

//Issues with VC++ 7.1 and earlier
#if defined(_MSC_VER) && (_MSC_VER <= 1310)
    //Compatibility issue, does not solve all of the issues, but solves the issues regarding the Framework
    #define _stscanf_s       _tscanf     

    #pragma warning(disable : 4995) 
#endif

//Issues with VC++ 8.0
#if defined(_MSC_VER) && (_MSC_VER == 1400)

#pragma function(strcmp) //Workarround for: KB 98890.  VS 2005: Performance Problem with Compiler Intrinsic of strcmp  

#endif

//New stuff with VC++ 8.0
#if defined(_MSC_VER) && (_MSC_VER >= 1400)

    #include <intrin.h>

    #pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchange)

#endif

//////////////////////////////////////////////////////////////////////////
//
//  Project configuration information, verification and validation
//
//////////////////////////////////////////////////////////////////////////
#ifdef _DEBUG
    #pragma message ("---> Debug Build")
    #pragma message ("    ---> Include <atldbgmem.h> to Debug Memory allocations")    
    //#include <atldbgmem.h> 
#endif

#ifdef _MANAGED
    #pragma message ("---> Using Managed Compilation (/clr*** switch enabled)")
    #pragma message ("    ---> Including <gcroot.h>")
    #pragma message ("    ---> Including \"Source/CLIUtils.h\"")

    #include <gcroot.h>

#endif

#ifdef _OPENMP
    #pragma message ("---> Using OpenMP")
#endif

#if defined(_DEBUG) & !defined(__MSVC_RUNTIME_CHECKS)
    #pragma message ("---> Runtime Checks are enable (/RTC flag)")
#else
    #pragma message ("---> Warning: Runtime Checks are DISABLE (/RTC flag)")
#endif

#ifdef _MSC_EXTENSIONS
    #pragma message ("---> Microsoft Language Extensions are enable (/Ze flag)")
#else
    #pragma message ("---> WARNING: Microsoft Language Extensions are DISABLE (/Ze flag)")    
#endif


#ifndef _CPPRTTI
    #error Run-Time Type Information not enabled
    // Enable Run-Time Information in Properties
#endif


#ifndef _CPPUNWIND
    #error Exception Handling not enabled
#endif




    


//////////////////////////////////////////////////////////////////////////
//
//  Static Always
//
//////////////////////////////////////////////////////////////////////////

#include "FrameworkHistory.h"
#include "FrameworkCommonTypes.h"

using namespace FrameworkTypes;

#include "FrameworkRunningConfig.h"

// Include 
//#include "FrameWork/Source/Policy_functor.h"




//////////////////////////////////////////////////////////////////////////
//
//  Hoard Memory Manager
//
//////////////////////////////////////////////////////////////////////////

#if defined(USE_WINHOARD) || defined(USE_WINHARD)
    #include "Hoard/implicit_link.h"
#endif

//////////////////////////////////////////////////////////////////////////
//
//  Frameworks includes
//
//////////////////////////////////////////////////////////////////////////

#ifdef DMP_SERVICE
    //
    // Framework Customization
    //
    #define USE_LOKI
    #define USE_STLSOFT
    //#define USE_STLSOFT_FASTFORMAT

    #define SRV_REGISTRATION_MANAGMENT_HELPER
    //#define UDT_SAFE_ARRAY_HELPER

    #define REGISTRY_MAPPER
    #define INSTANCE_MANAGER
    #define SERVICE_HANDLER

    #define FRAMEWORK_UTILS_POOL_THREAD
    #define FRAMEWORK_UTILS_THREADS
    #define FRAMEWORK_UTILS_SYNCRONIZATION
    #define FRAMEWORK_UTILS_OLEDB
    #define FRAMEWORK_UTILS_EXCEPTION
    #define FRAMEWORK_UTILS_DATACONVERSION

    #define FRAMEWORK_OLEDB_FASTROWSET
    //
    // Framework DMP Customization
    //
    #define FRAMEWORKDMP_SINGLETONS_CACHE_ALL
#endif

#ifdef PRV_SERVICE
    //
    // Framework Customization
    //
    #define USE_LOKI
    #define USE_STLSOFT

    #define SRV_REGISTRATION_MANAGMENT_HELPER
    #define UDT_SAFE_ARRAY_HELPER
   
    #define FRAMEWORK_UTILS_THREADS
    #define FRAMEWORK_UTILS_SYNCRONIZATION
    #define FRAMEWORK_UTILS_OLEDB
    #define FRAMEWORK_UTILS_EXCEPTION
    #define FRAMEWORK_UTILS_DATACONVERSION

    #define REGISTRY_MAPPER
    #define INSTANCE_MANAGER
    #define SERVICE_HANDLER
#endif

#ifdef RAW_SERVICE
    //
    // Framework Customization
    //
    #define USE_LOKI
    #define USE_STLSOFT

    #define SRV_REGISTRATION_MANAGMENT_HELPER
    #define UDT_SAFE_ARRAY_HELPER

    #define REGISTRY_MAPPER
    #define INSTANCE_MANAGER
    #define SERVICE_HANDLER

    #define FRAMEWORK_UTILS_THREADS
    #define FRAMEWORK_UTILS_SYNCRONIZATION
    #define FRAMEWORK_UTILS_OLEDB
    #define FRAMEWORK_UTILS_EXCEPTION
    //#define FRAMEWORK_UTILS_DATACONVERSION
    
#endif



//////////////////////////////////////////////////////////////////////////
//
//  MACROS 
//
//////////////////////////////////////////////////////////////////////////

//! Usage: RUNTIME_ASSERT ( condition ) 
//! Output: if condition == false then RAISE ASSERT
#define     RUNTIME_ASSERT                                  ATLASSERT

//! Usage: STRINGGIZING ( condition )
//! Output: 
#define     STRINGIZING2(x)                                 #x
#define     STRINGIZING(x)                                  STRINGIZING2(x)

//! Usage: PROPERTY ( (get = getprop, put = putprop) ) int the_prop;
#define     PROPERTY( PROP )                                __declspec(property PROP ) 

#define     COMPILE_MESSAGE(_STR_)                          message(_STR_)



//////////////////////////////////////////////////////////////////////////
//
//  Loki Includes
//
//////////////////////////////////////////////////////////////////////////
#ifdef USE_LOKI

    //Use Loki static_check for compile time assertions
    #include "Loki/static_check.h"

    //! Usage: STATIC_ASSERT ( condition, Text_to_Display_as_Error )
    #define     STATIC_ASSERT                                   LOKI_STATIC_CHECK

    //! Usage: STATIC_ASSERT_NOT_CLASS ( type_to_analyze )
    #define     STATIC_ASSERT_NOT_CLASS(ANALIZE_TYPE)           STATIC_ASSERT( __is_class(ANALIZE_TYPE) == true, NOT_CLASS_TYPE )

    //! Usage: STATIC_ASSERT_IS_NOT_BASE_OF ( base_class, derived_class )
    #define     STATIC_ASSERT_IS_NOT_BASE_OF(BASE,DERIVED)      STATIC_ASSERT( __is_base_of(BASE,DERIVED) == false, CLASS_IS_NOT_BASE)

    //! Usage: STATIC_ASSERT_NOT_HAVE_ASSIGN ( type_to_analyze )
    #define     STATIC_ASSERT_NOT_HAVE_ASSIGN(ANALIZE_TYPE)     STATIC_ASSERT( __has_assign(ANALIZE_TYPE) == false, CLASS_DOES_NOT_HAVE_ASSIGN);

    //! Usage: CONCEPT_MUST_IMPLEMENT ( class::member_function or class::typedefinition)
    #define     CONCEPT_MUST_IMPLEMENT(X)                       __if_not_exists(X)   { STATIC_ASSERT( FALSE, Failed_Concept-Must_Implement); };

    //! Usage: CONCEPT_MUST_NOT_IMPLEMENT ( class::member_function )
    #define     CONCEPT_MUST_NOT_IMPLEMENT(X)                   __if_exists(X)       { STATIC_ASSERT( TRUE, Failed_Concept-Must_Not_Implement); };

#endif




//////////////////////////////////////////////////////////////////////////
//
//  STLSOFT
//
//////////////////////////////////////////////////////////////////////////

#ifdef USE_STLSOFT_FASTFORMAT
    #include "Source_Wrappers/WRPFastFormat.h"
#endif

#ifdef USE_STLSOFT

    #define STLSOFT_STRING_ACCESS_SHIMS
    //CString Access Shims
    #include <mfcstl/shims/access/string.hpp>
    using mfcstl::c_str_len;
    using mfcstl::c_str_ptr;
    using mfcstl::c_str_data;

    //string Access Shims
    #include <stlsoft/shims/access/string.hpp>
    using stlsoft::c_str_ptr;
    using stlsoft::c_str_len;
    using stlsoft::c_str_data;

    #define USING_STRING_ACCESS_SHIMS   using stlsoft::c_str_ptr;   \
                                        using stlsoft::c_str_len;   \
                                        using stlsoft::c_str_data;  \
                                        using mfcstl::c_str_ptr;    \
                                        using mfcstl::c_str_len;    \
                                        using mfcstl::c_str_data;                                    
#endif




//////////////////////////////////////////////////////////////////////////
//
//  Generic Framework Funcionality 
//
//////////////////////////////////////////////////////////////////////////

//
// Classe Referente à leitura de valores do registry
//
#if defined(DEVELOPMENT_PATTERNS)

    #include "./FrameWork/Source/PatternsImp.h"

#endif

//
// Classe Referente à leitura de valores do registry
//
#if defined(REGISTRY_MAPPER)
    #define FRAMEWORK_UTILS_THREADS
    #define FRAMEWORK_UTILS_SYNCRONIZATION

    //Dependencias:
    //  #include "PatternsImp.h"
    //  #include "SyncUtils.h" 
    //  #include "atlextensions.h"
    #include "Source_Utils/Registry/RegistryMapper.h"

#endif


//
// Classes utilitárias de criacao de CLI
//
#ifdef FRAMEWORK_UTILS_CLI
    #ifdef _MANAGED
        #include "Source/CLIUtils.h"
    #else
        #pragma message ("---> FRAMEWORK_UTILS_CLI defined but NOT using any Managed Compilation (/clr*** switch not enabled)")
    #endif
#endif


//
// Classes utilitárias de criacao de threads
//
#if defined (FRAMEWORK_UTILS_THREADS)
    #include "Source/ConstFramework.hpp"
    #include "Source/Utils.h"
    #include "Source/Policy_Threads.h"
    #include "Source_Utils/Threads/Thread.hpp"
#endif

//
// Classes utilitárias de sincronizacao
//
#if defined (FRAMEWORK_UTILS_SYNCRONIZATION)
    #include "Source_Utils/Syncronization/MRSWLockAPI.h"
    #include "Source_Utils/Syncronization/SyncronizationPrimitives.h"
    #include "Source_Utils/Syncronization/SyncronizationData.h"
#endif

//
// Classes utilitárias de OLEDB
//
#if defined (FRAMEWORK_UTILS_OLEDB)
    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
#endif

//
// Classes utilitárias de SQL FASTROWSET
//
#if defined (FRAMEWORK_OLEDB_FASTROWSET)

	#define DBINITCONSTANTS
    #include "Source_ATLMFC/sqlncli.h"
	//#include "Source_ATLMFC/sqloledb.h"
	#undef DBINITCONSTANTS

    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
    #include "Source_Utils/OLEDB/OLEDBExtensions.h"
    #include "Source_Utils/OLEDB/SQLRowsetFastLoad.hpp"
#endif


#if defined (FRAMEWORK_UTILS_EXCEPTION)
    #include "Source/TException.h"
#endif

#if defined (FRAMEWORK_UTILS_DATACONVERSION)
    #include "Source/DataConversion.hpp"
#endif


#if defined (FRAMEWORK_UTILS_EXCEPTION) || defined (FRAMEWORK_UTILS_OLEDB) || defined (FRAMEWORK_UTILS_SYNCRONIZATION) || defined (FRAMEWORK_UTILS_THREADS) || defined (FRAMEWORK_UTILS_DATACONVERSION)
    
    using namespace FrameworkUtils;

#endif


#if defined (FRAMEWORK_REGISTRY_CONFIGURATOR)
    typedef FrameworkUtils::Registry::TRegistryConfigurator<FRAMEWORK_REGISTRY_CONFIGURATOR>                                              FrameworkRegistryConfig;
#endif
//////////////////////////////////////////////////////////////////////////
//
//  Service Related Frameworks includes
//
//////////////////////////////////////////////////////////////////////////
    
    //
    // Definicao de interfaces usualmente IServiceControl
    //
    #ifndef NO_SERVICE_CONTROL_TLB  
        #include "Source/ServiceControlIDL.h"
    #endif    

    //
    // Registro das Interfaces no Monitoring
    //
    #ifdef SRV_REGISTRATION_MANAGMENT_HELPER
	    //Dependencias: nenhuma

	    #include "Source/ServiceRegistration.h"
    #endif




    #if defined(INSTANCE_MANAGER) || defined (SERVICE_HANDLER) 

    #endif

    
        
    //
    // Classe Referente ao gestor dinamico de instancias
    //
    #ifdef INSTANCE_MANAGER
        //Dependencias:
        //  #include "stdCommonDefs.h"
        //  #include "TException.h"
        //  #include "PatternsImp.h"
        //  #include "RegistryEnumerator.h"
        //  #include "ConstFramework.h"
        //  #include "TypeTraits.h"
        
        #include "Source/ServiceManager.hpp"
    #endif

    //
    // Classe Referente às classes base dos tipos de instancia
    //
    #ifdef SERVICE_HANDLER
        //Dependencias:
        //  
        //  #include "TypeTraits.h"


        #include "Source/BaseService.hpp"
        #include "Source/SystemRuntimeGlobals.h"
        #include "Source/ServiceFactory.hpp"
        #include "Source/LinearServiceExecution.hpp"
        #include "Source/ServiceStateManagement.hpp"
        #include "Source/ServiceHandler.hpp"
        
    #endif
    
//////////////////////////////////////////////////////////////////////////
//
//  Frameworks includes
//
//////////////////////////////////////////////////////////////////////////
#ifndef NO_SERVICE_DEFINITIONS        

    //PRV Services will only be available if PRV_SERVICE is defined.
#include "Source_PRV/FrameworkPRVConfig.h"


    //DMP Services will only be available if DMP_SERVICE is defined.
#include "Source_DMP/FrameworkDMPConfig.h"


    //RAW Services will only be available if RAW_SERVICE is defined.
#include "Source_RAW/FrameworkRAWConfig.h"


#endif   


//////////////////////////////////////////////////////////////////////////
//
//  XML Includes
//
//////////////////////////////////////////////////////////////////////////

//#include "./Source_XML"



//////////////////////////////////////////////////////////////////////////
//
//  Global Initializations (based on defines that were defined)
//
//////////////////////////////////////////////////////////////////////////

#include "FrameworkInit.h"


#ifdef FRAMEWORK_UNMANAGED
#ifdef _MANAGED
    #pragma managed(pop)
#endif
#endif
