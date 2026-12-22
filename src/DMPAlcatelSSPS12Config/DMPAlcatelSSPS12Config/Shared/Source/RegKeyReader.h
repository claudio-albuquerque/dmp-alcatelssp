//****H***********************************************************************
// $Source: /home/cvscritical/critical/midwtelco/projects/interconnection-management/implementation/final-solution/SGIFileHandlerServer/SGISettings/RegKeyReader.h,v $
// $Id: RegKeyReader.h,v 1.1 2004/03/25 18:31:37 nuno Exp $
// $State $
// $Locker:  $
//
// Copyright (c) Critical Software (www.criticalsoftware.com)
//
/*!
 \CLASS       CRegKeyReader
 
 \MODULE      ICCS Server
  VERSION     V1.0.0
 
 \SPEC        CRITICAL-NNNN-XXX-NNNN-NN
 
 \OPSYSTEM    Windows 2000/NT/98/95
 
 \AUTHOR      nesculcas
 
 \KEYWORDS    ----
 
 \PURPOSE     This class provides a method to test the key existence and two
          methods for reading values from the key; one for numerical values and
          other for string values.
 
 \CREATED ON  05-12-2002 4:20:57
 \CHANGED ON  $Date: 2004/03/25 18:31:37 $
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

#if !defined(AFX_REGKEYREADER_H__5DF41DB3_D201_11D4_A2A6_0080C8D4A630__INCLUDED_)
#define AFX_REGKEYREADER_H__5DF41DB3_D201_11D4_A2A6_0080C8D4A630__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CRegKeyReader
{
public:	
    // Constructor and destructor
    CRegKeyReader(HKEY hkey_parent, const CString& rstr_key_name);
	virtual ~CRegKeyReader(void);

    // Key existence test
    bool Exists(void);

    // Values reading methods
    bool ReadField(const CString& rstr_field,
                   DWORD& rdw_value);

    bool ReadField(const CString& rstr_field,
                   CString& rstr_value);

    bool ReadField(const CString& rstr_field, 
                   BYTE** lppbt_data, 
                   DWORD* pdw_size);

	bool ReadField(const CString& rstr_field,
				   OUT vecCString& rvet_value);

////////////////////////////////////////////////////////////////////////////////
// Protected
////////////////////////////////////////////////////////////////////////////////
protected:
    // data members
    HKEY    m_hkeyParent;
    HKEY    m_hKeyOpened;
    CString m_strKeyName;
    bool    m_bOpened;
};

#endif // !defined(AFX_REGKEYREADER_H__5DF41DB3_D201_11D4_A2A6_0080C8D4A630__INCLUDED_)
