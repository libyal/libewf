/*
 * Library section functions test program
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

#include "ewf_test_functions.h"
#include "ewf_test_libbfio.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_checksum.h"
#include "../libewf/libewf_definitions.h"
#include "../libewf/libewf_io_handle.h"
#include "../libewf/libewf_media_values.h"
#include "../libewf/libewf_section.h"
#include "../libewf/libewf_section_descriptor.h"

#include "../libewf/ewf_data.h"
#include "../libewf/ewf_section.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Pre-compressed zlib stream for "1\nmain\nc\tn\ta\te\tt\tav\tov\tm\tu\tp\n\n"
 */
uint8_t ewf_test_section_compressed_string_data1[ 38 ] = {
	0x78, 0x9c, 0x33, 0xe4, 0xca, 0x4d, 0xcc, 0xcc, 0xe3, 0x4a, 0xe6, 0xcc, 0xe3, 0x4c, 0xe4, 0x4c,
	0xe5, 0x2c, 0xe1, 0x4c, 0x2c, 0xe3, 0xcc, 0x2f, 0xe3, 0xcc, 0xe5, 0x2c, 0xe5, 0x2c, 0xe0, 0xe2,
	0x02, 0x00, 0x77, 0xee, 0x07, 0x69 };

/* Tests the libewf_section_test_zero function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_test_zero(
     void )
{
	uint8_t non_zero_buffer[ 16 ];
	uint8_t zero_buffer[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     zero_buffer,
	     0,
	     16 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     non_zero_buffer,
	     0,
	     16 ) == NULL )
	{
		return( 0 );
	}

	non_zero_buffer[ 7 ] = 0x42;

	/* Test regular cases
	 */
	result = libewf_section_test_zero(
	          zero_buffer,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_test_zero(
	          non_zero_buffer,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_section_test_zero(
	          NULL,
	          16,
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

	result = libewf_section_test_zero(
	          zero_buffer,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libewf_section_read_data and libewf_section_write_data functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_read_write_data(
     void )
{
	uint8_t input_data[ 32 ];
	uint8_t pool_buffer[ 64 ];

	libbfio_pool_t *file_io_pool                    = NULL;
	libcerror_error_t *error                        = NULL;
	libewf_io_handle_t *io_handle                   = NULL;
	libewf_section_descriptor_t *section_descriptor = NULL;
	uint8_t *section_data                           = NULL;
	size_t section_data_size                        = 0;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	if( memory_set(
	     input_data,
	     0x5a,
	     32 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     pool_buffer,
	     0,
	     64 ) == NULL )
	{
		return( 0 );
	}

	result = libewf_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          pool_buffer,
	          64,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test write with integrity hash
	 */
	section_descriptor->data_size  = 32;
	section_descriptor->data_flags = LIBEWF_SECTION_DATA_FLAGS_HAS_INTEGRITY_HASH;

	write_count = libewf_section_write_data(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               input_data,
	               32,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 32 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Seek back to start and read with integrity hash verification
	 */
	result = (int) libbfio_pool_seek_offset(
	                file_io_pool,
	                0,
	                0,
	                SEEK_SET,
	                &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "section_data_size",
	 section_data_size,
	 (size_t) 32 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section_data",
	 section_data );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          section_data,
	          input_data,
	          32 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 section_data );

	section_data = NULL;

	/* Test integrity hash mismatch
	 */
	section_descriptor->data_integrity_hash[ 0 ] ^= 0xff;

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test encrypted flag on write and read
	 */
	section_descriptor->data_flags = LIBEWF_SECTION_DATA_FLAGS_IS_ENCRYPTED;

	write_count = libewf_section_write_data(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               input_data,
	               32,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases for libewf_section_read_data
	 */
	section_descriptor->data_flags = 0;

	read_count = libewf_section_read_data(
	              NULL,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	section_descriptor->data_size = 0;

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	section_descriptor->data_size = 32;

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              NULL,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              NULL,
	              &section_data_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	section_data = (uint8_t *) 0x12345678UL;

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              &section_data_size,
	              &error );

	section_data = NULL;

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_read_data(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              &section_data,
	              NULL,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases for libewf_section_write_data
	 */
	write_count = libewf_section_write_data(
	               NULL,
	               io_handle,
	               file_io_pool,
	               0,
	               input_data,
	               32,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_write_data(
	               section_descriptor,
	               NULL,
	               file_io_pool,
	               0,
	               input_data,
	               32,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_write_data(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               input_data,
	               (size_t) SSIZE_MAX + 1,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_descriptor_free(
	          &section_descriptor,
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
	if( section_data != NULL )
	{
		memory_free(
		 section_data );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libewf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libewf_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_compressed_string_read and write functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_compressed_string(
     void )
{
	uint8_t pool_buffer[ 512 ];
	uint8_t test_string[ 64 ];

	libbfio_pool_t *file_io_pool                    = NULL;
	libcerror_error_t *error                        = NULL;
	libewf_io_handle_t *io_handle                   = NULL;
	libewf_section_descriptor_t *section_descriptor = NULL;
	uint8_t *uncompressed_string                    = NULL;
	size_t uncompressed_string_size                 = 0;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int result                                      = 0;

	/* Initialize test
	 */
	if( memory_set(
	     pool_buffer,
	     0,
	     512 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     test_string,
	     'A',
	     64 ) == NULL )
	{
		return( 0 );
	}

	result = libewf_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          pool_buffer,
	          512,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WRITE_SUPPORT )
	/* Test v1 write and read compressed string
	 */
	write_count = libewf_section_write_compressed_string(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               1,
	               0,
	               (uint8_t *) "header",
	               6,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               test_string,
	               64,
	               0,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 (off64_t) sizeof( ewf_section_descriptor_v1_t ),
	 SEEK_SET,
	 &error );

	read_count = libewf_section_compressed_string_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              &uncompressed_string,
	              &uncompressed_string_size,
	              &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_string_size",
	 uncompressed_string_size,
	 (size_t) 64 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "uncompressed_string",
	 uncompressed_string );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_string,
	          test_string,
	          64 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 uncompressed_string );

	uncompressed_string = NULL;

	/* Test v2 write compressed string with fill_size
	 */
	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	write_count = libewf_section_write_compressed_string(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               2,
	               LIBEWF_SECTION_TYPE_CASE_DATA,
	               NULL,
	               0,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               test_string,
	               64,
	               128,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#else
	/* Test write compressed string returns error without write support
	 */
	write_count = libewf_section_write_compressed_string(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               1,
	               0,
	               (uint8_t *) "header",
	               6,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               test_string,
	               64,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WRITE_SUPPORT ) */

	/* Test read compressed string using pre-compressed data
	 */
	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	write_count = libbfio_pool_write_buffer(
	               file_io_pool,
	               0,
	               ewf_test_section_compressed_string_data1,
	               38,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 38 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	section_descriptor->data_size  = 38;
	section_descriptor->data_flags = 0;

	read_count = libewf_section_compressed_string_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              &uncompressed_string,
	              &uncompressed_string_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 38 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_string_size",
	 uncompressed_string_size,
	 (size_t) 30 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "uncompressed_string",
	 uncompressed_string );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_string,
	          "1\nmain\nc\tn\ta\te\tt\tav\tov\tm\tu\tp\n\n",
	          30 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 uncompressed_string );

	uncompressed_string = NULL;

	/* Test error cases for write_compressed_string
	 */
	write_count = libewf_section_write_compressed_string(
	               NULL,
	               io_handle,
	               file_io_pool,
	               0,
	               1,
	               0,
	               (uint8_t *) "header",
	               6,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               test_string,
	               64,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_write_compressed_string(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               99,
	               0,
	               (uint8_t *) "header",
	               6,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               test_string,
	               64,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_write_compressed_string(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               1,
	               0,
	               (uint8_t *) "header",
	               6,
	               0,
	               LIBEWF_COMPRESSION_METHOD_DEFLATE,
	               LIBEWF_COMPRESSION_LEVEL_DEFAULT,
	               NULL,
	               64,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases for compressed_string_read
	 */
	read_count = libewf_section_compressed_string_read(
	              NULL,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              &uncompressed_string,
	              &uncompressed_string_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_compressed_string_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              NULL,
	              &uncompressed_string_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	uncompressed_string = (uint8_t *) 0x12345678UL;

	read_count = libewf_section_compressed_string_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              &uncompressed_string,
	              &uncompressed_string_size,
	              &error );

	uncompressed_string = NULL;

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_compressed_string_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              LIBEWF_COMPRESSION_METHOD_DEFLATE,
	              &uncompressed_string,
	              NULL,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_io_handle_free(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_descriptor_free(
	          &section_descriptor,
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
	if( uncompressed_string != NULL )
	{
		memory_free(
		 uncompressed_string );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libewf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( section_descriptor != NULL )
	{
		libewf_section_descriptor_free(
		 &section_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_data_write and libewf_section_data_read functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_data_read_write(
     void )
{
	uint8_t pool_buffer[ 2048 ];

	ewf_data_t *cached_data_section                 = NULL;
	libbfio_pool_t *file_io_pool                    = NULL;
	libcerror_error_t *error                        = NULL;
	libewf_io_handle_t *io_handle                   = NULL;
	libewf_media_values_t *media_values             = NULL;
	libewf_section_descriptor_t *section_descriptor = NULL;
	ssize_t read_count                              = 0;
	ssize_t write_count                             = 0;
	int result                                      = 0;
	int set_identifier_change                       = 0;

	/* Initialize test
	 */
	if( memory_set(
	     pool_buffer,
	     0,
	     2048 ) == NULL )
	{
		return( 0 );
	}

	result = libewf_section_descriptor_initialize(
	          &section_descriptor,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_io_handle_initialize(
	          &io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_media_values_initialize(
	          &media_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	media_values->media_type        = LIBEWF_MEDIA_TYPE_FIXED;
	media_values->media_flags       = LIBEWF_MEDIA_FLAG_PHYSICAL;
	media_values->number_of_chunks  = 16;
	media_values->sectors_per_chunk = 64;
	media_values->bytes_per_sector  = 512;
	media_values->number_of_sectors = 1024;
	media_values->error_granularity = 64;
	io_handle->compression_level    = LIBEWF_COMPRESSION_LEVEL_FAST;

	if( memory_set(
	     media_values->set_identifier,
	     0x11,
	     16 ) == NULL )
	{
		goto on_error;
	}

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          pool_buffer,
	          2048,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test write data section
	 */
	write_count = libewf_section_data_write(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               0,
	               media_values,
	               &cached_data_section,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) ( sizeof( ewf_section_descriptor_v1_t ) + sizeof( ewf_data_t ) ) );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "cached_data_section",
	 cached_data_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read data section matching media_values
	 */
	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 (off64_t) sizeof( ewf_section_descriptor_v1_t ),
	 SEEK_SET,
	 &error );

	set_identifier_change = 0;

	read_count = libewf_section_data_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              media_values,
	              &set_identifier_change,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ewf_data_t ) );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "set_identifier_change",
	 set_identifier_change,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read data section with different set_identifier (triggers set_identifier_change)
	 */
	media_values->set_identifier[ 0 ] = 0x22;

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 (off64_t) sizeof( ewf_section_descriptor_v1_t ),
	 SEEK_SET,
	 &error );

	set_identifier_change = 0;

	read_count = libewf_section_data_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              media_values,
	              &set_identifier_change,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ewf_data_t ) );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "set_identifier_change",
	 set_identifier_change,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Restore set_identifier and test mismatch checks
	 */
	media_values->set_identifier[ 0 ] = 0x11;
	media_values->media_type          = LIBEWF_MEDIA_TYPE_OPTICAL;

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 (off64_t) sizeof( ewf_section_descriptor_v1_t ),
	 SEEK_SET,
	 &error );

	read_count = libewf_section_data_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              media_values,
	              &set_identifier_change,
	              &error );

	media_values->media_type = LIBEWF_MEDIA_TYPE_FIXED;

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test sectors_write (v1 and v2)
	 */
	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	write_count = libewf_section_sectors_write(
	               section_descriptor,
	               file_io_pool,
	               0,
	               1,
	               0,
	               4096,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( ewf_section_descriptor_v1_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libbfio_pool_seek_offset(
	 file_io_pool,
	 0,
	 0,
	 SEEK_SET,
	 &error );

	write_count = libewf_section_sectors_write(
	               section_descriptor,
	               file_io_pool,
	               0,
	               2,
	               0,
	               4096,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( ewf_section_descriptor_v2_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for data_read, data_write, sectors_write
	 */
	read_count = libewf_section_data_read(
	              NULL,
	              io_handle,
	              file_io_pool,
	              0,
	              media_values,
	              &set_identifier_change,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_data_read(
	              section_descriptor,
	              NULL,
	              file_io_pool,
	              0,
	              media_values,
	              &set_identifier_change,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_data_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              NULL,
	              &set_identifier_change,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_data_read(
	              section_descriptor,
	              io_handle,
	              file_io_pool,
	              0,
	              media_values,
	              NULL,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_data_write(
	               NULL,
	               io_handle,
	               file_io_pool,
	               0,
	               0,
	               media_values,
	               &cached_data_section,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_data_write(
	               section_descriptor,
	               NULL,
	               file_io_pool,
	               0,
	               0,
	               media_values,
	               &cached_data_section,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_data_write(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               0,
	               NULL,
	               &cached_data_section,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_data_write(
	               section_descriptor,
	               io_handle,
	               file_io_pool,
	               0,
	               0,
	               media_values,
	               NULL,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_sectors_write(
	               NULL,
	               file_io_pool,
	               0,
	               1,
	               0,
	               4096,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libewf_section_sectors_write(
	               section_descriptor,
	               file_io_pool,
	               0,
	               99,
	               0,
	               4096,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	memory_free(
	 cached_data_section );

	cached_data_section = NULL;

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_media_values_free(
	          &media_values,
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

	result = libewf_section_descriptor_free(
	          &section_descriptor,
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
	if( cached_data_section != NULL )
	{
		memory_free(
		 cached_data_section );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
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
	if( section_descriptor != NULL )
	{
		libewf_section_descriptor_free(
		 &section_descriptor,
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
	 "libewf_section_test_zero",
	 ewf_test_section_test_zero );

	EWF_TEST_RUN(
	 "libewf_section_read_write_data",
	 ewf_test_section_read_write_data );

	EWF_TEST_RUN(
	 "libewf_section_compressed_string",
	 ewf_test_section_compressed_string );

	EWF_TEST_RUN(
	 "libewf_section_data_read_write",
	 ewf_test_section_data_read_write );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
