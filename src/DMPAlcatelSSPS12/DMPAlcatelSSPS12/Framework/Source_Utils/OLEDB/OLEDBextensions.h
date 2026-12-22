//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Extension of OLEDB CDataSource required for SQL Rowset Fast Load
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
        ./FrameWork/Source_ATLMFC/atldbcli8.hpp
*/

#include "./FrameWork/Source_ATLMFC/atldbcli8.hpp"

//TraceLog Message Definition
//#include "OLEDBExtensions.h.tmh"

namespace FrameworkUtils { namespace OLEDB {



class CDataSourceEx: public CDataSource
{
public:

    // Open the datasource specified by the passed initialization string
    HRESULT OpenFromInitializationString(LPCTSTR szProgID,LPCOLESTR szInitializationString, bool fPromptForInfo = false) throw()
    {

        HRESULT hr;
        CLSID   clsid;

        hr = CLSIDFromProgID(CComBSTR(szProgID), &clsid);
        if (FAILED(hr))
        {
            return hr;
        }


        m_spInit.Release();
        hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER, __uuidof(IDBInitialize),
            (void**)&m_spInit);
        if (FAILED(hr))
            return hr;

        CComPtr<IDataInitialize> spDataInit;

        hr = CoCreateInstance(__uuidof(MSDAINITIALIZE), NULL, CLSCTX_INPROC_SERVER,__uuidof(IDataInitialize), (void**)&spDataInit);
        //hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER,__uuidof(IDataInitialize), (void**)&spDataInit);
        if (FAILED(hr))
            return hr;

        hr = spDataInit->GetDataSource(NULL, CLSCTX_INPROC_SERVER, szInitializationString,
            __uuidof(IDBInitialize), (IUnknown**)&m_spInit.p);
        if (FAILED(hr))
            return hr;

        if( fPromptForInfo )
        {
            CComPtr<IDBProperties> spIDBProperties;
            hr = m_spInit->QueryInterface( &spIDBProperties );

            DBPROP rgProperties[1];
            DBPROPSET rgPropertySets[1];

            VariantInit(&rgProperties[0].vValue);
            rgProperties[0].dwOptions = DBPROPOPTIONS_REQUIRED;
            rgProperties[0].colid = DB_NULLID;
            rgProperties[0].dwPropertyID = DBPROP_INIT_PROMPT;
            rgProperties[0].vValue.vt = VT_I2;
            rgProperties[0].vValue.lVal = DBPROMPT_COMPLETEREQUIRED;

            rgPropertySets[0].rgProperties = rgProperties;
            rgPropertySets[0].cProperties = 1;
            rgPropertySets[0].guidPropertySet = DBPROPSET_DBINIT;

            hr = spIDBProperties->SetProperties( 1, rgPropertySets );
            if (FAILED(hr))
                return hr;
        }

        return m_spInit->Initialize();
    }
};

}}