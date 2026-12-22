#pragma once

#include ".\..\..\stdafx.h"
#include <comdef.h>

#define ASSERT ATLASSERT

/*
*   Lets use the import directive to create some smart pointers for us
*/
#import "msado20.tlb" no_namespace rename("EOF", "IsEOF") rename("BOF", "IsBOF")
#import "oledb32.dll" rename_namespace("oledb")


class MyDBControl
{
public:
	MyDBControl(void);
	~MyDBControl(void);

	//
	BOOL ShowDataLink( _bstr_t* );


private:
	/*
	*  ---------------------------------------------------------------------------------------------------------------------------------------------------------------------
	*
	*  Function ..... : inline void TESTHR( HRESULT hr )
	*  Purpose ...... : Inline HRESULT tester function that triggers a _com_error exception for us
	*  Parameters ... : HRESULT hr - The result to test for failure
	*  Returns ...... : Nothing
	*
	*/
	inline void TESTHR( HRESULT hr ){if( FAILED(hr) ) _com_issue_error( hr );};


};
