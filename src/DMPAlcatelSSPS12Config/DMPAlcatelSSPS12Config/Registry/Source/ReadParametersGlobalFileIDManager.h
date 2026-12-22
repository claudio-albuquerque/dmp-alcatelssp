#pragma once


////////////////////////////////////////////////////////////////////////////////
// Defines
////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------
// Page: GlobalFileIDManager - GFIDM
#define REG_KEY_GFIDM_DBCONNECTIONSP					_T("DBConnectionSP")
#define REG_KEY_GFIDM_GLOBALMANAGERIDSP					_T("GlobalManagerIDSP")
#define REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST		_T("TypeInstancesManagersIDSPList")

//--------------------------------------------------------
//default values
#define DEFAULT_REG_KEY_GFIDM_DBCONNECTIONSP					_T("")
#define DEFAULT_REG_KEY_GFIDM_GLOBALMANAGERIDSP					_T("")
#define DEFAULT_REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST		_T("")





////////////////////////////////////////////////////////////////////////////////
// Include file
////////////////////////////////////////////////////////////////////////////////
#include ".\..\..\Shared\Source\RegistryValues.h"

////////////////////////////////////////////////////////////////////////////////
// Class CReadParametersGlobalFileIDManager
////////////////////////////////////////////////////////////////////////////////
class CReadParametersGlobalFileIDManager : protected CRegistryValues
{
public:
	CReadParametersGlobalFileIDManager();
	~CReadParametersGlobalFileIDManager(void);

	bool LoadParameters();
    bool SetParameters();
    
    //-------	get
	CString GetDBConnectionSP() const;
	CString GetGlobalManagerIDSP() const;
	vecCString GetTypeInstancesManagersIDSPList() const;

	//-------	set
	void SetDBConnectionSP(const CString& rstr_value);
	void SetGlobalManagerIDSP(const CString& rstr_value);
	void SetTypeInstancesManagersIDSPList(const vecCString& rstr_value);

private:
	CString	m_strDBConnectionSP;
	CString	m_strGlobalManagerIDSP;
	vecCString	m_vetTypeInstancesManagersIDSPList;
};

