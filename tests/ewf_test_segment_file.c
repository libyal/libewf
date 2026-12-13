/*
 * Library segment_file type test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_functions.h"
#include "ewf_test_libbfio.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_libfvalue.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_definitions.h"
#include "../libewf/libewf_hash_sections.h"
#include "../libewf/libewf_header_sections.h"
#include "../libewf/libewf_header_values.h"
#include "../libewf/libewf_io_handle.h"
#include "../libewf/libewf_media_values.h"
#include "../libewf/libewf_section_descriptor.h"
#include "../libewf/libewf_segment_file.h"

unsigned char ewf_test_segment_file_data1[ 13 ] = {
	0x45, 0x56, 0x46, 0x09, 0x0d, 0x0a, 0xff, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00 };

unsigned char ewf_test_segment_file_data2[ 32 ] = {
	0x45, 0x56, 0x46, 0x32, 0x0d, 0x0a, 0x81, 0x00, 0x02, 0x01, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,
	0xb0, 0x29, 0xc8, 0xd4, 0x97, 0xb5, 0xcc, 0xc7, 0xb4, 0x2a, 0x32, 0x3a, 0x7d, 0xf5, 0x18, 0x5a };

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_segment_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libewf_io_handle_t *io_handle       = NULL;
	libewf_segment_file_t *segment_file = NULL;
	int result                          = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 4;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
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

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_free(
	          &segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_segment_file_initialize(
	          NULL,
	          io_handle,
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

	segment_file = (libewf_segment_file_t *) 0x12345678UL;

	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );

	segment_file = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_segment_file_initialize(
	          &segment_file,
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

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_segment_file_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_segment_file_initialize(
		          &segment_file,
		          io_handle,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( segment_file != NULL )
			{
				libewf_segment_file_free(
				 &segment_file,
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
			 "segment_file",
			 segment_file );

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
		/* Test libewf_segment_file_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_segment_file_initialize(
		          &segment_file,
		          io_handle,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( segment_file != NULL )
			{
				libewf_segment_file_free(
				 &segment_file,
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
			 "segment_file",
			 segment_file );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( segment_file != NULL )
	{
		libewf_segment_file_free(
		 &segment_file,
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

/* Tests the libewf_segment_file_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_segment_file_free(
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

/* Tests the libewf_segment_file_clone function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_clone(
     void )
{
	libcerror_error_t *error                        = NULL;
	libewf_io_handle_t *io_handle                   = NULL;
	libewf_segment_file_t *destination_segment_file = NULL;
	libewf_segment_file_t *source_segment_file      = NULL;
	int result                                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 6;
	int test_number                                 = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests                 = 1;
#endif
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Initialize test
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_initialize(
	          &source_segment_file,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_segment_file",
	 source_segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_segment_file_clone(
	          &destination_segment_file,
	          source_segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_segment_file",
	 destination_segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_free(
	          &destination_segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_segment_file",
	 destination_segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_clone(
	          &destination_segment_file,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_segment_file",
	 destination_segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_segment_file_clone(
	          NULL,
	          source_segment_file,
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

	destination_segment_file = (libewf_segment_file_t *) 0x12345678UL;

	result = libewf_segment_file_clone(
	          &destination_segment_file,
	          source_segment_file,
	          &error );

	destination_segment_file = NULL;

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
		/* Test libewf_segment_file_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_segment_file_clone(
		          &destination_segment_file,
		          source_segment_file,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( destination_segment_file != NULL )
			{
				libewf_segment_file_free(
				 &destination_segment_file,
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
			 "destination_segment_file",
			 destination_segment_file );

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
		/* Test libewf_segment_file_clone with memcpy failing
		 */
		ewf_test_memcpy_attempts_before_fail = test_number;

		result = libewf_segment_file_clone(
		          &destination_segment_file,
		          source_segment_file,
		          &error );

		if( ewf_test_memcpy_attempts_before_fail != -1 )
		{
			ewf_test_memcpy_attempts_before_fail = -1;

			if( destination_segment_file != NULL )
			{
				libewf_segment_file_free(
				 &destination_segment_file,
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
			 "destination_segment_file",
			 destination_segment_file );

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
	result = libewf_segment_file_free(
	          &source_segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_segment_file",
	 source_segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( destination_segment_file != NULL )
	{
		libewf_segment_file_free(
		 &destination_segment_file,
		 NULL );
	}
	if( source_segment_file != NULL )
	{
		libewf_segment_file_free(
		 &source_segment_file,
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

/* Tests the libewf_segment_file_get_number_of_sections function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_get_number_of_sections(
     void )
{
	libcerror_error_t *error            = NULL;
	libewf_io_handle_t *io_handle       = NULL;
	libewf_segment_file_t *segment_file = NULL;
	int number_of_sections              = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_segment_file_get_number_of_sections(
	          segment_file,
	          &number_of_sections,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_segment_file_get_number_of_sections(
	          NULL,
	          &number_of_sections,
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

	result = libewf_segment_file_get_number_of_sections(
	          segment_file,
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

	/* Clean up
	 */
	result = libewf_segment_file_free(
	          &segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( segment_file != NULL )
	{
		libewf_segment_file_free(
		 &segment_file,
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

/* Tests the libewf_segment_file_read_file_header_data function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_read_file_header_data(
     void )
{
	libcerror_error_t *error            = NULL;
	libewf_io_handle_t *io_handle       = NULL;
	libewf_segment_file_t *segment_file = NULL;
	int result                          = 0;

	/* Initialize test
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_segment_file_read_file_header_data(
	          segment_file,
	          ewf_test_segment_file_data1,
	          13,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_read_file_header_data(
	          segment_file,
	          ewf_test_segment_file_data2,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_segment_file_read_file_header_data(
	          NULL,
	          ewf_test_segment_file_data1,
	          13,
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

	result = libewf_segment_file_read_file_header_data(
	          segment_file,
	          NULL,
	          32,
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

	/* Clean up
	 */
	result = libewf_segment_file_free(
	          &segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( segment_file != NULL )
	{
		libewf_segment_file_free(
		 &segment_file,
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

/* Tests the libewf_segment_file_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_seek_offset(
     void )
{
	libbfio_pool_t *file_io_pool        = NULL;
	libcerror_error_t *error            = NULL;
	libewf_io_handle_t *io_handle       = NULL;
	libewf_segment_file_t *segment_file = NULL;
	off64_t offset                      = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
/* TODO implement file IO pool
	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          file_io_pool,
	          0,
	          1024,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
*/

	/* Test error cases
	 */
	offset = libewf_segment_file_seek_offset(
	          NULL,
	          file_io_pool,
	          0,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          NULL,
	          0,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          file_io_pool,
	          -1,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          file_io_pool,
	          0,
	          -1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libewf_segment_file_free(
	          &segment_file,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "segment_file",
	 segment_file );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( segment_file != NULL )
	{
		libewf_segment_file_free(
		 &segment_file,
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

/* Tests file header read/write, seek_offset, and section read/write/error cases
 * Returns 1 if successful or 0 if not
 */
int ewf_test_segment_file_io_and_sections(
     void )
{
	uint8_t buffer[ 4096 ];
	uint8_t bad_header[ 13 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c };

	libbfio_pool_t *file_io_pool                     = NULL;
	libcerror_error_t *error                         = NULL;
	libewf_chunk_group_t *chunk_group                = NULL;
	libewf_hash_sections_t *hash_sections            = NULL;
	libewf_header_sections_t *header_sections        = NULL;
	libewf_io_handle_t *io_handle                    = NULL;
	libewf_media_values_t *media_values              = NULL;
	libewf_section_descriptor_t *section_descriptor  = NULL;
	libewf_segment_file_t *segment_file              = NULL;
	libfvalue_table_t *header_values                 = NULL;
	uint8_t *case_data                               = NULL;
	uint8_t *device_information                      = NULL;
	size_t case_data_size                            = 0;
	size_t device_information_size                   = 0;
	off64_t chunk_group_data_offset                  = 0;
	off64_t offset                                   = 0;
	ssize_t io_count                                 = 0;
	int chunk_group_index                            = 0;
	int result                                       = 0;

	if( memory_set(
	     buffer,
	     0,
	     4096 ) == NULL )
	{
		goto on_error;
	}
	/* Initialize common objects
	 */
	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_media_values_initialize(
	          &media_values,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_header_sections_initialize(
	          &header_sections,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_header_values_initialize(
	          &header_values,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_hash_sections_initialize(
	          &hash_sections,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_segment_file_initialize(
	          &segment_file,
	          io_handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* 1. Test read_file_header_file_io_pool (EWF1, EWF2, invalid, NULL)
	 */
	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          ewf_test_segment_file_data1,
	          13,
	          LIBBFIO_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	io_count = libewf_segment_file_read_file_header_file_io_pool(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) 13 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	io_count = libewf_segment_file_read_file_header_file_io_pool(
	            NULL,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_file_header_file_io_pool(
	            segment_file,
	            NULL,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	ewf_test_close_file_io_pool( &file_io_pool, NULL );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          ewf_test_segment_file_data2,
	          32,
	          LIBBFIO_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	io_count = libewf_segment_file_read_file_header_file_io_pool(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) 32 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	ewf_test_close_file_io_pool( &file_io_pool, NULL );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          bad_header,
	          13,
	          LIBBFIO_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	io_count = libewf_segment_file_read_file_header_file_io_pool(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	ewf_test_close_file_io_pool( &file_io_pool, NULL );

	/* 2. Test write_file_header (EWF1, EWF2, unsupported version, NULL) & seek_offset
	 */
	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          buffer,
	          4096,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          file_io_pool,
	          0,
	          128,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 128 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	offset = libewf_segment_file_seek_offset(
	          segment_file,
	          file_io_pool,
	          0,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT64( "offset", offset, (int64_t) 0 );

	segment_file->major_version  = 1;
	segment_file->type           = LIBEWF_SEGMENT_FILE_TYPE_EWF1;
	segment_file->segment_number = 1;

	io_count = libewf_segment_file_write_file_header(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) 13 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	segment_file->major_version = 2;
	segment_file->type          = LIBEWF_SEGMENT_FILE_TYPE_EWF2;

	io_count = libewf_segment_file_write_file_header(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) 32 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	segment_file->major_version = 9;

	io_count = libewf_segment_file_write_file_header(
	            segment_file,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_file_header(
	            NULL,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	/* 3. Test write_header_sections (ENCASE1 writes header once; ENCASE2 writes twice; NULL error cases)
	 */
	segment_file->major_version   = 1;
	segment_file->type            = LIBEWF_SEGMENT_FILE_TYPE_EWF1;
	segment_file->current_offset  = 13;
	io_handle->format             = LIBEWF_FORMAT_ENCASE2;
	io_handle->header_codepage    = LIBEWF_CODEPAGE_ASCII;
	io_handle->compression_method = LIBEWF_COMPRESSION_METHOD_DEFLATE;
	io_handle->compression_level  = LIBEWF_COMPRESSION_FAST;

	io_count = libewf_segment_file_write_header_sections(
	            segment_file,
	            file_io_pool,
	            0,
	            header_values,
	            1700000000,
	            &error );
#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_COMPRESS2 ) ) || defined( ZLIB_DLL )
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );
#else
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	EWF_TEST_ASSERT_IS_NOT_NULL( "error", error );
	libcerror_error_free( &error );
#endif

	io_count = libewf_segment_file_write_header_sections(
	            NULL,
	            file_io_pool,
	            0,
	            NULL,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	/* Test write_header_section, write_header2_section, write_xheader_section error cases
	 */
	io_count = libewf_segment_file_write_header_section(
	            NULL,
	            file_io_pool,
	            0,
	            header_sections,
	            LIBEWF_COMPRESSION_FAST,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_header_section(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            LIBEWF_COMPRESSION_FAST,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_header2_section(
	            NULL,
	            file_io_pool,
	            0,
	            header_sections,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_header2_section(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_xheader_section(
	            NULL,
	            file_io_pool,
	            0,
	            header_sections,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_xheader_section(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	/* Test write_device_information_section & write_case_data_section error cases
	 */
	io_count = libewf_segment_file_write_device_information_section(
	            NULL,
	            file_io_pool,
	            0,
	            &device_information,
	            &device_information_size,
	            media_values,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_device_information_section(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            &device_information_size,
	            media_values,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_case_data_section(
	            NULL,
	            file_io_pool,
	            0,
	            &case_data,
	            &case_data_size,
	            media_values,
	            NULL,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_case_data_section(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            &case_data_size,
	            media_values,
	            NULL,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	/* Test write_last_section (next & done, EWF1 & EWF2, NULL)
	 */
	io_count = libewf_segment_file_write_last_section(
	            NULL,
	            file_io_pool,
	            0,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_last_section(
	            segment_file,
	            file_io_pool,
	            0,
	            0,
	            &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );

	io_count = libewf_segment_file_write_last_section(
	            segment_file,
	            file_io_pool,
	            0,
	            1,
	            &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );

	/* Test error cases for get_section_by_index, read_table*, read_volume, write_*, reopen, read_element_data*, get_chunk_group_by_offset
	 */
	result = libewf_segment_file_get_section_by_index(
	          NULL,
	          0,
	          file_io_pool,
	          NULL,
	          &section_descriptor,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_get_section_by_index(
	          segment_file,
	          999,
	          file_io_pool,
	          NULL,
	          &section_descriptor,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_table_section(
	            NULL,
	            NULL,
	            file_io_pool,
	            0,
	            32768,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_table_section(
	            segment_file,
	            NULL,
	            file_io_pool,
	            0,
	            32768,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_table2_section(
	            NULL,
	            NULL,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_table2_section(
	            segment_file,
	            NULL,
	            file_io_pool,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_volume_section(
	            NULL,
	            NULL,
	            file_io_pool,
	            0,
	            media_values,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_read_volume_section(
	            segment_file,
	            NULL,
	            file_io_pool,
	            0,
	            media_values,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_start(
	            NULL,
	            file_io_pool,
	            0,
	            &case_data,
	            &case_data_size,
	            &device_information,
	            &device_information_size,
	            NULL,
	            media_values,
	            NULL,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_chunks_section_start(
	            NULL,
	            file_io_pool,
	            0,
	            buffer,
	            128,
	            buffer,
	            64,
	            1,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_chunks_section_end(
	            NULL,
	            file_io_pool,
	            0,
	            buffer,
	            128,
	            buffer,
	            64,
	            1,
	            0,
	            128,
	            0,
	            0,
	            0,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_chunk_data(
	            NULL,
	            file_io_pool,
	            0,
	            0,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_chunk_data(
	            segment_file,
	            file_io_pool,
	            0,
	            0,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_hash_sections(
	            NULL,
	            file_io_pool,
	            0,
	            hash_sections,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_hash_sections(
	            segment_file,
	            file_io_pool,
	            0,
	            NULL,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	io_count = libewf_segment_file_write_close(
	            NULL,
	            file_io_pool,
	            0,
	            0,
	            1,
	            hash_sections,
	            NULL,
	            media_values,
	            NULL,
	            NULL,
	            NULL,
	            NULL,
	            &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "io_count", io_count, (ssize_t) -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_reopen(
	          NULL,
	          0,
	          file_io_pool,
	          0,
	          NULL,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_reopen(
	          segment_file,
	          -1,
	          file_io_pool,
	          0,
	          NULL,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_write_sections_correction(
	          NULL,
	          file_io_pool,
	          0,
	          0,
	          1,
	          media_values,
	          NULL,
	          0,
	          NULL,
	          hash_sections,
	          NULL,
	          NULL,
	          NULL,
	          &case_data,
	          &case_data_size,
	          &device_information,
	          &device_information_size,
	          NULL,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_read_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_read_section_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_read_chunk_group_element_data(
	          NULL,
	          file_io_pool,
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_get_chunk_group_by_offset(
	          NULL,
	          file_io_pool,
	          0,
	          &chunk_group_index,
	          &chunk_group_data_offset,
	          &chunk_group,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_segment_file_get_chunk_group_by_offset(
	          segment_file,
	          file_io_pool,
	          0,
	          NULL,
	          &chunk_group_data_offset,
	          &chunk_group,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Clean up
	 */
	ewf_test_close_file_io_pool( &file_io_pool, NULL );

	libewf_segment_file_free( &segment_file, NULL );
	libfvalue_table_free( &header_values, NULL );
	libewf_hash_sections_free( &hash_sections, NULL );
	libewf_header_sections_free( &header_sections, NULL );
	libewf_media_values_free( &media_values, NULL );
	libewf_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( segment_file != NULL )
	{
		libewf_segment_file_free(
		 &segment_file,
		 NULL );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	if( hash_sections != NULL )
	{
		libewf_hash_sections_free(
		 &hash_sections,
		 NULL );
	}
	if( header_sections != NULL )
	{
		libewf_header_sections_free(
		 &header_sections,
		 NULL );
	}
	if( media_values != NULL )
	{
		libewf_media_values_free(
		 &media_values,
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
	 "libewf_segment_file_initialize",
	 ewf_test_segment_file_initialize );

	EWF_TEST_RUN(
	 "libewf_segment_file_free",
	 ewf_test_segment_file_free );

	EWF_TEST_RUN(
	 "libewf_segment_file_clone",
	 ewf_test_segment_file_clone );

	EWF_TEST_RUN(
	 "libewf_segment_file_get_number_of_sections",
	 ewf_test_segment_file_get_number_of_sections );

	/* TODO: add tests for libewf_segment_file_get_section_by_index
	 */

	EWF_TEST_RUN(
	 "libewf_segment_file_read_file_header_data",
	 ewf_test_segment_file_read_file_header_data );

	/* TODO: add tests for libewf_segment_file_read_file_header_file_io_pool
	 */

	/* TODO: add tests for libewf_segment_file_write_file_header_file_io_pool
	 */

	EWF_TEST_RUN(
	 "libewf_segment_file_seek_offset",
	 ewf_test_segment_file_seek_offset );

	EWF_TEST_RUN(
	 "libewf_segment_file_io_and_sections",
	 ewf_test_segment_file_io_and_sections );

	/* TODO: add tests for libewf_segment_file_read_table_section
	 */

	/* TODO: add tests for libewf_segment_file_read_table2_section
	 */

	/* TODO: add tests for libewf_segment_file_read_volume_section
	 */

	/* TODO: add tests for libewf_segment_file_write_device_information_section
	 */

	/* TODO: add tests for libewf_segment_file_write_case_data_section
	 */

	/* TODO: add tests for libewf_segment_file_write_header_section
	 */

	/* TODO: add tests for libewf_segment_file_write_header2_section
	 */

	/* TODO: add tests for libewf_segment_file_write_xheader_section
	 */

	/* TODO: add tests for libewf_segment_file_write_header_sections
	 */

	/* TODO: add tests for libewf_segment_file_write_last_section
	 */

	/* TODO: add tests for libewf_segment_file_write_start
	 */

	/* TODO: add tests for libewf_segment_file_write_chunks_section_start
	 */

	/* TODO: add tests for libewf_segment_file_write_chunks_section_end
	 */

	/* TODO: add tests for libewf_segment_file_write_chunk_data
	 */

	/* TODO: add tests for libewf_segment_file_write_hash_sections
	 */

	/* TODO: add tests for libewf_segment_file_write_close
	 */

	/* TODO: add tests for libewf_segment_file_reopen
	 */

	/* TODO: add tests for libewf_segment_file_write_sections_correction
	 */

	/* TODO: add tests for libewf_segment_file_read_element_data
	 */

	/* TODO: add tests for libewf_segment_file_read_section_element_data
	 */

	/* TODO: add tests for libewf_segment_file_read_chunk_group_element_data
	 */

	/* TODO: add tests for libewf_segment_file_get_chunk_group_by_offset
	 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

