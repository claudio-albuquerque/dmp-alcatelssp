//****H***********************************************************************
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegistryValues.h,v $
// $Id: RegistryValues.h,v 1.2 2004/04/28 16:57:05 nuno Exp $
// $State $
// $Locker:  $
//
// Copyright (c) Critical Software (www.criticalsoftware.com)
//
/*!
 \CLASS       CRegistryValues
 
 \MODULE      ICCS Server
  VERSION     V1.0.0
 
 \SPEC        CRITICAL-NNNN-XXX-NNNN-NN
 
 \OPSYSTEM    Windows 2000/NT/98/95
 
 \AUTHOR      nesculcas
 
 \KEYWORDS    ----
 
 \PURPOSE     interface for the CRegistryValues class.
               This class encapsulates all registry values and the access 
               to these values.

 \CREATED ON  05-12-2002 4:29:16
 \CHANGED ON  $Date: 2004/04/28 16:57:05 $
  CHANGED BY  $Author: nuno $
 
 \$Revision: 1.2 $ 
 \STICKY TAG  $Name:  $
 
 \INSPECTED   <date and time>
 \MODERATOR   <network login>
 
 \TABLES      <name of the database tables used>
 
 \HISTORY
 \REVISION  DATE        AUTHOR         DESCRIPTION							  \n
 --------- ----------- -------------- ----------------------------------------\n
 <number>  <date>      <author name>  <description>						  \n
 
 \NOTES        
 
*/
//******************************************************************************

#if !defined(AFX_REGISTRYVALUES_H__FDD42D5C_DEA0_43C8_AA1E_36EB8AB37E65__INCLUDED_)
#define AFX_REGISTRYVALUES_H__FDD42D5C_DEA0_43C8_AA1E_36EB8AB37E65__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

////////////////////////////////////////////////////////////////////////////////
// Include files
////////////////////////////////////////////////////////////////////////////////
#include "RegKeyAccessor.h"


class CRegistryValues : public CRegKeyAccessor
{
////////////////////////////////////////////////////////////////////////////////
// Constructor/Destructor
////////////////////////////////////////////////////////////////////////////////
public:
	CRegistryValues(HKEY hkey_parent, const CString& rstr_key_name);
	virtual ~CRegistryValues(void);

    bool ReadDefaultValueNOTSYNC(const CString& rstr_path, DWORD& rdw_val, const DWORD dw_default=-1);
    bool ReadDefaultValueNOTSYNC(const CString& rstr_path, CString& rstr_value, CString rstr_default_value=_T(""));
	bool ReadDefaultValueNOTSYNC(const CString& rstr_path, OUT vecCString& vet_value, CString rstr_default_value=_T(""));

    bool SetValueNotSync(const CString& rstr_filed, const CString& rstr_value);
    bool GetValueNotSync(const CString& rstr_filed, CString& rstr_value);
    bool SetValueNotSync(const CString& rstr_filed, const DWORD dw_value);
    bool GetValueNotSync(const CString& rstr_filed, DWORD& rdw_value);
	bool SetValueNotSync(const CString& rstr_filed, const vecCString& rvet_value);

////////////////////////////////////////////////////////////////////////////////
// Private function
////////////////////////////////////////////////////////////////////////////////
private:

////////////////////////////////////////////////////////////////////////////////
// Private members
////////////////////////////////////////////////////////////////////////////////
private:    
    CRegistryValues(const CRegistryValues& rc_registry_values);
    const CRegistryValues   operator=(const CRegistryValues& rc_registry_values);
};

#endif // !defined(AFX_REGISTRYVALUES_H__FDD42D5C_DEA0_43C8_AA1E_36EB8AB37E65__INCLUDED_)
