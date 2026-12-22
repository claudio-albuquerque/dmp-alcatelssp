//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Database Cache Implementation Data Classification
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
 
    <ATLComTime.h>
    "DatabaseBaseCache.hpp"
    "Source_Utils/Syncronization/SyncronizationPrimitives.h"

*/


#include <ATLComTime.h>
#include "DatabaseBaseCache.hpp"
#include "Source_Utils/Syncronization/SyncronizationPrimitives.h"

#include "DateClassificationCacheImpl.hpp.tmh"


#define DATA_TYPE_SPECIFIC_HOLLIDAY         1
#define DATA_TYPE_GENERAL_HOLLIDAY          2
#define DATA_TYPE_WEEKDAY                   3

#define YEAR_SEPARATOR_POSITION             4
#define MONTH_SEPARATOR_POSITION            6
#define DAY_SEPARATOR_POSITION              8
#define DATE_SEPARATOR                      _T('-')



namespace FrameworkDMP { namespace Cache {



template <  class _TDBAccess,               // OLEDB Database Access Class, expected to implement GetMatch()
            class _TCacheConfigShim         // Config Classe that provides access to  configuration of classe
> class DateClassificationCacheImpl: public TDatabaseBaseCache<_TDBAccess>
{
public:
    DateClassificationCacheImpl():
          m_unSchedule(0),
          m_unStartTime(0),
          m_bCacheFlagActive(false),
          m_strConnectionString(_T("")),
          m_strCacheSP(_T("")),
          m_strRegistryKeyConfig(_T(""))
    {
        m_cDayOfWeekCache.insert(m_cDayOfWeekCache.begin(),8,_T("Unknown"));    
    }

    bool Initialize()
    {          
        if (ReadData()==false)
        {
            return false;
        }

        if (m_bCacheFlagActive == false ) {
            DoTraceMessage(FrameworkWarn,"Cache %!WSTR! esta desligada via configuracao",m_Config.get_CacheName() );
            return true;
        }

        return __super::Initialize(m_unStartTime,m_unSchedule);
    }

    bool ClassifyDate (const CString& rstr, CString& rstr_datetype)
    {

        if (IsValid()==false) return false;


        COleDateTime cDt;
        cDt.ParseDateTime(rstr);

        if (cDt.m_status!=COleDateTime::valid) {
            return false;
        }

        CAutoLockMSRWShared cSync(m_rwl);

        for (DWORD unCount=0; unCount<m_cHollidaysCache.size(); unCount++)
        {                     
            if (rstr.Find(m_cHollidaysCache[unCount].strMatch)!=-1) {
                rstr_datetype=m_cHollidaysCache[unCount].strDateType;
                return true;
            }

        }
        rstr_datetype=m_cDayOfWeekCache[cDt.GetDayOfWeek()];

        return true;
    }

    template<class Y>
    bool ClassifyDate (const COleDateTime& rDt, const CString& rstr, Y& rstr_datetype)
    {

        if (IsValid()==false)  {            
            return false;
        }

        CAutoLockMSRWShared cSync(m_rwl);

        for (DWORD unCount=0; unCount<m_cHollidaysCache.size(); unCount++)
        {                     
            if (rstr.Find(m_cHollidaysCache[unCount].strMatch)!=-1) {
                rstr_datetype=m_cHollidaysCache[unCount].strDateType;

                return true;
            }

        }

        if ( ((uint32_t) rDt.GetDayOfWeek()) > m_cDayOfWeekCache.size() ) {
            DoTraceMessage(FrameworkError,"Day of the week not in cache");
            return false;
        }
        rstr_datetype=m_cDayOfWeekCache[rDt.GetDayOfWeek()];

        return true;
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
        CString strData(cRead.m_Data);

        strData.MakeLower();

        switch (cRead.m_TipoDeData)
        {

        case DATA_TYPE_GENERAL_HOLLIDAY:
            {
                CTime cToday(CTime::GetCurrentTime());
                CString strCurrentYear;
                strCurrentYear.Format(_T("%d"),cToday.GetYear());

                strData.Replace(_T("xxxx"),strCurrentYear);
            }
            //
            // fall through
            //
        case DATA_TYPE_SPECIFIC_HOLLIDAY:
            {

                //                strData.Insert(DAY_SEPARATOR_POSITION,DATE_SEPARATOR);
                strData.Insert(MONTH_SEPARATOR_POSITION,DATE_SEPARATOR);
                strData.Insert(YEAR_SEPARATOR_POSITION,DATE_SEPARATOR);

                COleDateTime cDT;
                cDT.ParseDateTime(strData);

                if (cDT.m_status!=COleDateTime::valid) {

                    return false;
                }
                SHollidaysDataCache sHolliday;
                sHolliday.strDateType=CString(cRead.m_TipoDeDia).TrimRight();
                sHolliday.strMatch=strData.TrimRight();

                m_cHollidaysCache.push_back(sHolliday);

                break;

            }


        case DATA_TYPE_WEEKDAY:
            {
                int nWeekDay;
                FrameworkUtils::ConversionShims::CConverter::FromString(strData,nWeekDay);

                m_cDayOfWeekCache[nWeekDay]=CString(cRead.m_TipoDeDia).TrimRight();
            }
            break;

        default:
            DoTraceMessage(FrameworkWarn,"Tipo de Data desconhecido a seguinte data nao sera usada - %!WSTR!",strData );
            
            return false;
        }


        return true;
    }

    CString GetConnectionString()
    {
        return m_strConnectionString;
    }

    CString GetStoredProcedure()
    {
        return m_strCacheSP;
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
    struct SHollidaysDataCache{
        CString     strMatch;          
        CString     strDateType;
    };

    vector<CString>                                m_cDayOfWeekCache;
    vector<SHollidaysDataCache>                    m_cHollidaysCache;

    Synchronization::CMRSWAutoInit                 m_rwl;


    _TCacheConfigShim                              m_Config;

    uint32_t                                       m_unSchedule;
    uint32_t                                       m_unStartTime;
    bool                                           m_bCacheFlagActive;
    CString                                        m_strConnectionString;
    CString                                        m_strCacheSP;

    CString                                        m_strRegistryKeyConfig;
};

}}; //End Namespace
