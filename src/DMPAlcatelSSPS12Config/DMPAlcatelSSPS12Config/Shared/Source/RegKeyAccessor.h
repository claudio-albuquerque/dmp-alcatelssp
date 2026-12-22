//****H***********************************************************************
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegKeyAccessor.h,v $
// $Id: RegKeyAccessor.h,v 1.1 2004/03/25 18:31:30 nuno Exp $
// $State $
// $Locker:  $
//
// Copyright (c) Critical Software (www.criticalsoftware.com)
//
/*!
 \CLASS       CRegKeyAccessor
 
 \MODULE      ICCS Server
  VERSION     V1.0.0
 
 \SPEC        CRITICAL-NNNN-XXX-NNNN-NN
 
 \OPSYSTEM    Windows 2000/NT/98/95
 
 \AUTHOR      nesculcas
 
 \KEYWORDS    ----
 
 \PURPOSE     This class provides a method to Create a registry key and two methods
          to write values in fields of the registry key associated with an object.
 
 \CREATED ON  05-12-2002 4:23:15
 \CHANGED ON  $Date: 2004/03/25 18:31:30 $
  CHANGED BY  $Author: nuno $
 
 \$Revision: 1.1 $ 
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

#if !defined(AFX_REGKEYACCESSOR_H__3B3DA700_D213_11D4_A2A6_0080C8D4A630__INCLUDED_)
#define AFX_REGKEYACCESSOR_H__3B3DA700_D213_11D4_A2A6_0080C8D4A630__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

////////////////////////////////////////////////////////////////////////////////
// Include files
////////////////////////////////////////////////////////////////////////////////
#include "RegKeyReader.h"

class CRegKeyAccessor : public CRegKeyReader  
{
public:

    // Constructor and destructor
    CRegKeyAccessor(HKEY hkey_parent, const CString& rstr_key_name);
	virtual ~CRegKeyAccessor(void);

    // Create/Open registry key method
    bool Create(void);

    // Registry key fields' creating/writing methods
    bool WriteField(const CString& rstr_field, DWORD dw_value);
    bool WriteField(const CString& rstr_field, const CString& rstr_value);
    bool WriteField(const CString& rstr_field, const BYTE* lpbt_data, const DWORD dw_size);

	bool WriteField(const CString& rstr_field, const vecCString& rvet_value);

    bool GetValideRegistryNodeName(CString& rstr_node_name);
	bool DeleteKey();
};

#endif // !defined(AFX_REGKEYACCESSOR_H__3B3DA700_D213_11D4_A2A6_0080C8D4A630__INCLUDED_)
