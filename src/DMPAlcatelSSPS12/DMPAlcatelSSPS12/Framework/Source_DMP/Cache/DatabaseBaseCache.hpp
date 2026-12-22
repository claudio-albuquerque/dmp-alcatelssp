//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Database Cache Timely Update
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    OLEDBHelpers.h
    ConstFramework.hpp
    FrameworkRunningConfig.hpp {Default Included}
*/

#define DATABASECACHE_DEFAULT_NUMBER_OF_RETRIES               3
#define DATABASECACHE_DEFAULT_SLEEP_TIME                      2000
#define DATABASEUPDATE_LOGINFO_THRESHOLD                        10000

#include "Source_Utils/OLEDB/OLEDBHelpers.h"
//#include "ConstFramework.hpp"

#include "DatabaseBaseCache.hpp.tmh"

namespace FrameworkDMP { namespace Cache {

//******************************************************************************
//INTERFACE IDatabaseBaseCache
/*!
 \brief     Declare Virtual Methods 
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/03/2007 18:47:21
*/
//******************************************************************************
template <class _TDBData>
interface IDatabaseBaseCache
{

/*!
 \brief     Derived class should return the database connection string  
*/
    virtual CString GetConnectionString(void)=0;

/*!
\brief     Derived class should return the database stored procedure to execute
*/
    virtual CString GetStoredProcedure(void)=0;

/*!
\brief     Method is called when an update to the cache is about to start.
*/
    virtual void BeginUpdateCache(void)=0;

/*!
\brief     Method is called for each element in the cache update, passing the _TDBData to derived method.
*/
    virtual bool InsertCache(_TDBData&)=0;

/*!
\brief     Method is called when an update to the cache has ended.
*/
    virtual void EndUpdateCache(void)=0;

/*!
\brief     Method is called to notify that cache system is stopping and resources should be freed.
*/
    virtual void DropCache(void)=0;   

};





//******************************************************************************
//CLASS     TDatabaseBaseCache
/*!
 \brief     Implements a Regularly Updated Cache Base on Data Retrieved from the Database
 
 \note      Implements some methods from the IDatabaseBaseCache<>:
                - BeginUpdateCache
                - EndUpdateCache
                - DropCache
 
 \author    claudio.albuquerque
 \date      04/03/2007 18:51:47
*/
//******************************************************************************
template<class _TDBData>
class TDatabaseBaseCache: public IDatabaseBaseCache<_TDBData>
{
public:


    TDatabaseBaseCache():
          m_bInitializedEvent(false),
          m_hQueueTimer(NULL),
          m_dwID(0),
          m_bInitialized(false),
          m_bIsUpdated(false),
          m_dwMainThreadID(0)

      {
      }

      virtual ~TDatabaseBaseCache()
      {
          Finalize();
      }

      //******************************************************************************
      //FUNCTION  Initialize
      /*!
      \brief     Initializes the system

      \param     un_start_time - 
      \param     un_schedule - 

      \note      Declared virtual to allow the derived class implement some initialization code of their own.

      \return    bool - true if successful, else otherwise 
      */
      //******************************************************************************
      virtual bool Initialize(uint32_t un_start_time,uint32_t un_schedule)
      {

          m_dwMainThreadID=GetCurrentThreadId();
          m_bInitializedEvent=false;

          TimerCallback(this,FALSE);

          if (m_bInitializedEvent==false) {
                return false;
          }

          CTime cToday(CTime::GetCurrentTime());
          CTimeSpan cSpan(un_start_time);;
          CTime cReferenceDate(cToday.GetYear(),cToday.GetMonth(),cToday.GetDay(),0,0,0);
          cReferenceDate+=cSpan;

          if (cToday>cReferenceDate) {
              cReferenceDate+=CTimeSpan(24*60*60);
          }

          cSpan=cReferenceDate-cToday;
          
          CreateTimerQueueTimer(&m_hQueueTimer,NULL,TimerCallback,this,(uint32_t)(cSpan.GetTotalSeconds()*1000),un_schedule,WT_EXECUTELONGFUNCTION);
          
          m_bInitialized=true;

          return true;
      }

      //******************************************************************************
      //FUNCTION  Finalize
      /*!
      \brief     Finalizes the system.

      \return    None.

      \note      Declared virtual to allow the derived class implement some initialization code of their own.

      \author    claudio.albuquerque
      \date      04/03/2007 19:01:53
      */
      //******************************************************************************
      virtual void Finalize()
      {

          if ( NULL != m_hQueueTimer ) {

              if ( DeleteTimerQueueTimer(NULL,m_hQueueTimer,INVALID_HANDLE_VALUE)==FALSE) {
                  ATLASSERT(FALSE);
              }

              m_hQueueTimer = NULL;
          }
          

          DropCache();
      }


      virtual void BeginUpdateCache(void)     
      {        
          return;    
      }

      virtual void EndUpdateCache(void)       
      {        
          return;    
      }

      virtual void DropCache(void)            
      {        
          return;    
      }    

     

      bool IsValid()
      {
          return m_bInitialized;
      }

      bool IsUpdated()
      {
          return m_bIsUpdated;
      }

      


private:

    static VOID CALLBACK TimerCallback(PVOID lpParameter,BOOLEAN /* TimerOrWaitFired */)
    {        

        TDatabaseBaseCache<_TDBData>* pThis=(TDatabaseBaseCache<_TDBData>*) lpParameter;
        
        bool bRetval=pThis->CacheThread();

        if (pThis->m_bInitializedEvent==false && bRetval==true) {

            pThis->m_bInitializedEvent=true;
        }
    }

    bool CacheThread()
    {      
        bool bRetval(false);


        OLEDB::TScopedClass<_TDBData> cRead(GetConnectionString(),GetStoredProcedure());
        
        HRESULT hr = cRead.Exec(FrameworkRunningConfig::unDEFAULT_DATABASE_NUMBER_OF_RETRIES,FrameworkRunningConfig::unDEFAULT_DATABASE_SLEEP_TIME);                    

        if (hr!=S_OK)
        {
            DoTraceMessage(FrameworkError,"Erro no a aceder a SP referente a cache" );
            
            m_bIsUpdated=bRetval=false;
            //PostThreadMessageEx(m_dwMainThreadID,WM_QUIT,0,0);

        }else {
            uint32_t unRegisterCount(0);
            uint32_t unThreshold(DATABASEUPDATE_LOGINFO_THRESHOLD);

            BeginUpdateCache();
            while (((hr=cRead.MoveNext())!= DB_S_ENDOFROWSET) && (SUCCEEDED(hr)))
            {
                InsertCache(cRead);
                ++unRegisterCount;

                if (unRegisterCount > unThreshold ) {
                    DoTraceMessage(FrameworkInfo,"Realizando update a' cache, %lu registros ja' processados",unRegisterCount);
                    unThreshold+=unThreshold;
                }
            }
            EndUpdateCache();

            DoTraceMessage(FrameworkInfo,"Update a cache realizado com sucesso %lu registros",unRegisterCount);
            m_bIsUpdated=bRetval=true;
        }        

        return bRetval;
    }

private:
    bool                m_bInitializedEvent;
    HANDLE              m_hQueueTimer;

    uint32_t            m_dwID;
    bool                m_bInitialized;
    bool                m_bIsUpdated;
    uint32_t            m_dwMainThreadID;

};

}}; //End namespace