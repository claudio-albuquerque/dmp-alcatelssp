//****C++***********************************************************************
// SRC-MODULE  : ICCS Server
// MODULE-VERS : V1.0.0
//
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegistryValues.cpp,v $
// $Id: RegistryValues.cpp,v 1.2 2004/04/28 16:57:05 nuno Exp $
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
// PURPOSE     : Implementation of CRegistryValues, see header file for
//               detailed description.
//
// CREATED ON  : 05-12-2002 4:37:51
// CHANGED ON  : $Date: 2004/04/28 16:57:05 $
// CHANGED BY  : $Author: nuno $
//
// $Revision: 1.2 $ 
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
// Include files
////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "RegistryValues.h"

//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     CRegistryValues
/*!
 \VISIBILITY   Private

 \ARGUMENT     HKEY hkey_parent - parent key handle
 \ARGUMENT     const CString& rstr_key_name - key path (starts at parent)
 
 \RETURN       None.
 
 \PURPOSE      Constructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 4:39:32
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegistryValues::CRegistryValues(HKEY hkey_parent, const CString& rstr_key_name):
        CRegKeyAccessor(hkey_parent, rstr_key_name)        
{
}



//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     ~CRegistryValues
/*!
 \VISIBILITY   Public

 \ARGUMENTS    None.
 
 \RETURN       None.
 
 \PURPOSE      Destructor.
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 4:40:09
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
CRegistryValues::~CRegistryValues(void)
{
}



//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     ReadDefaultValueNOTSYNC
/*!
 \VISIBILITY   Protected

 \ARGUMENT     const CString& rstr_path - path
 \ARGUMENT     DWORD& rdw_val - value
 \ARGUMENT     const DWORD dw_default - default value
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Read the value and if not exits then write the default value
 
 \AUTHOR       nesculcas
 \DATE         05-12-2002 4:39:04
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegistryValues::ReadDefaultValueNOTSYNC(const CString& rstr_path, DWORD& rdw_val, const DWORD dw_default)
{
    bool bRet = true;

    if (ReadField(rstr_path, rdw_val) == false)
    {
        if( dw_default != -1 )
        {
            rdw_val = dw_default;
            bRet = WriteField(rstr_path, rdw_val);
        }
        else
        {
            bRet = false;
        }
    }

    return bRet;
}

bool CRegistryValues::ReadDefaultValueNOTSYNC(const CString& rstr_path, CString& rstr_value, CString rstr_default_value)
{
    bool bRet = true;

    if (ReadField(rstr_path, rstr_value) == false)
    {
        if( rstr_default_value != _T("") )
        {
            rstr_value = rstr_default_value;
            bRet = WriteField(rstr_path, rstr_value);
        }
        else
        {
            bRet = false;
        }
    }

    return bRet;
}

bool CRegistryValues::ReadDefaultValueNOTSYNC(const CString& rstr_path, OUT vecCString& rvet_value, CString rstr_default_value)
{
	bool bRet = true;

	if (ReadField(rstr_path, rvet_value) == false)
	{
		if( rstr_default_value != _T("") )
		{
			rvet_value.push_back(rstr_default_value);
			bRet = WriteField(rstr_path, rvet_value);
		}
		else
		{
			bRet = false;
		}
	}

	return bRet;
}

// #############################################################################
// =============================================================================
//						
// =============================================================================
// #############################################################################


//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     SetValueNotSync
/*!
 \VISIBILITY   Protected

 \ARGUMENT     const CString &rstr_filed - 
 \ARGUMENT     const CString &rstr_value - 
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Set the 
 
 \AUTHOR       nesculcas
 \DATE         18-01-2003 1:47:43
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegistryValues::SetValueNotSync(const CString &rstr_filed, const CString &rstr_value)
{
    bool bRet = true;
    
    if (WriteField(rstr_filed, 
                  rstr_value) == false)
	{
		//_ASSERTE(FALSE);
        bRet = false;
	}    

    return bRet;
}


//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     GetValueNotSync
/*!
 \VISIBILITY   Protected

 \ARGUMENT     const CString &rstr_filed - 
 \ARGUMENT     CString &rstr_value - 
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Get the 
 
 \AUTHOR       nesculcas
 \DATE         18-01-2003 1:47:47
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegistryValues::GetValueNotSync(const CString &rstr_filed, CString &rstr_value)
{
    bool bRet = true;
    
    if (ReadField(rstr_filed, 
                  rstr_value) == false)
	{
		//_ASSERTE(FALSE);
        bRet = false;
	}    

    return bRet;
}


//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     SetValueNotSync
/*!
 \VISIBILITY   Protected

 \ARGUMENT     const CString &rstr_filed - 
 \ARGUMENT     const DWORD dw_value - 
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Set the 
 
 \AUTHOR       nesculcas
 \DATE         18-01-2003 1:47:51
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegistryValues::SetValueNotSync(const CString &rstr_filed, const DWORD dw_value)
{
    bool bRet = true;
    
    if (WriteField(rstr_filed, 
                  dw_value) == false)
	{
		//_ASSERTE(FALSE);
        bRet = false;
	}    

    return bRet;
}


//******************************************************************************
//CLASS        CRegistryValues
//FUNCTION     GetValueNotSync
/*!
 \VISIBILITY   Protected

 \ARGUMENT     const CString &rstr_filed - 
 \ARGUMENT     DWORD& rdw_value - 
 
 \RETURN       bool - true if sucessuful, false otherwise
 
 \PURPOSE      Get the 
 
 \AUTHOR       nesculcas
 \DATE         18-01-2003 1:47:56
 
 \HISTORY      
 
 REVISION  DATE/TIME   AUTHOR         DESCRIPTION                             \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date/time> <author login> <description>                           \n
 
 \NOTES         None
*/
//******************************************************************************
bool CRegistryValues::GetValueNotSync(const CString &rstr_filed, DWORD& rdw_value)
{
    bool bRet = true;
    
    if (ReadField(rstr_filed, 
                  rdw_value) == false)
	{
		//_ASSERTE(FALSE);
        bRet = false;
	}    

    return bRet;
}

bool CRegistryValues::SetValueNotSync(const CString& rstr_filed, const vecCString& rvet_value)
{
	bool bRet = true;

	if (WriteField(rstr_filed,rvet_value) == false)
	{
		//_ASSERTE(FALSE);
		bRet = false;
	}    

	return bRet;
}