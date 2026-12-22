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
// CREATED ON  : 03/30/2007 12:58:47
//******************************************************************************

// GetDateCache.h : Declaration of the CSP_GetDateCache

#pragma once

// code generated on terca-feira, 4 de Abril de 2006, 20:56
#pragma warning( push )
#pragma warning( disable : 6031 )

namespace FrameworkDMP { namespace DB {

class CSP_Get_DateCacheAccessor
{
public:

    CStringW m_strStoredProc;
    CStringW m_strConnectionStr;


    CSP_Get_DateCacheAccessor():      
        m_strStoredProc(L"{ ? = CALL dbo.DMP_Get_DateCache }"),
        m_strConnectionStr(_T(""))
      {
      }

      void Initialize(const CString& ref_Connection,const CString& ref_StoredProc)
      {
          m_strConnectionStr=ref_Connection;
          if (ref_StoredProc.IsEmpty()==false) {
              m_strStoredProc.Format(L"{ ? = CALL %s  }",ref_StoredProc);
          }
      }

	CComBSTR m_Data;
	CComBSTR  m_TipoDeDia;
	LONG m_TipoDeData;

	// The following wizard-generated data members contain status
	// values for the corresponding fields in the column map. You
	// can use these values to hold NULL values that the database
	// returns or to hold error information when the compiler returns
	// errors. See Field Status Data Members in Wizard-Generated
	// Accessors in the Visual C++ documentation for more information
	// on using these fields.
	// NOTE: You must initialize these fields before setting/inserting data!

	DBSTATUS m_dwDataStatus;
	DBSTATUS m_dwTipoDeDiaStatus;
	DBSTATUS m_dwTipoDeDataStatus;

	// The following wizard-generated data members contain length
	// values for the corresponding fields in the column map.
	// NOTE: For variable-length columns, you must initialize these
	//       fields before setting/inserting data!

	DBLENGTH m_dwDataLength;
	DBLENGTH m_dwTipoDeDiaLength;
	DBLENGTH m_dwTipoDeDataLength;

	LONG m_RETURN_VALUE;

	void GetRowsetProperties(CDBPropSet* pPropSet)
	{
		pPropSet->AddProperty(DBPROP_CANFETCHBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
		pPropSet->AddProperty(DBPROP_CANSCROLLBACKWARDS, true, DBPROPOPTIONS_OPTIONAL);
	}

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

	//DEFINE_COMMAND_EX(CSP_GetDateCacheAccessor, L"{ ? = CALL dbo.GetDateCache }")
    typedef CSP_Get_DateCacheAccessor _CommandClass;
    HRESULT GetDefaultCommand(LPCWSTR* ppwszCommand) throw () 
    { 
        *ppwszCommand = m_strStoredProc.GetString(); 
        return S_OK; 
    }

	// In order to fix several issues with some providers, the code below may bind
	// columns in a different order than reported by the provider

	BEGIN_COLUMN_MAP(CSP_Get_DateCacheAccessor)
		COLUMN_ENTRY_LENGTH_STATUS(1, m_Data, m_dwDataLength, m_dwDataStatus)
		COLUMN_ENTRY_LENGTH_STATUS(2, m_TipoDeDia, m_dwTipoDeDiaLength, m_dwTipoDeDiaStatus)
		COLUMN_ENTRY_LENGTH_STATUS(3, m_TipoDeData, m_dwTipoDeDataLength, m_dwTipoDeDataStatus)
	END_COLUMN_MAP()

	BEGIN_PARAM_MAP(CSP_Get_DateCacheAccessor)
		SET_PARAM_TYPE(DBPARAMIO_OUTPUT)
		COLUMN_ENTRY(1, m_RETURN_VALUE)
	END_PARAM_MAP()
};

class CSP_Get_DateCache : public CCommand<CAccessor<CSP_Get_DateCacheAccessor>,CBulkRowset >
{
public:

    CSP_Get_DateCache (const CString& ref_Connection,const CString& ref_StoredProc, DWORD num_rows=10)
    {
        SetRows(num_rows);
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


}}; //END Namespace

#pragma warning( pop )