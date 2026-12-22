//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Base Service Shim
//
// CREATED ON  : 03/08/2007 17:15:24
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
*/
#include <vector>

//TraceLog Message Definition
#include "baseservice.hpp.tmh" 

namespace FrameworkService { namespace Shims {

    
//////////////////////////////////////////////////////////////////////////
//
// Base Service Class
//
//////////////////////////////////////////////////////////////////////////


class IBaseService
{
public:    

    /*! Possible Return Values for ExecuteOperation:
		eStore		- Store, Move To Next
		eNotStore	- Do Not Store, Move To Next
		eExit		- Do Not Store, Execute StoreBulkData and Stop Execution Thread
		eAbort		- Do Not Store, NOT Execute StoreBulkData and Stop Execution Thread
	
    */
    enum EExecOpRetVal {eStore,eNotStore,eExit,eAbort }; 

    virtual bool Initialize(uint32_t dw_ID,const stringT& rstr_ID,const stringT& rstr_instance_type,const stringT& rstr_reg_key)=0;
    virtual bool Finalize()=0;
    virtual stringT GetServiceIDString()=0;

/*! Recognized Methods:

bool BeginOperation()=0;
    bool EndOperation()=0;
    EExecOpRetVal ExecuteOperation(T& ref_data)=0;
    bool GetData(vecData& _ref)=0;
    bool OpInitialize()=0;
    bool OpFinalize()=0;
    bool StoreData(T& ref_data)=0;
	bool StoreBulkData(/*vecData& _ref* /)=0;
*/
};


//******************************************************************************
//CLASS     TLinearBaseService
/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      05/21/2007 16:58:30
*/
//******************************************************************************
template <  class   _TBaseClass >
class TLinearBaseService: public _TBaseClass
{
private:
    typedef typename _TBaseClass       baseClass;

public:
    TLinearBaseService(void)
    {
    }

    ~TLinearBaseService(void)
    {
    }


    bool Initialize(uint32_t un_ID,const stringT& str_ID,const stringT& rstr_instance_type,const stringT& str_reg_key)
    {
        m_strID=str_ID;
        m_unID=un_ID;

        DoTraceMessage(FrameworkDebug,"Servico Inicializado [%u] - %!WSTR!",m_unID,m_strID.c_str() );
        
        return baseClass::Initialize(m_unID,str_ID,str_reg_key);
    }

    bool Finalize()
    {
        DoTraceMessage(FrameworkDebug,"Servico Finalizado: %!WSTR!",m_strID.c_str() );
            
        return baseClass::Finalize();
    }

    stringT GetServiceIDString()
    {
        return m_strID;
    }

    bool BeginOperation()
    {
        DoTraceMessage(FrameworkDebug,"Operacao Iniciada: [%u]-%!WSTR!",m_unID,m_strID.c_str() );
        __if_exists (baseClass::BeginOperation) {
            return baseClass::BeginOperation();
        }

        return true;
    }
    
    bool EndOperation()
    {
        DoTraceMessage(FrameworkDebug,"Operacao Finalizada" );
        return baseClass::EndOperation();
    }

    template<class _Type>
    IBaseService::EExecOpRetVal ExecuteOperation(_Type& ref_data)
    {

        __if_exists(_Type::DumpObject) {
            //TODO: Problematic, without definition of return type, solved through shims   
            DoTraceMessage(FrameworkDebug,"Dumping Object: %!WSTR!",ref_data.DumpObject().GetString() );
        }
        return baseClass::ExecuteOperation(ref_data);
    }
    
    template<class _DataContainer>
    bool GetData(_DataContainer& _ref)
    {
        bool bRetVal=baseClass::GetData(_ref);
        DoTraceMessage(FrameworkDebug,"Obtencao dos items de trabalho a processar, GetData retornou o %d registos", (int) _ref.size() );
        return bRetVal;
    }

    bool OpInitialize()
    {
        DoTraceMessage(FrameworkDebug,"Operacao de Inicializacao de Ciclo" );
        return baseClass::OpInitialize();
    }

    bool OpFinalize()
    {
        DoTraceMessage(FrameworkDebug,"Operacao de Finalizacao de Ciclo: OpFinalize" );
        return baseClass::OpFinalize();
    }

    template<class _Type>
    bool StoreData(_Type& ref_data)
    {
        __if_exists(_Type::GetID) {
            DoTraceMessage(FrameworkDebug,"A guardar items de trabalho processados: StoreData. ID: %I64u", ref_data.GetID() );
        }
        __if_not_exists(_Type::GetID) {
            DoTraceMessage(FrameworkDebug,"A guardar items de trabalho processados: StoreData." );
        }
        return baseClass::StoreData(ref_data);
    }

    template<class _DataContainer>
	bool StoreBulkData(const _DataContainer& _ref)
	{
        DoTraceMessage(FrameworkDebug,"A guardar items em bulk de trabalho processados: StoreBulkData" );
		return baseClass::StoreBulkData(_ref);
	}

protected:
    stringT         m_strID;
    uint32_t        m_unID;
};




//******************************************************************************
//CLASS     TParallelBaseService
/*!
\brief     

\note      

\author    claudio.albuquerque
\date      05/21/2007 16:58:30
*/
//******************************************************************************
template <  class   _TBaseClass >
class TParallelBaseService: public _TBaseClass
{


    typedef typename _TBaseClass       baseClass;

public:
    TParallelBaseService(void)
    {
    }

    ~TParallelBaseService(void)
    {
    }

    bool Initialize(uint32_t un_ID,const stringT& str_ID,const stringT& str_instance_type,const stringT& str_reg_key)
    {
        m_strID = str_ID;
        m_unID  = un_ID;

        DoTraceMessage(FrameworkDebug,"Servico Inicializado [%u] - %!WSTR!",m_unID,m_strID.c_str() );

        return baseClass::Initialize(m_unID,str_ID,str_instance_type,str_reg_key);
    }

    bool Finalize()
    {
        DoTraceMessage(FrameworkDebug,"Servico Finalizado: %!WSTR!",m_strID.c_str() );

        return baseClass::Finalize();
    }

    stringT GetServiceIDString()
    {
        return m_strID;
    }

    template<class _Interpreter>
    _Interpreter& GetInterpreter()
    {
        return baseClass::GetInterpreter();
    }

    bool BeginOperation()
    {
        DoTraceMessage(FrameworkDebug,"Operacao Iniciada: [%u]-%!WSTR!",m_unID,m_strID.c_str() );
        
        return baseClass::BeginOperation();
    }

    bool EndOperation()
    {
        DoTraceMessage(FrameworkDebug,"Operacao Finalizada" );
        return baseClass::EndOperation();
    }

    template<class _DataContainer>
    bool GetWorkItems(_DataContainer& _ref)
    {
        bool bRetVal=baseClass::GetWorkItems(_ref);

        DoTraceMessage(FrameworkDebug,"Obtencao dos items de trabalho a processar, GetData retornou o %d registos", (int) _ref.size() );

        return bRetVal;
    }

    bool OpInitialize()
    {
        DoTraceMessage(FrameworkDebug,"Operacao de Inicializacao de Ciclo" );
        return baseClass::OpInitialize();
    }

    bool OpFinalize()
    {
        DoTraceMessage(FrameworkDebug,"Operacao de Finalizacao de Ciclo: OpFinalize" );
        return baseClass::OpFinalize();
    }

    template<class _FirstStageWorkerConfig, class _SecondStageWorkerConfig>
    void    GetWorkersConfigData(_FirstStageWorkerConfig& ref_first_config, _SecondStageWorkerConfig& ref_second_config)
    {
        DoTraceMessage(FrameworkDebug,"Workers Config Data");

        return baseClass::GetWorkersConfigData(ref_first_config,ref_second_config);
    }


protected:
    stringT         m_strID;
    uint32_t        m_unID;

};
}}; //END Namespace