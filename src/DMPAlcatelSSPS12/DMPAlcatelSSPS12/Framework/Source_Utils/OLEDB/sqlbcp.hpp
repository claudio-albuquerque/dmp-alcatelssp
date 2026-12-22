//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Creation of CBCPSession for SQL BCP Load
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
    sqlncli.h
*/

//#include "./FrameWork/Source_ATLMFC/atldbcli8.hpp"

// #undef _SQLOLEDB_H_
// #define __SQLVARENUM_ENUM_DEFINED__
// #define __SSERRORINFO_STRUCT_DEFINED__
// #define __ISQLServerErrorInfo_INTERFACE_DEFINED__
// #define __IUMSInitialize_INTERFACE_DEFINED__
//#undef __IBCPSession_FWD_DEFINED__
//#include "Source_ATLMFC/sqlncli.h"



#include "sqlbcp.hpp.tmh"



namespace FrameworkUtils { namespace OLEDB {


    class CBCPSession
    {
    public:
        ~CBCPSession()
        {
            Close();
        }

        // Create a session on the passed datasource
        HRESULT Open(const CDataSource& ds, DBPROPSET *pPropSet = NULL, ULONG ulPropSets = 0) throw()
        {
            CComPtr<IDBCreateSession> spSession;

            // Check we have connected to the database
            ATLASSERT(ds.m_spInit != NULL);

            HRESULT hr = ds.m_spInit->QueryInterface(__uuidof(IDBCreateSession), (void**)&spSession);
            if (FAILED(hr))
                return hr;

            hr = spSession->CreateSession( NULL, IID_IBCPSession, (IUnknown **) &m_spBCPSession.p );
            

            if( pPropSet != NULL && SUCCEEDED(hr) && m_spBCPSession != NULL )
            {
                // If the user didn't specify the default parameter, use one
                if (pPropSet != NULL && ulPropSets == 0)
                    ulPropSets = 1;

                CComPtr<ISessionProperties> spSessionProperties;
                hr = spSession->QueryInterface(__uuidof(ISessionProperties), (void**)&spSessionProperties);
                if(FAILED(hr))
                    return hr;

                hr = spSessionProperties->SetProperties( ulPropSets, pPropSet );
            }
            return hr;
        }

        // Close the session
        void Close() throw()
        {
            m_spBCPSession.Release();
        
        }




        HRESULT ColFmt(/* [in] */ DBORDINAL idxUserDataCol,
            /* [in] */ int eUserDataType,
            /* [in] */ int cbIndicator,
            /* [in] */ int cbUserData,
            /* [size_is][in] */ BYTE *pbUserDataTerm,
            /* [in] */ int cbUserDataTerm,
            /* [in] */ DBORDINAL idxServerCol)
        {
            return m_spBCPSession->BCPColFmt(idxUserDataCol,eUserDataType,cbIndicator, cbUserData, pbUserDataTerm, cbUserDataTerm,idxServerCol );
        }

        HRESULT Columns( /* [in] */ DBCOUNTITEM nColumns)
        {
            return m_spBCPSession->BCPColumns(nColumns);
        }

        HRESULT Control( /* [in] */ int eOption,/* [in] */ void *iValue)
        {
            return m_spBCPSession->BCPControl(eOption, iValue);
        }

        HRESULT Done( void)
        {
            return m_spBCPSession->BCPDone();
        }

        HRESULT Exec( /* [out] */ DBROWCOUNT *pRowsCopied)
        {
            return m_spBCPSession->BCPExec(pRowsCopied);
        }

        HRESULT Init(/* [string][in] */ const wchar_t *pwszTable,
            /* [string][in] */ const wchar_t *pwszDataFile,
            /* [string][in] */ const wchar_t *pwszErrorFile,
            /* [in] */ int eDirection)
        {
            return m_spBCPSession->BCPInit(pwszTable,pwszDataFile,pwszErrorFile,eDirection);
        }

        HRESULT ReadFmt(/* [string][in] */ const wchar_t *pwszFormatFile)
        {
            return m_spBCPSession->BCPReadFmt(pwszFormatFile);
        }

        HRESULT WriteFmt(/* [string][in] */ const wchar_t *pwszFormatFile)
        {
            return m_spBCPSession->BCPWriteFmt(pwszFormatFile);
        }


        
        CComPtr<IBCPSession>    m_spBCPSession;
    };


    //******************************************************************************
    //CLASS    CRowsetBCP
    /*!
    \brief     

    \note      

    \author    claudio.albuquerque
    \date      04/05/2007 11:22:42
    */
    //******************************************************************************

    class CBCPRowset 
    {
    private:

    public:

          CBCPRowset():
            m_bSessionInitialized(false)
          {
          }

          ~CBCPRowset()
          {
              Close();
          }


          HRESULT Open(const stringW& strInitializationString, bool fPromptForInfo = false)
          {
              static wchar_t *wchProvider[] = {L"SQLNCLI.1"};

              Close();    

              ConnectionString connectionstr(strInitializationString);

              // Note: Legal C++ Code
              const stringT& rstr = connectionstr.get_Provider();

              if ( 0 != rstr.compare(wchProvider[0]) ) {
                  DoTraceMessage(FrameworkWarn,"Using an Database provider other than SQLNCLI.1 and that maybe does not conform to BCP interface. Open may fail"); 
              }

              HRESULT hr=m_db.OpenFromInitializationString(rstr.c_str(),strInitializationString.c_str(),fPromptForInfo);
              if (FAILED(hr)) {
                  return hr;
              }

              return Open();
          }


          HRESULT Open(const stringW& strAuthentication,const stringW& strDataSource, const stringW& strCatalog )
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

              return Open();
          }

         IBCPSession* get_interface () const
         {
             return m_session.m_spBCPSession.p;
         }


          HRESULT Close()
          {

              m_session.Close();
              m_db.Close();
              m_bSessionInitialized=false;

              return S_OK;
          }



            HRESULT ColFmt(/* [in] */ DBORDINAL idxUserDataCol,
                /* [in] */ int eUserDataType,
                /* [in] */ int cbIndicator,
                /* [in] */ int cbUserData,
                /* [size_is][in] */ BYTE *pbUserDataTerm,
                /* [in] */ int cbUserDataTerm,
                /* [in] */ DBORDINAL idxServerCol)
            {
                return m_session.ColFmt(idxUserDataCol,eUserDataType,cbIndicator, cbUserData, pbUserDataTerm, cbUserDataTerm,idxServerCol );
            }

            HRESULT Columns( /* [in] */ DBCOUNTITEM nColumns)
            {
                return m_session.Columns(nColumns);
            }

            HRESULT Control( /* [in] */ int eOption,/* [in] */ void *iValue)
            {
                return m_session.Control(eOption, iValue);
            }

            HRESULT Done( void)
            {
                return m_session.Done();
            }

            HRESULT Exec( /* [out] */ DBROWCOUNT *pRowsCopied)
            {
                return m_session.Exec(pRowsCopied);
            }

            HRESULT Init(/* [string][in] */ const wchar_t *pwszTable,
                            /* [string][in] */ const wchar_t *pwszDataFile,
                            /* [string][in] */ const wchar_t *pwszErrorFile,
                            /* [in] */ int eDirection)
            {
                return m_session.Init(pwszTable,pwszDataFile,pwszErrorFile,eDirection);
            }

            HRESULT ReadFmt(/* [string][in] */ const wchar_t *pwszFormatFile)
            {
                return m_session.ReadFmt(pwszFormatFile);
            }

            HRESULT WriteFmt(/* [string][in] */ const wchar_t *pwszFormatFile)
            {
                return m_session.WriteFmt(pwszFormatFile);
            }

    private:
        HRESULT Open()
        {

            HRESULT hr = S_OK;

            if (m_bSessionInitialized==false) {
                // Enable Fast Load
                CComPtr<IDBProperties>  spProperties;
                CDBPropSet  sqlinit;
                sqlinit.SetGUID(DBPROPSET_SQLSERVERDATASOURCE);
                sqlinit.AddProperty(SSPROP_ENABLEBULKCOPY, true);                

                hr = m_db.m_spInit->QueryInterface(IID_IDBProperties, (void**)&spProperties.p);
                if (FAILED(hr)) {
                    return hr;
                }

                hr = spProperties->SetProperties(1, &sqlinit);
                if (FAILED(hr)) {
                    return hr;
                } 

                hr = m_session.Open(m_db);
                if (FAILED(hr)) {
                    return hr;
                } 

                m_bSessionInitialized=true;
            }

            return hr;
        }



    private:
        bool                        m_bSessionInitialized;
        CBCPSession	                m_session;    


        FrameworkUtils::OLEDB::CDataSourceEx            m_db;
    };

}}