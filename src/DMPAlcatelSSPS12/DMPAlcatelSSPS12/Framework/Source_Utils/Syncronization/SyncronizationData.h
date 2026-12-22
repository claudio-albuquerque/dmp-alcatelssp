
#pragma once 


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



//Dependencies
#include "SyncronizationPrimitives.h"

//TraceLog Message Definition
//#include "SyncronizationData.h.tmh" 


namespace FrameworkUtils { namespace Synchronization {



    //////////////////////////////////////////////////////////////////////////
    //
    // Multi Reader Single Writer Shared Data 
    //
    // 
    template <class _TData>
    class TMRSWSharedData
    {
    public:        

        TMRSWSharedData(void)
        {
			//TODO: Check this
            //STATIC_ASSERT_NOT_HAVE_ASSIGN(_TData)
        }

        ~TMRSWSharedData(void)
        {
        }

        _TData ReadData() const
        {
            CAutoLockMSRWShared sync(m_refRWLock);            
            return m_TData;
        }

        void WriteData(const _TData& refData)
        {
            CAutoLockMSRWExclusive sync(m_refRWLock);
            m_TData=refData;
        }  
    private:
        //Do not allow for copy constructor 
        TMRSWSharedData (const TMRSWSharedData& refData)
        {     
        }

    private:
        _TData                      m_TData;    
        mutable CMRSWAutoInit       m_refRWLock;

        
    };

}} //END NAMEPSPACE
