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

#ifndef FRAMEWORK_REGISTRY_CONFIGURATOR   
    #error "FRAMEWORK_REGISTRY_CONFIGURATOR must be defined with Registry Configuration Variable. Ex: #define FRAMEWORK_REGISTRY_CONFIGURATOR _T("Registry Key String")"
#endif



/*! Direct Dependencies:
    Source_DMP/IDManager/IDManagerImpl.hpp
    Source_DMP/IDManager/FileIDManagerRegConfigShim.hpp
*/

#include "Source_DMP/IDManager/IDManagerImpl.hpp"
#include "Source_DMP/IDManager/FileIDManagerRegConfigShim.hpp"
#include "Source_DMP/BD/SP_Get_LastFileID.h"

#include "GlobalIDManagerSingleton.hpp.tmh"


namespace FrameworkSingleton { namespace FileIDManager {

#if defined(FRAMEWORKDMP_IDMANAGER_GLOBALFILEID)
    typedef Singleton::StaticImp< FrameworkDMP::IDManager::IDManagerImpl<
                                    FrameworkDMP::DB::CSP_GetLastFileID,
                                    FrameworkDMP::IDManager::FileIDManagerRegConfigShim<FrameworkRegistryConfig> >>		GlobalManager;
#endif

}};

