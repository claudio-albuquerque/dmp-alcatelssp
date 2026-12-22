//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : 
//
// CREATED ON  : 03/10/2007 17:24:40
//******************************************************************************
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
        FrameworkCommonTypes.h
*/

//Dependencies
#include "FrameworkCommonTypes.h"

//TraceLog Message Definition
//#include "RegistryEnumerator.h.tmh"





namespace FrameworkUtils { namespace Registry {




//******************************************************************************
//CLASS     TRegistryEnumerator
/*!
 \brief     Class that enumerates Registry Keys
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/05/2007 12:03:40
*/
//******************************************************************************

template <class _TRegConfig>
class TRegistryEnumerator
{
private:
	static const DWORD dwMAX_VALUE_NAME;

public:
    TRegistryEnumerator()
	{
	}
	
	~TRegistryEnumerator()
	{
	}
	
	//////////////////////////////////////////////////////////////////////////
	//
	// BuildKeyList - Builds the Key List
	//
	static mapStringT2setStringT BuildKeyList(const setStringT& ref_set)
	{
        mapStringT2setStringT   retMap;
        setStringT              setKeyValueList;

		if (ref_set.empty()) {
			return retMap;
		}
        

		for (setStringT::const_iterator it=ref_set.begin(), itEnd = ref_set.end(); it != itEnd; ++it)
		{
			HKEY        hRegKey;
			stringT     strRegKey(_TRegConfig::GetBaseRegistryKey());

            setKeyValueList.clear();

            strRegKey += '\\';
            strRegKey += (*it);
		
			if (ERROR_SUCCESS != RegOpenKeyEx(_TRegConfig::GetBaseKey(),strRegKey.c_str(),0,KEY_READ,&hRegKey))
			{
				RUNTIME_ASSERT(FALSE);
                continue;
			}

            
			EnumKeys(hRegKey,setKeyValueList);
            RegCloseKey(hRegKey);

            retMap.insert(mapStringT2setStringT::value_type((*it),setKeyValueList));
			
		}

		return retMap;
	}

private:

	//////////////////////////////////////////////////////////////////////////
	//
	// EnumKeys - Enumerates the registry keys inside the hKey variable
	//
	static void EnumKeys(IN HKEY hKey,OUT setStringT& ref_keylist) 
	{
		TCHAR    achKey[MAX_PATH]; 
		TCHAR    achClass[MAX_PATH] = _T("");  // buffer for class name 
		DWORD    cchClassName = MAX_PATH;  // size of class string 
		DWORD    cSubKeys;                 // number of subkeys 
		DWORD    cbMaxSubKey;              // longest subkey size 
		DWORD    cchMaxClass;              // longest class string 
		DWORD    cValues;              		// number of values for key 
		DWORD    cchMaxValue;          		// longest value name 
		DWORD    cbMaxValueData;       		// longest value data 
		DWORD    cbSecurityDescriptor; 		// size of security descriptor 
		FILETIME ftLastWriteTime;      		// last write time 

		DWORD i; 
		DWORD retCode; 

		//DWORD cchValue = MAX_VALUE_NAME; 

		// Get the class name and the value count. 
		RegQueryInfoKey(hKey,        // key handle 
			achClass,                // buffer for class name 
			&cchClassName,           // size of class string 
			NULL,                    // reserved 
			&cSubKeys,               // number of subkeys 
			&cbMaxSubKey,            // longest subkey size 
			&cchMaxClass,            // longest class string 
			&cValues,                // number of values for this key 
			&cchMaxValue,            // longest value name 
			&cbMaxValueData,         // longest value data 
			&cbSecurityDescriptor,   // security descriptor 
			&ftLastWriteTime);       // last write time 


		// Enumerate the child keys, until RegEnumKeyEx fails.
		for (i = 0, retCode = ERROR_SUCCESS; retCode == ERROR_SUCCESS; i++) 
		{ 
			DWORD dwMaxPath=MAX_PATH;
			retCode = RegEnumKeyEx(hKey, 
				i, 
				achKey, 
				&dwMaxPath, 
				NULL, 
				NULL, 
				NULL, 
				&ftLastWriteTime); 
			if (retCode == (DWORD)ERROR_SUCCESS) 
			{
				ref_keylist.insert(achKey);	
			}
		} 


	}
	
	//////////////////////////////////////////////////////////////////////////
	//
	// EnumValues - Enumerates the registry values inside the hKey variable
	//
	static void EnumValues(IN HKEY hKey,OUT setStringT& ref_vallist)
	{
		TCHAR    achClass[MAX_PATH] = "";  // buffer for class name 
		DWORD    cchClassName = MAX_PATH;  // size of class string 
		DWORD    cSubKeys;                 // number of subkeys 
		DWORD    cbMaxSubKey;              // longest subkey size 
		DWORD    cchMaxClass;              // longest class string 
		DWORD    cValues;              		// number of values for key 
		DWORD    cchMaxValue;          		// longest value name 
		DWORD    cbMaxValueData;       		// longest value data 
		DWORD    cbSecurityDescriptor; 		// size of security descriptor 
		FILETIME ftLastWriteTime;      		// last write time 

		DWORD j; 
		DWORD retValue; 

		TCHAR  achValue[dwMAX_VALUE_NAME]; 
		DWORD cchValue = dwMAX_VALUE_NAME; 

		// Get the class name and the value count. 
		RegQueryInfoKey(hKey,        // key handle 
			achClass,                // buffer for class name 
			&cchClassName,           // size of class string 
			NULL,                    // reserved 
			&cSubKeys,               // number of subkeys 
			&cbMaxSubKey,            // longest subkey size 
			&cchMaxClass,            // longest class string 
			&cValues,                // number of values for this key 
			&cchMaxValue,            // longest value name 
			&cbMaxValueData,         // longest value data 
			&cbSecurityDescriptor,   // security descriptor 
			&ftLastWriteTime);       // last write time 



		if (cValues) 
		{
			for (j = 0, retValue = ERROR_SUCCESS; j < cValues; j++) 
			{ 
				cchValue = dwMAX_VALUE_NAME; 
				achValue[0] = _T('\0'); 
				retValue = RegEnumValue(hKey, j, achValue, 
					&cchValue, 
					NULL, 
					NULL,    // &dwType, 
					NULL,    // &bData, 
					NULL);   // &bcData 

				if (retValue == (DWORD) ERROR_SUCCESS ) 
				{ 
					ref_vallist.insert(achValue);
				} 
			}

		}
	}
	
};

template<class T> DWORD TRegistryEnumerator<T>::dwMAX_VALUE_NAME=256;


}}; //END Namespace