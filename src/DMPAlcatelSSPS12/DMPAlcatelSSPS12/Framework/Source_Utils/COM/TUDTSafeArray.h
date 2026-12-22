//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of UDT Safe Array Handling
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
        <vector>
*/
#include <vector>

//TraceLog Message Definition
//#include "TUDTSafeArray.h.tmh" 


namespace ATLExtensions
{

    //////////////////////////////////////////////////////////////////////////
    //
    // TUDTSafeArray class	- Class that helps the handing of a UDT SafeArray
    //
    //		T		- UDT 
    //		Clean   - ==true Safearray will be destroyed when class is destroyed
    //
    //////////////////////////////////////////////////////////////////////////
    template <class T,bool Clean=true>
    class TUDTSafeArray
    {
    private:
	    SAFEARRAY	*m_psa;
	    CLSID		m_clsidTypeLib;
	    long		m_loBound;
	    DWORD		m_dwSize;

    public:
        //
        // Constructor: CLSID of the type lib that defines the UDT
        //
	    TUDTSafeArray(CLSID type_lib_clsid): 
	        m_psa(NULL),
		    m_loBound(0),
		    m_dwSize(0),
		    m_clsidTypeLib(type_lib_clsid)
	    {
	    }

	    ~TUDTSafeArray()
	    {
		    if (Clean==true)
		    {
			    Destroy();
		    }

	    }

        //
        // Creates a Safearray of size == dw_size of UDTs based on T
        //
        // Notes:
        //    If a previous safearray exists it will be destroyed (use Detach to prevent this)
	    HRESULT Create(DWORD dw_size)
	    {

		    ITypeInfo* pTypeInfo = NULL; 
		    LPTYPELIB pTypelib = NULL; 
		    IRecordInfo* pRecInfo = NULL; 
		    HRESULT hr; 
		    SAFEARRAYBOUND rgbounds; 
		    rgbounds.cElements=dw_size; 
		    rgbounds.lLbound=0; 
    		  
		    hr = LoadRegTypeLib(m_clsidTypeLib, 1, 0, GetUserDefaultLCID(), &pTypelib); 
		    if (hr!=S_OK || pTypelib==NULL) {
			    return hr;
		    }

		    hr = pTypelib->GetTypeInfoOfGuid(__uuidof(T), &pTypeInfo); 
		    if (hr!=S_OK || pTypeInfo==NULL) {		
			    return hr;
		    }

		    hr = GetRecordInfoFromTypeInfo(pTypeInfo, &pRecInfo);
		    if (hr!=S_OK || pRecInfo==NULL) {		
			    return hr;
		    }

		    pTypeInfo->Release(); 
		    pTypelib->Release(); 

		    if (m_psa!=NULL) {
			    Destroy();
		    }
		    m_psa = SafeArrayCreateEx(VT_RECORD, 1, &rgbounds, pRecInfo);
		    pRecInfo->Release(); 

		    if (m_psa==NULL) {
			    return E_FAIL;
		    }

		    m_loBound=0; 
		    m_dwSize=dw_size;

		    return S_OK;
	    }

        //
        // Destroy the Safearray
        //
        void Destroy (void)
	    {
		    if (m_psa!=NULL) {
			    SafeArrayDestroy(m_psa);
			    m_psa=NULL;
		    }

		    m_loBound=0;
		    m_dwSize=0;
	    }


        //
        // Loads the elements in the vector into the Safearray 
        //
        // Notes:
        //  Safearray will be created (uses Create function) with size of the number of elements in the vector
        //  Elements Y of vector can be different than T, though a T operator must be defined in Y
	    template <class Y> HRESULT Load(const std::vector<Y>& ref_vec)
	    {

		    //RUNTIME_ASSERT(sizeof(Y)==sizeof(T));
		    HRESULT hr;
    		  
		    if (hr=Create((DWORD)ref_vec.size())!=S_OK) {
			    return hr;
		    }

		    T* pUDT;

		    hr=SafeArrayAccessData(m_psa,static_cast<PVOID*>(&pUDT));
		    if (hr!=S_OK) {
			    return hr;
		    }

		    std::vector<Y>::const_iterator it;
		    long lCounter=m_loBound;
		    for (it=ref_vec.begin();it!=ref_vec.end();it++,lCounter++)
		    {
			    pUDT[lCounter]=(*it);
		    }

		    hr=SafeArrayUnaccessData(m_psa);
		    if (hr!=S_OK) {
			    return hr;
		    }

		    return S_OK;
	    }

        
        // Stores the elements in the Safearray into the vector
        //
        // Notes:
        //  Vector will not be cleared, elements will be pushed into the vector (push_back)
        //  Elements Y of vector can be different than T, though Y must accept construction based on a T element
	    template <class Y> HRESULT Store(std::vector<Y>& ref_vec)
	    {
		    if (m_psa==NULL) {
			    return S_FALSE;
		    }
    		  
		    HRESULT hr;
		    T* pUDT;

		    hr=SafeArrayAccessData(m_psa,static_cast<PVOID*>(&pUDT));

		    if (hr!=S_OK) {
			    return hr;
		    }

		    for (long lCounter=m_loBound;lCounter<m_dwSize;lCounter++)
		    {
			    ref_vec.push_back(Y(pUDT[lCounter]));
		    }

		    hr=SafeArrayUnaccessData(m_psa);
		    if (hr!=S_OK) {
			    return hr;
		    }

		    return S_OK;

	    }

	    HRESULT Set (const long index,const T& ref_T)
	    {
		    if (index<m_loBound || index>(long)m_dwSize || m_psa==NULL) {
			    return E_FAIL;
		    }

		    T* pUDT;
		    HRESULT hr=SafeArrayAccessData(m_psa,reinterpret_cast<PVOID*>(&pUDT));

		    if (hr!=S_OK) {
			    return hr;
		    }

		    pUDT[index]=ref_T;

		    SafeArrayUnaccessData(m_psa);

		    return S_OK;

	    }
	    operator SAFEARRAY*()
	    {
		    return m_psa;
	    }
	    /*
	    operator SAFEARRAY**()
	    {

	    }
	    */
	    SAFEARRAY* Detach() 
	    {
		    SAFEARRAY* psaTemp=m_psa;
		    m_psa=NULL;

		    return psaTemp;
	    }

	    HRESULT Attach(SAFEARRAY* psa) 
	    {
		    Destroy();
    		  
		    if(SafeArrayGetDim(psa) != 1) {
			    RUNTIME_ASSERT(FALSE);
			    return E_INVALIDARG;
		    }

    		  
		    HRESULT hresult;

		    // Verify that the SafeArray is the proper shape.
		    hresult = SafeArrayGetLBound(psa, 1, &m_loBound);
		    if (hresult!=S_OK) {
			    return hresult;
		    }

		    hresult = SafeArrayGetUBound(psa, 1, (long*)&m_dwSize);
		    if (hresult!=S_OK) {
			    return hresult;
		    }

		    m_dwSize++;
		    m_psa=psa;

		    return S_OK;


	    }
    };

};