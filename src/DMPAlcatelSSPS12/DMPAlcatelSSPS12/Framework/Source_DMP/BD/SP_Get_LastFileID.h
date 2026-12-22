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
// CREATED ON  : 03/30/2007 12:58:36
//******************************************************************************

// DMP_SP_GetLastFileID.h : Declaration of the CSP_GetLastFileID

#pragma once

// code generated on terca-feira, 15 de Agosto de 2006, 20:18

#pragma warning( push )
#pragma warning( disable : 6031 )

namespace FrameworkDMP { namespace DB {

class CSP_GetLastFileIDAccessor
{
    CStringW m_strStoredProc;
    CStringW m_strConnectionStr;

public:

    CSP_GetLastFileIDAccessor():      
        m_strStoredProc(L"{ ? = CALL dbo.DMP_Get_LastFileID(?)  }"),
        m_strConnectionStr(_T(""))
      {
      }

      template <  typename _ConstrucParam1,typename _ConstrucParam2>
      void Initialize(const _ConstrucParam1& ref_Connection,const _ConstrucParam2& ref_StoredProc)
      {
          m_strConnectionStr = c_str_data(ref_Connection);
          if ( c_str_len(ref_StoredProc) != 0 ) {
              m_strStoredProc.Format(L"{  ? = CALL %s(?) }",c_str_data(ref_StoredProc) );
          }
      }

	LARGE_INTEGER   m_ID;
    CComBSTR        m_instance;
	// The following wizard-generated data members contain status
	// values for the corresponding fields in the column map. You
	// can use these values to hold NULL values that the database
	// returns or to hold error information when the compiler returns
	// errors. See Field Status Data Members in Wizard-Generated
	// Accessors in the Visual C++ documentation for more information
	// on using these fields.
	// NOTE: You must initialize these fields before setting/inserting data!

	DBSTATUS m_dwIDStatus;

	// The following wizard-generated data members contain length
	// values for the corresponding fields in the column map.
	// NOTE: For variable-length columns, you must initialize these
	//       fields before setting/inserting data!

	DBLENGTH m_dwIDLength;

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

	//DEFINE_COMMAND_EX(CSP_GetLastFileIDAccessor, L"{ ? = CALL dbo.DMP_GetLastFileID }")
    typedef CSP_GetLastFileIDAccessor _CommandClass;
    HRESULT GetDefaultCommand(LPCWSTR* ppwszCommand) throw () 
    { 
        *ppwszCommand = m_strStoredProc.GetString(); 
        return S_OK; 
    }

	// In order to fix several issues with some providers, the code below may bind
	// columns in a different order than reported by the provider

	BEGIN_COLUMN_MAP(CSP_GetLastFileIDAccessor)
		COLUMN_ENTRY_LENGTH_STATUS(1, m_ID, m_dwIDLength, m_dwIDStatus)
	END_COLUMN_MAP()

	BEGIN_PARAM_MAP(CSP_GetLastFileIDAccessor)
		SET_PARAM_TYPE(DBPARAMIO_OUTPUT)
		COLUMN_ENTRY(1, m_RETURN_VALUE)
        SET_PARAM_TYPE(DBPARAMIO_INPUT)
        COLUMN_ENTRY(2, m_instance)
	END_PARAM_MAP()


};

class CSP_GetLastFileID : public CCommand<CAccessor<CSP_GetLastFileIDAccessor>,CRowset >
{

public:

    template <  typename _ConstrucParam1,typename _ConstrucParam2>
    CSP_GetLastFileID (const _ConstrucParam1& ref_Connection,const _ConstrucParam2& ref_StoredProc)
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



//////////////////////////////////////////////////////////////////////////
//
//  CSP_GetLastFileIDAccessor Access Shims

static inline sint64_t get_ID(const CSP_GetLastFileID& ref)
{
    return ref.m_ID.QuadPart;
}



}}; //END Namespace

#pragma warning( pop )

