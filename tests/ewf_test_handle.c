/*
 * Library handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "ewf_test_functions.h"
#include "ewf_test_getopt.h"
#include "ewf_test_libbfio.h"
#include "ewf_test_libcdata.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"

#include "../libewf/libewf_handle.h"
#include "../libewf/libewf_lef_file_entry.h"
#include "../libewf/libewf_single_files.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make ewf_test_handle generate verbose output
#define EWF_TEST_HANDLE_VERBOSE
 */

#define EWF_TEST_HANDLE_READ_BUFFER_SIZE	4096

#if !defined( LIBEWF_HAVE_BFIO )

LIBEWF_EXTERN \
int libewf_handle_open_file_io_pool(
     libewf_handle_t *handle,
     libbfio_pool_t *file_io_pool,
     int access_flags,
     libewf_error_t **error );

#endif /* !defined( LIBEWF_HAVE_BFIO ) */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_open_source(
     libewf_handle_t **handle,
     libbfio_pool_t *file_io_pool,
     libcerror_error_t **error )
{
	static char *function = "ewf_test_handle_open_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( file_io_pool == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO pool.",
		 function );

		return( -1 );
	}
	if( libewf_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
	result = libewf_handle_open_file_io_pool(
	          *handle,
	          file_io_pool,
	          LIBEWF_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libewf_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_close_source(
     libewf_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "ewf_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libewf_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libewf_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libewf_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libewf_handle_t *handle         = NULL;
	int result                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 12;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_handle_initialize(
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

	handle = (libewf_handle_t *) 0x12345678UL;

	result = libewf_handle_initialize(
	          &handle,
	          &error );

	handle = NULL;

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
		/* Test libewf_handle_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_handle_initialize(
		          &handle,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libewf_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libewf_handle_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_handle_initialize(
		          &handle,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libewf_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_free(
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

/* Tests the libewf_handle_clone function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_clone(
     void )
{
	libcerror_error_t *error            = NULL;
	libewf_handle_t *destination_handle = NULL;
	libewf_handle_t *source_handle      = NULL;
	int result                          = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 1;
	int test_number                     = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests     = 1;
#endif
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Initialize test
	 */
	result = libewf_handle_initialize(
	          &source_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_handle",
	 source_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_handle_clone(
	          &destination_handle,
	          source_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_handle",
	 destination_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &destination_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_handle",
	 destination_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_clone(
	          &destination_handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_handle",
	 destination_handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_handle_clone(
	          NULL,
	          source_handle,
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

	destination_handle = (libewf_handle_t *) 0x12345678UL;

	result = libewf_handle_clone(
	          &destination_handle,
	          source_handle,
	          &error );

	destination_handle = NULL;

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
		/* Test libewf_handle_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_handle_clone(
		          &destination_handle,
		          source_handle,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( destination_handle != NULL )
			{
				libewf_handle_free(
				 &destination_handle,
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
			 "destination_handle",
			 destination_handle );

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
		/* Test libewf_handle_clone with memcpy failing
		 */
		ewf_test_memcpy_attempts_before_fail = test_number;

		result = libewf_handle_clone(
		          &destination_handle,
		          source_handle,
		          &error );

		if( ewf_test_memcpy_attempts_before_fail != -1 )
		{
			ewf_test_memcpy_attempts_before_fail = -1;

			if( destination_handle != NULL )
			{
				libewf_handle_free(
				 &destination_handle,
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
			 "destination_handle",
			 destination_handle );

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
	result = libewf_handle_free(
	          &source_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_handle",
	 source_handle );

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
	if( destination_handle != NULL )
	{
		libewf_handle_free(
		 &destination_handle,
		 NULL );
	}
	if( source_handle != NULL )
	{
		libewf_handle_free(
		 &source_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_open function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error    = NULL;
	libewf_handle_t *handle     = NULL;
	char **filenames            = NULL;
	size_t narrow_source_length = 0;
	int number_of_filenames     = 0;
	int result                  = 0;

	/* Initialize test
	 */
	result = ewf_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	narrow_source_length = narrow_string_length(
	                        narrow_source );

	result = libewf_glob(
	          narrow_source,
	          narrow_source_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libewf_handle_open(
	          handle,
	          (char * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_glob_free(
	          filenames,
	          number_of_filenames,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( filenames != NULL )
	{
		libewf_glob_free(
		 filenames,
		 number_of_filenames,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libewf_handle_open_wide functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libewf_handle_t *handle   = NULL;
	wchar_t **filenames       = NULL;
	size_t wide_source_length = 0;
	int number_of_filenames   = 0;
	int result                = 0;

	/* Initialize test
	 */
	result = ewf_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	wide_source_length = wide_string_length(
	                      wide_source );

	result = libewf_glob_wide(
	          wide_source,
	          wide_source_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libewf_handle_open_wide(
	          handle,
	          (wchar_t * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_glob_wide_free(
	          filenames,
	          number_of_filenames,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( filenames != NULL )
	{
		libewf_glob_wide_free(
		 filenames,
		 number_of_filenames,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libewf_handle_open_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_open_file_io_pool(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libewf_handle_t *handle          = NULL;
	system_character_t **filenames   = NULL;
	size_t string_length             = 0;
	int filename_index               = 0;
	int number_of_filenames          = 0;
	int result                       = 0;

	/* Initialize test
	 */
	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_glob_wide(
	          source,
	          string_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );
#else
	result = libewf_glob(
	          source,
	          string_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          number_of_filenames,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( filename_index = 0;
	     filename_index < number_of_filenames;
	     filename_index++ )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 filenames[ filename_index ] );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          filenames[ filename_index ],
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          filenames[ filename_index ],
		          string_length,
		          &error );
#endif
		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_set_handle(
		          file_io_pool,
		          filename_index,
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		file_io_handle = NULL;
	}
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libewf_handle_open_file_io_pool(
	          handle,
	          file_io_pool,
	          LIBEWF_OPEN_READ,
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
	result = libewf_handle_open_file_io_pool(
	          NULL,
	          file_io_pool,
	          LIBEWF_OPEN_READ,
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

	result = libewf_handle_open_file_io_pool(
	          handle,
	          NULL,
	          LIBEWF_OPEN_READ,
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

	result = libewf_handle_open_file_io_pool(
	          handle,
	          file_io_pool,
	          -1,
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

	/* Test open when already opened
	 */
	result = libewf_handle_open_file_io_pool(
	          handle,
	          file_io_pool,
	          LIBEWF_OPEN_READ,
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
	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_glob_wide_free(
	          filenames,
	          number_of_filenames,
	          &error );
#else
	result = libewf_glob_free(
	          filenames,
	          number_of_filenames,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( filenames != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		libewf_glob_wide_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#else
		libewf_glob_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#endif
	}
	return( 0 );
}

/* Tests the libewf_handle_close function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_close(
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

/* Tests the libewf_handle_open and libewf_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error       = NULL;
	libewf_handle_t *handle        = NULL;
	system_character_t **filenames = NULL;
	size_t source_length           = 0;
	int number_of_filenames        = 0;
	int result                     = 0;

	/* Initialize test
	 */
	source_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_glob_wide(
	          source,
	          source_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );
#else
	result = libewf_glob(
	          source,
	          source_length,
	          LIBEWF_FORMAT_UNKNOWN,
	          &filenames,
	          &number_of_filenames,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_handle_open_wide(
	          handle,
	          (wchar_t * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
#else
	result = libewf_handle_open(
	          handle,
	          (char * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_handle_open_wide(
	          handle,
	          (wchar_t * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
#else
	result = libewf_handle_open(
	          handle,
	          (char * const *) filenames,
	          number_of_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libewf_glob_wide_free(
	          filenames,
	          number_of_filenames,
	          &error );
#else
	result = libewf_glob_free(
	          filenames,
	          number_of_filenames,
	          &error );
#endif
	filenames = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( filenames != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		libewf_glob_wide_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#else
		libewf_glob_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#endif
	}
	return( 0 );
}

/* Tests the libewf_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_signal_abort(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_signal_abort(
	          handle,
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
	result = libewf_handle_signal_abort(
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

/* Tests the libewf_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_read_buffer(
     libewf_handle_t *handle )
{
	uint8_t buffer[ EWF_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t offset                = 0;
	off64_t read_offset           = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libewf_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = EWF_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < EWF_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libewf_handle_read_buffer(
	              handle,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Set offset to media_size - 8
		 */
		offset = libewf_handle_seek_offset(
		          handle,
		          -8,
		          SEEK_END,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) media_size - 8 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on media_size boundary
		 */
		read_count = libewf_handle_read_buffer(
		              handle,
		              buffer,
		              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libewf_handle_read_buffer(
		              handle,
		              buffer,
		              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_media_size = media_size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % EWF_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( EWF_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libewf_handle_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libewf_handle_read_buffer(
		              handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libewf_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_media_size -= read_count;

		if( remaining_media_size == 0 )
		{
			offset = libewf_handle_seek_offset(
			          handle,
			          0,
			          SEEK_SET,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_media_size = media_size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libewf_handle_read_buffer(
	              NULL,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libewf_handle_read_buffer(
	              handle,
	              NULL,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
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

	read_count = libewf_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_EWF_TEST_RWLOCK_HOOK )

	/* Test libewf_handle_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	ewf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libewf_handle_read_buffer(
	              handle,
	              buffer,
	              EWF_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( ewf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libewf_handle_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	ewf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libewf_handle_read_buffer(
	              handle,
	              buffer,
	              EWF_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( ewf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_EWF_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_read_buffer_at_offset(
     libewf_handle_t *handle )
{
	uint8_t buffer[ EWF_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t offset                = 0;
	off64_t read_offset           = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libewf_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = EWF_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < EWF_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Read buffer on media_size boundary
		 */
		read_count = libewf_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size - 8,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libewf_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size + 8,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( media_size > 0 )
		{
			read_offset = (off64_t) random_number % media_size;
		}
		read_size = (size_t) random_number % EWF_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( EWF_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libewf_handle_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libewf_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_media_size = media_size - read_offset;

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libewf_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libewf_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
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

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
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

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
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

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              -1,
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

#if defined( HAVE_EWF_TEST_RWLOCK_HOOK )

	/* Test libewf_handle_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	ewf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( ewf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libewf_handle_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	ewf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              EWF_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( ewf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_EWF_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_get_data_chunk function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_data_chunk(
     libewf_handle_t *handle )
{
	libcerror_error_t *error        = NULL;
	libewf_data_chunk_t *data_chunk = NULL;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_data_chunk(
	          handle,
	          &data_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "data_chunk",
	 data_chunk );

	result = libewf_data_chunk_free(
	          &data_chunk,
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
	result = libewf_handle_get_data_chunk(
	          NULL,
	          &data_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "data_chunk",
	 data_chunk );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_data_chunk(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "data_chunk",
	 data_chunk );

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
	if( data_chunk != NULL )
	{
		libewf_data_chunk_free(
		 &data_chunk,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_seek_offset(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libewf_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libewf_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libewf_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libewf_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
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

	offset = libewf_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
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

	offset = libewf_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libewf_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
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

#if defined( HAVE_EWF_TEST_RWLOCK_HOOK )

	/* Test libewf_handle_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	ewf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( ewf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libewf_handle_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	ewf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libewf_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	if( ewf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		ewf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_EWF_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_offset(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_offset(
	          handle,
	          &offset,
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
	result = libewf_handle_get_offset(
	          NULL,
	          &offset,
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

	result = libewf_handle_get_offset(
	          handle,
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

/* Tests the libewf_handle_get_segment_filename_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_segment_filename_size(
     libewf_handle_t *handle )
{
	libcerror_error_t *error         = NULL;
	size_t segment_filename_size     = 0;
	int result                       = 0;
	int segment_filename_size_is_set = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_segment_filename_size(
	          handle,
	          &segment_filename_size,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libewf_handle_get_segment_filename_size(
	          NULL,
	          &segment_filename_size,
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

	if( segment_filename_size_is_set != 0 )
	{
		result = libewf_handle_get_segment_filename_size(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libewf_handle_get_segment_filename_size_wide function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_segment_filename_size_wide(
     libewf_handle_t *handle )
{
	libcerror_error_t *error              = NULL;
	size_t segment_filename_size_wide     = 0;
	int result                            = 0;
	int segment_filename_size_wide_is_set = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_segment_filename_size_wide(
	          handle,
	          &segment_filename_size_wide,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_filename_size_wide_is_set = result;

	/* Test error cases
	 */
	result = libewf_handle_get_segment_filename_size_wide(
	          NULL,
	          &segment_filename_size_wide,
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

	if( segment_filename_size_wide_is_set != 0 )
	{
		result = libewf_handle_get_segment_filename_size_wide(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libewf_handle_get_maximum_segment_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_maximum_segment_size(
     libewf_handle_t *handle )
{
	libcerror_error_t *error      = NULL;
	size64_t maximum_segment_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_maximum_segment_size(
	          handle,
	          &maximum_segment_size,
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
	result = libewf_handle_get_maximum_segment_size(
	          NULL,
	          &maximum_segment_size,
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

	result = libewf_handle_get_maximum_segment_size(
	          handle,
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

/* Tests the libewf_handle_get_filename_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_filename_size(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size_t filename_size     = 0;
	int filename_size_is_set = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_filename_size(
	          handle,
	          &filename_size,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	filename_size_is_set = result;

	/* Test error cases
	 */
	result = libewf_handle_get_filename_size(
	          NULL,
	          &filename_size,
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

	if( filename_size_is_set != 0 )
	{
		result = libewf_handle_get_filename_size(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libewf_handle_get_filename_size_wide function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_filename_size_wide(
     libewf_handle_t *handle )
{
	libcerror_error_t *error      = NULL;
	size_t filename_size_wide     = 0;
	int filename_size_wide_is_set = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_filename_size_wide(
	          handle,
	          &filename_size_wide,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	filename_size_wide_is_set = result;

	/* Test error cases
	 */
	result = libewf_handle_get_filename_size_wide(
	          NULL,
	          &filename_size_wide,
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

	if( filename_size_wide_is_set != 0 )
	{
		result = libewf_handle_get_filename_size_wide(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libewf_handle_get_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_file_io_handle(
     libewf_handle_t *handle )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int file_io_handle_is_set        = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_file_io_handle(
	          handle,
	          &file_io_handle,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_io_handle_is_set = result;

	/* Test error cases
	 */
	result = libewf_handle_get_file_io_handle(
	          NULL,
	          &file_io_handle,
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

	if( file_io_handle_is_set != 0 )
	{
		result = libewf_handle_get_file_io_handle(
		          handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_get_root_file_entry function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_root_file_entry(
     libewf_handle_t *handle )
{
	libcerror_error_t *error             = NULL;
	libewf_file_entry_t *root_file_entry = NULL;
	int result                           = 0;
	int root_file_entry_is_set           = 0;

	/* Test regular cases
	 */
#if defined( TODO )
/* TODO fix test
 */
	result = libewf_handle_get_root_file_entry(
	          handle,
	          &root_file_entry,
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	root_file_entry_is_set = result;

	if( root_file_entry_is_set != 0 )
	{
		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "root_file_entry",
		 root_file_entry );

		result = libewf_file_entry_free(
		          &root_file_entry,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( TODO ) */

	/* Test error cases
	 */
	result = libewf_handle_get_root_file_entry(
	          NULL,
	          &root_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "root_file_entry",
	 root_file_entry );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( root_file_entry_is_set != 0 )
	{
		result = libewf_handle_get_root_file_entry(
		          handle,
		          NULL,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "root_file_entry",
		 root_file_entry );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( root_file_entry != NULL )
	{
		libewf_file_entry_free(
		 &root_file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_get_sectors_per_chunk function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_sectors_per_chunk(
     libewf_handle_t *handle )
{
	libcerror_error_t *error   = NULL;
	uint32_t sectors_per_chunk = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_sectors_per_chunk(
	          handle,
	          &sectors_per_chunk,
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
	result = libewf_handle_get_sectors_per_chunk(
	          NULL,
	          &sectors_per_chunk,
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

	result = libewf_handle_get_sectors_per_chunk(
	          handle,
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

/* Tests the libewf_handle_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_bytes_per_sector(
     libewf_handle_t *handle )
{
	libcerror_error_t *error  = NULL;
	uint32_t bytes_per_sector = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_bytes_per_sector(
	          handle,
	          &bytes_per_sector,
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
	result = libewf_handle_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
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

	result = libewf_handle_get_bytes_per_sector(
	          handle,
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

/* Tests the libewf_handle_get_number_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_sectors(
     libewf_handle_t *handle )
{
	libcerror_error_t *error   = NULL;
	uint64_t number_of_sectors = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_sectors(
	          handle,
	          &number_of_sectors,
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
	result = libewf_handle_get_number_of_sectors(
	          NULL,
	          &number_of_sectors,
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

	result = libewf_handle_get_number_of_sectors(
	          handle,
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

/* Tests the libewf_handle_get_chunk_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_chunk_size(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size32_t chunk_size      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_chunk_size(
	          handle,
	          &chunk_size,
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
	result = libewf_handle_get_chunk_size(
	          NULL,
	          &chunk_size,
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

	result = libewf_handle_get_chunk_size(
	          handle,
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

/* Tests the libewf_handle_get_error_granularity function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_error_granularity(
     libewf_handle_t *handle )
{
	libcerror_error_t *error   = NULL;
	uint32_t error_granularity = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_error_granularity(
	          handle,
	          &error_granularity,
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
	result = libewf_handle_get_error_granularity(
	          NULL,
	          &error_granularity,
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

	result = libewf_handle_get_error_granularity(
	          handle,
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

/* Tests the libewf_handle_get_compression_method function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_compression_method(
     libewf_handle_t *handle )
{
	libcerror_error_t *error    = NULL;
	uint16_t compression_method = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_compression_method(
	          handle,
	          &compression_method,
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
	result = libewf_handle_get_compression_method(
	          NULL,
	          &compression_method,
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

	result = libewf_handle_get_compression_method(
	          handle,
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

/* Tests the libewf_handle_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_media_size(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_media_size(
	          handle,
	          &media_size,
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
	result = libewf_handle_get_media_size(
	          NULL,
	          &media_size,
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

	result = libewf_handle_get_media_size(
	          handle,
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

/* Tests the libewf_handle_get_media_type function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_media_type(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	uint8_t media_type       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_media_type(
	          handle,
	          &media_type,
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
	result = libewf_handle_get_media_type(
	          NULL,
	          &media_type,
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

	result = libewf_handle_get_media_type(
	          handle,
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

/* Tests the libewf_handle_get_media_flags function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_media_flags(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	uint8_t media_flags      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_media_flags(
	          handle,
	          &media_flags,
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
	result = libewf_handle_get_media_flags(
	          NULL,
	          &media_flags,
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

	result = libewf_handle_get_media_flags(
	          handle,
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

/* Tests the libewf_handle_get_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_format(
     libewf_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	uint8_t format           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_format(
	          handle,
	          &format,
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
	result = libewf_handle_get_format(
	          NULL,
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

	result = libewf_handle_get_format(
	          handle,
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

/* Tests the libewf_handle_get_number_of_acquiry_errors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_acquiry_errors(
     libewf_handle_t *handle )
{
	libcerror_error_t *error          = NULL;
	uint32_t number_of_acquiry_errors = 0;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
	          &number_of_acquiry_errors,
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
	result = libewf_handle_get_number_of_acquiry_errors(
	          NULL,
	          &number_of_acquiry_errors,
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

	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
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

/* Tests the libewf_handle_get_number_of_checksum_errors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_checksum_errors(
     libewf_handle_t *handle )
{
	libcerror_error_t *error           = NULL;
	uint32_t number_of_checksum_errors = 0;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_checksum_errors(
	          handle,
	          &number_of_checksum_errors,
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
	result = libewf_handle_get_number_of_checksum_errors(
	          NULL,
	          &number_of_checksum_errors,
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

	result = libewf_handle_get_number_of_checksum_errors(
	          handle,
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

/* Tests the libewf_handle_get_number_of_sessions function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_sessions(
     libewf_handle_t *handle )
{
	libcerror_error_t *error    = NULL;
	uint32_t number_of_sessions = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_sessions(
	          handle,
	          &number_of_sessions,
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
	result = libewf_handle_get_number_of_sessions(
	          NULL,
	          &number_of_sessions,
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

	result = libewf_handle_get_number_of_sessions(
	          handle,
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

/* Tests the libewf_handle_get_number_of_tracks function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_tracks(
     libewf_handle_t *handle )
{
	libcerror_error_t *error  = NULL;
	uint32_t number_of_tracks = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_tracks(
	          handle,
	          &number_of_tracks,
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
	result = libewf_handle_get_number_of_tracks(
	          NULL,
	          &number_of_tracks,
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

	result = libewf_handle_get_number_of_tracks(
	          handle,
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

/* Tests the libewf_handle_get_header_values_date_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_header_values_date_format(
     libewf_handle_t *handle )
{
	libcerror_error_t *error      = NULL;
	int header_values_date_format = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_header_values_date_format(
	          handle,
	          &header_values_date_format,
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
	result = libewf_handle_get_header_values_date_format(
	          NULL,
	          &header_values_date_format,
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

	result = libewf_handle_get_header_values_date_format(
	          handle,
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

/* Tests the libewf_handle_get_number_of_header_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_header_values(
     libewf_handle_t *handle )
{
	libcerror_error_t *error         = NULL;
	uint32_t number_of_header_values = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_header_values(
	          handle,
	          &number_of_header_values,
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
	result = libewf_handle_get_number_of_header_values(
	          NULL,
	          &number_of_header_values,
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

	result = libewf_handle_get_number_of_header_values(
	          handle,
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

/* Tests the libewf_handle_get_number_of_hash_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_get_number_of_hash_values(
     libewf_handle_t *handle )
{
	libcerror_error_t *error       = NULL;
	uint32_t number_of_hash_values = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libewf_handle_get_number_of_hash_values(
	          handle,
	          &number_of_hash_values,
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
	result = libewf_handle_get_number_of_hash_values(
	          NULL,
	          &number_of_hash_values,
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

	result = libewf_handle_get_number_of_hash_values(
	          handle,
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

#if defined( HAVE_WRITE_SUPPORT )

/* Creates a temporary EWF image for self-contained unit tests
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_create_test_image(
     const char *basename,
     uint8_t format,
     int8_t compression_level,
     uint8_t compression_flags,
     libcerror_error_t **error )
{
	uint8_t guid_data[ 16 ];
	uint8_t md5_hash[ 16 ];
	uint8_t sha1_hash[ 20 ];
	uint8_t write_buffer[ 65536 ];
	uint16_t utf16_case_number[ 8 ]  = { 'C', 'A', 'S', 'E', '0', '0', '1', 0 };
	uint16_t utf16_hash_value[ 33 ]  = {
		'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f',
		'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', 0 };

	char *filenames[ 1 ];
	libewf_handle_t *handle = NULL;
	size_t buffer_index     = 0;
	ssize_t write_count     = 0;
	int result              = 0;

	filenames[ 0 ] = (char *) basename;

	for( buffer_index = 0;
	     buffer_index < 65536;
	     buffer_index++ )
	{
		write_buffer[ buffer_index ] = (uint8_t) ( ( buffer_index * 7 + 13 ) & 0xff );
	}
	for( buffer_index = 0;
	     buffer_index < 16;
	     buffer_index++ )
	{
		guid_data[ buffer_index ] = (uint8_t) ( 0x10 + buffer_index );
		md5_hash[ buffer_index ]  = (uint8_t) ( 0x20 + buffer_index );
	}
	for( buffer_index = 0;
	     buffer_index < 20;
	     buffer_index++ )
	{
		sha1_hash[ buffer_index ] = (uint8_t) ( 0x30 + buffer_index );
	}
	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_open(
	     handle,
	     filenames,
	     1,
	     LIBEWF_OPEN_WRITE,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_format(
	     handle,
	     format,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_media_size(
	     handle,
	     65536,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_bytes_per_sector(
	     handle,
	     512,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_sectors_per_chunk(
	     handle,
	     64,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_error_granularity(
	     handle,
	     64,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_compression_values(
	     handle,
	     compression_level,
	     compression_flags,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_media_type(
	     handle,
	     LIBEWF_MEDIA_TYPE_FIXED,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_media_flags(
	     handle,
	     LIBEWF_MEDIA_FLAG_PHYSICAL,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_header_codepage(
	     handle,
	     LIBEWF_CODEPAGE_ASCII,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_header_values_date_format(
	     handle,
	     LIBEWF_DATE_FORMAT_ISO8601,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_utf8_header_value(
	     handle,
	     (uint8_t *) "description",
	     11,
	     (uint8_t *) "Test image description",
	     22,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_utf16_header_value(
	     handle,
	     (uint8_t *) "case_number",
	     11,
	     utf16_case_number,
	     7,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_utf8_header_value(
	     handle,
	     (uint8_t *) "examiner_name",
	     13,
	     (uint8_t *) "Tester",
	     6,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_utf8_header_value(
	     handle,
	     (uint8_t *) "notes",
	     5,
	     (uint8_t *) "Unit test notes",
	     15,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_set_utf8_header_value(
	     handle,
	     (uint8_t *) "acquiry_date",
	     12,
	     (uint8_t *) "2026-01-01 00:00:00",
	     19,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ( format != LIBEWF_FORMAT_SMART )
	 && ( format != LIBEWF_FORMAT_V2_ENCASE7 ) )
	{
		if( libewf_handle_set_segment_file_set_identifier(
		     handle,
		     guid_data,
		     16,
		     error ) != 1 )
		{
			goto on_error;
		}
	}
	if( libewf_handle_set_md5_hash(
	     handle,
	     md5_hash,
	     16,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( format != LIBEWF_FORMAT_SMART )
	{
		if( libewf_handle_set_sha1_hash(
		     handle,
		     sha1_hash,
		     20,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libewf_handle_set_utf8_hash_value(
		     handle,
		     (uint8_t *) "MD5",
		     3,
		     (uint8_t *) "0123456789abcdef0123456789abcdef",
		     32,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libewf_handle_set_utf16_hash_value(
		     handle,
		     (uint8_t *) "MD5",
		     3,
		     utf16_hash_value,
		     32,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libewf_handle_append_session(
		     handle,
		     0,
		     64,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libewf_handle_append_track(
		     handle,
		     0,
		     64,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libewf_handle_append_acquiry_error(
		     handle,
		     10,
		     2,
		     error ) != 1 )
		{
			goto on_error;
		}
	}
	write_count = libewf_handle_write_buffer(
	               handle,
	               write_buffer,
	               32768,
	               error );

	if( write_count != 32768 )
	{
		goto on_error;
	}
	write_count = libewf_handle_write_buffer_at_offset(
	               handle,
	               &( write_buffer[ 32768 ] ),
	               32768,
	               32768,
	               error );

	if( write_count != 32768 )
	{
		goto on_error;
	}
	write_count = libewf_handle_write_finalize(
	               handle,
	               error );

	if( write_count == -1 )
	{
		goto on_error;
	}
	result = libewf_handle_close(
	          handle,
	          error );

	if( result != 0 )
	{
		goto on_error;
	}
	result = libewf_handle_free(
	          &handle,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests handle properties, getters, setters, headers, hashes, sessions, tracks, errors, and clone
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_write_and_properties(
     void )
{
	uint8_t guid_data[ 16 ];
	uint8_t hash_buffer[ 32 ];
	uint8_t identifier[ 64 ];
	uint8_t read_buffer[ 4096 ];
	uint8_t utf8_value[ 128 ];
	uint16_t utf16_value[ 128 ];
	char filename_buffer[ 256 ];
	char *filenames[ 1 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_filename_buffer[ 256 ];
#endif

	libcerror_error_t *error         = NULL;
	libewf_data_chunk_t *data_chunk  = NULL;
	libewf_handle_t *cloned_handle   = NULL;
	libewf_handle_t *copy_handle     = NULL;
	libewf_handle_t *handle          = NULL;
	size64_t maximum_segment_size    = 0;
	size_t filename_size             = 0;
	size_t identifier_size           = 0;
	size_t value_size                = 0;
	ssize_t read_count               = 0;
	uint64_t number_of_sectors       = 0;
	uint64_t start_sector            = 0;
	uint32_t entry_index             = 0;
	uint32_t number_of_entries       = 0;
	uint16_t compression_method      = 0;
	uint8_t compression_flags        = 0;
	uint8_t major_version            = 0;
	uint8_t minor_version            = 0;
	int8_t compression_level         = 0;
	int codepage                     = 0;
	int result                       = 0;

	/* Create test EWF1 image
	 */
	result = ewf_test_handle_create_test_image(
	          "ewf_test_handle_props",
	          LIBEWF_FORMAT_ENCASE6,
	          LIBEWF_COMPRESSION_FAST,
	          LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Open the created EWF1 image for reading
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = "ewf_test_handle_props.E01";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test compression values & method getters
	 */
	result = libewf_handle_get_compression_method(
	          handle,
	          &compression_method,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_compression_values(
	          handle,
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT8(
	 "compression_level",
	 compression_level,
	 LIBEWF_COMPRESSION_FAST );

	/* Test segment file version and identifier
	 */
	result = libewf_handle_get_segment_file_version(
	          handle,
	          &major_version,
	          &minor_version,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "major_version",
	 major_version,
	 1 );

	result = libewf_handle_get_segment_file_set_identifier(
	          handle,
	          guid_data,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test MD5 and SHA1 hash getters
	 */
	result = libewf_handle_get_md5_hash(
	          handle,
	          hash_buffer,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_sha1_hash(
	          handle,
	          hash_buffer,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test corrupted / encrypted flags and open handles / read zero on error
	 */
	result = libewf_handle_segment_files_corrupted(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_segment_files_encrypted(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_read_zero_chunk_on_error(
	          handle,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test filename and segment filename getters
	 */
	result = libewf_handle_get_filename_size(
	          handle,
	          &filename_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_filename(
	          handle,
	          filename_buffer,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_segment_filename_size(
	          handle,
	          &filename_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_segment_filename(
	          handle,
	          filename_buffer,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libewf_handle_get_filename_size_wide(
	          handle,
	          &filename_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_filename_wide(
	          handle,
	          wide_filename_buffer,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_segment_filename_size_wide(
	          handle,
	          &filename_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_segment_filename_wide(
	          handle,
	          wide_filename_buffer,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test acquiry errors, checksum errors, sessions, tracks
	 */
	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	result = libewf_handle_get_acquiry_error(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 10 );

	result = libewf_handle_append_checksum_error(
	          handle,
	          4,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_checksum_error(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 4 );

	result = libewf_handle_get_session(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_tracks(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_entries > 0 )
	{
		result = libewf_handle_get_track(
		          handle,
		          0,
		          &start_sector,
		          &number_of_sectors,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else
	{
		result = libewf_handle_append_track(
		          handle,
		          0,
		          64,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_get_track(
		          handle,
		          0,
		          &start_sector,
		          &number_of_sectors,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test header values retrieval (codepage, identifiers, UTF-8, UTF-16)
	 */
	result = libewf_handle_get_header_codepage(
	          handle,
	          &codepage,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_header_values(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		result = libewf_handle_get_header_value_identifier_size(
		          handle,
		          entry_index,
		          &identifier_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_get_header_value_identifier(
		          handle,
		          entry_index,
		          identifier,
		          64,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_get_utf8_header_value_size(
		          handle,
		          identifier,
		          identifier_size - 1,
		          &value_size,
		          &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( ( result == 1 )
		 && ( value_size <= 128 ) )
		{
			result = libewf_handle_get_utf8_header_value(
			          handle,
			          identifier,
			          identifier_size - 1,
			          utf8_value,
			          128,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libewf_handle_get_utf16_header_value_size(
		          handle,
		          identifier,
		          identifier_size - 1,
		          &value_size,
		          &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( ( result == 1 )
		 && ( value_size <= 128 ) )
		{
			result = libewf_handle_get_utf16_header_value(
			          handle,
			          identifier,
			          identifier_size - 1,
			          utf16_value,
			          128,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	/* Test hash values retrieval (identifiers, UTF-8, UTF-16)
	 */
	result = libewf_handle_get_number_of_hash_values(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		result = libewf_handle_get_hash_value_identifier_size(
		          handle,
		          entry_index,
		          &identifier_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_get_hash_value_identifier(
		          handle,
		          entry_index,
		          identifier,
		          64,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_get_utf8_hash_value_size(
		          handle,
		          identifier,
		          identifier_size - 1,
		          &value_size,
		          &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( ( result == 1 )
		 && ( value_size <= 128 ) )
		{
			result = libewf_handle_get_utf8_hash_value(
			          handle,
			          identifier,
			          identifier_size - 1,
			          utf8_value,
			          128,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libewf_handle_get_utf16_hash_value_size(
		          handle,
		          identifier,
		          identifier_size - 1,
		          &value_size,
		          &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		if( ( result == 1 )
		 && ( value_size <= 128 ) )
		{
			result = libewf_handle_get_utf16_hash_value(
			          handle,
			          identifier,
			          identifier_size - 1,
			          utf16_value,
			          128,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	/* Test read_data_chunk
	 */
	result = libewf_handle_get_data_chunk(
	          handle,
	          &data_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libewf_handle_read_data_chunk(
	              handle,
	              data_chunk,
	              &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	result = libewf_data_chunk_is_corrupted(
	          data_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_data_chunk_free(
	          &data_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test clone on open handle (exercises clone paths)
	 */
	result = libewf_handle_clone(
	          &cloned_handle,
	          handle,
	          &error );

	if( result == 1 )
	{
		read_count = libewf_handle_read_buffer_at_offset(
		              cloned_handle,
		              read_buffer,
		              4096,
		              0,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 4096 );

		result = libewf_handle_close(
		          cloned_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libewf_handle_free(
		          &cloned_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else
	{
		libcerror_error_free(
		 &error );
	}

	/* Test copy_media_values, copy_header_values, set_segment_filename, set_maximum_segment_size
	 */
	result = libewf_handle_initialize(
	          &copy_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_maximum_number_of_open_handles(
	          copy_handle,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	filenames[ 0 ] = "ewf_test_copy";

	result = libewf_handle_open(
	          copy_handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_media_values(
	          copy_handle,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_header_values(
	          copy_handle,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_compression_method(
	          copy_handle,
	          LIBEWF_COMPRESSION_METHOD_DEFLATE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_segment_filename(
	          copy_handle,
	          "ewf_test_copy",
	          13,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libewf_handle_set_segment_filename_wide(
	          copy_handle,
	          L"ewf_test_copy",
	          13,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif
	result = libewf_handle_set_maximum_segment_size(
	          copy_handle,
	          2 * 1024 * 1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_maximum_segment_size(
	          copy_handle,
	          &maximum_segment_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 maximum_segment_size,
	 (size64_t) ( 2 * 1024 * 1024 ) );

	result = libewf_handle_close(
	          copy_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test NULL / invalid argument error cases
	 */
	result = libewf_handle_set_compression_method(
	          NULL,
	          LIBEWF_COMPRESSION_METHOD_DEFLATE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_compression_values(
	          NULL,
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_segment_file_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_segment_file_set_identifier(
	          NULL,
	          guid_data,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_md5_hash(
	          NULL,
	          hash_buffer,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sha1_hash(
	          NULL,
	          hash_buffer,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_copy_media_values(
	          NULL,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_copy_header_values(
	          NULL,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_segment_files_corrupted(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_segment_files_encrypted(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_free(
	          &copy_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "ewf_test_handle_props.E01" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_chunk != NULL )
	{
		libewf_data_chunk_free(
		 &data_chunk,
		 NULL );
	}
	if( cloned_handle != NULL )
	{
		libewf_handle_free(
		 &cloned_handle,
		 NULL );
	}
	if( copy_handle != NULL )
	{
		libewf_handle_free(
		 &copy_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	remove(
	 "ewf_test_handle_props.E01" );

	return( 0 );
}

/* Tests write/read roundtrips for EWF2, EWFX, and SMART formats
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_formats(
     void )
{
	uint8_t read_buffer[ 4096 ];
	const char *basenames[ 3 ]     = { "ewf_test_handle_v2", "ewf_test_handle_ewfx", "ewf_test_handle_s01" };
	const char *segment_names[ 3 ] = { "ewf_test_handle_v2.Ex01", "ewf_test_handle_ewfx.e01", "ewf_test_handle_s01.s01" };
	uint8_t formats[ 3 ]           = { LIBEWF_FORMAT_V2_ENCASE7, LIBEWF_FORMAT_EWFX, LIBEWF_FORMAT_SMART };
	char *filenames[ 1 ];

	libcerror_error_t *error = NULL;
	libewf_handle_t *handle  = NULL;
	ssize_t read_count       = 0;
	int format_index         = 0;
	int result               = 0;

	for( format_index = 0;
	     format_index < 3;
	     format_index++ )
	{
		result = ewf_test_handle_create_test_image(
		          basenames[ format_index ],
		          formats[ format_index ],
		          LIBEWF_COMPRESSION_FAST,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_handle_initialize(
		          &handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		filenames[ 0 ] = (char *) segment_names[ format_index ];

		result = libewf_handle_open(
		          handle,
		          filenames,
		          1,
		          LIBEWF_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		read_count = libewf_handle_read_buffer_at_offset(
		              handle,
		              read_buffer,
		              4096,
		              0,
		              &error );

		EWF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 4096 );

		result = libewf_handle_close(
		          handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libewf_handle_free(
		          &handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		remove(
		 segment_names[ format_index ] );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	for( format_index = 0;
	     format_index < 3;
	     format_index++ )
	{
		remove(
		 segment_names[ format_index ] );
	}
	return( 0 );
}

/* Tests write resume (LIBEWF_OPEN_WRITE_RESUME) and segment file reopen
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_write_resume(
     void )
{
	uint8_t read_buffer[ 65536 ];
	uint8_t write_buffer[ 65536 ];

	libcerror_error_t *error     = NULL;
	libewf_handle_t *handle      = NULL;
	const char *segment_name     = "ewf_test_handle_resume.E01";
	char * const open_names[ 1 ] = { (char *) "ewf_test_handle_resume" };
	char * const read_names[ 1 ] = { (char *) "ewf_test_handle_resume.E01" };
	off64_t resume_offset        = 0;
	ssize_t read_count           = 0;
	ssize_t write_count          = 0;
	size_t byte_index            = 0;
	size_t remaining_size        = 0;
	int result                   = 0;

	for( byte_index = 0;
	     byte_index < 65536;
	     byte_index++ )
	{
		write_buffer[ byte_index ] = (uint8_t) ( ( byte_index * 7 + 13 ) & 0xff );
	}
	/* Step 1: Write 1 chunk (32768 bytes) of a 65536-byte image and close without finalize
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          open_names,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_size(
	          handle,
	          65536,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	write_count = libewf_handle_write_buffer(
	               handle,
	               write_buffer,
	               32768,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 32768 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Step 2: Re-open with LIBEWF_OPEN_WRITE_RESUME and write remaining 32768 bytes
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          read_names,
	          1,
	          LIBEWF_OPEN_WRITE_RESUME,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_offset(
	          handle,
	          &resume_offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_NOT_EQUAL_INT64(
	 "resume_offset",
	 resume_offset,
	 (off64_t) -1 );

	remaining_size = (size_t) ( 65536 - resume_offset );

	write_count = libewf_handle_write_buffer(
	               handle,
	               &( write_buffer[ resume_offset ] ),
	               remaining_size,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) remaining_size );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Step 3: Read back full 65536 bytes and verify
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          read_names,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              65536,
	              0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 65536 );

	result = memory_compare(
	          read_buffer,
	          write_buffer,
	          65536 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 segment_name );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	remove(
	 segment_name );

	return( 0 );
}

#else

/* Tests that write open functions return an error when built without write support
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_open_write_unsupported(
     void )
{
	char *filenames[ 1 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t *wide_filenames[ 1 ];
#endif

	libbfio_pool_t *file_io_pool = NULL;
	libcerror_error_t *error     = NULL;
	libewf_handle_t *handle      = NULL;
	int result                   = 0;

	filenames[ 0 ] = (char *) "ewf_test_handle_unsupported";
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wide_filenames[ 0 ] = (wchar_t *) L"ewf_test_handle_unsupported";
#endif

	/* Initialize test
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libewf_handle_open_wide(
	          handle,
	          wide_filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libewf_handle_open_file_io_pool(
	          handle,
	          file_io_pool,
	          LIBEWF_OPEN_WRITE,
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
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WRITE_SUPPORT ) */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests handle single file entry lookup by UTF-8 and UTF-16 paths
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_single_files_paths(
     void )
{
	uint8_t utf16le_dir_name[ 6 ]  = { 'd', 0, 'i', 0, 'r', 0 };
	uint8_t utf16le_file_name[ 8 ] = { 'f', 0, 'i', 0, 'l', 0, 'e', 0 };
	uint8_t utf8_path[ 10 ]        = { LIBEWF_SEPARATOR, 'd', 'i', 'r', LIBEWF_SEPARATOR, 'f', 'i', 'l', 'e', 0 };
	uint8_t utf8_missing[ 8 ]      = { LIBEWF_SEPARATOR, 'n', 'o', 's', 'u', 'c', 'h', 0 };
	uint16_t utf16_path[ 10 ]      = { LIBEWF_SEPARATOR, 'd', 'i', 'r', LIBEWF_SEPARATOR, 'f', 'i', 'l', 'e', 0 };
	uint16_t utf16_missing[ 8 ]    = { LIBEWF_SEPARATOR, 'n', 'o', 's', 'u', 'c', 'h', 0 };

	libcdata_tree_node_t *dir_node            = NULL;
	libcdata_tree_node_t *file_node           = NULL;
	libcerror_error_t *error                  = NULL;
	libewf_file_entry_t *file_entry           = NULL;
	libewf_handle_t *handle                   = NULL;
	libewf_internal_handle_t *internal_handle = NULL;
	libewf_lef_file_entry_t *dir_lef          = NULL;
	libewf_lef_file_entry_t *file_lef         = NULL;
	libewf_lef_file_entry_t *root_lef         = NULL;
	int result                                = 0;

	/* Initialize handle and populate a single_files tree: root -> dir -> file
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libewf_internal_handle_t *) handle;

	result = libewf_single_files_initialize(
	          &( internal_handle->single_files ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_lef_file_entry_initialize(
	          &root_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_lef->type = LIBEWF_FILE_ENTRY_TYPE_DIRECTORY;

	result = libcdata_tree_node_initialize(
	          &( internal_handle->single_files->file_entry_tree_root_node ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          internal_handle->single_files->file_entry_tree_root_node,
	          (intptr_t *) root_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_lef = NULL;

	result = libewf_lef_file_entry_initialize(
	          &dir_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	dir_lef->type           = LIBEWF_FILE_ENTRY_TYPE_DIRECTORY;
	dir_lef->name_data_size = 6;
	dir_lef->name_data      = (uint8_t *) memory_allocate(
	                                       6 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "dir_lef->name_data",
	 dir_lef->name_data );

	if( memory_copy(
	     dir_lef->name_data,
	     utf16le_dir_name,
	     6 ) == NULL )
	{
		goto on_error;
	}
	result = libcdata_tree_node_initialize(
	          &dir_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          dir_node,
	          (intptr_t *) dir_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	dir_lef = NULL;

	result = libewf_lef_file_entry_initialize(
	          &file_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_lef->type           = LIBEWF_FILE_ENTRY_TYPE_FILE;
	file_lef->name_data_size = 8;
	file_lef->name_data      = (uint8_t *) memory_allocate(
	                                        8 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_lef->name_data",
	 file_lef->name_data );

	if( memory_copy(
	     file_lef->name_data,
	     utf16le_file_name,
	     8 ) == NULL )
	{
		goto on_error;
	}
	result = libcdata_tree_node_initialize(
	          &file_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          file_node,
	          (intptr_t *) file_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_lef = NULL;

	result = libcdata_tree_node_append_node(
	          dir_node,
	          file_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_node = NULL;

	result = libcdata_tree_node_append_node(
	          internal_handle->single_files->file_entry_tree_root_node,
	          dir_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	dir_node = NULL;

	/* Test root file entry
	 */
	result = libewf_handle_get_root_file_entry(
	          handle,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libewf_file_entry_free(
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-8 path lookup (found and not found)
	 */
	result = libewf_handle_get_file_entry_by_utf8_path(
	          handle,
	          utf8_path,
	          9,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libewf_file_entry_free(
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_file_entry_by_utf8_path(
	          handle,
	          utf8_missing,
	          7,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test UTF-16 path lookup (found and not found)
	 */
	result = libewf_handle_get_file_entry_by_utf16_path(
	          handle,
	          utf16_path,
	          9,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libewf_file_entry_free(
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_file_entry_by_utf16_path(
	          handle,
	          utf16_missing,
	          7,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libewf_handle_get_file_entry_by_utf8_path(
	          NULL,
	          utf8_path,
	          9,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_path,
	          9,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_single_files_free(
	          &( internal_handle->single_files ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_free(
	          &handle,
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
	if( file_entry != NULL )
	{
		libewf_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_node != NULL )
	{
		libcdata_tree_node_free(
		 &file_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_lef_file_entry_free,
		 NULL );
	}
	if( dir_node != NULL )
	{
		libcdata_tree_node_free(
		 &dir_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_lef_file_entry_free,
		 NULL );
	}
	if( file_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &file_lef,
		 NULL );
	}
	if( dir_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &dir_lef,
		 NULL );
	}
	if( root_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &root_lef,
		 NULL );
	}
	if( handle != NULL )
	{
		if( internal_handle != NULL )
		{
			libewf_single_files_free(
			 &( internal_handle->single_files ),
			 NULL );
		}
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WRITE_SUPPORT )

/* Tests streaming writes (sections correction), V2 hash/session/error sections,
 * handle open_wide, configured handle clone, and file_entry_read_buffer (regular + sparse)
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_streaming_and_file_entry_read(
     void )
{
	uint8_t data_buffer[ 65536 ];
	uint8_t read_buffer[ 64 ];
	uint8_t md5_hash[ 16 ];
	uint8_t sha1_hash[ 20 ];
	char *stream_e01_base[ 1 ];
	char *stream_e01_file[ 1 ];
	char *stream_ex01_base[ 1 ];
	char *stream_ex01_file[ 1 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t *wide_e01_file[ 1 ];
#endif

	libcdata_tree_node_t *file_node           = NULL;
	libcdata_tree_node_t *sparse_node         = NULL;
	libcerror_error_t *error                  = NULL;
	libewf_file_entry_t *file_entry           = NULL;
	libewf_file_entry_t *root_entry           = NULL;
	libewf_handle_t *cloned_handle            = NULL;
	libewf_handle_t *handle                   = NULL;
	libewf_internal_handle_t *internal_handle = NULL;
	libewf_lef_extent_t *lef_extent           = NULL;
	libewf_lef_file_entry_t *file_lef         = NULL;
	libewf_lef_file_entry_t *root_lef         = NULL;
	libewf_lef_file_entry_t *sparse_lef       = NULL;
	size_t byte_index                         = 0;
	ssize_t read_count                        = 0;
	ssize_t write_count                       = 0;
	int entry_index                           = 0;
	int result                                = 0;

	stream_e01_base[ 0 ]  = (char *) "ewf_test_handle_stream1";
	stream_e01_file[ 0 ]  = (char *) "ewf_test_handle_stream1.E01";
	stream_ex01_base[ 0 ] = (char *) "ewf_test_handle_stream2";
	stream_ex01_file[ 0 ] = (char *) "ewf_test_handle_stream2.Ex01";
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wide_e01_file[ 0 ]    = (wchar_t *) L"ewf_test_handle_stream1.E01";
#endif

	for( byte_index = 0;
	     byte_index < 65536;
	     byte_index++ )
	{
		data_buffer[ byte_index ] = (uint8_t) ( ( byte_index * 11 + 5 ) & 0xff );
	}
	for( byte_index = 0;
	     byte_index < 16;
	     byte_index++ )
	{
		md5_hash[ byte_index ] = (uint8_t) ( byte_index + 1 );
	}
	for( byte_index = 0;
	     byte_index < 20;
	     byte_index++ )
	{
		sha1_hash[ byte_index ] = (uint8_t) ( byte_index + 0x20 );
	}
	/* Part 1: Streaming write (media_size = 0) in EWF1 EnCase6 + clone configured handle
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          stream_e01_base,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_OPTICAL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_session(
	          handle,
	          0,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_acquiry_error(
	          handle,
	          8,
	          2,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_hash,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_sha1_hash(
	          handle,
	          sha1_hash,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Write 2 chunks in streaming mode (media_size == 0 triggers write_sections_correction)
	 */
	write_count = libewf_handle_write_buffer(
	               handle,
	               data_buffer,
	               65536,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 65536 );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Part 2: Streaming write in EWF2 V2_ENCASE7 with MD5, SHA1, session, acquiry_error
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          stream_ex01_base,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_V2_ENCASE7,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_OPTICAL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_session(
	          handle,
	          0,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_acquiry_error(
	          handle,
	          4,
	          2,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_hash,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_sha1_hash(
	          handle,
	          sha1_hash,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	write_count = libewf_handle_write_buffer(
	               handle,
	               data_buffer,
	               65536,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 65536 );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Re-open V2_ENCASE7 for read to exercise V2 session/error2/md5/sha1 read paths
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          stream_ex01_file,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              64,
	              0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Part 3: Open EWF1 with open_wide (if available), attach single_files, and read regular + sparse file entries
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libewf_handle_open_wide(
	          handle,
	          wide_e01_file,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );
#else
	result = libewf_handle_open(
	          handle,
	          stream_e01_file,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );
#endif

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_handle = (libewf_internal_handle_t *) handle;

	result = libewf_single_files_initialize(
	          &( internal_handle->single_files ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_lef_file_entry_initialize(
	          &root_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_lef->type = LIBEWF_FILE_ENTRY_TYPE_DIRECTORY;

	result = libcdata_tree_node_initialize(
	          &( internal_handle->single_files->file_entry_tree_root_node ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          internal_handle->single_files->file_entry_tree_root_node,
	          (intptr_t *) root_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_lef = NULL;

	/* Regular file entry backed by media data at offset 0
	 */
	result = libewf_lef_file_entry_initialize(
	          &file_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_lef->type           = LIBEWF_FILE_ENTRY_TYPE_FILE;
	file_lef->size           = 32;
	file_lef->logical_offset = 0;

	result = libewf_lef_extent_initialize(
	          &lef_extent,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	lef_extent->data_offset = 0;
	lef_extent->data_size   = 32;

	result = libcdata_array_append_entry(
	          file_lef->extents,
	          &entry_index,
	          (intptr_t *) lef_extent,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	lef_extent = NULL;

	result = libcdata_tree_node_initialize(
	          &file_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          file_node,
	          (intptr_t *) file_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_lef = NULL;

	result = libcdata_tree_node_append_node(
	          internal_handle->single_files->file_entry_tree_root_node,
	          file_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_node = NULL;

	/* Sparse file entry backed by 1 fill byte at offset 0
	 */
	result = libewf_lef_file_entry_initialize(
	          &sparse_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sparse_lef->type                  = LIBEWF_FILE_ENTRY_TYPE_FILE;
	sparse_lef->flags                 = LIBEWF_FILE_ENTRY_FLAG_SPARSE_DATA;
	sparse_lef->size                  = 32;
	sparse_lef->logical_offset        = 0;
	sparse_lef->duplicate_data_offset = -1;

	result = libewf_lef_extent_initialize(
	          &lef_extent,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	lef_extent->data_offset = 0;
	lef_extent->data_size   = 1;

	result = libcdata_array_append_entry(
	          sparse_lef->extents,
	          &entry_index,
	          (intptr_t *) lef_extent,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	lef_extent = NULL;

	result = libcdata_tree_node_initialize(
	          &sparse_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          sparse_node,
	          (intptr_t *) sparse_lef,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sparse_lef = NULL;

	result = libcdata_tree_node_append_node(
	          internal_handle->single_files->file_entry_tree_root_node,
	          sparse_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	sparse_node = NULL;

	/* Read from regular file entry (sub_file_entry index 0)
	 */
	result = libewf_handle_get_root_file_entry(
	          handle,
	          &root_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_file_entry_get_sub_file_entry(
	          root_entry,
	          0,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libewf_file_entry_read_buffer(
	              file_entry,
	              read_buffer,
	              16,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	read_count = libewf_file_entry_read_buffer_at_offset(
	              file_entry,
	              read_buffer,
	              64,
	              16,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	/* EOF read returns 0
	 */
	read_count = libewf_file_entry_read_buffer(
	              file_entry,
	              read_buffer,
	              16,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	result = libewf_file_entry_free(
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Read from sparse file entry (sub_file_entry index 1)
	 */
	result = libewf_file_entry_get_sub_file_entry(
	          root_entry,
	          1,
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libewf_file_entry_read_buffer(
	              file_entry,
	              read_buffer,
	              16,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	result = libewf_file_entry_free(
	          &file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_file_entry_free(
	          &root_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Part 4: Clone a configured handle
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          handle,
	          stream_e01_base,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_utf8_header_value(
	          handle,
	          (uint8_t *) "description",
	          11,
	          (uint8_t *) "Clone test",
	          10,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_hash,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_session(
	          handle,
	          0,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_append_acquiry_error(
	          handle,
	          2,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_clone(
	          &cloned_handle,
	          handle,
	          &error );

	if( result == 1 )
	{
		result = libewf_handle_close(
		          cloned_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libewf_handle_free(
		          &cloned_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else
	{
		libcerror_error_free(
		 &error );
	}
	write_count = libewf_handle_write_buffer(
	               handle,
	               data_buffer,
	               32768,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 32768 );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 stream_e01_file[ 0 ] );
	remove(
	 stream_ex01_file[ 0 ] );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libewf_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libewf_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( sparse_node != NULL )
	{
		libcdata_tree_node_free(
		 &sparse_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_lef_file_entry_free,
		 NULL );
	}
	if( file_node != NULL )
	{
		libcdata_tree_node_free(
		 &file_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_lef_file_entry_free,
		 NULL );
	}
	if( lef_extent != NULL )
	{
		libewf_lef_extent_free(
		 &lef_extent,
		 NULL );
	}
	if( sparse_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &sparse_lef,
		 NULL );
	}
	if( file_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &file_lef,
		 NULL );
	}
	if( root_lef != NULL )
	{
		libewf_lef_file_entry_free(
		 &root_lef,
		 NULL );
	}
	if( cloned_handle != NULL )
	{
		libewf_handle_free(
		 &cloned_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	remove(
	 stream_e01_file[ 0 ] );
	remove(
	 stream_ex01_file[ 0 ] );

	return( 0 );
}

#endif /* defined( HAVE_WRITE_SUPPORT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

#if defined( HAVE_WRITE_SUPPORT )

/* Tests error and validation cases across handle setters, getters, headers, hashes, and IO
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_property_error_cases(
     libewf_handle_t *read_handle )
{
	uint8_t guid_data[ 16 ];
	uint8_t hash_buffer[ 32 ];
	uint8_t io_buffer[ 64 ];
	uint16_t utf16_buffer[ 32 ];
	char filename_buffer[ 32 ];
	char *write_filenames[ 1 ];

	libcerror_error_t *error        = NULL;
	libewf_data_chunk_t *data_chunk = NULL;
	libewf_file_entry_t *file_entry = NULL;
	libewf_handle_t *cloned_handle  = NULL;
	libewf_handle_t *fresh_handle   = NULL;
	libewf_handle_t *write_handle   = NULL;
	size64_t size_64bit             = 0;
	size_t size_value               = 0;
	ssize_t count                   = 0;
	uint64_t number_of_sectors      = 0;
	uint64_t start_sector           = 0;
	uint16_t compression_method     = 0;
	uint8_t compression_flags       = 0;
	uint8_t major_version           = 0;
	uint8_t minor_version           = 0;
	int8_t compression_level        = 0;
	int codepage                    = 0;
	int result                      = 0;

	if( memory_set(
	     guid_data,
	     0x11,
	     16 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     hash_buffer,
	     0x22,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     io_buffer,
	     0x33,
	     64 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     utf16_buffer,
	     0,
	     sizeof( uint16_t ) * 32 ) == NULL )
	{
		goto on_error;
	}

	utf16_buffer[ 0 ] = (uint16_t) '/';
	utf16_buffer[ 1 ] = (uint16_t) 'x';

	write_filenames[ 0 ] = (char *) "ewf_test_handle_prop_err";

	/* Initialize a fresh closed handle and an open write handle
	 */
	result = libewf_handle_initialize(
	          &fresh_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_initialize(
	          &write_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_open(
	          write_handle,
	          write_filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test header codepage validation and error cases
	 */
	result = libewf_handle_get_header_codepage(
	          NULL,
	          &codepage,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_header_codepage(
	          read_handle,
	          NULL,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_header_codepage(
	          NULL,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_header_codepage(
	          write_handle,
	          0xff,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test compression method and values validation
	 */
	result = libewf_handle_set_compression_method(
	          NULL,
	          LIBEWF_COMPRESSION_METHOD_DEFLATE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_method(
	          write_handle,
	          0xffff,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_method(
	          write_handle,
	          LIBEWF_COMPRESSION_METHOD_BZIP2,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_method(
	          read_handle,
	          LIBEWF_COMPRESSION_METHOD_DEFLATE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_compression_values(
	          NULL,
	          &compression_level,
	          &compression_flags,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_compression_values(
	          read_handle,
	          NULL,
	          &compression_flags,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_compression_values(
	          read_handle,
	          &compression_level,
	          NULL,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_values(
	          NULL,
	          LIBEWF_COMPRESSION_FAST,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_values(
	          write_handle,
	          99,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_values(
	          write_handle,
	          LIBEWF_COMPRESSION_FAST,
	          0xff,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_compression_values(
	          read_handle,
	          LIBEWF_COMPRESSION_FAST,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test MD5 and SHA1 hash getters and setters error cases
	 */
	result = libewf_handle_get_md5_hash( NULL, hash_buffer, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_md5_hash( read_handle, NULL, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_md5_hash( read_handle, hash_buffer, 8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_md5_hash( fresh_handle, hash_buffer, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_md5_hash( write_handle, hash_buffer, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_set_md5_hash( NULL, hash_buffer, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_md5_hash( write_handle, NULL, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_md5_hash( write_handle, hash_buffer, 8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_md5_hash( read_handle, hash_buffer, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_sha1_hash( NULL, hash_buffer, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_sha1_hash( read_handle, NULL, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_sha1_hash( read_handle, hash_buffer, 10, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_sha1_hash( fresh_handle, hash_buffer, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_sha1_hash( write_handle, hash_buffer, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_set_sha1_hash( NULL, hash_buffer, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sha1_hash( write_handle, NULL, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sha1_hash( write_handle, hash_buffer, 10, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sha1_hash( read_handle, hash_buffer, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test segment file set identifier, version, corrupted/encrypted, filenames
	 */
	result = libewf_handle_get_segment_file_set_identifier( NULL, guid_data, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_file_set_identifier( read_handle, NULL, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_file_set_identifier( read_handle, guid_data, 8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_file_set_identifier( NULL, guid_data, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_file_set_identifier( write_handle, NULL, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_file_set_identifier( write_handle, guid_data, 8, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_file_set_identifier( read_handle, guid_data, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_file_version( NULL, &major_version, &minor_version, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_file_version( read_handle, NULL, &minor_version, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_file_version( read_handle, &major_version, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_segment_files_corrupted( NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_segment_files_encrypted( NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_read_zero_chunk_on_error( NULL, 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_maximum_number_of_open_handles( NULL, 10, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_maximum_number_of_open_handles( read_handle, -1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_segment_filename( NULL, filename_buffer, 32, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_filename( NULL, "abc", 3, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_segment_filename( read_handle, "abc", 3, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_filename( NULL, filename_buffer, 32, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_filename( read_handle, NULL, 32, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test media setters error cases (NULL, invalid values, read-only handle)
	 */
	result = libewf_handle_set_maximum_segment_size( NULL, 1048576, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_maximum_segment_size( read_handle, 1048576, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_maximum_segment_size( write_handle, (size64_t) INT64_MAX + 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sectors_per_chunk( NULL, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sectors_per_chunk( read_handle, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_sectors_per_chunk( write_handle, 0, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_bytes_per_sector( NULL, 512, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_bytes_per_sector( read_handle, 512, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_bytes_per_sector( write_handle, 0, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_error_granularity( NULL, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_error_granularity( read_handle, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_size( NULL, 65536, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_size( read_handle, 65536, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_size( write_handle, (size64_t) INT64_MAX + 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_type( NULL, LIBEWF_MEDIA_TYPE_FIXED, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_type( read_handle, LIBEWF_MEDIA_TYPE_FIXED, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_type( write_handle, LIBEWF_MEDIA_TYPE_FIXED, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	result = libewf_handle_set_media_flags( NULL, LIBEWF_MEDIA_FLAG_PHYSICAL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_media_flags( read_handle, LIBEWF_MEDIA_FLAG_PHYSICAL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_format( NULL, LIBEWF_FORMAT_ENCASE6, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_format( read_handle, LIBEWF_FORMAT_ENCASE6, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_format( write_handle, 0xff, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_header_values_date_format( NULL, LIBEWF_DATE_FORMAT_ISO8601, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_header_values_date_format( write_handle, 99, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_copy_media_values( NULL, read_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_copy_media_values( write_handle, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_copy_header_values( NULL, read_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_copy_header_values( write_handle, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test acquiry error, checksum error, session, track error cases
	 */
	result = libewf_handle_get_acquiry_error( NULL, 0, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_acquiry_error( read_handle, 999, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_append_acquiry_error( NULL, 0, 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_checksum_error( NULL, 0, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_checksum_error( read_handle, 999, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_append_checksum_error( NULL, 0, 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_session( NULL, 0, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_session( read_handle, 999, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_append_session( NULL, 0, 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_track( NULL, 0, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_track( read_handle, 999, &start_sector, &number_of_sectors, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_append_track( NULL, 0, 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test header & hash value error cases + setting UTF-8/UTF-16 hash values before parse
	 */
	result = libewf_handle_get_header_value_identifier_size( NULL, 0, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_header_value_identifier( NULL, 0, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf8_header_value_size( NULL, (uint8_t *) "notes", 5, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf8_header_value( NULL, (uint8_t *) "notes", 5, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf8_header_value( NULL, (uint8_t *) "notes", 5, (uint8_t *) "x", 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf8_header_value( read_handle, (uint8_t *) "notes", 5, (uint8_t *) "x", 1, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf16_header_value_size( NULL, (uint8_t *) "notes", 5, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf16_header_value( NULL, (uint8_t *) "notes", 5, utf16_buffer, 32, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf16_header_value( NULL, (uint8_t *) "notes", 5, utf16_buffer, 2, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf16_header_value( read_handle, (uint8_t *) "notes", 5, utf16_buffer, 2, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_hash_value_identifier_size( NULL, 0, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_hash_value_identifier( NULL, 0, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf8_hash_value_size( NULL, (uint8_t *) "MD5", 3, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf8_hash_value( NULL, (uint8_t *) "MD5", 3, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf8_hash_value( NULL, (uint8_t *) "MD5", 3, (uint8_t *) "0123", 4, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf8_hash_value( read_handle, (uint8_t *) "MD5", 3, (uint8_t *) "0123", 4, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf16_hash_value_size( NULL, (uint8_t *) "MD5", 3, &size_value, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_utf16_hash_value( NULL, (uint8_t *) "MD5", 3, utf16_buffer, 32, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf16_hash_value( NULL, (uint8_t *) "MD5", 3, utf16_buffer, 2, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_set_utf16_hash_value( read_handle, (uint8_t *) "MD5", 3, utf16_buffer, 2, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test setting UTF-8 and UTF-16 hash values on a fresh write handle before hash_values_parsed
	 */
	result = libewf_handle_set_utf8_hash_value(
	          write_handle,
	          (uint8_t *) "MD5",
	          3,
	          (uint8_t *) "0123456789abcdef0123456789abcdef",
	          32,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	/* Test file entry path lookup error cases
	 */
	result = libewf_handle_get_file_entry_by_utf8_path( NULL, (uint8_t *) "/", 1, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf8_path( read_handle, NULL, 1, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf8_path( read_handle, (uint8_t *) "/x", 2, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf8_path( read_handle, (uint8_t *) "/x", 2, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf16_path( NULL, utf16_buffer, 2, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf16_path( read_handle, NULL, 2, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf16_path( read_handle, utf16_buffer, 2, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_file_entry_by_utf16_path( read_handle, utf16_buffer, 2, &file_entry, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Test IO error cases (closed handle, read-only handle, NULL buffers, NULL data chunk)
	 */
	count = libewf_handle_write_buffer( NULL, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_buffer( fresh_handle, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_buffer( read_handle, io_buffer, 64, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_buffer_at_offset( NULL, io_buffer, 64, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_buffer_at_offset( fresh_handle, io_buffer, 64, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_buffer_at_offset( read_handle, io_buffer, 64, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_finalize( NULL, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_finalize( fresh_handle, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	result = libewf_handle_get_data_chunk( read_handle, &data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	count = libewf_handle_read_data_chunk( NULL, data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_read_data_chunk( read_handle, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_read_data_chunk( fresh_handle, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_read_data_chunk( fresh_handle, data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	/* Test reading a data chunk after cached read at offset 0 (no cache double-free)
	 */
	count = libewf_handle_read_buffer_at_offset( read_handle, io_buffer, 64, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) 64 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 libewf_handle_seek_offset( read_handle, 0, SEEK_SET, &error ),
	 (int64_t) 0 );

	count = libewf_handle_read_data_chunk( read_handle, data_chunk, &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "count", count, (ssize_t) 0 );

	count = libewf_handle_write_data_chunk( NULL, data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_data_chunk( fresh_handle, data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	count = libewf_handle_write_data_chunk( write_handle, NULL, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );
	libcerror_error_free( &error );

	result = libewf_data_chunk_free( &data_chunk, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test cloning an open read handle and rejecting cloning an open write handle
	 */
	result = libewf_handle_clone( &cloned_handle, write_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_clone( &cloned_handle, read_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_IS_NOT_NULL( "cloned_handle", cloned_handle );

	count = libewf_handle_read_buffer_at_offset( cloned_handle, io_buffer, 64, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) 64 );

	result = libewf_handle_close( cloned_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &cloned_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test unused media size/compression getters on fresh handle
	 */
	result = libewf_handle_get_compression_method( fresh_handle, &compression_method, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_get_media_size( fresh_handle, &size_64bit, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Clean up
	 */
	result = libewf_handle_set_format( write_handle, LIBEWF_FORMAT_ENCASE6, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	count = libewf_handle_write_buffer( write_handle, io_buffer, 0, &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "count", count, (ssize_t) 0 );

	count = libewf_handle_write_finalize( write_handle, &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "count", count, (ssize_t) -1 );

	result = libewf_handle_close( write_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &write_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_free( &fresh_handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	remove( "ewf_test_handle_prop_err.E01" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_chunk != NULL )
	{
		libewf_data_chunk_free(
		 &data_chunk,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libewf_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( cloned_handle != NULL )
	{
		libewf_handle_free(
		 &cloned_handle,
		 NULL );
	}
	if( write_handle != NULL )
	{
		libewf_handle_free(
		 &write_handle,
		 NULL );
	}
	if( fresh_handle != NULL )
	{
		libewf_handle_free(
		 &fresh_handle,
		 NULL );
	}
	remove( "ewf_test_handle_prop_err.E01" );

	return( 0 );
}

/* Tests multi-segment EWF1/EWF2, empty image finalize, write-handle clone, EWFX, and open/clone edge cases
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_multisegment_and_edge_cases(
     void )
{
	uint8_t md5_hash[ 16 ];
	uint8_t sha1_hash[ 20 ];
	uint8_t read_buffer[ 65536 ];
	uint8_t write_buffer[ 65536 ];
	uint16_t utf16_md5[ 32 ];
	char *filenames[ 4 ];

	libcerror_error_t *error        = NULL;
	libewf_handle_t *handle         = NULL;
	char **glob_filenames           = NULL;
	ssize_t read_count              = 0;
	ssize_t write_count             = 0;
	uint32_t state                  = 0x12345678UL;
	size_t buffer_index             = 0;
	int chunk_index                 = 0;
	int filename_index              = 0;
	int number_of_glob_filenames    = 0;
	int result                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 15;
	int test_number                 = 0;
#endif

	/* Fill incompressible pseudo-random pattern for multi-segment testing
	 */
	for( buffer_index = 0;
	     buffer_index < 65536;
	     buffer_index++ )
	{
		state = ( state * 1103515245UL ) + 12345UL;
		write_buffer[ buffer_index ] = (uint8_t) ( ( state >> 16 ) & 0xff );
	}
	for( buffer_index = 0;
	     buffer_index < 16;
	     buffer_index++ )
	{
		md5_hash[ buffer_index ] = (uint8_t) ( 0x10 + buffer_index );
	}
	for( buffer_index = 0;
	     buffer_index < 20;
	     buffer_index++ )
	{
		sha1_hash[ buffer_index ] = (uint8_t) ( 0x20 + buffer_index );
	}
	for( buffer_index = 0;
	     buffer_index < 32;
	     buffer_index++ )
	{
		utf16_md5[ buffer_index ] = (uint16_t) 'a';
	}
	/* 1. Test empty (0-byte) EWF1 image write_finalize and UTF-16 hash value init
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	filenames[ 0 ] = (char *) "ewf_test_handle_empty";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_utf16_hash_value(
	          handle,
	          (uint8_t *) "MD5",
	          3,
	          utf16_md5,
	          32,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Write 0 bytes should return 0
	 */
	write_count = libewf_handle_write_buffer(
	               handle,
	               write_buffer,
	               0,
	               &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) 0 );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) -1 );

	/* Calling write_finalize a second time should return 0
	 */
	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) 0 );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	remove( "ewf_test_handle_empty.E01" );

	/* 2. Test non-chunk-multiple media_size and write_buffer_at_offset as first write
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	filenames[ 0 ] = (char *) "ewf_test_handle_unaligned";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_media_size(
	          handle,
	          33280,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	write_count = libewf_handle_write_buffer_at_offset(
	               handle,
	               write_buffer,
	               33280,
	               0,
	               &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) 33280 );

	write_count = libewf_handle_write_finalize(
	               handle,
	               &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) -1 );

	result = libewf_handle_close(
	          handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free(
	          &handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	remove( "ewf_test_handle_unaligned.E01" );

	/* 3. Test multi-segment EWF1 write, glob, read across segments, and open-handle clone + malloc fail
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	filenames[ 0 ] = (char *) "ewf_test_handle_mseg1";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_NONE,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_maximum_segment_size(
	          handle,
	          131072,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_media_size(
	          handle,
	          262144,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_md5_hash( handle, md5_hash, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_sha1_hash( handle, sha1_hash, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	for( chunk_index = 0;
	     chunk_index < 4;
	     chunk_index++ )
	{
		write_count = libewf_handle_write_buffer(
		               handle,
		               write_buffer,
		               65536,
		               &error );
		EWF_TEST_ASSERT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) 65536 );
	}
	write_count = libewf_handle_write_finalize( handle, &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) -1 );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_glob(
	          "ewf_test_handle_mseg1.E01",
	          25,
	          LIBEWF_FORMAT_UNKNOWN,
	          &glob_filenames,
	          &number_of_glob_filenames,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_GREATER_THAN_INT( "number_of_glob_filenames", number_of_glob_filenames, 1 );

	result = libewf_handle_initialize( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_open(
	          handle,
	          glob_filenames,
	          number_of_glob_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Read across segment boundary
	 */
	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              65536,
	              98304,
	              &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 65536 );

	/* Read 0 bytes
	 */
	read_count = libewf_handle_read_buffer(
	              handle,
	              read_buffer,
	              0,
	              &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 0 );

	/* Verify MD5 hash on multi-segment read handle
	 */
	result = libewf_handle_get_md5_hash( handle, md5_hash, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              65536,
	              196608,
	              &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 65536 );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

#if defined( HAVE_EWF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libewf_handle_initialize(
		          &handle,
		          &error );
		EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_handle_open(
		          handle,
		          glob_filenames,
		          number_of_glob_filenames,
		          LIBEWF_OPEN_READ,
		          &error );

		ewf_test_malloc_attempts_before_fail = -1;

		if( result == -1 )
		{
			EWF_TEST_ASSERT_IS_NOT_NULL( "error", error );
			libcerror_error_free( &error );
		}
		else
		{
			libewf_handle_close( handle, NULL );
		}
		libewf_handle_free( &handle, NULL );
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	for( filename_index = 0;
	     filename_index < number_of_glob_filenames;
	     filename_index++ )
	{
		remove( glob_filenames[ filename_index ] );
	}
	libewf_glob_free( glob_filenames, number_of_glob_filenames, NULL );
	glob_filenames           = NULL;
	number_of_glob_filenames = 0;

	/* 4. Test multi-segment EWF2 (V2_ENCASE7) write, glob, open, read, and close
	 */
	result = libewf_handle_initialize( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	filenames[ 0 ] = (char *) "ewf_test_handle_mseg2";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_V2_ENCASE7,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_NONE,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_maximum_segment_size(
	          handle,
	          131072,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_media_size(
	          handle,
	          262144,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_utf8_header_value(
	          handle,
	          (uint8_t *) "description",
	          11,
	          (uint8_t *) "V2 multi-segment",
	          16,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_md5_hash( handle, md5_hash, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_set_sha1_hash( handle, sha1_hash, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	for( chunk_index = 0;
	     chunk_index < 4;
	     chunk_index++ )
	{
		write_count = libewf_handle_write_buffer(
		               handle,
		               write_buffer,
		               65536,
		               &error );
		EWF_TEST_ASSERT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) 65536 );
	}
	write_count = libewf_handle_write_finalize( handle, &error );
	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE( "write_count", write_count, (ssize_t) -1 );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_glob(
	          "ewf_test_handle_mseg2.Ex01",
	          26,
	          LIBEWF_FORMAT_UNKNOWN,
	          &glob_filenames,
	          &number_of_glob_filenames,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EWF_TEST_ASSERT_GREATER_THAN_INT( "number_of_glob_filenames", number_of_glob_filenames, 1 );

	result = libewf_handle_initialize( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_open(
	          handle,
	          glob_filenames,
	          number_of_glob_filenames,
	          LIBEWF_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	read_count = libewf_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              65536,
	              131072,
	              &error );
	EWF_TEST_ASSERT_EQUAL_SSIZE( "read_count", read_count, (ssize_t) 65536 );

	result = libewf_handle_get_sha1_hash( handle, sha1_hash, 20, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	for( filename_index = 0;
	     filename_index < number_of_glob_filenames;
	     filename_index++ )
	{
		remove( glob_filenames[ filename_index ] );
	}
	libewf_glob_free( glob_filenames, number_of_glob_filenames, NULL );
	glob_filenames           = NULL;
	number_of_glob_filenames = 0;

	/* 5. Test EWFX xhash parsing and handle_open error cases
	 */
	result = ewf_test_handle_create_test_image(
	          "ewf_test_handle_ewfx",
	          LIBEWF_FORMAT_EWFX,
	          LIBEWF_COMPRESSION_FAST,
	          0,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_initialize( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	filenames[ 0 ] = (char *) "ewf_test_handle_ewfx.e01";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_get_md5_hash( handle, md5_hash, 16, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libewf_handle_get_sha1_hash( handle, sha1_hash, 20, &error );
	EWF_TEST_ASSERT_NOT_EQUAL_INT( "result", result, -1 );

	result = libewf_handle_get_number_of_hash_values( handle, &state, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Opening an already-open handle should fail
	 */
	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Closing an already-closed handle succeeds with 0
	 */
	result = libewf_handle_close( handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 0 );
	EWF_TEST_ASSERT_IS_NULL( "error", error );

	/* Opening non-existent file should fail
	 */
	filenames[ 0 ] = (char *) "ewf_test_handle_does_not_exist.E01";

	result = libewf_handle_open(
	          handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_READ,
	          &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = libewf_handle_free( &handle, &error );
	EWF_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	remove( "ewf_test_handle_ewfx.e01" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( glob_filenames != NULL )
	{
		for( filename_index = 0;
		     filename_index < number_of_glob_filenames;
		     filename_index++ )
		{
			remove(
			 glob_filenames[ filename_index ] );
		}
		libewf_glob_free(
		 glob_filenames,
		 number_of_glob_filenames,
		 NULL );
	}
	remove( "ewf_test_handle_empty.E01" );
	remove( "ewf_test_handle_unaligned.E01" );
	remove( "ewf_test_handle_ewfx.e01" );

	return( 0 );
}

#endif /* defined( HAVE_WRITE_SUPPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libewf_handle_t *handle          = NULL;
	system_character_t **filenames   = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
#if defined( HAVE_WRITE_SUPPORT )
	int created_temp_source          = 0;
#endif
	int filename_index               = 0;
	int number_of_filenames          = 0;
	int result                       = 0;

	while( ( option = ewf_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( EWF_TEST_HANDLE_VERBOSE )
	libewf_notify_set_verbose(
	 1 );
	libewf_notify_set_stream(
	 stderr,
	 NULL );
#endif

	EWF_TEST_RUN(
	 "libewf_handle_initialize",
	 ewf_test_handle_initialize );

	EWF_TEST_RUN(
	 "libewf_handle_free",
	 ewf_test_handle_free );

	EWF_TEST_RUN(
	 "libewf_handle_clone",
	 ewf_test_handle_clone );

#if defined( HAVE_WRITE_SUPPORT )

	EWF_TEST_RUN(
	 "libewf_handle_write_and_properties",
	 ewf_test_handle_write_and_properties );

	EWF_TEST_RUN(
	 "libewf_handle_formats",
	 ewf_test_handle_formats );

	EWF_TEST_RUN(
	 "libewf_handle_write_resume",
	 ewf_test_handle_write_resume );

	EWF_TEST_RUN(
	 "libewf_handle_multisegment_and_edge_cases",
	 ewf_test_handle_multisegment_and_edge_cases );

#else

	EWF_TEST_RUN(
	 "libewf_handle_open_write_unsupported",
	 ewf_test_handle_open_write_unsupported );

#endif /* defined( HAVE_WRITE_SUPPORT ) */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "libewf_handle_single_files_paths",
	 ewf_test_handle_single_files_paths );

#if defined( HAVE_WRITE_SUPPORT )

	EWF_TEST_RUN(
	 "libewf_handle_streaming_and_file_entry_read",
	 ewf_test_handle_streaming_and_file_entry_read );

#endif /* defined( HAVE_WRITE_SUPPORT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
#if defined( HAVE_WRITE_SUPPORT )
	if( source == NULL )
	{
		result = ewf_test_handle_create_test_image(
		          "ewf_test_handle_tmp_src",
		          LIBEWF_FORMAT_ENCASE6,
		          LIBEWF_COMPRESSION_FAST,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		source              = _SYSTEM_STRING( "ewf_test_handle_tmp_src.E01" );
		created_temp_source = 1;
	}
#endif
	if( source != NULL )
	{
		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libewf_glob_wide(
		          source,
		          string_length,
		          LIBEWF_FORMAT_UNKNOWN,
		          &filenames,
		          &number_of_filenames,
		          &error );
#else
		result = libewf_glob(
		          source,
		          string_length,
		          LIBEWF_FORMAT_UNKNOWN,
		          &filenames,
		          &number_of_filenames,
		          &error );
#endif

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "filenames",
		 filenames );

		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_filenames",
		 number_of_filenames,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_initialize(
		          &file_io_pool,
		          number_of_filenames,
		          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_pool",
		 file_io_pool );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		for( filename_index = 0;
		     filename_index < number_of_filenames;
		     filename_index++ )
		{
			result = libbfio_file_initialize(
			          &file_io_handle,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "file_io_handle",
			 file_io_handle );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			string_length = system_string_length(
			                 filenames[ filename_index ] );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
			result = libbfio_file_set_name_wide(
			          file_io_handle,
			          filenames[ filename_index ],
			          string_length,
			          &error );
#else
			result = libbfio_file_set_name(
			          file_io_handle,
			          filenames[ filename_index ],
			          string_length,
			          &error );
#endif
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libbfio_pool_set_handle(
			          file_io_pool,
			          filename_index,
			          file_io_handle,
			          LIBBFIO_OPEN_READ,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			file_io_handle = NULL;
		}
		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_open",
		 ewf_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_open_wide",
		 ewf_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_open_file_io_pool",
		 ewf_test_handle_open_file_io_pool,
		 source );

		EWF_TEST_RUN(
		 "libewf_handle_close",
		 ewf_test_handle_close );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_open_close",
		 ewf_test_handle_open_close,
		 source );

		/* Initialize handle for tests
		 */
		result = ewf_test_handle_open_source(
		          &handle,
		          file_io_pool,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_signal_abort",
		 ewf_test_handle_signal_abort,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_open_read_segment_file_section_data
		 */

		/* TODO: add tests for libewf_internal_handle_open_read_segment_files
		 */

		/* TODO: add tests for libewf_internal_handle_open_file_io_pool
		 */

		/* TODO: add tests for libewf_internal_handle_read_buffer_from_file_io_pool
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_read_buffer",
		 ewf_test_handle_read_buffer,
		 handle );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_read_buffer_at_offset",
		 ewf_test_handle_read_buffer_at_offset,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_write_buffer_to_file_io_pool
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_write_buffer
		 */

		/* TODO: add tests for libewf_handle_write_buffer_at_offset
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_data_chunk",
		 ewf_test_handle_get_data_chunk,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_read_data_chunk_from_file_io_pool
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_read_data_chunk
		 */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_write_data_chunk_to_file_io_pool
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_write_data_chunk
		 */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_write_finalize_file_io_pool
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_write_finalize
		 */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_seek_offset
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_seek_offset",
		 ewf_test_handle_seek_offset,
		 handle );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_offset",
		 ewf_test_handle_get_offset,
		 handle );

		/* TODO: add tests for libewf_handle_set_maximum_number_of_open_handles
		 */

		/* TODO: add tests for libewf_handle_segment_files_corrupted
		 */

		/* TODO: add tests for libewf_handle_segment_files_encrypted
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_segment_filename_size",
		 ewf_test_handle_get_segment_filename_size,
		 handle );

		/* TODO: add tests for libewf_handle_get_segment_filename
		 */

		/* TODO: add tests for libewf_handle_set_segment_filename
		 */

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_segment_filename_size_wide",
		 ewf_test_handle_get_segment_filename_size_wide,
		 handle );

		/* TODO: add tests for libewf_handle_get_segment_filename_wide
		 */

		/* TODO: add tests for libewf_handle_set_segment_filename_wide
		 */

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_maximum_segment_size",
		 ewf_test_handle_get_maximum_segment_size,
		 handle );

		/* TODO: add tests for libewf_handle_set_maximum_segment_size
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_filename_size",
		 ewf_test_handle_get_filename_size,
		 handle );

		/* TODO: add tests for libewf_handle_get_filename
		 */

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_filename_size_wide",
		 ewf_test_handle_get_filename_size_wide,
		 handle );

		/* TODO: add tests for libewf_handle_get_filename_wide
		 */

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_get_file_io_handle
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_file_io_handle",
		 ewf_test_handle_get_file_io_handle,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_get_media_values
		 */

		/* TODO: add tests for libewf_internal_handle_set_media_values
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_root_file_entry",
		 ewf_test_handle_get_root_file_entry,
		 handle );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_get_file_entry_by_utf8_path
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_get_file_entry_by_utf8_path
		 */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_get_file_entry_by_utf16_path
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		/* TODO: add tests for libewf_handle_get_file_entry_by_utf16_path
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_sectors_per_chunk",
		 ewf_test_handle_get_sectors_per_chunk,
		 handle );

		/* TODO: add tests for libewf_handle_set_sectors_per_chunk
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_bytes_per_sector",
		 ewf_test_handle_get_bytes_per_sector,
		 handle );

		/* TODO: add tests for libewf_handle_set_bytes_per_sector
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_sectors",
		 ewf_test_handle_get_number_of_sectors,
		 handle );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_chunk_size",
		 ewf_test_handle_get_chunk_size,
		 handle );

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_error_granularity",
		 ewf_test_handle_get_error_granularity,
		 handle );

		/* TODO: add tests for libewf_handle_set_error_granularity
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_compression_method",
		 ewf_test_handle_get_compression_method,
		 handle );

		/* TODO: add tests for libewf_handle_set_compression_method
		 */

		/* TODO: add tests for libewf_handle_get_compression_values
		 */

		/* TODO: add tests for libewf_handle_set_compression_values
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_media_size",
		 ewf_test_handle_get_media_size,
		 handle );

		/* TODO: add tests for libewf_handle_set_media_size
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_media_type",
		 ewf_test_handle_get_media_type,
		 handle );

		/* TODO: add tests for libewf_handle_set_media_type
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_media_flags",
		 ewf_test_handle_get_media_flags,
		 handle );

		/* TODO: add tests for libewf_handle_set_media_flags
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_format",
		 ewf_test_handle_get_format,
		 handle );

		/* TODO: add tests for libewf_handle_set_format
		 */

		/* TODO: add tests for libewf_handle_get_segment_file_version
		 */

		/* TODO: add tests for libewf_handle_get_segment_file_set_identifier
		 */

		/* TODO: add tests for libewf_handle_set_segment_file_set_identifier
		 */

		/* TODO: add tests for libewf_handle_get_md5_hash
		 */

		/* TODO: add tests for libewf_handle_set_md5_hash
		 */

		/* TODO: add tests for libewf_handle_get_sha1_hash
		 */

		/* TODO: add tests for libewf_handle_set_sha1_hash
		 */

		/* TODO: add tests for libewf_handle_set_read_zero_chunk_on_error
		 */

		/* TODO: add tests for libewf_handle_copy_media_values
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_acquiry_errors",
		 ewf_test_handle_get_number_of_acquiry_errors,
		 handle );

		/* TODO: add tests for libewf_handle_get_acquiry_error
		 */

		/* TODO: add tests for libewf_handle_append_acquiry_error
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_checksum_errors",
		 ewf_test_handle_get_number_of_checksum_errors,
		 handle );

		/* TODO: add tests for libewf_handle_get_checksum_error
		 */

		/* TODO: add tests for libewf_handle_append_checksum_error
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_sessions",
		 ewf_test_handle_get_number_of_sessions,
		 handle );

		/* TODO: add tests for libewf_handle_get_session
		 */

		/* TODO: add tests for libewf_handle_append_session
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_tracks",
		 ewf_test_handle_get_number_of_tracks,
		 handle );

		/* TODO: add tests for libewf_handle_get_track
		 */

		/* TODO: add tests for libewf_handle_append_track
		 */

		/* TODO: add tests for libewf_handle_get_header_codepage
		 */

		/* TODO: add tests for libewf_handle_set_header_codepage
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_header_values_date_format",
		 ewf_test_handle_get_header_values_date_format,
		 handle );

		/* TODO: add tests for libewf_handle_set_header_values_date_format
		 */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_header_values",
		 ewf_test_handle_get_number_of_header_values,
		 handle );

		/* TODO: add tests for libewf_handle_get_header_value_identifier_size
		 */

		/* TODO: add tests for libewf_handle_get_header_value_identifier
		 */

		/* TODO: add tests for libewf_handle_get_utf8_header_value_size
		 */

		/* TODO: add tests for libewf_handle_get_utf8_header_value
		 */

		/* TODO: add tests for libewf_handle_set_utf8_header_value
		 */

		/* TODO: add tests for libewf_handle_get_utf16_header_value_size
		 */

		/* TODO: add tests for libewf_handle_get_utf16_header_value
		 */

		/* TODO: add tests for libewf_handle_set_utf16_header_value
		 */

		/* TODO: add tests for libewf_handle_copy_header_values
		 */

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

		/* TODO: add tests for libewf_internal_handle_parse_hash_values
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_get_number_of_hash_values",
		 ewf_test_handle_get_number_of_hash_values,
		 handle );

#if defined( HAVE_WRITE_SUPPORT )

		EWF_TEST_RUN_WITH_ARGS(
		 "libewf_handle_property_error_cases",
		 ewf_test_handle_property_error_cases,
		 handle );

#endif /* defined( HAVE_WRITE_SUPPORT ) */

		/* TODO: add tests for libewf_handle_get_hash_value_identifier_size
		 */

		/* TODO: add tests for libewf_handle_get_hash_value_identifier
		 */

		/* TODO: add tests for libewf_handle_get_utf8_hash_value_size
		 */

		/* TODO: add tests for libewf_handle_get_utf8_hash_value
		 */

		/* TODO: add tests for libewf_handle_set_utf8_hash_value
		 */

		/* TODO: add tests for libewf_handle_get_utf16_hash_value_size
		 */

		/* TODO: add tests for libewf_handle_get_utf16_hash_value
		 */

		/* TODO: add tests for libewf_handle_set_utf16_hash_value
		 */

		/* Clean up
		 */
		result = ewf_test_handle_close_source(
		          &handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_free(
		          &file_io_pool,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "file_io_pool",
		 file_io_pool );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libewf_glob_wide_free(
		          filenames,
		          number_of_filenames,
		          &error );
#else
		result = libewf_glob_free(
		          filenames,
		          number_of_filenames,
		          &error );
#endif

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_WRITE_SUPPORT )
	if( created_temp_source != 0 )
	{
		remove(
		 "ewf_test_handle_tmp_src.E01" );
	}
#endif
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( HAVE_WRITE_SUPPORT )
	if( created_temp_source != 0 )
	{
		remove(
		 "ewf_test_handle_tmp_src.E01" );
	}
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( filenames != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		libewf_glob_wide_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#else
		libewf_glob_free(
		 filenames,
		 number_of_filenames,
		 NULL );
#endif
	}
	return( EXIT_FAILURE );
}

