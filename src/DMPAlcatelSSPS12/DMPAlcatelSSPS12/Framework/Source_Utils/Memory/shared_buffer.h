//******************************************************************************
// SRC-MODULE  : Framework - Utils
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Resource Release Functors
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    Source_Wrapper/WRPboost_memory.h
*/

#include "Source_Wrappers/WRPboost_memory.h"

namespace FrameworkUtils  { namespace Memory {


    template<class _TType>
    class shared_buffer
    {
    public:

        shared_buffer():
          m_pbtBuffer((_TType*)NULL),
          m_unOffset(0),
          m_unSizeOfView(0)
          {}

        shared_buffer(const std::tr1::shared_ptr<_TType>& pbt_buffer, size_t un_size_of_view, size_t un_offset = 0  ):
          m_pbtBuffer(pbt_buffer),
          m_unOffset(un_offset),
          m_unSizeOfView(un_size_of_view)            
        {}

        ~shared_buffer()
        {}

        shared_buffer(const shared_buffer& buffer)
        {
            m_pbtBuffer =  buffer.m_pbtBuffer;
            m_unOffset  =  buffer.m_unOffset;
            m_unSizeOfView =  buffer.m_unSizeOfView;
        }

        template <class _TOther>
        shared_buffer& operator=(const shared_buffer<_TOther>& buffer)
        {
            m_pbtBuffer =  buffer.m_pbtBuffer;
            m_unOffset  =  buffer.m_unOffset;
            m_unSizeOfView =  buffer.m_unSizeOfView;

            return *this;
        }
        

        std::tr1::shared_ptr<_TType> get_shared_ptr() const
        {
            return m_pbtBuffer;
        }

        _TType* get() const
        {
            return &(m_pbtBuffer.get()[m_unOffset]);
        }


        template <class _TOther>
        void set(const std::tr1::shared_ptr<_TOther>& pbt_buffer, size_t un_size_of_view, size_t un_offset = 0 )
        {
            m_pbtBuffer = pbt_buffer;
            m_unSizeOfView = un_size_of_view;
            m_unOffset = un_offset;        
        }

        size_t get_size() const
        {
            return m_unSizeOfView;
        }

        void swap(shared_buffer& s)
        {
            size_t tmpOffset(m_unOffset);
            size_t tmpunSizeOfView(m_unSizeOfView);

            m_pbtBuffer.swap(s.m_pbtBuffer);
            m_unOffset = s.m_unOffset;
            m_unSizeOfView = s.m_unSizeOfView;

            s.m_unOffset = tmpOffset;
            s.m_unSizeOfView = tmpunSizeOfView;
        }


        void reset()
        {
            m_pbtBuffer.reset();
            m_unOffset = 0;
            m_unSizeOfView = 0;
        }

    private:
        std::tr1::shared_ptr<_TType>    m_pbtBuffer;    
        size_t                          m_unOffset;
        size_t                          m_unSizeOfView;

    };

}};