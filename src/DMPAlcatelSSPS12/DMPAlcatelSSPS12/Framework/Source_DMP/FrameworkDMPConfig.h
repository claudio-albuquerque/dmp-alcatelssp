
#pragma  once

//
//-----------------------------------------------------------------------------------------------------------------------------------
//  #define                                 Acccao
//-----------------------------------------------------------------------------------------------------------------------------------
//
// FRAMEWORKDMP_SINGLETON_CACHE_ALL                   - inclui todos os ficheiros necessários à definicao das caches, criando os objectos singleton correspondentes 
// FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER           - inclui todos os ficheiros necessários à definicao da cache de phonenumber e cria o respectivo singleton
// FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN         - inclui todos os ficheiros necessários à definicao da cache de numberingplan e cria o respectivo singleton
// FRAMEWORKDMP_SINGLETON_CACHE_DATE                  - inclui todos os ficheiros necessários à definicao da cache de date e cria o respectivo singleton
// FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN    - inclui todos os ficheiros necessários à definicao da cache de worldnumberingplan e cria o respectivo singleton
//


//////////////////////////////////////////////////////////////////////////
//
//  Static Always
//
//////////////////////////////////////////////////////////////////////////



#include "FrameworkRunningConfig.h"


//////////////////////////////////////////////////////////////////////////
//
//  Programmer Defined Includes
//
//////////////////////////////////////////////////////////////////////////

#ifdef FRAMEWORKDMP_CACHE_ALL
    #error Please define FRAMEWORKDMP_SINGLETON_CACHE_ALL instead FRAMEWORKDMP_CACHE_ALL
#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_ALL)    
    #define FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER
    #define FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN
    #define FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN
    #define FRAMEWORKDMP_SINGLETON_CACHE_DATE
#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_DATE) || defined (FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER) || defined (FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN)   || defined (FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN) || defined (FRAMEWORKDMP_CACHE_DATE) || defined (FRAMEWORKDMP_CACHE_PHONENUMBER) || defined (FRAMEWORKDMP_CACHE_NUMBERINGPLAN)  || defined (FRAMEWORKDMP_CACHE_WORLDNUMBERINGPLAN) 

    #define FRAMEWORKDMP_CACHE_REGISTRYSHIMS
#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_REGISTRYSHIMS) || defined (FRAMEWORKDMP_CACHE_REGISTRYSHIMS)
    
    // Dependencies
    //     #include "./Source/RegistryMapper.h"
    //     #include "./Source/TException.h"
    //     #include "./Source/OLEDBHelpers.h"
    //     #include "./Source/ConstFramework.hpp"

    #include "Cache/CacheRegConfigShims.hpp"    

#endif


#if defined (FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER)  || defined (FRAMEWORKDMP_CACHE_PHONENUMBER)  

    //! Dependency begins
    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
    //! Dependency ends

    #include "BD/SP_Get_PhoneCache.h"   
    #include "Cache/NumberDecoderCacheImpl.hpp"     
    #include "Cache/PhoneNumberData.h"

#endif


#if defined (FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN) || defined (FRAMEWORKDMP_CACHE_NUMBERINGPLAN)
    //! Dependency begins
    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
    //! Dependency ends

    #include "BD/SP_Get_PlanoDeNumeracao.h"
    #include "Cache/NumberDecoderCacheImpl.hpp"
    #include "Cache/NumberingPlanData.h"

#endif



#if defined (FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN) || defined (FRAMEWORKDMP_CACHE_WORLDNUMBERINGPLAN)

    //! Dependency begins
    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
    //! Dependency ends

    #include "BD/SP_Get_WorldNumberingPlan.h"
    #include "Cache/NumberDecoderCacheImpl.hpp"
    #include "Cache/WorldNumberingPlanData.h"
    #include "Source_DMP/Config/NumberingPlanRegConfigShim.hpp"

#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_DATE)  || defined (FRAMEWORKDMP_CACHE_DATE)

    //! Dependency begins
    #include "Source_Utils/OLEDB/OLEDBUtils.hpp"
    //! Dependency ends

    #include "BD/SP_Get_DateCache.h"
    #include "Cache/CacheRegConfigShims.hpp"    
    #include "Cache/DateClassificationCacheImpl.hpp"

#endif





#ifdef DMP_SERVICE
    #include "FrameworkDMPDefinitions.h"
#endif

