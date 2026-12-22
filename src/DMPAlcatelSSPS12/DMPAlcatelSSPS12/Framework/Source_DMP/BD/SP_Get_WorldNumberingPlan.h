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


class CSP_Get_WorldNumberingPlanAccessor
{
    CStringW m_strStoredProc;
    CStringW m_strConnectionStr;

public:

      CSP_Get_WorldNumberingPlanAccessor():      
         m_strStoredProc(L"{ ? = CALL dbo.NOT_INTIALIZED }"),
         m_strConnectionStr(_T(""))
      {
      }

      void Initialize(const CString& ref_Connection,const CString& ref_StoredProc)
      {
          m_strConnectionStr=ref_Connection;
          if (ref_StoredProc.IsEmpty()==false) {
              m_strStoredProc.Format(L"{ ? = CALL %s }",ref_StoredProc);
          }
      }

public:
	LONG m_id;
	TCHAR m_cns[21];

	// The following wizard-generated data members contain status
	// values for the corresponding fields in the column map. You
	// can use these values to hold NULL values that the database
	// returns or to hold error information when the compiler returns
	// errors. See Field Status Data Members in Wizard-Generated
	// Accessors in the Visual C++ documentation for more information
	// on using these fields.
	// NOTE: You must initialize these fields before setting/inserting data!

	DBSTATUS m_dwidStatus;
	DBSTATUS m_dwcnsStatus;

	// The following wizard-generated data members contain length
	// values for the corresponding fields in the column map.
	// NOTE: For variable-length columns, you must initialize these
	//       fields before setting/inserting data!

	DBLENGTH m_dwidLength;
	DBLENGTH m_dwcnsLength;

	LONG m_RETURN_VALUE;
/*
	void GetRowsetProperties(CDBPropSet* pPropSet)
	{
		pPropSet->AddProperty(DBPROP_CANFETCHBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
		pPropSet->AddProperty(DBPROP_CANSCROLLBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
	}
*/
	HRESULT OpenDataSource()
	{
        CDataSource _db;
        HRESULT hr;


        hr = _db.OpenFromInitializationString(m_strConnectionStr);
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

	//DEFINE_COMMAND_EX(CSP_Get_WorldNumberingPlanAccessor, L"{ ? = CALL dbo.DMP_Get_WorldNumberingPlan }")
    typedef CSP_Get_WorldNumberingPlanAccessor _CommandClass;
    HRESULT GetDefaultCommand(LPCWSTR* ppwszCommand) throw () 
    { 
        *ppwszCommand = m_strStoredProc.GetString(); 
        return S_OK; 
    }


	// In order to fix several issues with some providers, the code below may bind
	// columns in a different order than reported by the provider

	BEGIN_COLUMN_MAP(CSP_Get_WorldNumberingPlanAccessor)
		COLUMN_ENTRY_LENGTH_STATUS(1, m_id, m_dwidLength, m_dwidStatus)
		COLUMN_ENTRY_LENGTH_STATUS(2, m_cns, m_dwcnsLength, m_dwcnsStatus)
	END_COLUMN_MAP()

	BEGIN_PARAM_MAP(CSP_Get_WorldNumberingPlanAccessor)
		SET_PARAM_TYPE(DBPARAMIO_OUTPUT)
		COLUMN_ENTRY(1, m_RETURN_VALUE)
	END_PARAM_MAP()
};

class CSP_Get_WorldNumberingPlan : public CCommand<CAccessor<CSP_Get_WorldNumberingPlanAccessor>,CBulkRowset >
{
public:
    CSP_Get_WorldNumberingPlan (const CString& ref_Connection,const CString& ref_StoredProc, DWORD num_rows=100)
    {
        SetRows(num_rows);
        Initialize(ref_Connection,ref_StoredProc);
    }

    CString GetMatch()
    {
        return CString(m_cns);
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



//////////////////////////////////////////////////////////////////////////
//
//  CSP_Get_WorldNumberingPlan Access Shims
/*
static inline uint32_t get_MatchLength(const CSP_Get_PlanoDeNumeracao& ref)
{

    return ref.m_Match.Length();
}
*/
static inline sint32_t get_ID(const CSP_Get_WorldNumberingPlan& ref)
{
    return sint32_t(ref.m_id);
}

static inline CString get_Designacao(const CSP_Get_WorldNumberingPlan& ref)
{
    return CString(ref.m_cns);
}

}}; //END Namespace

#pragma warning( pop )