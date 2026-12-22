#pragma once

#include "./Source_DMP/BD/SP_ImporterFinalizer.h"
#include "./Source_DMP/Workers/CDRDecoderConfigData.h"


class CTTKCDRFinalizer
{
public:
    typedef         FrameworkDMP::DB::CSP_ImporterFinalizer       finalizer_stored_procedure;


    CTTKCDRFinalizer(void);
    virtual ~CTTKCDRFinalizer(void);

    void Initialize (const FrameworkDMP::Finalizer::CDRFinalizerConfigData& ref_config);    

    void BuildDBMapping (FrameworkUtils::OLEDB::mapStringW_vecDBType&) const;

    bool GetTableName(const uint32_t un_cdr_type, const uint32_t un_cdr_subtype ,stringT& );

    bool Execute(const uint32_t un_cdr_type, const uint32_t un_cdr_subtype, shared_buffer<BYTE>&  buffer);

    bool FinalizerSP(HRESULT exec_result, finalizer_stored_procedure& rfinalizer_sp);


private:
    mapStringT2StringT          m_mapTableNames;
    COleDateTime                m_dtFirstCall;
    COleDateTime                m_dtLastCall;
};
