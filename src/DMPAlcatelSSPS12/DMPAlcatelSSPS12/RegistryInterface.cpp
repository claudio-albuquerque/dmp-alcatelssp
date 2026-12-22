#include "StdAfx.h"

#include "RegistryInterface.h"




//////////////////////////////////////////////////////////////////////////
// INSTANCE-GENERAL
CRegistryInstanceGeneral::CRegistryInstanceGeneral()
{
}

CRegistryInstanceGeneral::~CRegistryInstanceGeneral()
{
}

//////////////////////////////////////////////////////////////////////////
// CACHE
CRegistryCache::CRegistryCache()
{
}

CRegistryCache::~CRegistryCache()
{
}


//////////////////////////////////////////////////////////////////////////
// BD
CRegistryBDConfig::CRegistryBDConfig (const CString& ref_subkey )
{

    if (Initialize(ref_subkey)==false) {
        _ASSERT(FALSE);
    }
}

CRegistryBDConfig::CRegistryBDConfig ()
{
}
CRegistryBDConfig::~CRegistryBDConfig (void)
{
}

//////////////////////////////////////////////////////////////////////////
// Files
CRegistryFilesConfig::CRegistryFilesConfig (const CString& ref_subkey )
{

	if (Initialize(ref_subkey)==false) {
		_ASSERT(FALSE);
	}
}

CRegistryFilesConfig::CRegistryFilesConfig ()
{
}
CRegistryFilesConfig::~CRegistryFilesConfig (void)
{
}



//////////////////////////////////////////////////////////////////////////
// Specific for Detailed_Billing Instance
CRegistryBDDetailedBillingConfig::CRegistryBDDetailedBillingConfig (const CString& ref_subkey )
{

    if (Initialize(ref_subkey)==false) {
        _ASSERT(FALSE);
    }
}

CRegistryBDDetailedBillingConfig::CRegistryBDDetailedBillingConfig ()
{
}
CRegistryBDDetailedBillingConfig::~CRegistryBDDetailedBillingConfig (void)
{
}




//////////////////////////////////////////////////////////////////////////
//  Specific for Toll_Ticketing Instance
CRegistryBDTollTicketingConfig::CRegistryBDTollTicketingConfig (const CString& ref_subkey )
{

	if (Initialize(ref_subkey)==false) {
		_ASSERT(FALSE);
	}
}

CRegistryBDTollTicketingConfig::CRegistryBDTollTicketingConfig ()
{
}
CRegistryBDTollTicketingConfig::~CRegistryBDTollTicketingConfig (void)
{
}
