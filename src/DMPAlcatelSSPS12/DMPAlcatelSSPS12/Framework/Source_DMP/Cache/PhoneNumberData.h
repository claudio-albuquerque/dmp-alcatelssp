//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Cache Phone Numbering Data
//
// CREATED ON  : 04/03/2007 11:42:32
//******************************************************************************

#pragma once 


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
*/

namespace FrameworkDMP { namespace Cache {

//******************************************************************************
//CLASS     CPhoneNumberData

/*!
 \brief     Implementation of the Data Stored regarding the Phone Cache
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/03/2007 12:24:44
*/
//******************************************************************************
class CPhoneNumberData
{

public:

    CPhoneNumberData():
      m_strCC(_T("")),
      m_strNDC(_T("")),
      m_strOrigDest(_T(""))
      {

      };

     ~CPhoneNumberData()
     {}

    template <class TShimClass>
    CPhoneNumberData(const TShimClass& ref_data):
      m_strCC( get_CCode(ref_data) ),
      m_strNDC( get_NCode(ref_data) ),
      m_strOrigDest( get_OrigDest(ref_data) )
    {

#ifdef DEBUG
        m_strDesig=get_Designacao(ref_data);
#endif
    };

    
    template <class TShimClass>
    void operator= (const TShimClass& ref)
    {
        m_strCC = get_CCode(ref);
        m_strNDC = get_NCode(ref);
        m_strOrigDest = get_OrigDest(ref);
#ifdef DEBUG
        m_strDesig = get_Designacao(ref);
#endif
    }

    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type m_strCC;
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type m_strNDC;
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type m_strOrigDest;

#ifdef DEBUG
    stringT                 m_strDesig;
#endif
};


}}; //END Namespace