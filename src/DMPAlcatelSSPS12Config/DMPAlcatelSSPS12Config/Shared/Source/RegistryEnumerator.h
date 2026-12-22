#pragma once

#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )

#include "stdCommonDefs.h"
//#include "PatternsImp.h"

namespace ServiceFramework {

template <TCHAR const* tch_base_reg_key, HKEY h_basekey=HKEY_LOCAL_MACHINE>
class TRegistryConfigurator
{
private:
	TRegistryConfigurator()
	{
	}

public:
	static const TCHAR* GetBaseRegistryKey()  
	{
		return tch_base_reg_key;
	}

	static HKEY GetBaseKey()
	{
		return h_basekey;
	}
};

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
	mapCString2setCString BuildKeyList(const setCString& ref_set)
	{
        mapCString2setCString retMap;
        setCString setKeyValueList;

		if (ref_set.empty()) {
			return retMap;
		}

        

		for (setCString::const_iterator it=ref_set.begin(); it!=ref_set.end();it++)
		{
			HKEY hRegKey;
			CString strRegKey;

            setKeyValueList.clear();

			strRegKey.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),(*it));
			
			if (RegOpenKeyEx(_TRegConfig::GetBaseKey(),strRegKey.GetBuffer(),0,KEY_READ,&hRegKey)!=ERROR_SUCCESS)
			{
				_ASSERTE(FALSE);
                continue;
			}

            
			EnumKeys(hRegKey,setKeyValueList);
            RegCloseKey(hRegKey);

            retMap.insert(mapCString2setCString::value_type((*it),setKeyValueList));
			
		}

		return retMap;
	}

private:

	//////////////////////////////////////////////////////////////////////////
	//
	// EnumKeys - Enumerates the registry keys inside the hKey variable
	//
	void EnumKeys(HKEY hKey,setCString& ref_keylist) 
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
	// (Not Used)
	void EnumValues(HKEY hKey,setCString& ref_vallist)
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
			for (j = 0, retValue = ERROR_SUCCESS; 
				j < cValues; j++) 
			{ 
				cchValue = dwMAX_VALUE_NAME; 
				achValue[0] = '\0'; 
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
}