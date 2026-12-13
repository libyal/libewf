/*
 * Library value_reader type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_libfdata.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_definitions.h"
#include "../libewf/libewf_serialized_string.h"
#include "../libewf/libewf_value_reader.h"

uint8_t ewf_test_value_reader_data1[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

uint8_t ewf_test_value_reader_utf8_line[ 30 ] = {
	'-', '4', '2', '\t', '1', '2', '3', '\t', 'h', 'e', 'l', 'l', 'o', '\t',
	'4', '1', '4', '2', '\t', '\t', '+', '7', '\t', 'a', 'b', 'c', 'd', '\t', 'z', 0 };

uint8_t ewf_test_value_reader_utf16_line[ 54 ] = {
	'-', 0x00, '4', 0x00, '2', 0x00, '\t', 0x00,
	'1', 0x00, '2', 0x00, '3', 0x00, '\t', 0x00,
	'h', 0x00, 'i', 0x00, '\t', 0x00,
	'4', 0x00, '1', 0x00, '4', 0x00, '2', 0x00, '\t', 0x00,
	'4', 0x00, '3', 0x00, '4', 0x00, '4', 0x00, '\t', 0x00,
	'u', 0x00, 't', 0x00, 'f', 0x00, '8', 0x00, '\t', 0x00,
	0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_value_reader_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_value_reader_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libewf_value_reader_t *value_reader = NULL;
	int result                          = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Test regular cases
	 */
	result = libewf_value_reader_initialize(
	          &value_reader,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "value_reader",
	 value_reader );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_value_reader_free(
	          &value_reader,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "value_reader",
	 value_reader );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_value_reader_initialize(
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

	value_reader = (libewf_value_reader_t *) 0x12345678UL;

	result = libewf_value_reader_initialize(
	          &value_reader,
	          &error );

	value_reader = NULL;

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
		/* Test libewf_value_reader_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_value_reader_initialize(
		          &value_reader,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( value_reader != NULL )
			{
				libewf_value_reader_free(
				 &value_reader,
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
			 "value_reader",
			 value_reader );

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
		/* Test libewf_value_reader_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_value_reader_initialize(
		          &value_reader,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( value_reader != NULL )
			{
				libewf_value_reader_free(
				 &value_reader,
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
			 "value_reader",
			 value_reader );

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
	if( value_reader != NULL )
	{
		libewf_value_reader_free(
		 &value_reader,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_value_reader_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_value_reader_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_value_reader_free(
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

/* Tests the libewf_value_reader_set_buffer and read functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_value_reader_read_values(
     void )
{
	libcerror_error_t *error                      = NULL;
	libewf_serialized_string_t *serialized_string = NULL;
	libewf_value_reader_t *value_reader           = NULL;
	uint8_t *byte_stream                          = NULL;
	uint8_t *utf8_string                          = NULL;
	const uint8_t *value_data                     = NULL;
	size_t byte_stream_size                       = 0;
	size_t utf8_string_size                       = 0;
	size_t value_data_size                        = 0;
	int64_t signed_value                          = 0;
	uint64_t unsigned_value                       = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libewf_value_reader_initialize(
	          &value_reader,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_serialized_string_initialize(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-8 buffer reading
	 */
	result = libewf_value_reader_set_buffer(
	          value_reader,
	          0,
	          ewf_test_value_reader_utf8_line,
	          29,
	          LIBEWF_VALUE_DATA_TYPE_UTF8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_integer_signed(
	          value_reader,
	          &signed_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "signed_value",
	 signed_value,
	 (int64_t) -42 );

	result = libewf_value_reader_read_integer_unsigned(
	          value_reader,
	          &unsigned_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "unsigned_value",
	 unsigned_value,
	 (uint64_t) 123 );

	result = libewf_value_reader_read_serialized_string(
	          value_reader,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_serialized_string_free(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_serialized_string_initialize(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_serialized_string_base16(
	          value_reader,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Empty value -> returns 0
	 */
	result = libewf_value_reader_read_serialized_string(
	          value_reader,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_value_reader_read_integer_signed(
	          value_reader,
	          &signed_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "signed_value",
	 signed_value,
	 (int64_t) 7 );

	result = libewf_value_reader_read_data(
	          value_reader,
	          &value_data,
	          &value_data_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-16 buffer reading
	 */
	result = libewf_value_reader_set_buffer(
	          value_reader,
	          0,
	          ewf_test_value_reader_utf16_line,
	          52,
	          LIBEWF_VALUE_DATA_TYPE_UTF16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_integer_signed(
	          value_reader,
	          &signed_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "signed_value",
	 signed_value,
	 (int64_t) -42 );

	result = libewf_value_reader_read_integer_unsigned(
	          value_reader,
	          &unsigned_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "unsigned_value",
	 unsigned_value,
	 (uint64_t) 123 );

	result = libewf_serialized_string_free(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_serialized_string_initialize(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_serialized_string(
	          value_reader,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_byte_stream_base16(
	          value_reader,
	          &byte_stream,
	          &byte_stream_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 2 );

	result = libewf_serialized_string_free(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_serialized_string_initialize(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_serialized_string_base16(
	          value_reader,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_read_utf8_string(
	          value_reader,
	          &utf8_string,
	          &utf8_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	/* Test error cases
	 */
	result = libewf_value_reader_set_buffer(
	          NULL,
	          0,
	          ewf_test_value_reader_utf8_line,
	          29,
	          LIBEWF_VALUE_DATA_TYPE_UTF8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_data(
	          NULL,
	          &value_data,
	          &value_data_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_byte_stream_base16(
	          NULL,
	          &byte_stream,
	          &byte_stream_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_integer_signed(
	          NULL,
	          &signed_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_integer_unsigned(
	          NULL,
	          &unsigned_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_serialized_string(
	          NULL,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_serialized_string_base16(
	          NULL,
	          serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_value_reader_read_utf8_string(
	          NULL,
	          &utf8_string,
	          &utf8_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libewf_serialized_string_free(
	          &serialized_string,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_value_reader_free(
	          &value_reader,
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
	if( serialized_string != NULL )
	{
		libewf_serialized_string_free(
		 &serialized_string,
		 NULL );
	}
	if( value_reader != NULL )
	{
		libewf_value_reader_free(
		 &value_reader,
		 NULL );
	}
	return( 0 );
}

/* Tests edge and error cases for value_reader functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_value_reader_edge_cases(
     void )
{
	uint8_t neg_with_tab[ 10 ]   = { '-', 0, '4', 0, '2', 0, '\t', 0, '9', 0 };
	uint8_t pos_with_tab[ 8 ]    = { '1', 0, '2', 0, '\t', 0, '3', 0 };
	uint8_t bad_int[ 6 ]         = { 'a', 0, 'b', 0, 'c', 0 };
	uint8_t bad_utf8_int[ 3 ]    = { 'a', 'b', 'c' };
	uint8_t long_int[ 42 ]       = {
		'1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0, '7', 0, '8', 0, '9', 0, '0', 0,
		'1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0, '7', 0, '8', 0, '9', 0, '0', 0,
		'1', 0 };
	uint8_t bad_hex[ 8 ]         = { 'z', 0, 'z', 0, '0', 0, '0', 0 };
	uint8_t odd_hex[ 6 ]         = { 'a', 0, 'b', 0, 'c', 0 };

	libcerror_error_t *error                = NULL;
	libewf_serialized_string_t *ser_string  = NULL;
	libewf_value_reader_t *value_reader     = NULL;
	const uint8_t *data_ptr                 = NULL;
	uint8_t *byte_stream                    = NULL;
	uint8_t *utf8_string                    = NULL;
	size_t byte_stream_size                 = 0;
	size_t data_size                        = 0;
	size_t utf8_string_size                 = 0;
	int64_t signed_value                    = 0;
	uint64_t unsigned_value                 = 0;
	int result                              = 0;

	result = libewf_value_reader_initialize( &value_reader, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_serialized_string_initialize( &ser_string, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test read_integer_signed with negative value + delimiter + invalid/oversized + UTF-8 bad + NULL args
	 */
	result = libewf_value_reader_set_buffer( value_reader, 0, neg_with_tab, 10, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_signed( value_reader, &signed_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_EQUAL_INT64( "signed_value", signed_value, (int64_t) -42 );

	result = libewf_value_reader_set_buffer( value_reader, 0, bad_int, 6, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_signed( value_reader, &signed_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, long_int, 42, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_signed( value_reader, &signed_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, bad_utf8_int, 3, LIBEWF_VALUE_DATA_TYPE_UTF8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_signed( value_reader, &signed_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_integer_signed( value_reader, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_integer_signed( NULL, &signed_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test read_integer_unsigned with delimiter + invalid/oversized + UTF-8 bad + NULL args
	 */
	result = libewf_value_reader_set_buffer( value_reader, 0, pos_with_tab, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_unsigned( value_reader, &unsigned_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_EQUAL_UINT64( "unsigned_value", unsigned_value, (uint64_t) 12 );

	result = libewf_value_reader_set_buffer( value_reader, 0, bad_int, 6, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_unsigned( value_reader, &unsigned_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, long_int, 42, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_unsigned( value_reader, &unsigned_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, bad_utf8_int, 3, LIBEWF_VALUE_DATA_TYPE_UTF8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_integer_unsigned( value_reader, &unsigned_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_integer_unsigned( value_reader, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_integer_unsigned( NULL, &unsigned_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test read_byte_stream_base16 error cases (NULL, invalid hex, odd hex)
	 */
	result = libewf_value_reader_set_buffer( value_reader, 0, bad_hex, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_byte_stream_base16( NULL, &byte_stream, &byte_stream_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_byte_stream_base16( value_reader, NULL, &byte_stream_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_byte_stream_base16( value_reader, &byte_stream, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_byte_stream_base16( value_reader, &byte_stream, &byte_stream_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, odd_hex, 6, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_byte_stream_base16( value_reader, &byte_stream, &byte_stream_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test read_utf8_string success and error cases
	 */
	result = libewf_value_reader_set_buffer( value_reader, 0, pos_with_tab, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_utf8_string( NULL, &utf8_string, &utf8_string_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_utf8_string( value_reader, NULL, &utf8_string_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_utf8_string( value_reader, &utf8_string, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_utf8_string( value_reader, &utf8_string, &utf8_string_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_EQUAL_SIZE( "utf8_string_size", utf8_string_size, (size_t) 3 );

	/* Test set_buffer, read_data, read_serialized_string* error cases
	 */
	result = libewf_value_reader_set_buffer( NULL, 0, pos_with_tab, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, NULL, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, pos_with_tab, (size_t) SSIZE_MAX + 1, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_data( NULL, &data_ptr, &data_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_data( value_reader, NULL, &data_size, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_data( value_reader, &data_ptr, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_serialized_string( NULL, ser_string, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, pos_with_tab, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_serialized_string( value_reader, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_read_serialized_string_base16( NULL, ser_string, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, pos_with_tab, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_serialized_string_base16( value_reader, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_value_reader_set_buffer( value_reader, 0, bad_hex, 8, LIBEWF_VALUE_DATA_TYPE_UTF16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_value_reader_read_serialized_string_base16( value_reader, ser_string, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libewf_serialized_string_free( &ser_string, NULL );
	libewf_value_reader_free( &value_reader, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( ser_string != NULL )
	{
		libewf_serialized_string_free( &ser_string, NULL );
	}
	if( value_reader != NULL )
	{
		libewf_value_reader_free( &value_reader, NULL );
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
	 "libewf_value_reader_initialize",
	 ewf_test_value_reader_initialize );

	EWF_TEST_RUN(
	 "libewf_value_reader_free",
	 ewf_test_value_reader_free );

	EWF_TEST_RUN(
	 "libewf_value_reader_read_values",
	 ewf_test_value_reader_read_values );

	EWF_TEST_RUN(
	 "libewf_value_reader_edge_cases",
	 ewf_test_value_reader_edge_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

