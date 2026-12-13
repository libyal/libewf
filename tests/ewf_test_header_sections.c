/*
 * Library header_sections type test program
 *
 * Copyright (C) 2006-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_libfvalue.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_codepage.h"
#include "../libewf/libewf_definitions.h"
#include "../libewf/libewf_header_sections.h"
#include "../libewf/libewf_header_values.h"
#include "../libewf/libewf_io_handle.h"
#include "../libewf/libewf_value_table.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_header_sections_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_sections_initialize(
     void )
{
	libcerror_error_t *error                  = NULL;
	libewf_header_sections_t *header_sections = NULL;
	int result                                = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests           = 1;
	int number_of_memset_fail_tests           = 1;
	int test_number                           = 0;
#endif

	/* Test regular cases
	 */
	result = libewf_header_sections_initialize(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_sections",
	 header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_sections_free(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_sections",
	 header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_sections_initialize(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	header_sections = (libewf_header_sections_t *) 0x12345678UL;

	result = libewf_header_sections_initialize(
	          &header_sections,
	          &error );

	header_sections = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_header_sections_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( header_sections != NULL )
			{
				libewf_header_sections_free(
				 &header_sections,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "header_sections",
			 header_sections );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libewf_header_sections_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( header_sections != NULL )
			{
				libewf_header_sections_free(
				 &header_sections,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "header_sections",
			 header_sections );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header_sections != NULL )
	{
		libewf_header_sections_free(
		 &header_sections,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_sections_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_sections_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_header_sections_free(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_header_sections_clone function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_sections_clone(
     void )
{
	libcerror_error_t *error                              = NULL;
	libewf_header_sections_t *destination_header_sections = NULL;
	libewf_header_sections_t *source_header_sections      = NULL;
	libfvalue_table_t *header_values                      = NULL;
	int result                                            = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests                       = 4;
	int test_number                                       = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests                       = 3;
#endif
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Initialize test
	 */
	result = libewf_header_sections_initialize(
	          &source_header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_header_sections",
	 source_header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_sections_generate(
	          source_header_sections,
	          header_values,
	          (time_t) 1142165868,
	          LIBEWF_COMPRESSION_LEVEL_FAST,
	          LIBEWF_FORMAT_EWFX,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libewf_header_sections_clone(
	          &destination_header_sections,
	          source_header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_header_sections",
	 destination_header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_sections_free(
	          &destination_header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_header_sections",
	 destination_header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_sections_clone(
	          &destination_header_sections,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_header_sections",
	 destination_header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_sections_clone(
	          NULL,
	          source_header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	destination_header_sections = (libewf_header_sections_t *) 0x12345678UL;

	result = libewf_header_sections_clone(
	          &destination_header_sections,
	          source_header_sections,
	          &error );

	destination_header_sections = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_header_sections_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_header_sections_clone(
		          &destination_header_sections,
		          source_header_sections,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( destination_header_sections != NULL )
			{
				libewf_header_sections_free(
				 &destination_header_sections,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "destination_header_sections",
			 destination_header_sections );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libewf_header_sections_clone with memcpy failing
		 */
		ewf_test_memcpy_attempts_before_fail = test_number;

		result = libewf_header_sections_clone(
		          &destination_header_sections,
		          source_header_sections,
		          &error );

		if( ewf_test_memcpy_attempts_before_fail != -1 )
		{
			ewf_test_memcpy_attempts_before_fail = -1;

			if( destination_header_sections != NULL )
			{
				libewf_header_sections_free(
				 &destination_header_sections,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "destination_header_sections",
			 destination_header_sections );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libewf_header_sections_free(
	          &source_header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_header_sections",
	 source_header_sections );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_header_sections != NULL )
	{
		libewf_header_sections_free(
		 &destination_header_sections,
		 NULL );
	}
	if( source_header_sections != NULL )
	{
		libewf_header_sections_free(
		 &source_header_sections,
		 NULL );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_sections_generate and libewf_header_sections_parse functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_sections_generate_and_parse(
     void )
{
	libcerror_error_t *error                              = NULL;
	libewf_header_sections_t *cloned_header_sections      = NULL;
	libewf_header_sections_t *header_sections             = NULL;
	libewf_io_handle_t *io_handle                         = NULL;
	libfvalue_table_t *header_values                      = NULL;
	libfvalue_table_t *parsed_header_values               = NULL;
	int format_index                                      = 0;
	int result                                            = 0;
	uint8_t format                                        = LIBEWF_FORMAT_UNKNOWN;
	uint8_t formats[ 9 ]                                  = {
		LIBEWF_FORMAT_EWF,
		LIBEWF_FORMAT_SMART,
		LIBEWF_FORMAT_FTK_IMAGER,
		LIBEWF_FORMAT_ENCASE1,
		LIBEWF_FORMAT_ENCASE2,
		LIBEWF_FORMAT_ENCASE4,
		LIBEWF_FORMAT_ENCASE6,
		LIBEWF_FORMAT_LINEN6,
		LIBEWF_FORMAT_EWFX };
#if defined( HAVE_EWF_TEST_MEMORY )
	int test_number                                       = 0;
#endif

	/* Initialize test
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_table_copy_value_from_utf8_string(
	          header_values,
	          (uint8_t *) "description",
	          11,
	          (uint8_t *) "Test image",
	          10,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( format_index = 0;
	     format_index < 9;
	     format_index++ )
	{
		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_header_sections_generate(
		          header_sections,
		          header_values,
		          (time_t) 1142165868,
		          LIBEWF_COMPRESSION_LEVEL_FAST,
		          formats[ format_index ],
		          LIBEWF_CODEPAGE_ASCII,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Clone populated header_sections (covers header/header2/xheader clone paths)
		 */
		result = libewf_header_sections_clone(
		          &cloned_header_sections,
		          header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_header_values_initialize(
		          &parsed_header_values,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		format = LIBEWF_FORMAT_UNKNOWN;

		result = libewf_header_sections_parse(
		          cloned_header_sections,
		          io_handle,
		          parsed_header_values,
		          &format,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfvalue_table_free(
		          &parsed_header_values,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_header_sections_free(
		          &cloned_header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_header_sections_free(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test error cases: generate with NULL header_values for each format
	 */
	for( format_index = 0;
	     format_index < 9;
	     format_index++ )
	{
		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_header_sections_generate(
		          header_sections,
		          NULL,
		          (time_t) 1142165868,
		          LIBEWF_COMPRESSION_LEVEL_FAST,
		          formats[ format_index ],
		          LIBEWF_CODEPAGE_ASCII,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libewf_header_sections_free(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#if defined( HAVE_EWF_TEST_MEMORY )
	/* Test libewf_header_sections_generate with malloc failing on EWFX and ENCASE6 (header2/xheader failure + on_error cleanup)
	 */
	for( test_number = 0;
	     test_number < 40;
	     test_number++ )
	{
		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_header_sections_generate(
		          header_sections,
		          header_values,
		          (time_t) 1142165868,
		          LIBEWF_COMPRESSION_LEVEL_FAST,
		          LIBEWF_FORMAT_EWFX,
		          LIBEWF_CODEPAGE_ASCII,
		          &error );

		ewf_test_malloc_attempts_before_fail = -1;

		if( result == -1 )
		{
			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = libewf_header_sections_free(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		result = libewf_header_sections_initialize(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_header_sections_generate(
		          header_sections,
		          header_values,
		          (time_t) 1142165868,
		          LIBEWF_COMPRESSION_LEVEL_FAST,
		          LIBEWF_FORMAT_ENCASE6,
		          LIBEWF_CODEPAGE_ASCII,
		          &error );

		ewf_test_malloc_attempts_before_fail = -1;

		if( result == -1 )
		{
			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = libewf_header_sections_free(
		          &header_sections,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Test parse with partial and total corrupt header/header2/xheader
	 */
	result = libewf_header_sections_initialize(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_sections_generate(
	          header_sections,
	          header_values,
	          (time_t) 1142165868,
	          LIBEWF_COMPRESSION_LEVEL_FAST,
	          LIBEWF_FORMAT_EWFX,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Corrupt header only -> header2 + xheader still succeed, parse returns 1
	 */
	header_sections->header_size = 0;

	result = libewf_header_values_initialize(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_sections_parse(
	          header_sections,
	          io_handle,
	          parsed_header_values,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Corrupt header2 and xheader too -> all 3 fail, parse returns -1
	 */
	header_sections->header2_size = 0;
	header_sections->xheader_size = 0;

	result = libewf_header_sections_parse(
	          header_sections,
	          io_handle,
	          parsed_header_values,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_free(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_sections_free(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libewf_header_sections_generate(
	          NULL,
	          header_values,
	          0,
	          LIBEWF_COMPRESSION_LEVEL_FAST,
	          LIBEWF_FORMAT_ENCASE6,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_header_sections_parse(
	          NULL,
	          io_handle,
	          header_values,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_header_sections_initialize(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_sections_parse(
	          header_sections,
	          NULL,
	          header_values,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_header_sections_parse(
	          header_sections,
	          io_handle,
	          header_values,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libewf_header_sections_free(
	          &header_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( parsed_header_values != NULL )
	{
		libfvalue_table_free(
		 &parsed_header_values,
		 NULL );
	}
	if( cloned_header_sections != NULL )
	{
		libewf_header_sections_free(
		 &cloned_header_sections,
		 NULL );
	}
	if( header_sections != NULL )
	{
		libewf_header_sections_free(
		 &header_sections,
		 NULL );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libewf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EWF_TEST_UNREFERENCED_PARAMETER( argc )
	EWF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "libewf_header_sections_initialize",
	 ewf_test_header_sections_initialize );

	EWF_TEST_RUN(
	 "libewf_header_sections_free",
	 ewf_test_header_sections_free );

	EWF_TEST_RUN(
	 "libewf_header_sections_clone",
	 ewf_test_header_sections_clone );

	EWF_TEST_RUN(
	 "libewf_header_sections_generate_and_parse",
	 ewf_test_header_sections_generate_and_parse );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

