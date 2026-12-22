#include "StdAfx.h"
#include ".\mydbcontrol.h"

MyDBControl::MyDBControl(void)
{
	if( FAILED(CoInitialize( NULL )) ) 
	{
		ASSERT(FALSE);
		return;
	}
}

MyDBControl::~MyDBControl(void)
{
	CoUninitialize();
}


/*
*  ---------------------------------------------------------------------------------------------------------------------------------------------------------------------
*
*  Function ..... : BOOL ShowDataLink( _bstr_t * bstr_ConnectString )
*  Purpose ...... : Display the OLE DB Data Link properties dialog, using (if supplied) a 
*				   : pre-configured connection string.
*  Parameters ... : bstr_ConnectString = A pointer to a _bstr_t that currently holds the 
*				   :                      connection string. Upon completion, it will contain 
*				   :					  the new connection string.
*  Returns ...... : TRUE indicating OK was pressed to save the connection string.
*
*/
BOOL MyDBControl::ShowDataLink( _bstr_t * bstr_ConnectString )
{

	HRESULT		hr;
	oledb::IDataSourceLocatorPtr	p_IDSL= NULL;			// This is the Data Link dialog object
	_ConnectionPtr					p_conn = NULL;			// We need a connection pointer too
	BOOL							b_ConnValid = FALSE;

	try
	{

		/*
		*   Create an instance of the IDataSourceLocator interface and check for errors.
		*/
		hr = p_IDSL.CreateInstance( __uuidof( oledb::DataLinks ));
		TESTHR( hr );

		/*
		*   If the passed in Connection String is blank, we are creating a new connection
		*/
		if( *bstr_ConnectString == _bstr_t("") )
		{
			/*
			*   Simply display the dialog. It will return a NULL or a valid connection object 
			*   with the connection string filled in for you. If it returns NULL, the user
			*	 must of clicked the cancel button.
			*/
			p_conn = p_IDSL->PromptNew();
			if( p_conn != NULL ) b_ConnValid = TRUE;

		}
		else 
		{
			/*
			*   We are going to use a pre-existing connection string, so first we need to
			*	 create a connection object ourselves. After creating it, we'll copy the
			*   connection string into the object's connection string member
			*/
			p_conn.CreateInstance( "ADODB.Connection" );
			p_conn->ConnectionString = *bstr_ConnectString;

			/*	 
			*   When editing a data link, the IDataSourceLocator interface requires we pass 
			*	 it a connection object under the guise of an IDispatch interface. So,
			*	 here we'll query the interface to get a pointer to the IDispatch interface,
			*	 and we'll pass that to the data link dialog.
			*/
			IDispatch * p_Dispatch = NULL;
			p_conn.QueryInterface( IID_IDispatch, (LPVOID*) & p_Dispatch );

			if( p_IDSL->PromptEdit( &p_Dispatch )) b_ConnValid = TRUE;

			p_Dispatch->Release();
		}
		/*   
		*   Once we arrive here, we're done editing. Did the user press OK or cancel ?
		*
		*	 If OK was pressed, we want to return the new connection string in the parameter given to us.
		*/
		if( b_ConnValid )
		{
			*bstr_ConnectString = p_conn->ConnectionString;
		}

	}
	catch( _com_error & e )
	{

		/*
		*   Catcher for any _com_error's that are generated.
		*/

		//		cout << "\nCom Exception raised\n";
		//		cout << "Description : " << (char*) e.Description() << "\n";
		//		cout << "Message     : " << (char*) e.ErrorMessage() << "\n";		

		ASSERT(FALSE);

		return FALSE;
	}

	return b_ConnValid;
}

