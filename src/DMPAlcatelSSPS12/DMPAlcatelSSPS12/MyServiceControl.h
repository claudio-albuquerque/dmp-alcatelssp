// MyServiceControl.h : Declaration of the CMyServiceControl

#pragma once
#include "resource.h"       // main symbols

#include "./Framework/Source/ServiceControl.h"


[
	coclass,
	threading(free),
	vi_progid("NortelSS17MD.MyServiceControl"),
	progid("NortelSS17MD.MyServiceContro.1"),
	version(1.0),
	uuid("1B7EA5BA-C5EA-43b9-BDC9-A7F7C3AEB3BB"),
	helpstring("MyServiceControl Class")
]
class ATL_NO_VTABLE CMyServiceControl : 
	public CServiceControl
{
public:
	CMyServiceControl()
	{
	}


	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		return S_OK;
	}
	
	void FinalRelease() 
	{
	}

public:

};

