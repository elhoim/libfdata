/*
 * Library range_list type test program
 *
 * Copyright (C) 2010-2027, Joachim Metz <joachim.metz@gmail.com>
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

#include "fdata_test_libcerror.h"
#include "fdata_test_libfdata.h"
#include "fdata_test_macros.h"
#include "fdata_test_memory.h"
#include "fdata_test_unused.h"

#include "../libfdata/libfdata_list.h"
#include "../libfdata/libfdata_list_element.h"
#include "../libfdata/libfdata_range_list.h"

int fdata_test_range_list_data_handle_free_function_return_value   = 1;
int fdata_test_range_list_data_handle_clone_function_return_value  = 1;
int fdata_test_range_list_element_value_free_function_return_value = 1;

#if defined( HAVE_FDATA_TEST_MEMORY )

int fdata_test_range_list_data_handle_clone_value = 0;
int fdata_test_range_list_data_handle_clone_count = 0;
int fdata_test_range_list_data_handle_free_count  = 0;

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

/* Test data handle free function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_data_handle_free_function(
     intptr_t **data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_range_list_data_handle_free_function_return_value );
}

/* Test data handle clone function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_data_handle_clone_function(
     intptr_t **destination_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     intptr_t *source_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( destination_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( source_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_range_list_data_handle_clone_function_return_value );
}

/* Test element value free function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_element_value_free_function(
     intptr_t **element_value FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( element_value )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_range_list_element_value_free_function_return_value );
}

/* Reads element data
 * Callback function for the range_list
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_read_element_data(
     intptr_t *data_handle,
     intptr_t *file_io_handle,
     libfdata_list_element_t *list_element,
     libfdata_cache_t *cache,
     int element_data_file_index,
     off64_t element_data_offset,
     size64_t element_data_size,
     uint32_t element_data_flags,
     uint8_t read_flags,
     libcerror_error_t **error )
{
	uint8_t *element_value = NULL;
	static char *function  = "fdata_test_range_list_read_element_data";
	uint32_t element_index = 0;

	if( data_handle != NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid data handle.",
		 function );

		return( -1 );
	}
	if( element_data_file_index != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid element data file index value out of bounds.",
		 function );

		return( -1 );
	}
	if( ( element_data_offset < 1024 )
	 || ( element_data_offset >= ( 1024 + 2048 ) ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid element data offset value out of bounds.",
		 function );

		return( -1 );
	}
	if( element_data_size != 128 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid element data size value out of bounds.",
		 function );

		return( -1 );
	}
	if( element_data_flags != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid element data flags value out of bounds.",
		 function );

		return( -1 );
	}
	if( read_flags != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid read flags value out of bounds.",
		 function );

		return( -1 );
	}
	element_value = (uint8_t *) memory_allocate(
	                             4 * sizeof( uint8_t ) );

	if( element_value == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create element value.",
		 function );

		goto on_error;
	}
	element_index = (uint32_t) ( ( element_data_offset - 1024 ) / element_data_size );

	byte_stream_copy_from_uint32_little_endian(
	 element_value,
	 element_index );

	if( libfdata_list_element_set_element_value(
	     list_element,
	     file_io_handle,
	     cache,
	     (intptr_t *) element_value,
	     (int (*)(intptr_t **, libcerror_error_t **)) &fdata_test_range_list_element_value_free_function,
	     LIBFDATA_LIST_ELEMENT_VALUE_FLAG_MANAGED,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set list element value.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( element_value != NULL )
	{
		memory_free(
		 element_value );
	}
	return( -1 );
}

/* Tests the libfdata_range_list_initialize function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	int result                        = 0;

#if defined( HAVE_FDATA_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 2;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_initialize(
	          NULL,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	range_list = (libfdata_range_list_t *) 0x12345678UL;

	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	range_list = NULL;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0xff,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FDATA_TEST_MEMORY )

	/* 1 fail in memory_allocate_structure
	 * 2 fail in memory_allocate of libcdata_range_list_initialize
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_range_list_initialize with malloc failing
		 */
		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_range_list_initialize(
		          &range_list,
		          NULL,
		          &fdata_test_range_list_data_handle_free_function,
		          &fdata_test_range_list_data_handle_clone_function,
		          &fdata_test_range_list_read_element_data,
		          NULL,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;

			if( range_list != NULL )
			{
				libfdata_range_list_free(
				 &range_list,
				 NULL );
			}
		}
		else
		{
			FDATA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FDATA_TEST_ASSERT_IS_NULL(
			 "range_list",
			 range_list );

			FDATA_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* 1 fail in memset after memory_allocate_structure
	 */
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_range_list_initialize with memset failing
		 */
		fdata_test_memset_attempts_before_fail = test_number;

		result = libfdata_range_list_initialize(
		          &range_list,
		          NULL,
		          &fdata_test_range_list_data_handle_free_function,
		          &fdata_test_range_list_data_handle_clone_function,
		          &fdata_test_range_list_read_element_data,
		          NULL,
		          0,
		          &error );

		if( fdata_test_memset_attempts_before_fail != -1 )
		{
			fdata_test_memset_attempts_before_fail = -1;

			if( range_list != NULL )
			{
				libfdata_range_list_free(
				 &range_list,
				 NULL );
			}
		}
		else
		{
			FDATA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FDATA_TEST_ASSERT_IS_NULL(
			 "range_list",
			 range_list );

			FDATA_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_free function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_free(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	int data_handle_value             = 1;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_free(
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing free_data_handle
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          (intptr_t *) &data_handle_value,
	          NULL,
	          NULL,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Failing free_data_handle
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fdata_test_range_list_data_handle_free_function_return_value = -1;

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	fdata_test_range_list_data_handle_free_function_return_value = 1;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	fdata_test_range_list_data_handle_free_function_return_value = 1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_clone function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_clone(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfdata_range_list_t *destination_range_list = NULL;
	libfdata_range_list_t *source_range_list      = NULL;
	int data_handle_value                         = 1;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &source_range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "source_range_list",
	 source_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfdata_range_list_clone with initialized range_list
	 */
	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_free(
	          &destination_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfdata_range_list_clone with non-initialized range_list
	 */
	result = libfdata_range_list_clone(
	          &destination_range_list,
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_clone(
	          NULL,
	          source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	destination_range_list = (libfdata_range_list_t *) 0x12345678UL;

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	destination_range_list = NULL;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FDATA_TEST_MEMORY )

	/* Test libfdata_range_list_clone with malloc failing
	 */
	fdata_test_malloc_attempts_before_fail = 0;

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	if( fdata_test_malloc_attempts_before_fail != -1 )
	{
		fdata_test_malloc_attempts_before_fail = -1;

		if( destination_range_list != NULL )
		{
			libfdata_range_list_free(
			 &destination_range_list,
			 &error );
		}
	}
	else
	{
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NULL(
		 "destination_range_list",
		 destination_range_list );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfdata_range_list_clone with memset failing
	 */
	fdata_test_memset_attempts_before_fail = 0;

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	if( fdata_test_memset_attempts_before_fail != -1 )
	{
		fdata_test_memset_attempts_before_fail = -1;

		if( destination_range_list != NULL )
		{
			libfdata_range_list_free(
			 &destination_range_list,
			 &error );
		}
	}
	else
	{
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NULL(
		 "destination_range_list",
		 destination_range_list );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "source_range_list",
	 source_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test clone with data_handle and elements
	 */
	result = libfdata_range_list_initialize(
	          &source_range_list,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          source_range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_range_list",
	 destination_range_list );

	result = libfdata_range_list_free(
	          &destination_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Failing clone_data_handle
	 */
	fdata_test_range_list_data_handle_clone_function_return_value = -1;

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	fdata_test_range_list_data_handle_clone_function_return_value = 1;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_free(
	          &source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing free_data_handle
	 */
	result = libfdata_range_list_initialize(
	          &source_range_list,
	          (intptr_t *) &data_handle_value,
	          NULL,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_free(
	          &source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing clone_data_handle
	 */
	result = libfdata_range_list_initialize(
	          &source_range_list,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_range_list_data_handle_free_function,
	          NULL,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_clone(
	          &destination_range_list,
	          source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_free(
	          &source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	return( 1 );

on_error:
	fdata_test_range_list_data_handle_clone_function_return_value = 1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_range_list != NULL )
	{
		libfdata_range_list_free(
		 &destination_range_list,
		 NULL );
	}
	if( source_range_list != NULL )
	{
		libfdata_range_list_free(
		 &source_range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_empty function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_empty(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_range_list_empty(
	          range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_empty(
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_get_list_element_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_get_list_element_at_offset(
     void )
{
	libcerror_error_t *error              = NULL;
	libfdata_list_element_t *list_element = NULL;
	libfdata_range_list_t *range_list     = NULL;
	off64_t element_data_offset           = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          512,
	          &element_data_offset,
	          &list_element,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "element_data_offset",
	 (int64_t) element_data_offset,
	 (int64_t) 512 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "list_element",
	 list_element );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	list_element = NULL;

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          4096,
	          &element_data_offset,
	          &list_element,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_get_list_element_at_offset(
	          NULL,
	          0,
	          &element_data_offset,
	          &list_element,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          0,
	          NULL,
	          &list_element,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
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
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_get_element_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_get_element_at_offset(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	size64_t element_size             = 0;
	off64_t element_data_offset       = 0;
	off64_t element_offset            = 0;
	uint32_t element_flags            = 0;
	int element_file_index            = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfdata_range_list_get_element_at_offset(
	          range_list,
	          256,
	          &element_data_offset,
	          &element_file_index,
	          &element_offset,
	          &element_size,
	          &element_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "element_data_offset",
	 (int64_t) element_data_offset,
	 (int64_t) 256 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "element_file_index",
	 element_file_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "element_offset",
	 (int64_t) element_offset,
	 (int64_t) 1024 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "element_size",
	 (uint64_t) element_size,
	 (uint64_t) 128 );

	FDATA_TEST_ASSERT_EQUAL_UINT32(
	 "element_flags",
	 element_flags,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_get_element_at_offset(
	          range_list,
	          4096,
	          &element_data_offset,
	          &element_file_index,
	          &element_offset,
	          &element_size,
	          &element_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_get_element_at_offset(
	          NULL,
	          0,
	          &element_data_offset,
	          &element_file_index,
	          &element_offset,
	          &element_size,
	          &element_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_get_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          NULL,
	          &element_offset,
	          &element_size,
	          &element_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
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
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_insert_element function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_insert_element(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Insert second non-adjacent range
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          3072,
	          1024,
	          1,
	          1152,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Update existing element at exact same offset and size
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1280,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_insert_element(
	          NULL,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_insert_element(
	          range_list,
	          -1,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          (size64_t) INT64_MAX + 1,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Offset inside existing range (element_data_offset != 0)
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          512,
	          512,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Existing offset with mismatched mapped size
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          1024,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Existing offset with invalid element_file_index
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          -1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* New offset with invalid element_file_index
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          8192,
	          2048,
	          -1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Overlapping range triggers libcdata_range_list_insert_range failure
	 */
	result = libfdata_range_list_insert_element(
	          range_list,
	          6144,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          range_list,
	          5120,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_get_element_value_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_get_element_value_at_offset(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_cache_t *cache           = NULL;
	libfdata_range_list_t *range_list = NULL;
	intptr_t *element_value           = NULL;
	off64_t element_data_offset       = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfdata_cache_initialize(
	          &cache,
	          16,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	element_value = NULL;

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          &element_data_offset,
	          &element_value,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "element_value",
	 element_value );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 element_value );

	element_value = NULL;

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          (libfdata_cache_t *) cache,
	          4096,
	          &element_data_offset,
	          &element_value,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "element_value",
	 element_value );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 element_value );

	element_value = NULL;

	/* Test error cases
	 */
	result = libfdata_range_list_get_element_value_at_offset(
	          NULL,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          &element_data_offset,
	          &element_value,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          NULL,
	          &element_value,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0,
	          &element_data_offset,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_cache_free(
	          &cache,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfdata_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_set_element_value_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_set_element_value_at_offset(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_cache_t *cache           = NULL;
	libfdata_range_list_t *range_list = NULL;
	int result                        = 0;
	int value1                        = 1;

	/* Initialize test
	 */
	result = libfdata_cache_initialize(
	          &cache,
	          16,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          &fdata_test_range_list_data_handle_free_function,
	          &fdata_test_range_list_data_handle_clone_function,
	          &fdata_test_range_list_read_element_data,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          2048,
	          1,
	          1024,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfdata_range_list_set_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          0,
	          (intptr_t *) &value1,
	          &fdata_test_range_list_element_value_free_function,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_set_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          4096,
	          (intptr_t *) &value1,
	          &fdata_test_range_list_element_value_free_function,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_range_list_set_element_value_at_offset(
	          NULL,
	          NULL,
	          cache,
	          0,
	          (intptr_t *) &value1,
	          &fdata_test_range_list_element_value_free_function,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_range_list_set_element_value_at_offset(
	          range_list,
	          NULL,
	          NULL,
	          0,
	          (intptr_t *) &value1,
	          &fdata_test_range_list_element_value_free_function,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_cache_free(
	          &cache,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfdata_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_FDATA_TEST_MEMORY )

/* Test data handle free function that counts the frees of a cloned data handle
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_data_handle_free_function_count(
     intptr_t **data_handle,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( *data_handle == (intptr_t *) &fdata_test_range_list_data_handle_clone_value )
	{
		fdata_test_range_list_data_handle_free_count++;
	}
	*data_handle = NULL;

	return( 1 );
}

/* Test data handle clone function that sets the destination data handle
 * Returns 1 if successful or -1 on error
 */
int fdata_test_range_list_data_handle_clone_function_copy(
     intptr_t **destination_data_handle,
     intptr_t *source_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( source_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	*destination_data_handle = (intptr_t *) &fdata_test_range_list_data_handle_clone_value;

	fdata_test_range_list_data_handle_clone_count++;

	return( 1 );
}

/* Tests the libfdata_range_list_clone function with failing memory allocations
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_clone_memory_failure(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfdata_range_list_t *destination_range_list = NULL;
	libfdata_range_list_t *source_range_list      = NULL;
	int data_handle_value                         = 1;
	int result                                    = 0;
	int test_number                               = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &source_range_list,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_range_list_data_handle_free_function_count,
	          &fdata_test_range_list_data_handle_clone_function_copy,
	          NULL,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          source_range_list,
	          0,
	          1024,
	          1,
	          0,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_insert_element(
	          source_range_list,
	          4096,
	          1024,
	          1,
	          4096,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Fail every memory allocation of the clone in turn
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		fdata_test_range_list_data_handle_clone_count = 0;
		fdata_test_range_list_data_handle_free_count  = 0;
		fdata_test_malloc_attempts_before_fail        = test_number;

		result = libfdata_range_list_clone(
		          &destination_range_list,
		          source_range_list,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;

			break;
		}
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NULL(
		 "destination_range_list",
		 destination_range_list );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		/* Every cloned data handle is freed
		 */
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "fdata_test_range_list_data_handle_free_count",
		 fdata_test_range_list_data_handle_free_count,
		 fdata_test_range_list_data_handle_clone_count );
	}
	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_range_list",
	 destination_range_list );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfdata_range_list_free(
	          &destination_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_free(
	          &source_range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fdata_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_range_list != NULL )
	{
		libfdata_range_list_free(
		 &destination_range_list,
		 NULL );
	}
	if( source_range_list != NULL )
	{
		libfdata_range_list_free(
		 &source_range_list,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_range_list_insert_element function with failing memory allocations
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_insert_element_memory_failure(
     void )
{
	libcerror_error_t *error          = NULL;
	libfdata_range_list_t *range_list = NULL;
	off64_t element_data_offset       = 0;
	off64_t element_offset            = 0;
	size64_t element_size             = 0;
	uint32_t element_flags            = 0;
	int element_file_index            = 0;
	int result                        = 0;
	int test_number                   = 0;

	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		result = libfdata_range_list_initialize(
		          &range_list,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_range_list_insert_element(
		          range_list,
		          0,
		          64,
		          1,
		          1024,
		          64,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;

			break;
		}
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfdata_range_list_get_element_at_offset(
		          range_list,
		          0,
		          &element_data_offset,
		          &element_file_index,
		          &element_offset,
		          &element_size,
		          &element_flags,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libfdata_range_list_free(
		          &range_list,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_range_list_get_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          &element_file_index,
	          &element_offset,
	          &element_size,
	          &element_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "element_offset",
	 (int64_t) element_offset,
	 (int64_t) 1024 );

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fdata_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

/* Tests the libfdata_range_list functions with an inconsistent internal state
 * Returns 1 if successful or 0 if not
 */
int fdata_test_range_list_internal_errors(
     void )
{
	libcdata_array_t *mapped_ranges_array      = NULL;
	libcdata_range_list_t *elements_range_list = NULL;
	libcerror_error_t *error                   = NULL;
	libfdata_cache_t *cache                    = NULL;
	libfdata_list_element_t *element           = NULL;
	libfdata_list_t *element_list              = NULL;
	libfdata_range_list_t *range_list          = NULL;
	intptr_t *element_value                    = NULL;
	off64_t element_data_offset                = 0;
	size64_t saved_size                        = 0;
	uint8_t saved_flags                        = 0;
	uint8_t saved_list_flags                   = 0;
	int result                                 = 0;
	int value                                  = 0;

	/* Initialize test
	 */
	result = libfdata_range_list_initialize(
	          &range_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_cache_initialize(
	          &cache,
	          4,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          64,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          &element,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	element_list = ( (libfdata_internal_list_element_t *) element )->list;

	/* Range list is missing in libfdata_range_list_empty
	 */
	elements_range_list = ( (libfdata_internal_range_list_t *) range_list )->elements_range_list;
	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = NULL;

	result = libfdata_range_list_empty(
	          range_list,
	          &error );

	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = elements_range_list;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Range list is missing in libfdata_range_list_get_list_element_at_offset
	 */
	elements_range_list = ( (libfdata_internal_range_list_t *) range_list )->elements_range_list;
	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = NULL;

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          &element,
	          &error );

	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = elements_range_list;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Range list is missing in libfdata_range_list_get_element_value_at_offset
	 */
	elements_range_list = ( (libfdata_internal_range_list_t *) range_list )->elements_range_list;
	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = NULL;

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          0,
	          &element_data_offset,
	          &element_value,
	          0,
	          &error );

	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = elements_range_list;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Range list is missing in libfdata_range_list_set_element_value_at_offset
	 */
	elements_range_list = ( (libfdata_internal_range_list_t *) range_list )->elements_range_list;
	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = NULL;

	result = libfdata_range_list_set_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          0,
	          (intptr_t *) &value,
	          NULL,
	          0,
	          &error );

	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = elements_range_list;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Range list is missing in libfdata_range_list_insert_element
	 */
	elements_range_list = ( (libfdata_internal_range_list_t *) range_list )->elements_range_list;
	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = NULL;

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          64,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	( (libfdata_internal_range_list_t *) range_list )->elements_range_list = elements_range_list;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* List does not contain the element in libfdata_range_list_get_list_element_at_offset
	 */
	saved_size = ( (libfdata_internal_list_t *) element_list )->size;
	( (libfdata_internal_list_t *) element_list )->size = 0;

	result = libfdata_range_list_get_list_element_at_offset(
	          range_list,
	          0,
	          &element_data_offset,
	          &element,
	          &error );

	( (libfdata_internal_list_t *) element_list )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* List does not contain the element in libfdata_range_list_get_element_value_at_offset
	 */
	saved_size = ( (libfdata_internal_list_t *) element_list )->size;
	( (libfdata_internal_list_t *) element_list )->size = 0;

	result = libfdata_range_list_get_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          0,
	          &element_data_offset,
	          &element_value,
	          0,
	          &error );

	( (libfdata_internal_list_t *) element_list )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* List does not contain the element in libfdata_range_list_set_element_value_at_offset
	 */
	saved_size = ( (libfdata_internal_list_t *) element_list )->size;
	( (libfdata_internal_list_t *) element_list )->size = 0;

	result = libfdata_range_list_set_element_value_at_offset(
	          range_list,
	          NULL,
	          cache,
	          0,
	          (intptr_t *) &value,
	          NULL,
	          0,
	          &error );

	( (libfdata_internal_list_t *) element_list )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* List does not contain the element when inserting
	 */
	saved_size = ( (libfdata_internal_list_t *) element_list )->size;
	( (libfdata_internal_list_t *) element_list )->size = 0;

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          64,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	( (libfdata_internal_list_t *) element_list )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Element cannot be retrieved from the list when inserting
	 */
	saved_list_flags = ( (libfdata_internal_list_t *) element_list )->flags;
	( (libfdata_internal_list_t *) element_list )->flags |= LIBFDATA_FLAG_CALCULATE_MAPPED_RANGES;

	mapped_ranges_array = ( (libfdata_internal_list_t *) element_list )->mapped_ranges_array;
	( (libfdata_internal_list_t *) element_list )->mapped_ranges_array = NULL;

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          64,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	( (libfdata_internal_list_t *) element_list )->mapped_ranges_array = mapped_ranges_array;
	( (libfdata_internal_list_t *) element_list )->flags = saved_list_flags;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Element has no mapped size when inserting
	 */
	saved_flags = ( (libfdata_internal_list_element_t *) element )->flags;
	( (libfdata_internal_list_element_t *) element )->flags = 0;

	result = libfdata_range_list_insert_element(
	          range_list,
	          0,
	          64,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	( (libfdata_internal_list_element_t *) element )->flags = saved_flags;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The list in the range list cannot free its data handle
	 */
	( (libfdata_internal_list_t *) element_list )->flags           |= LIBFDATA_DATA_HANDLE_FLAG_MANAGED;
	( (libfdata_internal_list_t *) element_list )->data_handle      = (intptr_t *) &value;
	( (libfdata_internal_list_t *) element_list )->free_data_handle = &fdata_test_range_list_data_handle_free_function;
	fdata_test_range_list_data_handle_free_function_return_value    = -1;

	result = libfdata_range_list_free(
	          &range_list,
	          &error );

	fdata_test_range_list_data_handle_free_function_return_value = 1;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	FDATA_TEST_ASSERT_IS_NULL(
	 "range_list",
	 range_list );

	/* Clean up
	 */
	result = libfdata_cache_free(
	          &cache,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fdata_test_range_list_data_handle_free_function_return_value = 1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( range_list != NULL )
	{
		libfdata_range_list_free(
		 &range_list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfdata_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FDATA_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FDATA_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FDATA_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FDATA_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FDATA_TEST_UNREFERENCED_PARAMETER( argc )
	FDATA_TEST_UNREFERENCED_PARAMETER( argv )

	FDATA_TEST_RUN(
	 "libfdata_range_list_initialize",
	 fdata_test_range_list_initialize );

	FDATA_TEST_RUN(
	 "libfdata_range_list_free",
	 fdata_test_range_list_free );

	FDATA_TEST_RUN(
	 "libfdata_range_list_clone",
	 fdata_test_range_list_clone );

	FDATA_TEST_RUN(
	 "libfdata_range_list_empty",
	 fdata_test_range_list_empty );

	FDATA_TEST_RUN(
	 "libfdata_range_list_get_list_element_at_offset",
	 fdata_test_range_list_get_list_element_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_range_list_get_element_at_offset",
	 fdata_test_range_list_get_element_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_range_list_insert_element",
	 fdata_test_range_list_insert_element );

	FDATA_TEST_RUN(
	 "libfdata_range_list_get_element_value_at_offset",
	 fdata_test_range_list_get_element_value_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_range_list_set_element_value_at_offset",
	 fdata_test_range_list_set_element_value_at_offset );

#if defined( HAVE_FDATA_TEST_MEMORY )

	FDATA_TEST_RUN(
	 "libfdata_range_list_clone (memory failure)",
	 fdata_test_range_list_clone_memory_failure );

	FDATA_TEST_RUN(
	 "libfdata_range_list_insert_element (memory failure)",
	 fdata_test_range_list_insert_element_memory_failure );

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

	FDATA_TEST_RUN(
	 "libfdata_range_list functions (internal errors)",
	 fdata_test_range_list_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

