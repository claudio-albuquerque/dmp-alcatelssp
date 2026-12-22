//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Database Cache Implementation for Number Decoding
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    DatabaseBaseCache.hpp
    Source/StringTreeSearch.h
    Source_Utils/Syncronization/SyncronizationPrimitives.h
    Source/Policy_functor.h
*/

#include "DatabaseBaseCache.hpp"
#include "Source/StringTreeSearch.h"
#include "Source_Utils/Syncronization/SyncronizationPrimitives.h"
#include "Source/Policy_functor.h"

#include "NumberDecoderCacheImpl.hpp.tmh"

namespace FrameworkDMP { namespace Cache {


template <  class _TDataElement,            // Element that will store the data and will be returned
            class _TDBAccess,               // OLEDB Database Access Class, expected to implement GetMatch()
            class _TCacheConfigShim         // Config Classe that provides access to  configuration of classe
>
class  NumberDecoderCacheImpl: protected TDatabaseBaseCache <_TDBAccess>
{
public:
       NumberDecoderCacheImpl():
          m_unSchedule(0),
          m_unStartTime(0),
          m_bCacheFlagActive(false),
          m_strConnectionString(_T("")),
          m_strCacheSP(_T("")),
          m_strRegistryKeyConfig(_T(""))
      {
      }

      CString GetConnectionString()
      {
          return m_strConnectionString;
      }

      CString GetStoredProcedure()
      {
          return m_strCacheSP;
      }

      template <class _TSource>
      bool Find( const _TSource& ref_str, _TDataElement& ref_dados )
      {
          if (IsValid()==false) return false;

          CAutoLockMSRWShared cLock(m_rwl);            
          bool bRetval=m_cCache.Find(ref_str,ref_dados);


          return bRetval;
      }

      template <class _TConfig>
      bool Initialize(const _TConfig& ref_config ) 
      {          
          return m_Config.Initialize(ref_config) == false ? false : Initialize();
      }

      bool Initialize()
      {          
          if (IsValid()==true) return true;

          if (ReadData()==false)  return false;


          if (m_bCacheFlagActive == false ) {
              DoTraceMessage(FrameworkWarn,"Cache %!WSTR! esta desligada via configuracao",m_Config.get_CacheName() );
              return true;
          }

          return __super::Initialize(m_unStartTime,m_unSchedule);
      }

      template <class _TSource>      
      bool FindChilds( const _TSource& ref_str, std::vector<_TDataElement>& ref_dados )
      {
          if (IsValid()==false) return false;

          CAutoLockMSRWShared cLock(m_rwl);            
          bool bRetval=m_cCache.FindChilds(ref_str,ref_dados);


          return bRetval;
      }

      void BeginUpdateCache()     
      {      
          CMRSWExclusiveLock::Lock(m_rwl);        
      }

      void EndUpdateCache() 
      {
          CMRSWExclusiveLock::Unlock(m_rwl);        
      }

      bool InsertCache(_TDBAccess& cRead)
      {          
          return  m_cCache.Insert(cRead.GetMatch(),cRead);
      }


private:
    bool ReadData()
    {
        try {

            m_unSchedule = m_Config.get_ScheduleRenew();

            m_strConnectionString = m_Config.get_DatabaseConnection();

            m_strCacheSP = m_Config.get_StoredProcedure();

            m_bCacheFlagActive = m_Config.get_CacheFlagState();

            m_unStartTime = m_Config.get_ScheduleStartTime();

        } catch (Exceptions::TExitException) 
        {
            return false;
        }


        return true;
    }


private:
    FrameworkUtils::Search::TStringTreeSearch<_TDataElement>        m_cCache;  
    FrameworkUtils::Synchronization::CMRSWAutoInit                  m_rwl;


    _TCacheConfigShim      m_Config;

    uint32_t               m_unSchedule;
    uint32_t               m_unStartTime;
    bool                   m_bCacheFlagActive;
    CString                m_strConnectionString;
    CString                m_strCacheSP;

    CString                 m_strRegistryKeyConfig;

};


}}; //END Namespace