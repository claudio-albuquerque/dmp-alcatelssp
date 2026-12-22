//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Cache Numbering Plan Data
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
//CLASS     CNumberingPlanData

/*!
 \brief     Implementation of the Data Stored regarding the Numbering Cache
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/03/2007 12:25:40
*/
//******************************************************************************
class CNumberingPlanData
{

public:

    CNumberingPlanData():
        m_unMatchSize(0),
        m_strCodNormalizado(_T("")),
        m_strCC(_T("")),
        m_strNDC(_T("")),  
        m_strOrigDest(_T(""))
    {
    }

    ~CNumberingPlanData()
    {};


    template <class TShimClass>
    CNumberingPlanData(const TShimClass& ref_data):
      m_unMatchSize( get_MatchLength(ref_data) ),
      m_strCodNormalizado( get_CodNormalizado(ref_data) ),
      m_strCC( get_CCode(ref_data) ),
      m_strNDC( get_NCode(ref_data) ),
      m_strOrigDest( get_OrigDest(ref_data) )
    {
        #ifdef DEBUG 
            m_strDesig = get_Designacao(ref_data);
        #endif
    };

    template <class TShimClass>
    void operator= (const TShimClass& ref_data)
    {
      m_unMatchSize = get_MatchLength(ref_data);
      m_strCodNormalizado = get_CodNormalizado(ref_data);
      m_strCC = get_CCode(ref_data);
      m_strNDC = get_NCode(ref_data);
      m_strOrigDest =  get_OrigDest(ref_data);

    #ifdef DEBUG
      m_strDesig = get_Designacao(ref_data);
    #endif
    }



    uint32_t    m_unMatchSize;
    
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type    m_strCodNormalizado;
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type    m_strCC;
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type    m_strNDC;
    stringT_stack<FrameworkRunningConfig::DMP::Cache::unCACHE_CLASSIFICATION_CLASSES_BUFFER_SIZE>::type    m_strOrigDest;

    // Only necessary/used when debbugging
#ifdef DEBUG
    stringT                     m_strDesig;
#endif

};


}}; //END Namespace