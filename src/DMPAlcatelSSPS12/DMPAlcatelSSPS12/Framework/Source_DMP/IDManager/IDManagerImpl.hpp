//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : IDManager Implementation
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#include "IDManager.h"
#include "IDManagerImpl.hpp.tmh"

namespace FrameworkDMP { namespace IDManager {


template <  class _TDBAccess,               // OLEDB Database Access Class, expected to implement get_ID() Shim
            class _TCacheConfigShim         // Config Classe that provides access to  configuration of classe
> class IDManagerImpl: public IIDManager
{

    typedef stdext::hash_map <stringT,sint64_t>        IDsPerInstanceType;
    typedef stdext::hash_map <stringT,bool>            InstanceStatus;

public:

    IDManagerImpl()      
    {
    }

    template <typename _TConfig>
    bool Initialize(const _TConfig& ref_config ) 
    {          
        return m_Config.Initialize(ref_config) == false ? false : Initialize();
    }

    template <typename _TConfig,typename _TParam>
    bool Initialize(const _TConfig& ref_config, const _TParam& ref_param ) 
    {          
        return m_Config.Initialize(ref_config,ref_param) == false ? false : Initialize();
    }

    bool Initialize()
    {          
        DoTraceMessage(LogInfo,"Inicializando a configuracao dos Indexers Globais de Ficheiros...");

        try
        {
            typedef _TCacheConfigShim::storedproc_value_type                sp_value_type;
            typedef typename _TCacheConfigShim::storedproc_items_shim       sp_items;
            
            sp_value_type SPsPerInstance = m_Config.get_InstancesStoredProcedures();

            if ( true == m_Config.get_DatabaseConnection().empty() ) {

                DoTraceMessage(LogInfo,"Configuracao do Global ID Manager e' vazia o Global ID Manager nao sera inicializado" );
                return true;
            }

            // Use __if_exists method to avoid having class adaptors that provide diferente initializes
            __if_exists(_TCacheConfigShim::get_GlobalStoredProcedure) 
            {
                m_InstanceStatus[IIDManager::GLOBAL_MANAGER] = InitializeGlobalManager();                
            }                        

            if ( false == SPsPerInstance.empty() ) {
                
                DoTraceMessage(LogInfo,"Inicio da Configuracao dos Instance ID Manageres" );

            for (sp_value_type::const_iterator it = SPsPerInstance.begin(), itEnd = SPsPerInstance.end(); it != itEnd; ++it)
            {
                    
                OLEDB::TScopedClass<_TDBAccess> m_spGetLastID(m_Config.get_DatabaseConnection() , sp_items::get_StoredProcedure((*it)) );

                m_spGetLastID.m_instance = sp_items::get_InstanceType(*it).c_str();
                HRESULT hr = m_spGetLastID.Exec();

                if (SUCCEEDED(hr))  {

                    hr=m_spGetLastID.MoveNext();
                }
                if (SUCCEEDED(hr))  {

                    m_IDStore.insert( IDsPerInstanceType::value_type( sp_items::get_InstanceType(*it), get_ID(m_spGetLastID))  );

                    DoTraceMessage(LogInfo,"FileID foi inicializado para o valor base: %I64d", get_ID(m_spGetLastID) );
                } else {
                        DoTraceMessage(LogFatal,"Falhou a inicializar o Global ID Manager %!WSTR! - %!HRESULT!", sp_items::get_InstanceType(*it).c_str() , hr);
                        continue;
                }

                    m_InstanceStatus[sp_items::get_InstanceType(*it)] = true;
            }
            
                DoTraceMessage(LogInfo,"Fim da Configuracao dos Instance ID Manageres" );
                

            } else {
                DoTraceMessage(LogInfo,"Configuracao do Global ID Manager referente a instancias e' vazia as Instance IDs Manager nao serao inicializadas" );             
            }            

            

        }
        catch (Exceptions::TExitException)
        {
            // handle the exitexception
            return false;	
        }
        

        return true;
    }

    bool IsValid(const stringT& inst_type )
    {
        InstanceStatus::const_iterator it = m_InstanceStatus.find(inst_type);

        if ( it == m_InstanceStatus.end() ) {

            return false; 
        }
 
        return (*it).second;
    }


    sint64_t    GetNextID(const stringT& inst_type )
    {

    #if _WIN32_WINNT  >= 0x0502
        return InterlockedIncrement64(&m_IDStore[inst_type] );
    #else    
         #pragma message ("---> Warning: Using a the 32bit InterlockedIncrement on a 64bit integer. Compile for Windows 2003 or above to solve this issue!")
         return InterlockedIncrement( (LONG*) &m_IDStore[inst_type]);
    #endif

    }

private:
    bool InitializeGlobalManager()
    {
        DoTraceMessage(LogInfo,"Inicio da Configuracao do Global ID Manager" );

        OLEDB::TScopedClass<_TDBAccess> m_spGetLastID(m_Config.get_DatabaseConnection() , m_Config.get_GlobalStoredProcedure() );

        m_spGetLastID.m_instance = IIDManager::GLOBAL_MANAGER;
        HRESULT hr = m_spGetLastID.Exec();

        if (SUCCEEDED(hr))  {

            hr=m_spGetLastID.MoveNext();
        }
        if (SUCCEEDED(hr))  {
            m_IDStore.insert( IDsPerInstanceType::value_type( GLOBAL_MANAGER,get_ID(m_spGetLastID))  );
        }

        DoTraceMessage(LogInfo,"Fim da Configuracao do Global ID Manager" );

        if (FAILED(hr)) return false;

        return true;
    }


private:
    _TCacheConfigShim           m_Config;
    IDsPerInstanceType          m_IDStore;
    InstanceStatus              m_InstanceStatus;
    
};



}} //END NAMESPACE