//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Cache World Numbering Plan Data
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
    class WorldNumberingPlanData
    {

    public:

          WorldNumberingPlanData():
              m_nNumberingPlanID(0)              
          {
          }

          ~WorldNumberingPlanData()
          {};


          template <class TShimClass>
          WorldNumberingPlanData(const TShimClass& ref_data):
              m_nNumberingPlanID( get_ID(ref_data) )             
          {
#ifdef DEBUG_WORLDNUMBERINGPLAN 
              m_strDesig = get_Designacao(ref_data);
#endif
          };

          template <class TShimClass>
          void operator= (const TShimClass& ref_data)
          {
              m_nNumberingPlanID = get_ID(ref_data);              

#ifdef DEBUG_WORLDNUMBERINGPLAN
              m_strDesig = get_Designacao(ref_data);
#endif
          }


          sint32_t    get_NumberingPlanID() const
          {
              return m_nNumberingPlanID;
          }

private:
          sint32_t    m_nNumberingPlanID;
          
          // Only necessary/used when debbugging
#ifdef DEBUG_WORLDNUMBERINGPLAN
          CString     m_strDesig;
#endif

    };


}}; //END Namespace