/*
 * Library chunk_group type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_rwlock.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_chunk_group.h"
#include "../libewf/libewf_definitions.h"
#include "../libewf/libewf_section_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_chunk_group_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libewf_chunk_group_t *chunk_group = NULL;
	libewf_io_handle_t *io_handle     = NULL;
	int result                        = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 2;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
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
	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_free(
	          &chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_chunk_group_initialize(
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

	chunk_group = (libewf_chunk_group_t *) 0x12345678UL;

	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	chunk_group = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_chunk_group_initialize(
	          &chunk_group,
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
		/* Test libewf_chunk_group_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_chunk_group_initialize(
		          &chunk_group,
		          io_handle,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( chunk_group != NULL )
			{
				libewf_chunk_group_free(
				 &chunk_group,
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
			 "chunk_group",
			 chunk_group );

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
		/* Test libewf_chunk_group_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_chunk_group_initialize(
		          &chunk_group,
		          io_handle,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( chunk_group != NULL )
			{
				libewf_chunk_group_free(
				 &chunk_group,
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
			 "chunk_group",
			 chunk_group );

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
	if( chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &chunk_group,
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

/* Tests the libewf_chunk_group_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_chunk_group_free(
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

/* Tests the libewf_chunk_group_empty function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_empty(
     void )
{
	libcerror_error_t *error          = NULL;
	libewf_chunk_group_t *chunk_group = NULL;
	libewf_io_handle_t *io_handle     = NULL;
	int result                        = 0;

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

	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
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
	result = libewf_chunk_group_empty(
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
	result = libewf_chunk_group_free(
	          &chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "chunk_group",
	 chunk_group );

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
	if( chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &chunk_group,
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

/* Tests the libewf_chunk_group_clone function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_clone(
     void )
{
	libcerror_error_t *error                      = NULL;
	libewf_chunk_group_t *destination_chunk_group = NULL;
	libewf_chunk_group_t *source_chunk_group      = NULL;
	libewf_io_handle_t *io_handle                 = NULL;
	int result                                    = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int test_number                               = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests               = 1;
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

	result = libewf_chunk_group_initialize(
	          &source_chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_chunk_group",
	 source_chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_chunk_group_clone(
	          &destination_chunk_group,
	          source_chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_chunk_group",
	 destination_chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_free(
	          &destination_chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_chunk_group",
	 destination_chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_clone(
	          &destination_chunk_group,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_chunk_group",
	 destination_chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_chunk_group_clone(
	          NULL,
	          source_chunk_group,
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

	destination_chunk_group = (libewf_chunk_group_t *) 0x12345678UL;

	result = libewf_chunk_group_clone(
	          &destination_chunk_group,
	          source_chunk_group,
	          &error );

	destination_chunk_group = NULL;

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
		/* Test libewf_chunk_group_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_chunk_group_clone(
		          &destination_chunk_group,
		          source_chunk_group,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( destination_chunk_group != NULL )
			{
				libewf_chunk_group_free(
				 &destination_chunk_group,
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
			 "destination_chunk_group",
			 destination_chunk_group );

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
		/* Test libewf_chunk_group_clone with memcpy failing
		 */
		ewf_test_memcpy_attempts_before_fail = test_number;

		result = libewf_chunk_group_clone(
		          &destination_chunk_group,
		          source_chunk_group,
		          &error );

		if( ewf_test_memcpy_attempts_before_fail != -1 )
		{
			ewf_test_memcpy_attempts_before_fail = -1;

			if( destination_chunk_group != NULL )
			{
				libewf_chunk_group_free(
				 &destination_chunk_group,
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
			 "destination_chunk_group",
			 destination_chunk_group );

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
	result = libewf_chunk_group_free(
	          &source_chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_chunk_group",
	 source_chunk_group );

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
	if( destination_chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &destination_chunk_group,
		 NULL );
	}
	if( source_chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &source_chunk_group,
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

/* Tests the libewf_chunk_group_fill_v1 function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_fill_v1(
     void )
{
	uint8_t overflow_entries_data[ 16 ];
	uint8_t table_entries_data[ 16 ];

	libcerror_error_t *error                   = NULL;
	libewf_chunk_group_t *chunk_group          = NULL;
	libewf_io_handle_t *io_handle              = NULL;
	libewf_section_descriptor_t *table_section = NULL;
	int result                                 = 0;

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

	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_descriptor_initialize(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: normal table, compressed + uncompressed entries
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 0 ] ),
	 (uint32_t) 0x80000100UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 4 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 8 ] ),
	 (uint32_t) 0x80000300UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 12 ] ),
	 (uint32_t) 0x00000400UL );

	table_section->start_offset = 0x00000500;
	table_section->end_offset   = 0x00000600;
	table_section->size         = 0x00000100;

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test table2 section with tainted flag
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_copy(
	     table_section->type_string,
	     "table2",
	     6 ) == NULL )
	{
		goto on_error;
	}
	table_section->type_string_length = 6;
	table_section->start_offset       = 0x00000700;
	table_section->end_offset         = 0x00000800;
	table_section->size               = 0x00000100;

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overflow (> 2 GiB EnCase 6.7) and corrupted entry paths
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_section->type_string_length = 5;
	if( memory_copy(
	     table_section->type_string,
	     "table",
	     5 ) == NULL )
	{
		goto on_error;
	}
	table_section->start_offset = 0x80005000LL;
	table_section->end_offset   = 0x80006000LL;
	table_section->size         = 0x00001000;

	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 0 ] ),
	 (uint32_t) 0x7ffff000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 4 ] ),
	 (uint32_t) 0x80001000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 8 ] ),
	 (uint32_t) 0x80002000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 12 ] ),
	 (uint32_t) 0x80003000UL );

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          overflow_entries_data,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test corrupted entries: stored_offset < current_offset, zero size, > INT32_MAX, last chunk > end_offset
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 0 ] ),
	 (uint32_t) 0x00000400UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 4 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 8 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( overflow_entries_data[ 12 ] ),
	 (uint32_t) 0x00000900UL );

	table_section->start_offset = 0x00000500;
	table_section->end_offset   = 0x00000600;
	table_section->size         = 0x00000100;

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          overflow_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test last chunk size > INT32_MAX
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_section->start_offset = (off64_t) INT32_MAX + 0x10000;
	table_section->end_offset   = (off64_t) INT32_MAX + 0x20000;

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          0,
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
	result = libewf_chunk_group_fill_v1(
	          NULL,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          NULL,
	          0,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          -1,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          NULL,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          table_entries_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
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
	result = libewf_section_descriptor_free(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_free(
	          &chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "chunk_group",
	 chunk_group );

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
	if( table_section != NULL )
	{
		libewf_section_descriptor_free(
		 &table_section,
		 NULL );
	}
	if( chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &chunk_group,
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

/* Tests the libewf_chunk_group_fill_v2 function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_fill_v2(
     void )
{
	uint8_t table_entries_data[ 48 ];

	libcerror_error_t *error                   = NULL;
	libewf_chunk_group_t *chunk_group          = NULL;
	libewf_io_handle_t *io_handle              = NULL;
	libewf_section_descriptor_t *table_section = NULL;
	int result                                 = 0;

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

	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_descriptor_initialize(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: compressed, checksum, and pattern fill entries with tainted flag
	 */
	if( memory_set(
	     table_entries_data,
	     0,
	     48 ) == NULL )
	{
		goto on_error;
	}

	/* Entry 0: compressed
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( table_entries_data[ 0 ] ),
	 (uint64_t) 0x00000100UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 8 ] ),
	 (uint32_t) 512 );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 12 ] ),
	 (uint32_t) LIBEWF_CHUNK_DATA_FLAG_IS_COMPRESSED );

	/* Entry 1: uncompressed with checksum
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( table_entries_data[ 16 ] ),
	 (uint64_t) 0x00000300UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 24 ] ),
	 (uint32_t) 32772 );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 28 ] ),
	 (uint32_t) LIBEWF_CHUNK_DATA_FLAG_HAS_CHECKSUM );

	/* Entry 2: compressed pattern fill
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( table_entries_data[ 32 ] ),
	 (uint64_t) 0x0000000000000000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 40 ] ),
	 (uint32_t) 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 44 ] ),
	 (uint32_t) ( LIBEWF_CHUNK_DATA_FLAG_IS_COMPRESSED | LIBEWF_CHUNK_DATA_FLAG_USES_PATTERN_FILL ) );

	table_section->start_offset = 0x00001000;

	result = libewf_chunk_group_fill_v2(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          3,
	          table_entries_data,
	          48,
	          1,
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
	result = libewf_chunk_group_fill_v2(
	          NULL,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v2(
	          chunk_group,
	          0,
	          0,
	          0,
	          NULL,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v2(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          NULL,
	          16,
	          0,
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

	result = libewf_chunk_group_fill_v2(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          table_entries_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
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
	result = libewf_section_descriptor_free(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_free(
	          &chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "chunk_group",
	 chunk_group );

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
	if( table_section != NULL )
	{
		libewf_section_descriptor_free(
		 &table_section,
		 NULL );
	}
	if( chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &chunk_group,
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

/* Tests the libewf_chunk_group_correct_v1 function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_chunk_group_correct_v1(
     void )
{
	uint8_t corrected_entries_data[ 16 ];
	uint8_t table_entries_data[ 16 ];

	libcerror_error_t *error                   = NULL;
	libewf_chunk_group_t *chunk_group          = NULL;
	libewf_io_handle_t *io_handle              = NULL;
	libewf_section_descriptor_t *table_section = NULL;
	int result                                 = 0;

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

	result = libewf_chunk_group_initialize(
	          &chunk_group,
	          io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_group",
	 chunk_group );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_descriptor_initialize(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: fill tainted table then correct with matching entries
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 0 ] ),
	 (uint32_t) 0x80000100UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 4 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 8 ] ),
	 (uint32_t) 0x80000300UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 12 ] ),
	 (uint32_t) 0x00000400UL );

	table_section->start_offset = 0x00000600;
	table_section->end_offset   = 0x00000700;
	table_section->size         = 0x00000100;

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test offset mismatch, size mismatch, and compression flag mismatch (both untainted and tainted)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 0 ] ),
	 (uint32_t) 0x00000100UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 4 ] ),
	 (uint32_t) 0x00000240UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 8 ] ),
	 (uint32_t) 0x80000320UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 12 ] ),
	 (uint32_t) 0x80000400UL );

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          corrected_entries_data,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test last chunk with last_chunk_data_offset between start_offset and end_offset, and > end_offset
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 12 ] ),
	 (uint32_t) 0x00000620UL );

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          corrected_entries_data,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test overflow (> 2 GiB EnCase 6.7) and corrupted entries + tainted repair of corrupted previous entry
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 0 ] ),
	 (uint32_t) 0x00000400UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 4 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 8 ] ),
	 (uint32_t) 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( table_entries_data[ 12 ] ),
	 (uint32_t) 0x00000900UL );

	result = libewf_chunk_group_fill_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Correct corrupted entries with tainted=1 and valid offsets
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 0 ] ),
	 (uint32_t) 0x7ffff000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 4 ] ),
	 (uint32_t) 0x80001000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 8 ] ),
	 (uint32_t) 0x80002000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( corrected_entries_data[ 12 ] ),
	 (uint32_t) 0x80003000UL );

	table_section->start_offset = 0x80005000LL;
	table_section->end_offset   = 0x80006000LL;
	table_section->size         = 0x00001000;

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          corrected_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Correct with corrupted entries (stored_offset < current_offset, zero size, last chunk > INT32_MAX)
	 */
	table_section->start_offset = (off64_t) INT32_MAX + 0x10000;
	table_section->end_offset   = (off64_t) INT32_MAX + 0x20000;
	table_section->size         = 0x00000100;

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error case: chunks_list empty while number_of_entries > 0
	 */
	result = libewf_chunk_group_empty(
	          chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          32768,
	          0,
	          table_section,
	          0,
	          4,
	          table_entries_data,
	          16,
	          0,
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

	/* Test error cases
	 */
	result = libewf_chunk_group_correct_v1(
	          NULL,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          NULL,
	          0,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          -1,
	          0,
	          table_entries_data,
	          16,
	          0,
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

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          NULL,
	          16,
	          0,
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

	result = libewf_chunk_group_correct_v1(
	          chunk_group,
	          0,
	          0,
	          0,
	          table_section,
	          0,
	          0,
	          table_entries_data,
	          (size_t) SSIZE_MAX + 1,
	          0,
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
	result = libewf_section_descriptor_free(
	          &table_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "table_section",
	 table_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_chunk_group_free(
	          &chunk_group,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "chunk_group",
	 chunk_group );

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
	if( table_section != NULL )
	{
		libewf_section_descriptor_free(
		 &table_section,
		 NULL );
	}
	if( chunk_group != NULL )
	{
		libewf_chunk_group_free(
		 &chunk_group,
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
	 "libewf_chunk_group_initialize",
	 ewf_test_chunk_group_initialize );

	EWF_TEST_RUN(
	 "libewf_chunk_group_free",
	 ewf_test_chunk_group_free );

	EWF_TEST_RUN(
	 "libewf_chunk_group_empty",
	 ewf_test_chunk_group_empty );

	EWF_TEST_RUN(
	 "libewf_chunk_group_clone",
	 ewf_test_chunk_group_clone );

	EWF_TEST_RUN(
	 "libewf_chunk_group_fill_v1",
	 ewf_test_chunk_group_fill_v1 );

	EWF_TEST_RUN(
	 "libewf_chunk_group_fill_v2",
	 ewf_test_chunk_group_fill_v2 );

	EWF_TEST_RUN(
	 "libewf_chunk_group_correct_v1",
	 ewf_test_chunk_group_correct_v1 );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

