//////////////////////////////////////////////////////////////////////////////
// FILE: marshal_stringarray.h												//
// ------------------------------------------------------------------------ //
//
// marshal_as specializations to convert between STL Unicode string array
// ( std::vector< std::wstring > ) and CLR string array.
//
//	by Giovanni Dicanio
//	2008, June 4th
//
//////////////////////////////////////////////////////////////////////////////


#pragma once


#ifndef INC__MARSHAL_STRINGARRAY_H
#define INC__MARSHAL_STRINGARRAY_H


// ---------------------------------------------------------------------------
//
// Need to include the following header files
// (a good place to do that is StdAfx.h):
//
//
// #include <vector>
// #include <string>
//
// #include <msclr\marshal.h>
//
// ---------------------------------------------------------------------------

namespace msclr
{
	namespace interop
	{
		//
		// Array of CLR strings.
		//
		typedef array< System::String ^ > ClrStringArray;

		//
		// Array of STL strings.
		//
		// (std :: wstring is used - not std :: string - because 
		// std :: wstring stores Unicode UTF-16 strings, like
		// CRL strings do.)
		//
		typedef std::vector< std::wstring > StlStringArray;



		//====================================================================
		// Marshal from STL string array to CLR string array:
		//
		//     std::vector< std::wstring >  ==>  array< String^ > ^
		//====================================================================
		template <> 
		inline ClrStringArray ^
			marshal_as< ClrStringArray ^, StlStringArray >(
			const StlStringArray & from )
		{
			// Special case of empty input array
			if ( from.empty() )
			{
				return gcnew ClrStringArray(0);
			}

			// Create a managed array of the same size of input STL array
			ClrStringArray ^ result = gcnew ClrStringArray( from.size() );

			// Copy Unicode strings from input STL array to managed array
			for ( size_t i = 0; i < from.size(); i++ )
			{
				// Marshal from Unicode (wchar_t *) string to managed String
				result[i] = marshal_as< System::String ^ >( from[i].c_str() );
			}

			// Return the managed string array
			return result;
		}



		//====================================================================
		// Marshal from CLR string array to STL string array:
		//
		//     array< String^ > ^ ==>  std::vector< std::wstring >
		//====================================================================
		template <>
		inline StlStringArray
			marshal_as< StlStringArray, ClrStringArray ^ >(
			ClrStringArray ^ const & from )
		{
			// Special case of empty input array
			if ( from->Length == 0 )
			{
				// Return empty STL array
				return StlStringArray();
			}

			// Create a STL array of the same size of input managed array
			StlStringArray result( from->Length );

			// A marshal_context is needed for 'const wchar_t *' marshaling
			marshal_context context;

			// Copy Unicode strings from input managed array to STL array
			for ( int i = 0; i < from->Length; i++ )
			{
				// Marshal from managed string to Unicode (wchar_t *) string

				// This gives compiler error:
				//
				//  result[i] = context.marshal_as< const wchar_t * >( from[i] );
				//
				// so I use a "temporary" intermediate String^ variable:

				System::String ^ str = from[i];
				result[i] = context.marshal_as< const wchar_t * >( str );
			}

			// Return the STL string array
			return result;
		}

	} //namespace interop

} //namespace msclr


//////////////////////////////////////////////////////////////////////////////


#endif // INC__MARSHAL_STRINGARRAY_H
