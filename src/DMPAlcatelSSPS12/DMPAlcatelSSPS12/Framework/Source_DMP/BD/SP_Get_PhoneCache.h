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
// CREATED ON  : 03/30/2007 12:58:13
//******************************************************************************

// Get_PhoneCache.h : Declaration of the CSP_Get_PhoneCache

#pragma once

// code generated on sábado, 1 de Abril de 2006, 0:22
#pragma warning( push )
#pragma warning( disable : 6031 )

namespace FrameworkDMP { namespace DB {

class CSP_Get_PhoneCacheAccessor
{

    CStringW m_strStoredProc;
    CStringW m_strConnectionStr;

public:

      CSP_Get_PhoneCacheAccessor():      
        m_strStoredProc(L"{ ? = CALL dbo.DMP_Get_MatchPhNumberCache }"),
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
    
      
    CComBSTR m_Match;
    CComBSTR m_Desig;
    CComBSTR m_CCode;
    CComBSTR m_NCode;
    CComBSTR m_OrigDest;
    LONG m_Size;

    // The following wizard-generated data members contain status
    // values for the corresponding fields in the column map. You
    // can use these values to hold NULL values that the database
    // returns or to hold error information when the compiler returns
    // errors. See Field Status Data Members in Wizard-Generated
    // Accessors in the Visual C++ documentation for more information
    // on using these fields.
    // NOTE: You must initialize these fields before setting/inserting data!

    DBSTATUS m_dwMatchStatus;
    DBSTATUS m_dwDesigStatus;
    DBSTATUS m_dwCCodeStatus;
    DBSTATUS m_dwNCodeStatus;
    DBSTATUS m_dwOrigDestStatus;
    DBSTATUS m_dwSizeStatus;


    // The following wizard-generated data members contain length
    // values for the corresponding fields in the column map.
    // NOTE: For variable-length columns, you must initialize these
    //       fields before setting/inserting data!

    DBLENGTH m_dwMatchLength;
    DBLENGTH m_dwDesigLength;
    DBLENGTH m_dwCCodeLength;
    DBLENGTH m_dwNCodeLength;
    DBLENGTH m_dwOrigDestLength;
    DBLENGTH m_dwSizeLength;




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

	//DEFINE_COMMAND_EX(CSP_Get_PhoneCacheAccessor, L"{ ? = CALL dbo.Get_PhoneCache }")
    typedef CSP_Get_PhoneCacheAccessor _CommandClass;
    HRESULT GetDefaultCommand(LPCWSTR* ppwszCommand) throw () 
    { 
        *ppwszCommand = m_strStoredProc.GetString(); 
        return S_OK; 
    }

    BEGIN_COLUMN_MAP(CSP_Get_PhoneCacheAccessor)
        COLUMN_ENTRY_LENGTH_STATUS(1, m_Match, m_dwMatchLength, m_dwMatchStatus)
        COLUMN_ENTRY_LENGTH_STATUS(2, m_Size, m_dwSizeLength, m_dwSizeStatus)
        COLUMN_ENTRY_LENGTH_STATUS(3, m_Desig, m_dwDesigLength, m_dwDesigStatus)
        COLUMN_ENTRY_LENGTH_STATUS(4, m_CCode, m_dwCCodeLength, m_dwCCodeStatus)
        COLUMN_ENTRY_LENGTH_STATUS(5, m_NCode, m_dwNCodeLength, m_dwNCodeStatus)
        COLUMN_ENTRY_LENGTH_STATUS(6, m_OrigDest, m_dwOrigDestLength, m_dwOrigDestStatus)
    END_COLUMN_MAP()

	BEGIN_PARAM_MAP(CSP_Get_PhoneCacheAccessor)
		SET_PARAM_TYPE(DBPARAMIO_OUTPUT)
		COLUMN_ENTRY(1, m_RETURN_VALUE)
	END_PARAM_MAP()
};

class CSP_Get_PhoneCache : public CCommand<CAccessor<CSP_Get_PhoneCacheAccessor>, CBulkRowset >
{
public:

    CSP_Get_PhoneCache (const CString& ref_Connection,const CString& ref_StoredProc, DWORD num_rows=10)
    {
        SetRows(num_rows);
        Initialize(ref_Connection,ref_StoredProc);
    }

    CString GetMatch()
    {
        return CString(m_Match);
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
//  CSP_Get_PhoneCache Access Shims

static inline uint32_t get_MatchLength(const CSP_Get_PhoneCache& ref)
{

    return ref.m_Match.Length();
}

static inline CString get_CodNormalizado(const CSP_Get_PhoneCache& ref)
{
    return CString(ref.m_Match);
}

static inline CString get_CCode(const CSP_Get_PhoneCache& ref)
{
    return CString(ref.m_CCode);
}

static inline CString get_NCode(const CSP_Get_PhoneCache& ref)
{
    return CString(ref.m_NCode);
}

static inline CString get_OrigDest(const CSP_Get_PhoneCache& ref)
{
    return CString(ref.m_OrigDest);
}

static inline CString get_Designacao(const CSP_Get_PhoneCache& ref)
{
    return CString(ref.m_Desig);
}

}}; //END Namespace

#pragma warning( pop )