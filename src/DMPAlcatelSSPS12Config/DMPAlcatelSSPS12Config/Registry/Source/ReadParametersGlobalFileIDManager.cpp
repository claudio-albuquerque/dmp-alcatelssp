#include "StdAfx.h"
#include "ReadParametersGlobalFileIDManager.h"
//

CReadParametersGlobalFileIDManager::CReadParametersGlobalFileIDManager():
	CRegistryValues(HKEY_LOCATION_MACHINE,HKEY_LOCATION_STR_GLOBALFILEIDMANAGER),

		m_strDBConnectionSP(		DEFAULT_REG_KEY_GFIDM_DBCONNECTIONSP				),
		m_strGlobalManagerIDSP(		DEFAULT_REG_KEY_GFIDM_GLOBALMANAGERIDSP				)
		//m_vet(					DEFAULT_REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST	)
{
}


CReadParametersGlobalFileIDManager::~CReadParametersGlobalFileIDManager(void)
{
}

bool CReadParametersGlobalFileIDManager::LoadParameters()
{
	ReadDefaultValueNOTSYNC(REG_KEY_GFIDM_DBCONNECTIONSP,m_strDBConnectionSP,DEFAULT_REG_KEY_GFIDM_DBCONNECTIONSP);
	ReadDefaultValueNOTSYNC(REG_KEY_GFIDM_GLOBALMANAGERIDSP,m_strGlobalManagerIDSP,DEFAULT_REG_KEY_GFIDM_GLOBALMANAGERIDSP);
	ReadDefaultValueNOTSYNC(REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST,m_vetTypeInstancesManagersIDSPList,DEFAULT_REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST);
    return true;
}

bool CReadParametersGlobalFileIDManager::SetParameters()
{
	SetValueNotSync(REG_KEY_GFIDM_DBCONNECTIONSP,m_strDBConnectionSP);
	SetValueNotSync(REG_KEY_GFIDM_GLOBALMANAGERIDSP,m_strGlobalManagerIDSP);
	SetValueNotSync(REG_KEY_GFIDM_TYPEINSTANCESMANAGERSIDSPLIST,m_vetTypeInstancesManagersIDSPList);
	return true;
}


// ------------------------------------------- Get
CString CReadParametersGlobalFileIDManager::GetDBConnectionSP() const{return m_strDBConnectionSP;}
CString CReadParametersGlobalFileIDManager::GetGlobalManagerIDSP() const{return m_strGlobalManagerIDSP;}
vecCString CReadParametersGlobalFileIDManager::GetTypeInstancesManagersIDSPList() const{return m_vetTypeInstancesManagersIDSPList;}

// ------------------------------------------- Set
void CReadParametersGlobalFileIDManager::SetDBConnectionSP(const CString& rstr_value){m_strDBConnectionSP = rstr_value;}
void CReadParametersGlobalFileIDManager::SetGlobalManagerIDSP(const CString& rstr_value) {m_strGlobalManagerIDSP = rstr_value;}
void CReadParametersGlobalFileIDManager::SetTypeInstancesManagersIDSPList(const vecCString& rstr_value){m_vetTypeInstancesManagersIDSPList = rstr_value;}
