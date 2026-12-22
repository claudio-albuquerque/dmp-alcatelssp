//****C++***********************************************************************
// SRC-MODULE  : ICCS
// MODULE-VERS : V1.0.0
//
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegKeyReader.cpp,v $
// $Id: RegKeyReader.cpp,v 1.1 2004/03/25 18:31:33 nuno Exp $
// $State $
// $Locker:  $
//
// Copyright (c) Critical Software (www.criticalsoftware.com)
//
// SPEC-NO     : CRITICAL-NNNN-XXX-NNNN-NN
//
// OS-TYPE     : Windows 2000/NT/98/95
//
// AUTHOR      : nesculcas
//
// KEYWORDS    : ----
// PURPOSE     : Implementation of CRegKeyReader, see header file for
//               detailed description.
//
// CREATED ON  : 05-12-2002 3:12:21
// CHANGED ON  : $Date: 2004/03/25 18:31:33 $
// CHANGED BY  : $Author: nuno $
//
// $Revision: 1.1 $ 
// STICKY TAG  : $Name:  $
//
// INSPECTED ON: <date and time>
// MODERATOR   : <network login>
//
// TABLES      : <name of the database tables used>
// 
// HISTORY TABLE
// REVISION  DATE        AUTHOR         DESCRIPTION
// --------- ----------- -------------- ----------------------------------------
// <number>  <date>      <author name>  <description>
// 
// NOTES      :
// 
//******************************************************************************

////////////////////////////////////////////////////////////////////////////////
// Includes
////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "RegKeyReader.h"

//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     CRegKeyReader
/*!
 \VISIBILITY   Protected

 \ARGUMENT     HKEY hkey_parent - parent key handle
 \ARGUMENT     const CString& rstr_key_name - key path (starts at parent)
 
 \RETURN       None.
 
 \PURPOSE      Constructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:12:33
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegKeyReader::CRegKeyReader(HKEY hkey_parent, const CString& rstr_key_name)
        : m_hkeyParent(hkey_parent),
          m_hKeyOpened(NULL),
          m_strKeyName(rstr_key_name),
          m_bOpened(false)
{
}

//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     ~CRegKeyReader
/*!
 \VISIBILITY   Public

 \ARGUMENTS    None.
 
 \RETURN       None.
 
 \PURPOSE      Destructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:13:09
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegKeyReader::~CRegKeyReader(void)
{
}

//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     Exists
/*!
 \VISIBILITY   Public

 \ARGUMENTS    None.
 
 \RETURN       bool - (true) if the key is opened successfully OR if
                      it was already opened.
                      (false) otherwise. Probably the key doesn't exist.
 
 \PURPOSE      Key accessibility test
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:13:24
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyReader::Exists(void)
{
    if (m_bOpened)
    {
        return true;
    }

    m_bOpened = (RegOpenKeyEx(
                      m_hkeyParent,
                      (LPCTSTR)m_strKeyName,
                      NULL,
                      KEY_ALL_ACCESS,
                      &m_hKeyOpened) == ERROR_SUCCESS);
    
    return m_bOpened;
}

//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     ReadField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to read
 \ARGUMENT     DWORD& rdw_value - reference to return the read value
 
 \RETURN       bool - (true) - if the value is successfully read.
                      (false) - if it is not. Probably the specified field 
                          does not exist in the registry or the registry key
                          associated with this object does not exist in the 
                          registry.
 
 \PURPOSE      Reads a numerical value from a field in the registry key
          associated with this object.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:14:09
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyReader::ReadField(const CString& rstr_field, DWORD& rdw_value)
{
    if (!Exists())
    {
        return false;
    }
        
	DWORD dwSize(sizeof(DWORD));

	LONG lResult = RegQueryValueEx(
								   m_hKeyOpened,                // handle to key
								   (LPCTSTR)rstr_field,         // value name
								   NULL,                        // reserved
								   NULL,                     // type buffer
								   (LPBYTE)&rdw_value,                   // data buffer
								   &dwSize                      // size of data buffer
								  );

    //_ASSERTE(dwType==REG_DWORD);

	return (lResult == ERROR_SUCCESS);
}

//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     ReadField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to read
 \ARGUMENT     CString& rstr_value - CString object non-const reference 
                              to return the read value
 \ARGUMENT     DWORD dw_max_value_length - max string value length
 
 \RETURN       bool - (true) - if the value is successfully read.
                      (false) - if it is not. Probably the specified field 
                          does not exist in the registry or the registry key
                          associated with this object does not exist in the 
                          registry.
 
 \PURPOSE      Reads a string value from a field in the registry key
          associated with this object
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:18:29
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyReader::ReadField(const CString& rstr_field, 
                              CString& rstr_value)
{
    if (!Exists())
    {
        return false;
    }
    
    DWORD dwType(0);
	DWORD dwSize(0);

	LONG lResult = RegQueryValueEx(
								   m_hKeyOpened,                // handle to key
								   (LPCTSTR)rstr_field,         // value name
								   NULL,                        // reserved
								   &dwType,                     // type buffer
								   NULL,                        // data buffer
								   &dwSize                      // size of data buffer
								  );

	if (lResult == ERROR_SUCCESS && dwType == REG_SZ)
	{
        if(dwSize==0)
        {
            rstr_value.Empty();
            return true;
        }

        dwSize++; //Add extra char. Unknown if Size returned by RegQueryValueEx accounts for null char, so it's saffer

		TCHAR* pchData = new TCHAR[dwSize];
		if (pchData != NULL)
		{
			lResult = RegQueryValueEx(
									   m_hKeyOpened,              // handle to key
									   (LPCTSTR)rstr_field,       // value name
									   NULL,                        // reserved
									   &dwType,                     // type buffer
									   (LPBYTE)pchData,                     // data buffer
									   &dwSize                      // size of data buffer
									 );

			if (lResult == ERROR_SUCCESS)
			{
                rstr_value = pchData;
                delete[] pchData;
                pchData = NULL;
				return true;
			}
			else
			{
				delete [] pchData;
			}
        }
    }

    return false;
}


//******************************************************************************
//CLASS        CRegKeyReader
//FUNCTION     ReadField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to read
 \ARGUMENT     BYTE** lppbt_data - 
 \ARGUMENT     DWORD* pdw_size - 
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:25:02
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         The caller is responsible to release the memory of the BYTE** if
                function succedes
*/
//******************************************************************************
bool CRegKeyReader::ReadField(const CString& rstr_field, 
                              BYTE** lppbt_data, DWORD* pdw_size)
{
    if (!Exists())
    {
        return false;
    }
    
    DWORD dwType(0);
	DWORD dwSize(0);

	LONG lResult = RegQueryValueEx(
								   m_hKeyOpened,                // handle to key
								   (LPCTSTR)rstr_field,         // value name
								   NULL,                        // reserved
								   &dwType,                     // type buffer
								   NULL,                        // data buffer
								   &dwSize                      // size of data buffer
								  );

	if (lResult == ERROR_SUCCESS && dwType == REG_BINARY)
	{
        if(dwSize==0)
        {
            pdw_size=0;
            *lppbt_data=NULL;
            return true;
        }

		
		BYTE* pbtData = new BYTE[dwSize];
		if (pbtData != NULL)
		{

			lResult = RegQueryValueEx(
									   m_hKeyOpened,              // handle to key
									   (LPCTSTR)rstr_field,     // value name
									   NULL,                        // reserved
									   &dwType,                     // type buffer
									   pbtData,                     // data buffer
									   &dwSize                      // size of data buffer
									 );

			if (lResult == ERROR_SUCCESS)
			{
                *lppbt_data = pbtData;
                *pdw_size = dwSize;
				return true;
			}
			else
			{
				delete [] pbtData;
			}
        }
    }

    return false;
}


bool CRegKeyReader::ReadField(const CString& rstr_field,OUT vecCString& rvet_value)
{
	DWORD dwAllocBufferSize;
	dwAllocBufferSize=0;

	CRegKey cRegBaseKey;
	cRegBaseKey.Attach(m_hKeyOpened);
	RegQueryValueEx(cRegBaseKey,rstr_field,NULL,NULL,NULL,&dwAllocBufferSize);

	if (dwAllocBufferSize==0) {
		cRegBaseKey.Detach();
		return (false);
	}


	std::auto_ptr<TCHAR> ptchBuffer(new TCHAR[dwAllocBufferSize]);
	long lRetVal=cRegBaseKey.QueryMultiStringValue(rstr_field, ptchBuffer.get(), &dwAllocBufferSize);
	cRegBaseKey.Detach();

	if (lRetVal!=ERROR_SUCCESS) {
		return false;
	}

	size_t   Index(0);
	size_t   StrLen;
	TCHAR*  pBuffer = ptchBuffer.get(); 
	while ( (StrLen = _tcslen( &pBuffer[Index]) ) != 0)
	{
		rvet_value.push_back(CString( &pBuffer[Index]) );
		Index += StrLen + 1;
	}        

	return true;

}