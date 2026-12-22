//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : OLEDB Access "Shims"
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
    .\Source_Wrappers\WRPcomutil.h
    ./FrameWork/Source_ATLMFC/atldbcli8.hpp
*/

#include "Source_ATLMFC/atldbcli8.hpp"
#include "Source_ATLMFC/sqlncli.h"

#include "./Source_Wrappers/WRPcomutil.h"

//TraceLog Message Definition
#include "OLEDBUtils.hpp.tmh"


namespace FrameworkUtils { namespace OLEDB {



//******************************************************************************
//FUNCTION  TraceErrorRecords
/*!
 \brief     Prints OLEDB Trace Error Messages to Log
 
 \param     hrErr - HRESULT return by OleDB access
 
 \return    None.
 
 \note      None
 
 \author    claudio.albuquerque
 \date      04/03/2007 12:59:38
*/
//******************************************************************************
    inline void TraceErrorRecords(HRESULT hrErr = S_OK)
    {
        CDBErrorInfo    ErrorInfo;
        ULONG           cRecords;
        HRESULT         hr;
        ULONG           i;
        _bstr_t         bstrDesc, bstrHelpFile, bstrSource;
        DWORD           dwHelpContext;

        // If the user passed in an HRESULT then trace it
        if (hrErr != S_OK)
            DoTraceMessage(FrameworkError,"Begin OLE DB Error Record dump for hr = %!HRESULT!",hrErr );	

        LCID lcLocale = GetSystemDefaultLCID();


        hr = ErrorInfo.GetErrorRecords(&cRecords);
        if (FAILED(hr) && ErrorInfo.m_spErrorInfo == NULL)
        {
            DoTraceMessage(FrameworkError,"No OLE DB Error Information found: hr = %!HRESULT!",hr );	
        }
        else
        {
            BSTR            bstrDescTemp;

            ErrorInfo.m_spErrorInfo->GetSource(&bstrDescTemp);
            bstrDesc.Attach(bstrDescTemp);
            DoTraceMessage(FrameworkError, "Source: %!WSTR!", bstrDesc );	

            ErrorInfo.m_spErrorInfo->GetDescription(&bstrDescTemp);
            bstrDesc.Attach(bstrDescTemp);
            DoTraceMessage(FrameworkError, "Description: %!WSTR! ", bstrDesc );


            for (i = 0; i < cRecords; i++)
            {                  
                BSTR bstrSourceTemp, bstrHelpFileTemp;
                
                hr = ErrorInfo.GetAllErrorInfo (i, lcLocale, &bstrDescTemp, &bstrSourceTemp, NULL,&dwHelpContext, &bstrHelpFileTemp);
                bstrSource.Attach(bstrSourceTemp);
                bstrDesc.Attach(bstrDescTemp);
                bstrHelpFile.Attach(bstrHelpFileTemp);

                if (FAILED(hr))
                {
                    DoTraceMessage(FrameworkError,"OLE DB Error Record dump retrieval failed: hr = %!HRESULT!",hr );	

                    return;
                }

                DoTraceMessage(FrameworkError,"#Row: %d #Source: %!WSTR!  #Description: %!WSTR!  #Help File: %!WSTR!  #Help Context: %d",i, bstrSource, bstrDesc, bstrHelpFile, dwHelpContext );
            }                

            DoTraceMessage(FrameworkError, "OLE DB Error Record" );	
        }
    }




    // DumpErrorInfo queries SQLOLEDB error interfaces, retrieving available status 
    // or error information. This version is called when an SQL Server error could occur.
    inline void DumpErrorInfo (IUnknown* pObjectWithError, REFIID IID_InterfaceWithError, BOOL &has_sql_errors ) {
        // Interfaces used in the example.
        IErrorInfo * pIErrorInfoAll = NULL;
        IErrorInfo * pIErrorInfoRecord = NULL;
        IErrorRecords * pIErrorRecords = NULL;
        ISupportErrorInfo * pISupportErrorInfo = NULL;
        ISQLErrorInfo * pISQLErrorInfo = NULL;
        ISQLServerErrorInfo * pISQLServerErrorInfo = NULL;

        // Number of error records.
        ULONG nRecs;
        ULONG nRec;

        // Basic error information from GetBasicErrorInfo.
        ERRORINFO errorinfo;

        // IErrorInfo values.
        BSTR bstrDescription;
        BSTR bstrSource;

        // ISQLErrorInfo parameters.
        BSTR bstrSQLSTATE;
        LONG lNativeError;

        // ISQLServerErrorInfo parameter pointers.
        SSERRORINFO * pSSErrorInfo = NULL;
        OLECHAR * pSSErrorStrings = NULL;

        // Hard-code an American English locale for the example.
        DWORD MYLOCALEID = 0x0409;

        has_sql_errors = 0;

        // Only ask for error information if the interface supports it.
        if (FAILED(pObjectWithError->QueryInterface(IID_ISupportErrorInfo, (void**) &pISupportErrorInfo)))   {
            DoTraceMessage(LogError,"SupportErrorErrorInfo interface not supported");
        }
        else if (FAILED(pISupportErrorInfo->InterfaceSupportsErrorInfo(IID_InterfaceWithError)))  {
            DoTraceMessage(LogError,"InterfaceWithError interface not supported");
        }            



        // Do not test the return of GetErrorInfo. It can succeed and return
        // a NULL pointer in pIErrorInfoAll. Simply test the pointer.
        GetErrorInfo(0, &pIErrorInfoAll);

        // Test to see if it's a valid OLE DB IErrorInfo interface exposing a list of records.
        if (pIErrorInfoAll != NULL)  {
            if (SUCCEEDED(pIErrorInfoAll->QueryInterface(IID_IErrorRecords, (void**) &pIErrorRecords))) {
                pIErrorRecords->GetRecordCount(&nRecs);

                // Within each record, retrieve information from each of the defined interfaces.
                for (nRec = 0; nRec < nRecs; nRec++) {
                    ULONG errorno = nRecs - nRec - 1;
                    // From IErrorRecords, get the HRESULT and a reference to the ISQLErrorInfo interface.
                    pIErrorRecords->GetBasicErrorInfo(errorno, &errorinfo);
                    pIErrorRecords->GetCustomErrorObject(errorno,IID_ISQLErrorInfo, (IUnknown**) &pISQLErrorInfo);

                    // Display the HRESULT, then use the ISQLErrorInfo.
                    DoTraceMessage(LogError,"HRESULT: %!HRESULT! ",errorinfo.hrError );                    

                    if (pISQLErrorInfo != NULL) {
                        pISQLErrorInfo->GetSQLInfo(&bstrSQLSTATE, &lNativeError);
                        // Display SQLSTATE and native error values.
                        DoTraceMessage(LogError,"SQLSTATE: %!WSTR!  Native Error: %ld",bstrSQLSTATE, lNativeError );                        

                        // SysFree BSTR references.
                        SysFreeString(bstrSQLSTATE);

                        // Get the ISQLServerErrorInfo interface from
                        // ISQLErrorInfo before releasing the reference.
                        pISQLErrorInfo->QueryInterface(IID_ISQLServerErrorInfo, (void**) &pISQLServerErrorInfo);

                        pISQLErrorInfo->Release();
                    }

                    // Test to ensure the reference is valid, then get error information from ISQLServerErrorInfo.
                    if (pISQLServerErrorInfo != NULL) {
                        pISQLServerErrorInfo->GetErrorInfo(&pSSErrorInfo, &pSSErrorStrings);

                        // ISQLServerErrorInfo::GetErrorInfo succeeds even when it
                        // has nothing to return. Test the pointers before using.
                        if (pSSErrorInfo) {
                            // Display the state and severity from the returned
                            // information. The error message comes from
                            // IErrorInfo::GetDescription.
                            DoTraceMessage(LogError,"Error state: %d     Severity: %d",pSSErrorInfo->bState, pSSErrorInfo->bClass);    
                            DoTraceMessage(LogError,"Procedure: %!WSTR!    Line: %d",pSSErrorInfo->pwszProcedure, pSSErrorInfo->wLineNumber);                                

                            has_sql_errors++;

                            // IMalloc::Free needed to release references on returned values.
                            LPMALLOC pMalloc = NULL;
                            CoGetMalloc(1, &pMalloc);

                            pMalloc->Free(pSSErrorStrings);
                            pMalloc->Free(pSSErrorInfo);
                        }

                        pISQLServerErrorInfo->Release();
                    }

                    if (SUCCEEDED(pIErrorRecords->GetErrorInfo(errno, MYLOCALEID, &pIErrorInfoRecord))) {
                        // Get the source and description (error message) from the record's IErrorInfo.
                        pIErrorInfoRecord->GetSource(&bstrSource);
                        pIErrorInfoRecord->GetDescription(&bstrDescription);

                        if (bstrSource != NULL) {
                            DoTraceMessage(LogError,"Source: %!WSTR!",bstrSource);                            
                            SysFreeString(bstrSource);
                        }

                        if (bstrDescription != NULL) {
                            DoTraceMessage(LogError,"Error message: %!WSTR!",bstrDescription);                            
                            SysFreeString(bstrDescription);
                        }

                        pIErrorInfoRecord->Release();
                    }
                }

                pIErrorRecords->Release();
            }
            else {
                // IErrorInfo is valid; get the source and
                // description to see what it is.
                pIErrorInfoAll->GetSource(&bstrSource);
                pIErrorInfoAll->GetDescription(&bstrDescription);

                if (bstrSource != NULL) {
                    DoTraceMessage(LogError,"Source: %!WSTR!",bstrSource);                     
                    SysFreeString(bstrSource);
                }

                if (bstrDescription != NULL) {                    
                    DoTraceMessage(LogError,"Error message: %!WSTR!",bstrDescription);  
                    SysFreeString(bstrDescription);
                }
            }

            pIErrorInfoAll->Release();
        }
        else {
            DoTraceMessage(LogError,"GetErrorInfo failed");             
        }

        if (pISupportErrorInfo != NULL)
            pISupportErrorInfo->Release();
    }


    // DumpErrorInfo queries SQLOLEDB error interfaces, retrieving available status
    // or error information. This version is called when SQL Server errors are not expected.
    inline void DumpErrorInfo (IUnknown* pObjectWithError, REFIID IID_InterfaceWithError) {
        BOOL has_sql_errors;
        DumpErrorInfo (pObjectWithError, IID_InterfaceWithError, has_sql_errors);
    }



//******************************************************************************
//FUNCTION  OLEDBExecute 
/*!
 \brief     Executes an OleDB Statement via Open
 
 \param     _DBConnect  - Database Connection
 \param     _Accessor   - Database Accessor
 \param     unRetries   - Number of Retries
 \param     unSleepTime - Sleep Time Between Retries
 
 \return    HRESULT of final operation
 
 \note      In case of Success, Accessor is NOT Closed
 
 \author    claudio.albuquerque
 \date      04/03/2007 13:00:30
*/
//******************************************************************************
    template <  class OLEDBDataConnection,
                class OLEDBAccessor >
    inline HRESULT OLEDBExecute (OLEDBDataConnection& _DBConnect,OLEDBAccessor& _Accessor,uint32_t unRetries,uint32_t unSleepTime)
    {

        HRESULT hr(S_OK);

        for (uint32_t dwRetries=0;dwRetries<=unRetries;dwRetries++)
        {      
            hr=_Accessor.Open(_DBConnect);
            if (SUCCEEDED(hr)) {
                
                break;                
            }
            OLEDB::TraceErrorRecords(hr);
            Sleep(unSleepTime*dwRetries);
            _Accessor.Close();      

            if (dwRetries!=0) {
                DoTraceMessage(FrameworkInfo,"Reconnecting to database" ); 


                BSTR* bstrConnectString;
                _DBConnect.GetInitializationString(&bstrConnectString,true);
                _DBConnect.Close();
                hr = _DBConnect.Open(bstrConnectString);
                SysFreeString(bstrConnectString);

                if (FAILED(hr)) {
                    DoTraceMessage(FrameworkError,"Error in the reconnection to the database" ); 
                    Sleep(unSleepTime);
                    if ( FAILED (hr = _DBConnect.Open(bstrConnectString))) {
                        DoTraceMessage(FrameworkError,"The reconnection to the database Failed" ); 
                        break;
                    }
                }
            }

            DoTraceMessage(FrameworkInfo, "Retry commiting data to database" ); 
        }
        
        return hr;
    }


//******************************************************************************
//FUNCTION  OLEDBExecute 
/*!
\brief     Executes an OleDB Statement via OpenAll

\param     _Accessor   - Database Accessor
\param     unRetries   - Number of Retries
\param     unSleepTime - Sleep Time Between Retries

\return    HRESULT of final operation

\note      In case of Success, Accessor is NOT Closed

\author    claudio.albuquerque
\date      04/03/2007 13:00:30
*/
//******************************************************************************
    template <class OLEDBAccessor>
    inline HRESULT OLEDBExecute (OLEDBAccessor& _Accessor,uint32_t unRetries,uint32_t unSleepTime)
    {

        HRESULT hr(S_OK);

        for (uint32_t dwRetries=0;dwRetries<=unRetries;dwRetries++)
        {      
            hr=_Accessor.OpenAll();
            if (SUCCEEDED(hr)) {
                
                break;                
            }
            
            LPCWSTR lpstr;
            _Accessor.GetDefaultCommand(&lpstr);
            DoTraceMessage(FrameworkError,"Error Executing: %!WSTR!", lpstr);

            OLEDB::TraceErrorRecords(hr);
            Sleep(unSleepTime*dwRetries);
            _Accessor.CloseAll();      

            DoTraceMessage(FrameworkWarn,"Retrying database operation..." ); 
        }

        return hr;
    }


}}; //END Namespace