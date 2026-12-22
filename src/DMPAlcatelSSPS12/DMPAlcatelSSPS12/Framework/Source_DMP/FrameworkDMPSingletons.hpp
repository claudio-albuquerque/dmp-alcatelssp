//******************************************************************************
// SRC-MODULE  : Framework - Singleton's
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Aglomerate Frameworks DMP Singleton Objects
//
// CREATED ON  : 03/30/2007 12:57:58
//******************************************************************************

//! Note: 
//      - The #defines are explained in FrameworkDMPConfig.h
//      - "FrameworkPatterns::TRegistryConfigurator<szRegKey>  RegistryConfig;" Must be defined
//

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#ifndef FRAMEWORK_REGISTRY_CONFIGURATOR   
    #error "FRAMEWORK_REGISTRY_CONFIGURATOR must be defined with Registry Configuration Variable. Ex: #define FRAMEWORK_REGISTRY_CONFIGURATOR _T("Registry Key String")"
#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_ALL) || defined (FRAMEWORKDMP_SINGLETON_CACHE_REGISTRYSHIMS) \
    || defined (FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER) || defined (FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN) \
    || defined (FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN) || defined (FRAMEWORKDMP_SINGLETON_CACHE_DATE)


    #include "Cache/CacheSingletons.hpp"

#endif


#if defined(FRAMEWORKDMP_IDMANAGER_GLOBALFILEID)

    #include "IDManager/GlobalIDManagerSingleton.hpp"
#endif


#include "FrameworkDMPSingletons.hpp.tmh"



namespace FrameworkSingleton {

    class ScopedDMPSingletons
    {
    public:
        ScopedDMPSingletons()
        {

#ifdef FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN

            DoTraceMessage(FrameworkInfo,"Inicializar o sistema de cache referente ao plano de numeracao global....");
            if (DMPCache::WorldNumberingPlanDecoder::GetInstance()->Initialize()==false) {
                DoTraceMessage(FrameworkFatal,"Erro a inicializar o sistema de cache referente ao plano de numeracao global, o sistema vai parar");
                throw TExitException();
            }


            DoTraceMessage(LogInfo,"Inicializar o sistema de cache referente ao plano de numeracao local....");
            if (DMPCache::LocalNumberingPlanDecoder::GetInstance()->Initialize()==false) {
                DoTraceMessage(LogFatal,"Erro a inicializar o sistema de cache referente ao plano de numeracao local, o sistema vai parar");
                throw TExitException();
            }

#endif

#ifdef FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN

            DoTraceMessage(FrameworkInfo,"Inicializar o sistema de cache referente ao plano de numeracao ....");
            if (DMPCache::NumberingPlanDecoder::GetInstance()->Initialize()==false) {
                DoTraceMessage(FrameworkFatal,"Erro a inicializar o sistema de cache referente ao plano de numeracao, o sistema vai parar");
                throw TExitException();
            }
#endif

#ifdef FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER

            DoTraceMessage(FrameworkInfo,"Inicializar o sistema de cache referente ao numero de telefone....");
            if (DMPCache::PhoneNumberDecoder::GetInstance()->Initialize()==false) {
                DoTraceMessage(FrameworkFatal,"Erro a inicializar o sistema de cache referente ao numero de telefone, o sistema vai parar");
                throw TExitException();
            }
#endif

#ifdef FRAMEWORKDMP_SINGLETON_CACHE_DATE

            DoTraceMessage(FrameworkInfo,"Inicializar o sistema de cache referente a classificacao das datas....");
            if (DMPCache::DateClassification::GetInstance()->Initialize()==false) {
                DoTraceMessage(FrameworkFatal,"Erro a inicializar o sistema de cache referente a classificacao das datas, o sistema vai parar");
                throw TExitException();
            }
#endif


#ifdef FRAMEWORKDMP_IDMANAGER_GLOBALFILEID

            DoTraceMessage(FrameworkInfo,"Inicializar o Global File ID Manager....");

            if (FrameworkSingleton::FileIDManager::GlobalManager::GetInstance()->Initialize()==false) {
                DoTraceMessage(FrameworkError,"Erro a inicializar o sistema Global File ID Manager");                
            }

#endif
        }

        ~ScopedDMPSingletons()
        {

        }

    };

};
