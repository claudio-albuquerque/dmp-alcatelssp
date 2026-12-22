//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of SQL Rowset Fast Load
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma once


#pragma warning( push )

#ifndef _WIN64
    // Warning as to be considered when migrating to x64 so issue warning 4312 only once.
    #pragma warning( disable : 4312 )
#endif

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
    <map>
    <vector>
    <algorithm>
    FrameworkCommonTypes.h
    ./Source/oledbextensions.h
    ./Source/DBType.h
    ./Source/Patterns_Functor.hZ
*/

#include <map>
#include <vector>
#include <algorithm>
#include <locale>



#include "FrameworkCommonTypes.h"
#include "Source_Utils/OLEDB/oledbextensions.h"

#include "Source/Patterns_Functor.h"

#include "Source_Utils/OLEDB/DBType.h"

//TraceLog Message Definition
#include "SQLRowsetFastLoad.hpp.tmh" 


namespace FrameworkUtils { namespace OLEDB {





//******************************************************************************
//CLASS     CGenericDirectAccessor:
/*!
 \brief     Given a vector of CDBTypes it binds the multiple collumn itens
 
 \note      TODO: Implement a Status Variable to be checked by derived classes!
 
 \author    claudio.albuquerque
 \date      04/05/2007 11:17:13
*/
//******************************************************************************
class CGenericDirectAccessor: public CManualAccessor
{   
public:

    CGenericDirectAccessor()
    {
    }

    ~CGenericDirectAccessor()
    {

    }

    void Initialize(const vecDBType& vecTableDesc)
    {
        m_vecTableDescription=vecTableDesc;
    }

    template <class _DBClass>
    void Initialize(const _DBClass& refTableClass)
    {
        CONCEPT_MUST_IMPLEMENT(_DBClass::BuildDBMapping);

        m_vecTableDescription.empty();
        refTableClass.BuildDBMapping(m_vecTableDescription);
    }    

    HRESULT BindColumns(IUnknown* pUnk) throw()
    {
        HRESULT hr;


        hr=CreateAccessor((int)m_vecTableDescription.size(),NULL,0);            

        if (FAILED(hr)) return hr;

        for (vecDBType::iterator it=m_vecTableDescription.begin(), itEnd = m_vecTableDescription.end(); it != itEnd; ++it)
        {

            DBTYPE wType = (*it).GetDBType();
            DBLENGTH nLength=(*it).GetDBLength();            

            //
            DBBYTEOFFSET dataOffset=((*it).GetDataOffset());

            //
            //Note: Not being used
            //
            //BYTE nPrecision= (*it).GetPrecision();
            //BYTE nScale=(*it).GetScale();
            DBBYTEOFFSET lengthOffset=(*it).GetLengthOffset(); 
            DBBYTEOFFSET statusOffset=(*it).GetStatusOffset();

            //Note: The NULL pointer passed in CreateAccessor will be used has a base to calculate 
            //      the dataoffeset. Since we have the real dataOffset then pass it through the cast to void HACK
            AddBindEntry( (*it).GetOrdinal(),wType,nLength,(void*) dataOffset, (void*) lengthOffset, (void*) statusOffset);


        } 

        hr=CManualAccessor::BindColumns(pUnk);

        if (FAILED(hr)) return hr;

        return hr;
    }


private:

    vecDBType  m_vecTableDescription;
};



//******************************************************************************
//CLASS     CGenericDirectAccessorMultiTable:
/*!
 \brief     Given a vector of CDBTypes and the string of the table it binds the multiple collumn itens
 
 \note      Todo: Implement a Type List parameter for the AddTableDescription method
 
 \author    claudio.albuquerque
 \date      04/05/2007 11:19:24
*/
//******************************************************************************
class CGenericDirectAccessorMultiTable: public CManualAccessor
{
public:
    CGenericDirectAccessorMultiTable() : 
      m_bInitialized(false)
    {
    }

    ~CGenericDirectAccessorMultiTable()
    {

    }

    void Initialize(const mapStringW_vecDBType& refTablesDesc)
    {          
        m_mapTableDescription = refTablesDesc;
        m_bInitialized = true;
    }

    template <class _DBClass>       
    void Initialize(_DBClass& refTableClass)
    {
        CONCEPT_MUST_IMPLEMENT(_DBClass::BuildDBMapping);

        refTableClass.BuildDBMapping(m_mapTableDescription);
        m_bInitialized = true;
    }

    void AddTableDescription(const stringW& rstrTableName,const vecDBType& vecTableDesc)
    {
        m_mapTableDescription[rstrTableName] = vecTableDesc;
        m_bInitialized = true;
    }

    template <class _DBClass>   
    void AddTableDescription(const stringW& rstrTableName,const _DBClass& refTableClass)
    {
        CONCEPT_MUST_IMPLEMENT(_DBClass::BuildDBMapping);

        vecDBType vecTable;
        refTableClass.BuildDBMapping(vecTable);

        m_mapTableDescription[rstrTableName] = vecTable;
        m_bInitialized = true;
    }
    
    
    HRESULT BindColumns(const CSession& r_session, const stringW& rstrTableName,IUnknown* pUnk) throw()
    {
        HRESULT hr;

        DoTraceMessage(FrameworkInfo,"Binding Columns to DB %!WSTR!",rstrTableName.c_str() ); 

        mapStringW_vecDBType::iterator itTableName=m_mapTableDescription.find(rstrTableName);
        
        if (itTableName==m_mapTableDescription.end()) {

            return E_FAIL;
        }

        vecDBType& vecTableDescription=(*itTableName).second;
        hr=CreateAccessor((int)vecTableDescription.size(),NULL,0);            

        if (FAILED(hr)) return hr;

        CTable<CDynamicAccessor> cTable;
        hr = cTable.Open( r_session, rstrTableName.c_str() );

        uint32_t unTableCount = cTable.GetColumnCount();
        uint32_t unMapTableCount = (uint32_t) vecTableDescription.size();

        if ( unTableCount < unMapTableCount ) {
            DoTraceMessage(FrameworkError,"Number of columns in the database table (%u) is smaller than the map columns (%u)",unTableCount, unMapTableCount); 
        }

        if ( unTableCount > unMapTableCount ) {
            DoTraceMessage(FrameworkWarn,"Number of columns in the database table (%u) is bigger than the map columns (%u)",unTableCount, unMapTableCount); 
        }


        uint32_t unIndexCount(1);
        for (vecDBType::iterator it=vecTableDescription.begin(), itEnd = vecTableDescription.end(); it != itEnd; ++it, ++unIndexCount)
        {
            DBTYPE wType = (*it).GetDBType();
            DBLENGTH nLength=(*it).GetDBLength();

            DBBYTEOFFSET dataOffset= (*it).GetDataOffset();

            //Note: Not being used
            //
            //BYTE nPrecision= (*it).GetPrecision();
            //BYTE nScale=(*it).GetScale();
            //
            DBBYTEOFFSET lengthOffset=(*it).GetLengthOffset(); 
            DBBYTEOFFSET statusOffset=(*it).GetStatusOffset();

            //Note: The NULL pointer passed in CreateAccessor will be used has a base to calculate 
            //      the dataoffeset. Since we have the real dataOffset then pass it through the cast to void HACK
            AddBindEntry((*it).GetOrdinal(),wType,nLength,(void*) dataOffset, (void*) lengthOffset, (void*) statusOffset);            

            if (SUCCEEDED( hr ) && unIndexCount <= unTableCount ) {
                DBTYPE wTableType;
                cTable.GetColumnType( unIndexCount, &wTableType);
                
                if ( (wTableType == DBTYPE_STR && wType != DBTYPE_STR && wType != DBTYPE_WSTR)  &&
                     (wType != wTableType) ) 
                {
                    DoTraceMessage(FrameworkError,"Different types when binding Database Column (%d) %!WSTR! of Type: %d to MapDatabase Column (%d) %!WSTR! Size: %d Type: %d",unIndexCount, cTable.GetColumnName( unIndexCount ),wTableType,(*it).GetOrdinal(),(*it).GetFieldName().c_str(),nLength,wType); 
                } else {
                    DoTraceMessage(FrameworkDebug,"Database Column (%d) %!WSTR! of Type: %d binding to MapDatabase Column (%d) %!WSTR! Type: %d",unIndexCount, cTable.GetColumnName( unIndexCount ),wTableType ,(*it).GetOrdinal(),(*it).GetFieldName().c_str(),wType); 
                }                
            } else {
                DoTraceMessage(FrameworkDebug,"Binding Column (%d) %!WSTR! Size: %d Type: %d",(*it).GetOrdinal(),(*it).GetFieldName().c_str(),nLength,wType); 
            }
        } 

        hr=CManualAccessor::BindColumns(pUnk);

        if (FAILED(hr)) {
            DoTraceMessage(FrameworkError,"Binding Columns to DB %!WSTR! has errors %!HRESULT!",rstrTableName.c_str(),hr );
            return hr;
        }

        DoTraceMessage(FrameworkInfo,"Binding Columns to DB %!WSTR! was done with success",rstrTableName.c_str() ); 
        return hr;
    }
    
protected:
    vecStringW GetTableNames() const
    {
        using namespace FrameworkPatterns::Functor;

        vecStringW vecTableNames;//(m_mapTableDescription.size());
        
        std::transform(m_mapTableDescription.begin(),m_mapTableDescription.end(), std::back_inserter(vecTableNames),select1st() ) ;
       
        return vecTableNames;
    }

    bool IsInitialized() const
    {
        return m_bInitialized;
    }

private:
    mapStringW_vecDBType    m_mapTableDescription;
    bool                    m_bInitialized;

};


//******************************************************************************
//CLASS    ConnectionString
/*!
\brief     Connection String Helper

\note      

\author    claudio.albuquerque
\date      04/05/2007 11:22:42
*/
//******************************************************************************
class ConnectionString
{
    const stringW           m_strConnectionString;
    mapStringW2StringW      m_mapConnectionStringProperties;

    static const TCHAR szEMPTY_STRING[]; 

public:
    template <typename _TStr>
    ConnectionString(const _TStr& connection_string):
      m_strConnectionString(c_str_data(connection_string))
    {
        stringW::size_type LastIndex = 0;
        locale loc;
        

        while (true) {
       
            stringW::size_type Index = m_strConnectionString.find(L'=',LastIndex );

            if (stringW::npos == Index || LastIndex == Index) {
                break;
            }

            stringW strKey(m_strConnectionString,LastIndex, Index - LastIndex );
            LastIndex = Index;

            Index = m_strConnectionString.find(L';',LastIndex );

            if (stringW::npos == Index) {
                Index = LastIndex;
            }

            stringW strValue(m_strConnectionString,LastIndex+1, Index-LastIndex-1 );
            LastIndex = Index +1 ;

            use_facet<ctype<wchar_t>> ( loc ).toupper ( &strKey[0], &strKey[strKey.size()] );
            
            m_mapConnectionStringProperties.insert(mapStringW2StringW::value_type(strKey,strValue));
        }
    }

    stringW get_ConnectionString() const
    {
        return m_strConnectionString;
    }

    stringW get_Provider() const
    {
        static wchar_t wchProvider[] = {L"PROVIDER"};

        mapStringT2StringT::const_iterator it = m_mapConnectionStringProperties.find(wchProvider);
        if (m_mapConnectionStringProperties.end() == it) {
            return szEMPTY_STRING;
        }

        return (*it).second;
    }

};

const TCHAR __declspec(selectany) ConnectionString::szEMPTY_STRING[] ={L""};


//******************************************************************************
//CLASS    CRowsetFastLoadMultiTable
/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/05/2007 11:22:42
*/
//******************************************************************************
template <class TAccessor=CGenericDirectAccessorMultiTable>
class CRowsetFastLoadMultiTable : public CCommand<TAccessor>
{
private:
    typedef CCommand<TAccessor>     baseClass;

public:

    CRowsetFastLoadMultiTable():
      m_bSessionInitialized(false)
    {
    }

    ~CRowsetFastLoadMultiTable()
    {
        Close();
    }

    HRESULT Open(const stringW& strInitializationString , bool fPromptForInfo = false)
    {
        CONCEPT_MUST_IMPLEMENT(baseClass::GetTableNames);
     
        vecStringW vecstrTableName = baseClass::GetTableNames();

        return Open(strInitializationString, vecstrTableName, fPromptForInfo);
    }

    HRESULT Open(const stringW& strInitializationString, const vecStringW& vecstrTableName, bool fPromptForInfo = false)
    {
        static wchar_t *wchProvider[] = {L"SQLOLEDB.1", L"SQLNCLI.1"};

        Close();    

        ConnectionString connectionstr(strInitializationString);
        
        // Note: Legal C++ Code
        const stringT& rstr = connectionstr.get_Provider();

        if ( 0 != rstr.compare(wchProvider[0])  && 0 != rstr.compare(wchProvider[1]) ) {
            DoTraceMessage(FrameworkWarn,"Using an Database provider other than SQLOLEDB.1 or SQLNCLI.1 that and maybe does not conform to BULK INSERT interface. Open may fail"); 
        }
        
        HRESULT hr=m_db.OpenFromInitializationString(rstr.c_str(),strInitializationString.c_str(),fPromptForInfo);
        if (FAILED(hr)) {
            return hr;
        }

        return Open(vecstrTableName);
    }

    
    HRESULT Open(const stringW& strAuthentication,const stringW& strDataSource, const stringW& strCatalog,const vecStringW& vecstrTableName  )
    {
        Close();

        HRESULT hr;

        CDBPropSet	dbinit;

        dbinit.SetGUID(DBPROPSET_DBINIT);
        dbinit.AddProperty(DBPROP_AUTH_INTEGRATED, strAuthentication.c_str()  /*OLESTR("SSPI")*/ );
        dbinit.AddProperty(DBPROP_INIT_DATASOURCE, strDataSource.c_str()      /*OLESTR("(local)")*/ );
        dbinit.AddProperty(DBPROP_INIT_PROMPT, (short)4);
        dbinit.AddProperty(DBPROP_INIT_LCID, (long)2057);
        dbinit.AddProperty(DBPROP_INIT_CATALOG, strCatalog.c_str() /*OLESTR("pubs")*/ );

        hr = m_db.Open(_T("SQLOLEDB.1"), &dbinit);

        return Open(vecstrTableName  );
    }





    HRESULT InsertRow(const stringW& rstrTable,BYTE *pbtBuffer=NULL,int nAccessor = 0)
    {
        RUNTIME_ASSERT(m_pAccessor != NULL);
        HRESULT hr;
        BYTE *pbt;

        if (pbtBuffer == NULL) {
            pbt=m_pAccessor->GetBuffer();
        } else {
            pbt=pbtBuffer;
        }

        mapStringWIRowsetFastLoad::const_iterator it=m_mapspFastLoad.find(rstrTable);
        
        if ( it != m_mapspFastLoad.end() && (*it).second!=NULL) {
            
            IRowsetFastLoad* pi=(*it).second;
            
            hr = pi->InsertRow(m_pAccessor->GetHAccessor(nAccessor),pbt);
        }
        else {
            hr = E_NOINTERFACE;
        }

        return hr;
    }


    HRESULT Commit(const stringW& rstrTable, BOOL bDone = TRUE)
    {
        HRESULT hr;
        mapCStringIRowsetFastLoad::const_iterator it=m_mapspFastLoad.find(rstrTable);

        if ( it != m_mapspFastLoad.end() && (*it).second!=NULL) {

            hr = (*it).second->Commit(bDone);
        } else {
            hr = E_NOINTERFACE;
        }

        return hr;
    }

    HRESULT CommitAll(BOOL bDone = TRUE)
    {
        HRESULT hr(E_FAIL);
        
        for (mapStringWIRowsetFastLoad::const_iterator it=m_mapspFastLoad.begin(), itEnd = m_mapspFastLoad.end() ;it!=itEnd ;++it)
        {  
            if ( (*it).second!=NULL ) {

                hr = (*it).second->Commit(bDone);
            } else {
                RUNTIME_ASSERT(FALSE);
                return E_NOINTERFACE;
            }
        }        

//         struct  
//         {
//             IRowsetFastLoad*    piDB;
//             BOOL                Param;
//             HRESULT             hr;
//         };
// 
//         QueueUserWorkItem(CommitThreadShim,)
        return hr;
    }

    HRESULT Close()
    {
        
        for (mapStringWIRowsetFastLoad::iterator it=m_mapspFastLoad.begin();it!=m_mapspFastLoad.end();it++)
        {
            if ((*it).second!=NULL ) {

                ReleaseAccessors((*it).second);
                TAccessor::Close();
                (*it).second.Release();
                (*it).second=NULL;
            }
        }

        m_session.Close();
        m_db.Close();

        m_mapspFastLoad.clear();
        m_bSessionInitialized=false;

        return S_OK;
    }


private:
    HRESULT Open(const vecStringW& vecstrTableName)
    {
        CComPtr<IRowsetFastLoad>    spFastLoad;

        
        for (vecStringW::const_iterator it=vecstrTableName.begin();it!=vecstrTableName.end();it++)
        {
            spFastLoad=NULL;
            HRESULT hr=OpenFastLoadRowset(*it,spFastLoad);
            
            if (SUCCEEDED(hr) ) {
                
                m_mapspFastLoad.insert(mapStringWIRowsetFastLoad::value_type(*it,spFastLoad));
                
            } else {
            
                return hr;
            }
        }
        

        return S_OK;
    }



    HRESULT OpenFastLoadRowset(const stringW &rstrTableName,CComPtr<IRowsetFastLoad>    &spFastLoad)
    {
        HRESULT     hr;
        DBID        dbTableId;

        //Setup Table ID
        memset(&dbTableId,0,sizeof(DBID));
        dbTableId.eKind = DBKIND_NAME;
        dbTableId.uName.pwszName = new WCHAR[rstrTableName.size()+2];
        wcscpy_s( dbTableId.uName.pwszName,rstrTableName.size()+1, rstrTableName.c_str());

        if (m_bSessionInitialized==false) {
            // Enable Fast Load
            CComPtr<IDBProperties>  spProperties;
            CDBPropSet  sqlinit;
            sqlinit.SetGUID(DBPROPSET_SQLSERVERDATASOURCE);
            sqlinit.AddProperty(SSPROP_ENABLEFASTLOAD, true);

            sqlinit.AddProperty(SSPROP_FASTLOADOPTIONS,CComBSTR(_T("TABLOCK")) );

            hr = m_db.m_spInit->QueryInterface(IID_IDBProperties, (void**)&spProperties.p);
            if (FAILED(hr)) {
                delete [] dbTableId.uName.pwszName;
                return hr;
            }

            hr = spProperties->SetProperties(1, &sqlinit);
            if (FAILED(hr)) {
                delete [] dbTableId.uName.pwszName;
                return hr;
            } 

            hr = m_session.Open(m_db);
            if (FAILED(hr)) {
                delete [] dbTableId.uName.pwszName;
                return hr;
            } 

            m_bSessionInitialized=true;
        }
        
        // Open the table
        hr = m_session.m_spOpenRowset->OpenRowset(	NULL, &dbTableId, NULL, 
            IID_IRowsetFastLoad,
            0, NULL, 
            (LPUNKNOWN*) &spFastLoad);

        delete [] dbTableId.uName.pwszName;

        if (FAILED(hr)) {
            return hr;
        } 

        // Bind the parameters if we have't already
        hr = CCommand<TAccessor>::BindColumns(m_session,rstrTableName,spFastLoad);

        if (SUCCEEDED(hr))
            hr = BindFinished();

        return hr;
    }

private:
    bool                        m_bSessionInitialized;
    CSession	                m_session;    


    typedef std::map<stringW,CComPtr<IRowsetFastLoad>>  mapStringWIRowsetFastLoad;

    mapStringWIRowsetFastLoad                       m_mapspFastLoad;
    
    FrameworkUtils::OLEDB::CDataSourceEx            m_db;
};






//******************************************************************************
//CLASS    CRowsetFastLoad
/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/05/2007 11:23:32
*/
//******************************************************************************
template <class TAccessor=CGenericDirectAccessor>
class CRowsetFastLoad : public CCommand<TAccessor>
{

public:

    CRowsetFastLoad()
    {
        memset(&m_TableId,0,sizeof(DBID));
    }

    ~CRowsetFastLoad()
    {
        Close();
    }

    HRESULT Open(const stringW& strInitializationString,const stringW& strTableName, bool fPromptForInfo = false)
    {
        Close();    

        HRESULT hr=m_db.OpenFromInitializationString(_T("SQLOLEDB.1"),strInitializationString,fPromptForInfo);
        if (FAILED(hr)) {
            return hr;
        }

        return Open(strTableName);
    }



    HRESULT Open(const stringW& strAuthentication,const stringW& strDataSource, const stringW& strCatalog,const stringW& strTableName  )
    {
        Close();

        HRESULT hr;

        CDBPropSet	dbinit;

        dbinit.SetGUID(DBPROPSET_DBINIT);
        dbinit.AddProperty(DBPROP_AUTH_INTEGRATED, strAuthentication.c_str()  /*OLESTR("SSPI")*/ );
        dbinit.AddProperty(DBPROP_INIT_DATASOURCE, strDataSource.c_str()      /*OLESTR("(local)")*/ );
        dbinit.AddProperty(DBPROP_INIT_PROMPT, (short)4);
        dbinit.AddProperty(DBPROP_INIT_LCID, (long)2057);
        dbinit.AddProperty(DBPROP_INIT_CATALOG, strCatalog.c_str() /*OLESTR("pubs")*/ );

        hr = m_db.Open(_T("SQLOLEDB.1"), &dbinit);

        return Open(strTableName);
    }





    HRESULT InsertRow(BYTE *pbtBuffer=NULL,int nAccessor = 0)
    {
        RUNTIME_ASSERT(m_pAccessor != NULL);
        HRESULT hr;
        BYTE *pbt;

        if (pbtBuffer == NULL) {
            pbt=m_pAccessor->GetBuffer();
        } else {
            pbt=pbtBuffer;
        }

        if (m_spFastLoad != NULL)
        {
            hr = m_spFastLoad->InsertRow(m_pAccessor->GetHAccessor(nAccessor),pbt);
        }
        else
            hr = E_NOINTERFACE;
        return hr;
    }


    HRESULT Commit( BOOL bDone = TRUE)
    {
        HRESULT hr;
        if (m_spFastLoad != NULL)
        {
            hr = m_spFastLoad->Commit(bDone);
        }
        else
            hr = E_NOINTERFACE;
        return hr;
    }

    HRESULT Close()
    {
        if (m_spFastLoad != NULL)
        {
            ReleaseAccessors(m_spFastLoad);
            TAccessor::Close();
            m_spFastLoad.Release();
            m_spFastLoad=NULL;
        }

        m_session.Close();
        m_db.Close();

        if (m_TableId.uName.pwszName!=NULL) {
            delete [] m_TableId.uName.pwszName;
            m_TableId.uName.pwszName=NULL;
        }

        return S_OK;
    }


private:
    HRESULT Open(const CStringW& strTableName)
    {
        m_TableId.eKind = DBKIND_NAME;
        m_TableId.uName.pwszName = new WCHAR[strTableName.GetLength()+2];
        wcscpy_s( m_TableId.uName.pwszName,strTableName.GetLength()+1, strTableName);

        return OpenFastLoadRowset();
    }



    HRESULT OpenFastLoadRowset()
    {
        HRESULT hr;

        // Enable Fast Load
        CComPtr<IDBProperties>  spProperties;
        CDBPropSet  sqlinit;
        sqlinit.SetGUID(DBPROPSET_SQLSERVERDATASOURCE);
        sqlinit.AddProperty(SSPROP_ENABLEFASTLOAD, true);
        hr = m_db.m_spInit->QueryInterface(IID_IDBProperties, (void**)&spProperties.p);
        if (FAILED(hr)) return hr;
        hr = spProperties->SetProperties(1, &sqlinit);
        if (FAILED(hr)) return hr;

        hr = m_session.Open(m_db);
        if (FAILED(hr)) return hr;

        // Open the table
        hr = m_session.m_spOpenRowset->OpenRowset(	NULL, &m_TableId, NULL, 
            IID_IRowsetFastLoad,
            0, NULL, 
            (LPUNKNOWN*) &m_spFastLoad);
        if (FAILED(hr)) return hr;

        // Bind the parameters if we have't already
        hr = CCommand<TAccessor>::BindColumns( m_spFastLoad);

        if (SUCCEEDED(hr))
            hr = BindFinished();

        return hr;
    }

private:
    CSession	                m_session;    
    DBID                        m_TableId;
    CComPtr<IRowsetFastLoad>    m_spFastLoad;

    FrameworkUtils::OLEDB::CDataSourceEx               m_db;

};



}}; //End Namespace

#pragma warning( pop )