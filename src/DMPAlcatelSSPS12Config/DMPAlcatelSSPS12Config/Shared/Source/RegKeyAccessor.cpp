//****C++***********************************************************************
// SRC-MODULE  : ICCS
// MODULE-VERS : V1.0.0
//
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegKeyAccessor.cpp,v $
// $Id: RegKeyAccessor.cpp,v 1.1 2004/03/25 18:31:26 nuno Exp $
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
// PURPOSE     : Implementation of CRegKeyAccessor, see header file for
//               detailed description.
//
// CREATED ON  : 05-12-2002 3:02:40
// CHANGED ON  : $Date: 2004/03/25 18:31:26 $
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
#include "RegKeyAccessor.h"


//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     CRegKeyAccessor
/*!
 \VISIBILITY   Public

 \ARGUMENT     HKEY hkey_parent - parent key handle
 \ARGUMENT     const CString& rstr_key_name - key path (starts at parent)
 
 \RETURN       None.
 
 \PURPOSE      Constructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:03:16
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegKeyAccessor::CRegKeyAccessor(HKEY hkey_parent, const CString& rstr_key_name)
        : CRegKeyReader(hkey_parent,rstr_key_name)
{
}

//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     ~CRegKeyAccessor
/*!
 \VISIBILITY   Public

 \ARGUMENTS    None.
 
 \RETURN       None.
 
 \PURPOSE      Destructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:03:53
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegKeyAccessor::~CRegKeyAccessor(void)
{
}

//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     Create
/*!
 \VISIBILITY   Public

 \ARGUMENTS    None.
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Creates the registry key associated with this object
               (or opens it if already exists).
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:04:04
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyAccessor::Create(void)
{
    if (m_bOpened)
    {
        return true;
    }

    m_bOpened = (RegCreateKeyEx(
                      m_hkeyParent,
                      (LPCTSTR)m_strKeyName,
                      0,
                      NULL,
                      REG_OPTION_NON_VOLATILE,
                      KEY_ALL_ACCESS,
                      NULL,
                      &m_hKeyOpened,
                      NULL) == ERROR_SUCCESS);

    return m_bOpened;
}

//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     WriteField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to create/write
 \ARGUMENT     DWORD dw_value - value to write
 
 \RETURN       bool - (true) - if the value is successfully created/writen.
                      (false) - if it is not. The key or the field could not 
                      be crated.
 
 \PURPOSE      Writes a numerical value to a field in the registry key
          associated with this object. If the key does not exist, it is 
          created. If the field does not exist, it is created.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:04:38
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyAccessor::WriteField(const CString& rstr_field, DWORD dw_value)
{
    if (!Create())
    {
        return false;
    }

    LONG lRes = RegSetValueEx(
                        m_hKeyOpened,
                        (LPCTSTR)rstr_field,
                        NULL,
                        REG_DWORD,
                        (LPBYTE)&dw_value,
                        sizeof(DWORD));
    return ( lRes == ERROR_SUCCESS);
}

//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     WriteField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to create/write
 \ARGUMENT     const CString& rstr_value - value to write
 
 \RETURN       bool - (true) - if the value is successfully created/writen.
                      (false) - if it is not. The key or the field could not 
                      be crated.
 
 \PURPOSE      Writes a string value to a field in the registry key
          associated with this object. If the key does not exist, it is 
          created. If the field does not exist, it is created.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:07:41
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyAccessor::WriteField(const CString& rstr_field, 
                                 const CString& rstr_value)
{
    if (!Create())
    {
        return false;
    }

    LONG lRes = RegSetValueEx(
                        m_hKeyOpened,
                        (LPCTSTR)rstr_field,
                        NULL,
                        REG_SZ,
                        (LPBYTE)(LPCTSTR)CString(rstr_value),
                        rstr_value.GetLength()*sizeof(TCHAR));
    return ( lRes == ERROR_SUCCESS );
}


//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     WriteField
/*!
 \VISIBILITY   Public

 \ARGUMENT     const CString& rstr_field - name of the field to create/write
 \ARGUMENT     const BYTE* lpbt_data - info to write
 \ARGUMENT     const DWORD dw_size - size of data
 
 \RETURN       bool - (true) - if the value is successfully created/writen.
                      (false) - if it is not. The key or the field could not 
                      be crated.
 
 \PURPOSE      Writes a BYTE* value to a field in the registry key
          associated with this object. If the key does not exist, it is 
          created. If the field does not exist, it is created.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:08:17
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyAccessor::WriteField(const CString& rstr_field, 
                                 const BYTE* lpbt_data,
                                 const DWORD dw_size)
{
    if (!Create())
    {
        return false;
    }

    LONG lRes = RegSetValueEx(
                        m_hKeyOpened,
                        (LPCTSTR)rstr_field,
                        NULL,
                        REG_BINARY,
                        lpbt_data,
                        dw_size);
    return ( lRes == ERROR_SUCCESS );
}

bool CRegKeyAccessor::WriteField(const CString& rstr_field, const vecCString& rvet_value)
{

	int nCount=rvet_value.size();
	int nLengthTotal=0;

	for (int i=0;i<nCount;++i)
	{
		nLengthTotal+=rvet_value[i].GetLength()+1;
	}

	TCHAR* buffer = new TCHAR[nLengthTotal+2];

	UINT unINDEX = 0;
	for(vecCString::const_iterator itVet=rvet_value.begin();itVet!=rvet_value.end();itVet++)
	{
		DWORD unSize = (*itVet).GetLength()+1;
		memcpy(&buffer[unINDEX],(void*)((*itVet).GetString()), unSize * sizeof (TCHAR));
		unINDEX += unSize;
	}

	buffer[unINDEX] = '\0';
	buffer[++unINDEX] = '\0';

	LONG lRes = RegSetValueEx(
							  m_hKeyOpened,
							  (LPCTSTR)rstr_field,
							  NULL,
							  REG_MULTI_SZ,
							  (BYTE*) buffer,
							  unINDEX * sizeof (TCHAR));

	if (NULL != buffer) delete buffer;

	return ( lRes == ERROR_SUCCESS );

}


//******************************************************************************
//CLASS        CRegKeyAccessor
//FUNCTION     GetValideRegistryNodeName
/*!
 \VISIBILITY   Public

 \ARGUMENT     CString& rstr_node_name - node name
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Get the a new name for a new node (number name)
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 3:12:07
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegKeyAccessor::GetValideRegistryNodeName(CString& rstr_node_name)
{
    int     nIndex   = 0;
    CRegKey cRegKey;
    CString strKeyName;
    PHKEY hKeyOpened = NULL;
    
    while(true)
    {   
        // Generate the key name
        strKeyName.Format(_T("%s\\%d"), m_strKeyName, nIndex);

        // Try to opne a key
        if ( RegOpenKeyEx(
                      m_hkeyParent,
                      (LPCTSTR)strKeyName,
                      NULL,
                      KEY_ALL_ACCESS,
                      hKeyOpened) != ERROR_SUCCESS)
        {
            rstr_node_name.Format(_T("%d"), nIndex);
            break;
        }
        nIndex++;
    }

    return true;
}


bool CRegKeyAccessor::DeleteKey()
{ 
	return (RegDeleteKey(m_hkeyParent, (LPCTSTR)m_strKeyName) == ERROR_SUCCESS);
}

