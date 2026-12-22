

#pragma once


#include "implicit_link.h"
#include "XMLLite.h"

#include "Source/texception.h"

#include "XMLReader.hpp.tmh"


class XMLReader 
{
public:

    typedef std::vector<stringW>                    XMLStack;
    typedef stdext::hash_map<stringW, stringW>      XMLAttributes;


public:
    XMLReader():
      m_pReader(CreateXMLReader()),
      m_pFileStream(NULL),
      m_ulLevel(0)
      {

          if (NULL == m_pReader) {
              throw std::exception();
          }
      }


      //TODO: use string shims
      template <class _TStr>
      XMLReader(const _TStr& file_name):
          m_pReader(CreateXMLReader()),
          m_pFileStream(NULL),
          m_ulLevel(0)
      {

          HRESULT hr = LoadFile(file_name);

          if ( FAILED(hr) ) {
              throw TCOMException( _T("LoadFile Error"), hr );
          }

          if (NULL == m_pReader || NULL == m_pFileStream) {
              throw std::exception();
          }
      }

      template <class _TStr>
      HRESULT LoadFile(const _TStr& file_name)
      {
          m_pFileStream = CreateStreamOnFile(file_name);

          if (NULL == m_pFileStream) {
              return E_FAIL;
          }

          HRESULT hr = m_pReader->SetInput(m_pFileStream);

          if ( FAILED(hr) ) {

              return hr;
          }

          return hr;
      }

      HRESULT SetProperty ( UINT nProperty, LONG_PTR pValue)
      {
          return m_pReader->SetProperty(nProperty,pValue);
      }



      HRESULT  ReadNode(XMLStack& xml_stack, stringW& str_node, XMLAttributes& attrib_values, XmlNodeType* p_xml_node_type = NULL)
      {
          const WCHAR* pwszPrefix;
          const WCHAR* pwszLocalName;
          const WCHAR* pwszValue;
          XmlNodeType  nodeType;
          UINT         cwchPrefix;
          HRESULT hr = S_OK;

          if ( false == IsValid() ) {
              throw std::exception();
          }

          if (FAILED (hr = m_pReader->Read(&nodeType))) {
              DoTraceMessage(LogError,"Error on Read, error is %!HRESULT!", hr);
              return hr;
          }


          switch (nodeType)
          {
          case XmlNodeType_XmlDeclaration:
              break;

          case XmlNodeType_Element:

              if (FAILED(hr = m_pReader->GetPrefix(&pwszPrefix, &cwchPrefix))) {

                  DoTraceMessage(LogError,"Error getting prefix, error is %!HRESULT!", hr);                  
                  return hr;
              }
              if (FAILED(hr = m_pReader->GetLocalName(&pwszLocalName, NULL))) {

                  DoTraceMessage(LogError,"Error getting local name, error is %!HRESULT!", hr);                  
                  return hr;
              }

              if (FAILED(hr = ReadAllAttributes(attrib_values))) {

                  DoTraceMessage(LogError,"Error writing attributes, error is %!HRESULT!", hr);                  
                  return hr;
              }

              if (FAILED(hr = m_pReader->GetValue(&pwszValue, NULL))) {

                  DoTraceMessage(LogError,"Error getting value, error is %!HRESULT!", hr);
                  return hr;
              }

              if (cwchPrefix > 0) {
                  str_node = pwszPrefix;
                  str_node += L':';
                  str_node += pwszLocalName;                  
              }
              else {
                  str_node = pwszLocalName;
              }

              std::transform(str_node.begin(),str_node.end(),str_node.begin(), ::tolower);

              xml_stack = m_vecXMLStack;
              if (m_pReader->IsEmptyElement() ) {
                  break;
              }

              m_vecXMLStack.push_back(str_node);
              break;

          case XmlNodeType_EndElement:
              m_vecXMLStack.pop_back();
              break;


          case XmlNodeType_Comment:
              if (FAILED(hr = m_pReader->GetValue(&pwszValue, NULL)))
              {
                  DoTraceMessage(LogError,"Error getting value, error is %!HRESULT!", hr);
                  return hr;
              }

              str_node =  pwszValue;

              break;

          case XmlNodeType_Text:
          case XmlNodeType_Whitespace:
              break;

          case XmlNodeType_CDATA:
              break;

          case XmlNodeType_ProcessingInstruction:
              break;

          case XmlNodeType_DocumentType:
              break;
          }

          if (NULL != p_xml_node_type) {
              *p_xml_node_type = nodeType;
          }

          return hr;
      }




      HRESULT  ReadAllAttributes(XMLAttributes& attrib_values) 
      {
          if ( false == IsValid() ) {
              throw std::exception();
          }

          const WCHAR* pwszPrefix;
          const WCHAR* pwszLocalName;
          const WCHAR* pwszValue;
          HRESULT hr = m_pReader->MoveToFirstAttribute();

          if ( FAILED(hr) ) {
              DoTraceMessage(LogError,"Error moving to first attribute, error is %!HRESULT!", hr);      
              return hr;
          }

          while (TRUE)
          {
              if (!m_pReader->IsDefault())
              {
                  UINT cwchPrefix;
                  if (FAILED(hr = m_pReader->GetPrefix(&pwszPrefix, &cwchPrefix)))
                  {
                      DoTraceMessage(LogError,"Error getting prefix, error is %!HRESULT!", hr);              
                      return hr;
                  }
                  if (FAILED(hr = m_pReader->GetLocalName(&pwszLocalName, NULL)))
                  {
                      DoTraceMessage(LogError,"Error getting local name, error is %!HRESULT!", hr);              
                      return hr;
                  }
                  if (FAILED(hr = m_pReader->GetValue(&pwszValue, NULL)))
                  {
                      DoTraceMessage(LogError,"Error getting value, error is %!HRESULT!", hr);
                      return hr;
                  }
                  stringW strAttrib;                

                  if (cwchPrefix > 0) {
                      strAttrib = pwszPrefix;
                      strAttrib += L':';
                      strAttrib += pwszLocalName;
                  }
                  else {
                      strAttrib = pwszLocalName;
                  }

                  std::transform(strAttrib.begin(),strAttrib.end(),strAttrib.begin(), ::tolower);

                  if (false == strAttrib.empty()) {
                      attrib_values.insert(XMLAttributes::value_type(strAttrib,pwszValue));
                  }

              }


              if (S_OK != m_pReader->MoveToNextAttribute()) break;

          }

          m_pReader->MoveToElement();

          return hr;

      }

      bool IsValid() const 
      {
          if (NULL == m_pReader || NULL == m_pFileStream) {
              return false;
          }

          return true;
      }



private:
    static CComPtr<IXmlReader> CreateXMLReader()
    {
        HRESULT hr(E_FAIL);
        CComPtr<IXmlReader> pReader(NULL);

        if (FAILED(hr = CreateXmlReader(__uuidof(IXmlReader), (void**) &pReader, NULL)))
        {
            DoTraceMessage(LogError,"Error creating xml reader, error is %!HRESULT!", hr);        
        }

        return pReader;
    }



    static CComPtr<IStream> CreateStreamOnFile(const TCHAR* file_name)
    {
        HRESULT hr(E_FAIL);
        CComPtr<IStream>        pFileStream(NULL);

        if (FAILED(hr = SHCreateStreamOnFile(file_name, STGM_READ, &pFileStream)))
        {
            DoTraceMessage(LogError,"Error creating file reader, error is %!HRESULT!", hr);            
        }

        return pFileStream;
    }




private:

    XMLStack                m_vecXMLStack;
    DWORD                   m_ulLevel;
    CComPtr<IXmlReader>     m_pReader;
    CComPtr<IStream>        m_pFileStream;
};
