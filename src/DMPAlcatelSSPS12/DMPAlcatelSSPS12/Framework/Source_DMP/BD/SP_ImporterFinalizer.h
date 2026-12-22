//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : BD Access
//
// CREATED ON  : 03/30/2007 12:57:46
//******************************************************************************

// DMP_SP_ImporterFinalizer.h : Declaration of the CSP_ImporterFinalizer

#pragma once

// code generated on terca-feira, 15 de Agosto de 2006, 1:10

#pragma warning( push )
#pragma warning( disable : 6031 )

namespace FrameworkDMP { namespace DB {


class CSP_ImporterFinalizerAccessor
{
    stringW m_strStoredProc;
    stringW m_strConnectionStr;

public:
  
    CSP_ImporterFinalizerAccessor():      
        m_strStoredProc(L"{ ? = CALL dbo.DMP_ImporterFinalizer(?,?,?,?,?,?,?,?,?) }"),
        m_strConnectionStr(_T(""))
      {
      }

      void Initialize(const stringW& ref_Connection,const stringW& ref_StoredProc)
      {
          m_strConnectionStr=ref_Connection;
          if ( false == ref_StoredProc.empty() ) {
              CStringW strStoredProc;
              strStoredProc.Format(L"{ ? = CALL %s (?,?,?,?,?,?,?,?,?) }",ref_StoredProc.c_str() );

              m_strStoredProc = strStoredProc;

          }
      }

	LONG            m_RETURN_VALUE;
	LARGE_INTEGER   m_ID;
	CComBSTR        m_filename;
	CComBSTR        m_path;
    INT             m_commitsize;
    DBTIMESTAMP     m_starttime;
    DBTIMESTAMP     m_FirstCDR;
    DBTIMESTAMP     m_LastCDR;
    CComBSTR        m_InstanceType;
    CComBSTR        m_ModuleID;


	void GetRowsetProperties(CDBPropSet* pPropSet)
	{
		pPropSet->AddProperty(DBPROP_CANFETCHBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
		pPropSet->AddProperty(DBPROP_CANSCROLLBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
	}

	HRESULT OpenDataSource()
	{
		CDataSource _db;
		HRESULT hr;
        
        hr = _db.OpenFromInitializationString(m_strConnectionStr.c_str());
		if (FAILED(hr))
		{
            FrameworkUtils::OLEDB::TraceErrorRecords(hr);

			return hr;
		}
		return m_session.Open(_db);
	}

	void CloseDataSource()
	{
		m_session.Close();
	}

	operator const CSession&()
	{
		return m_session;
	}

	CSession m_session;

	//DEFINE_COMMAND_EX(CSP_ImporterFinalizerAccessor, L"{ ? = CALL dbo.DMP_ImporterFinalizer(?,?,?) }")
    typedef CSP_ImporterFinalizerAccessor _CommandClass;
    HRESULT GetDefaultCommand(LPCWSTR* ppwszCommand) throw () 
    { 
        *ppwszCommand = m_strStoredProc.c_str(); 
        return S_OK; 
    }


	BEGIN_PARAM_MAP(CSP_ImporterFinalizerAccessor)
		SET_PARAM_TYPE(DBPARAMIO_OUTPUT)
		COLUMN_ENTRY(1, m_RETURN_VALUE)
		SET_PARAM_TYPE(DBPARAMIO_INPUT)
		COLUMN_ENTRY(2, m_ID)
		SET_PARAM_TYPE(DBPARAMIO_INPUT)
		COLUMN_ENTRY(3, m_filename)
		SET_PARAM_TYPE(DBPARAMIO_INPUT)
		COLUMN_ENTRY(4, m_path)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(5, m_commitsize)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(6, m_starttime)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(7, m_FirstCDR)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(8, m_LastCDR)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(9, m_InstanceType)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(10, m_ModuleID)
	END_PARAM_MAP()
};

class CSP_ImporterFinalizer : public CCommand<CAccessor<CSP_ImporterFinalizerAccessor>, CNoRowset >
{
public:

    CSP_ImporterFinalizer (const stringW& ref_Connection,const stringW& ref_StoredProc)
    {        
        Initialize(ref_Connection,ref_StoredProc);
    }


	HRESULT OpenAll()
	{
		HRESULT hr;
		hr = OpenDataSource();
		if (FAILED(hr))
			return hr;
		__if_exists(GetRowsetProperties)
		{
			CDBPropSet propset(DBPROPSET_ROWSET);
			__if_exists(HasBookmark)
			{
				if( HasBookmark() )
					propset.AddProperty(DBPROP_IRowsetLocate, true);
			}
			GetRowsetProperties(&propset);
			return OpenRowset(&propset);
		}
		__if_not_exists(GetRowsetProperties)
		{
			__if_exists(HasBookmark)
			{
				if( HasBookmark() )
				{
					CDBPropSet propset(DBPROPSET_ROWSET);
					propset.AddProperty(DBPROP_IRowsetLocate, true);
					return OpenRowset(&propset);
				}
			}
		}
		return OpenRowset();
	}

	HRESULT OpenRowset(DBPROPSET *pPropSet = NULL)
	{
		HRESULT hr = Open(m_session, NULL, pPropSet);

		if(FAILED(hr))
            FrameworkUtils::OLEDB::TraceErrorRecords(hr);

		return hr;
	}

	void CloseAll()
	{
		Close();
		ReleaseCommand();
		CloseDataSource();
	}
};


//Shims

inline void set_workgroupid(CSP_ImporterFinalizer& r_sp, const sint64_t& work_group_id)
{    
    r_sp.m_ID.QuadPart = work_group_id;
}

inline void set_workgroupid(CSP_ImporterFinalizer* p_sp, const sint64_t& work_group_id)
{
    set_workgroupid ((*p_sp), work_group_id);
}


inline void set_filename(CSP_ImporterFinalizer& r_sp, const stringT& full_file_name)
{
    size_t  unLastSlash = full_file_name.rfind(L'\\');
    

    r_sp.m_filename = full_file_name.substr( unLastSlash +1 ,full_file_name.length() - unLastSlash + 1 ).c_str();
    r_sp.m_path = full_file_name.substr(0,  unLastSlash ).c_str();
}

inline void set_filename(CSP_ImporterFinalizer* p_sp, const stringT& full_file_name)
{
    set_filename( (*p_sp), full_file_name);
}


inline void set_commitsize(CSP_ImporterFinalizer& r_sp, const uint32_t& commit_size)
{
    r_sp.m_commitsize = commit_size;
}

inline void set_commitsize(CSP_ImporterFinalizer* p_sp, const uint32_t& commit_size)
{
    set_commitsize( (*p_sp), commit_size);
}


inline void set_starttime(CSP_ImporterFinalizer& r_sp, const DBTIMESTAMP& timestamp)
{
    r_sp.m_starttime = timestamp;
}

inline void set_starttime(CSP_ImporterFinalizer* p_sp, const DBTIMESTAMP& timestamp)
{
    set_starttime ( (*p_sp), timestamp);    
}

inline void set_starttime(CSP_ImporterFinalizer& r_sp, const time_t& timestamp)
{
    DBTIMESTAMP dbTimestamp;

    CTime cTimestamp(timestamp);

    dbTimestamp.year = (USHORT) cTimestamp.GetYear();
    dbTimestamp.month = (USHORT) cTimestamp.GetMonth();
    dbTimestamp.day = (USHORT) cTimestamp.GetDay();
    dbTimestamp.hour = (USHORT) cTimestamp.GetHour();
    dbTimestamp.minute = (USHORT) cTimestamp.GetMinute();
    dbTimestamp.second = (USHORT) cTimestamp.GetSecond();
    dbTimestamp.fraction = 0;

    set_starttime ( r_sp, dbTimestamp);    
}

inline void set_starttime(CSP_ImporterFinalizer* p_sp, const time_t& timestamp)
{
    set_starttime ( (*p_sp), timestamp); 
}


inline void set_firstcdr_timestamp(CSP_ImporterFinalizer& r_sp, const DBTIMESTAMP& timestamp)
{
    r_sp.m_FirstCDR = timestamp;
}

inline void set_firstcdr_timestamp(CSP_ImporterFinalizer* p_sp, DBTIMESTAMP timestamp)
{
    set_firstcdr_timestamp ( (*p_sp), timestamp);    
}



inline void set_lastcdr_timestamp(CSP_ImporterFinalizer& r_sp, const DBTIMESTAMP& timestamp)
{
    r_sp.m_LastCDR = timestamp;
}

inline void set_lastcdr_timestamp(CSP_ImporterFinalizer* p_sp, DBTIMESTAMP timestamp)
{
    set_lastcdr_timestamp ( (*p_sp), timestamp);    
}



inline void set_instancetype(CSP_ImporterFinalizer& r_sp, const stringT& instance_type)
{
    r_sp.m_InstanceType = instance_type.c_str();
}

inline void set_instancetype(CSP_ImporterFinalizer* p_sp, const stringT& instance_type)
{
    set_instancetype ( (*p_sp), instance_type);    
}


inline void set_moduleid(CSP_ImporterFinalizer& r_sp, const stringT& module_id)
{
    r_sp.m_ModuleID = module_id.c_str();
}

inline void set_moduleid(CSP_ImporterFinalizer* p_sp, const stringT& module_id)
{
    set_moduleid ( (*p_sp), module_id);    
}


}}; //END Namespace

#pragma warning( pop )