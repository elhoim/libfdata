/*
 * Library stream type test program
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
#include "../libfdata/libfdata_stream.h"

int fdata_test_stream_data_handle_free_function_return_value   = 1;
int fdata_test_stream_data_handle_clone_function_return_value  = 1;
int fdata_test_stream_element_value_free_function_return_value = 1;
int fdata_test_stream_create_segment_return_value              = 1;
int fdata_test_stream_create_segment_fail_after                = -1;
int fdata_test_stream_create_segment_zero_after                = -1;
int fdata_test_stream_read_segment_data_fail_after             = -1;
int fdata_test_stream_write_segment_data_fail_after            = -1;
int fdata_test_stream_seek_segment_offset_fail_after           = -1;

#if defined( HAVE_FDATA_TEST_MEMORY )

int fdata_test_stream_data_handle_clone_value = 0;
int fdata_test_stream_data_handle_clone_count = 0;
int fdata_test_stream_data_handle_free_count  = 0;

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

/* Test create segment callback
 * Returns 1 if successful, 0 if no more segments or -1 on error
 */
int fdata_test_stream_create_segment(
     intptr_t *data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     intptr_t *file_io_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     int segment_index,
     int *segment_file_index,
     off64_t *segment_offset,
     size64_t *segment_size,
     uint32_t *segment_flags,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( file_io_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( fdata_test_stream_create_segment_fail_after == 0 )
	{
		fdata_test_stream_create_segment_fail_after = -1;

		return( -1 );
	}
	else if( fdata_test_stream_create_segment_fail_after > 0 )
	{
		fdata_test_stream_create_segment_fail_after--;
	}
	if( fdata_test_stream_create_segment_zero_after == 0 )
	{
		fdata_test_stream_create_segment_zero_after = -1;

		return( 0 );
	}
	else if( fdata_test_stream_create_segment_zero_after > 0 )
	{
		fdata_test_stream_create_segment_zero_after--;
	}
	if( fdata_test_stream_create_segment_return_value != 1 )
	{
		return( fdata_test_stream_create_segment_return_value );
	}
	*segment_file_index = 1;
	*segment_offset     = (off64_t) ( segment_index * 64 );
	*segment_size       = 64;
	*segment_flags      = 0;

	return( 1 );
}

/* Test read segment data callback
 * Returns the number of bytes read or -1 on error
 */
ssize_t fdata_test_stream_read_segment_data(
         intptr_t *data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         intptr_t *file_io_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         int segment_index,
         int segment_file_index FDATA_TEST_ATTRIBUTE_UNUSED,
         uint8_t *segment_data,
         size_t segment_data_size,
         uint32_t segment_flags FDATA_TEST_ATTRIBUTE_UNUSED,
         uint8_t read_flags FDATA_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( file_io_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_file_index )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_flags )
	FDATA_TEST_UNREFERENCED_PARAMETER( read_flags )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( fdata_test_stream_read_segment_data_fail_after == 0 )
	{
		fdata_test_stream_read_segment_data_fail_after = -1;

		return( -1 );
	}
	else if( fdata_test_stream_read_segment_data_fail_after > 0 )
	{
		fdata_test_stream_read_segment_data_fail_after--;
	}
	if( memory_set(
	     segment_data,
	     (int) ( 0x10 + segment_index ),
	     segment_data_size ) == NULL )
	{
		return( -1 );
	}
	return( (ssize_t) segment_data_size );
}

/* Test write segment data callback
 * Returns the number of bytes written or -1 on error
 */
ssize_t fdata_test_stream_write_segment_data(
         intptr_t *data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         intptr_t *file_io_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         int segment_index FDATA_TEST_ATTRIBUTE_UNUSED,
         int segment_file_index FDATA_TEST_ATTRIBUTE_UNUSED,
         const uint8_t *segment_data FDATA_TEST_ATTRIBUTE_UNUSED,
         size_t segment_data_size,
         uint32_t segment_flags FDATA_TEST_ATTRIBUTE_UNUSED,
         uint8_t write_flags FDATA_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( file_io_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_index )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_file_index )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_data )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_flags )
	FDATA_TEST_UNREFERENCED_PARAMETER( write_flags )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( fdata_test_stream_write_segment_data_fail_after == 0 )
	{
		fdata_test_stream_write_segment_data_fail_after = -1;

		return( -1 );
	}
	else if( fdata_test_stream_write_segment_data_fail_after > 0 )
	{
		fdata_test_stream_write_segment_data_fail_after--;
	}
	return( (ssize_t) segment_data_size );
}

/* Test seek segment offset callback
 * Returns the offset or -1 on error
 */
off64_t fdata_test_stream_seek_segment_offset(
         intptr_t *data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         intptr_t *file_io_handle FDATA_TEST_ATTRIBUTE_UNUSED,
         int segment_index FDATA_TEST_ATTRIBUTE_UNUSED,
         int segment_file_index FDATA_TEST_ATTRIBUTE_UNUSED,
         off64_t segment_offset,
         libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( file_io_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_index )
	FDATA_TEST_UNREFERENCED_PARAMETER( segment_file_index )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( fdata_test_stream_seek_segment_offset_fail_after == 0 )
	{
		fdata_test_stream_seek_segment_offset_fail_after = -1;

		return( -1 );
	}
	else if( fdata_test_stream_seek_segment_offset_fail_after > 0 )
	{
		fdata_test_stream_seek_segment_offset_fail_after--;
	}
	return( segment_offset );
}

/* Test data handle free function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_data_handle_free_function(
     intptr_t **data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_stream_data_handle_free_function_return_value );
}

/* Test data handle clone function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_data_handle_clone_function(
     intptr_t **destination_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     intptr_t *source_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( destination_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( source_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_stream_data_handle_clone_function_return_value );
}

/* Test element value free function
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_element_value_free_function(
     intptr_t **element_value FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( element_value )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	return( fdata_test_stream_element_value_free_function_return_value );
}

/* Tests the libfdata_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfdata_stream_t *stream       = NULL;
	int result                      = 0;

#if defined( HAVE_FDATA_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_initialize(
	          NULL,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          NULL,
	          NULL,
	          NULL,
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

	stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	stream = NULL;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          NULL,
	          NULL,
	          NULL,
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
	 * 2 and 3 fail in memory_allocate of libcdata_array_initialize of segments_array
	 * 4 and 5 fail in memory_allocate of libcdata_array_initialize of mapped_ranges_array
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfdata_stream_initialize with malloc failing
		 */
		fdata_test_malloc_attempts_before_fail = test_number;

		result = libfdata_stream_initialize(
		          &stream,
		          NULL,
		          &fdata_test_stream_data_handle_free_function,
		          &fdata_test_stream_data_handle_clone_function,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          &error );

		if( fdata_test_malloc_attempts_before_fail != -1 )
		{
			fdata_test_malloc_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libfdata_stream_free(
				 &stream,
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
			 "stream",
			 stream );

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
		/* Test libfdata_stream_initialize with memset failing
		 */
		fdata_test_memset_attempts_before_fail = test_number;

		result = libfdata_stream_initialize(
		          &stream,
		          NULL,
		          &fdata_test_stream_data_handle_free_function,
		          &fdata_test_stream_data_handle_clone_function,
		          NULL,
		          NULL,
		          NULL,
		          NULL,
		          0,
		          &error );

		if( fdata_test_memset_attempts_before_fail != -1 )
		{
			fdata_test_memset_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libfdata_stream_free(
				 &stream,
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
			 "stream",
			 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_free function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_free(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int data_handle_value     = 1;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_free(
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
	result = libfdata_stream_initialize(
	          &stream,
	          (intptr_t *) &data_handle_value,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Failing free_data_handle
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fdata_test_stream_data_handle_free_function_return_value = -1;

	result = libfdata_stream_free(
	          &stream,
	          &error );

	fdata_test_stream_data_handle_free_function_return_value = 1;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	fdata_test_stream_data_handle_free_function_return_value = 1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_clone function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_clone(
     void )
{
	libcerror_error_t *error              = NULL;
	libfdata_stream_t *destination_stream = NULL;
	libfdata_stream_t *source_stream      = NULL;
	int data_handle_value                 = 1;
	int result                            = 0;
	int segment_index                     = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &source_stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "source_stream",
	 source_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfdata_stream_clone with initialized stream
	 */
	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &destination_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfdata_stream_clone with non-initialized stream
	 */
	result = libfdata_stream_clone(
	          &destination_stream,
	          NULL,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_clone(
	          NULL,
	          source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	destination_stream = (libfdata_stream_t *) 0x12345678UL;

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	destination_stream = NULL;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FDATA_TEST_MEMORY )

	/* Test libfdata_stream_clone with malloc failing
	 */
	fdata_test_malloc_attempts_before_fail = 0;

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	if( fdata_test_malloc_attempts_before_fail != -1 )
	{
		fdata_test_malloc_attempts_before_fail = -1;

		if( destination_stream != NULL )
		{
			libfdata_stream_free(
			 &destination_stream,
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
		 "destination_stream",
		 destination_stream );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfdata_stream_clone with memset failing
	 */
	fdata_test_memset_attempts_before_fail = 0;

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	if( fdata_test_memset_attempts_before_fail != -1 )
	{
		fdata_test_memset_attempts_before_fail = -1;

		if( destination_stream != NULL )
		{
			libfdata_stream_free(
			 &destination_stream,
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
		 "destination_stream",
		 destination_stream );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "source_stream",
	 source_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test clone with data_handle
	 */
	result = libfdata_stream_initialize(
	          &source_stream,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	result = libfdata_stream_append_segment(
	          source_stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_stream",
	 destination_stream );

	result = libfdata_stream_free(
	          &destination_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Failing clone_data_handle
	 */
	fdata_test_stream_data_handle_clone_function_return_value = -1;

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	fdata_test_stream_data_handle_clone_function_return_value = 1;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing free_data_handle
	 */
	result = libfdata_stream_initialize(
	          &source_stream,
	          (intptr_t *) &data_handle_value,
	          NULL,
	          &fdata_test_stream_data_handle_clone_function,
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

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing clone_data_handle
	 */
	result = libfdata_stream_initialize(
	          &source_stream,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_stream_data_handle_free_function,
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

	result = libfdata_stream_clone(
	          &destination_stream,
	          source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &source_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fdata_test_stream_data_handle_clone_function_return_value = 1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_stream != NULL )
	{
		libfdata_stream_free(
		 &destination_stream,
		 NULL );
	}
	if( source_stream != NULL )
	{
		libfdata_stream_free(
		 &source_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_empty function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_empty(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_stream_empty(
	          stream,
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
	result = libfdata_stream_empty(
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_resize function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_resize(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_stream_resize(
	          stream,
	          10,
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
	result = libfdata_stream_resize(
	          NULL,
	          10,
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

	result = libfdata_stream_resize(
	          stream,
	          -1,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_number_of_segments function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_number_of_segments(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int number_of_segments    = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_stream_get_number_of_segments(
	          stream,
	          &number_of_segments,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize test
	 */
	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_number_of_segments(
	          stream,
	          &number_of_segments,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_get_number_of_segments(
	          NULL,
	          &number_of_segments,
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

	result = libfdata_stream_get_number_of_segments(
	          stream,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_segment_by_index function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_segment_by_index(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	size64_t segment_size     = 0;
	off64_t segment_offset    = 0;
	uint32_t segment_flags    = 0;
	int result                = 0;
	int segment_file_index    = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_segment_by_index(
	          stream,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 (int64_t) segment_offset,
	 (int64_t) 1024 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) 2048 );

	FDATA_TEST_ASSERT_EQUAL_UINT32(
	 "segment_flags",
	 (uint32_t) segment_flags,
	 (uint32_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_get_segment_by_index(
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_stream_get_segment_by_index(
	          stream,
	          -1,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_set_segment_by_index function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_set_segment_by_index(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_resize(
	          stream,
	          1,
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
	result = libfdata_stream_set_segment_by_index(
	          stream,
	          0,
	          0,
	          0,
	          0,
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
	result = libfdata_stream_set_segment_by_index(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = libfdata_stream_set_segment_by_index(
	          stream,
	          -1,
	          0,
	          0,
	          0,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_prepend_segment function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_prepend_segment(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_stream_prepend_segment(
	          stream,
	          0,
	          0,
	          0,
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
	result = libfdata_stream_prepend_segment(
	          NULL,
	          0,
	          0,
	          0,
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

	result = libfdata_stream_prepend_segment(
	          stream,
	          -1,
	          0,
	          0,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_append_segment function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_append_segment(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_append_segment(
	          NULL,
	          &segment_index,
	          1,
	          1024,
	          2048,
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

	result = libfdata_stream_append_segment(
	          stream,
	          NULL,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_set_mapped_size function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_set_mapped_size(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_set_mapped_size(
	          stream,
	          512,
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
	result = libfdata_stream_set_mapped_size(
	          NULL,
	          512,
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

	result = libfdata_stream_set_mapped_size(
	          stream,
	          4096,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_segment_mapped_range function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_segment_mapped_range(
     void )
{
	libcerror_error_t *error    = NULL;
	libfdata_stream_t *stream   = NULL;
	size64_t mapped_range_size  = 0;
	off64_t mapped_range_offset = 0;
	int result                  = 0;
	int segment_index           = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_segment_mapped_range(
	          stream,
	          0,
	          &mapped_range_offset,
	          &mapped_range_size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "mapped_range_offset",
	 (int64_t) mapped_range_offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "mapped_range_size",
	 (uint64_t) mapped_range_size,
	 (uint64_t) 2048 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_get_segment_mapped_range(
	          NULL,
	          0,
	          &mapped_range_offset,
	          &mapped_range_size,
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

	result = libfdata_stream_get_segment_mapped_range(
	          stream,
	          -1,
	          &mapped_range_offset,
	          &mapped_range_size,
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

	result = libfdata_stream_get_segment_mapped_range(
	          stream,
	          0,
	          NULL,
	          &mapped_range_size,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_segment_index_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_segment_index_at_offset(
     void )
{
	libcerror_error_t *error    = NULL;
	libfdata_stream_t *stream   = NULL;
	off64_t segment_data_offset = 0;
	int result                  = 0;
	int segment_index           = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (empty stream, upward and downward search, mapped size)
	 */
	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          3072,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          3200,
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

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 0 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Trigger downward search: offset 1600 -> initial_segment_index = (3 * 1600) / 2304 = 2
	 */
	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          1600,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 0 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) 1600 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Trigger mapped_size != 0 and calculate_mapped_ranges via prepend
	 */
	result = libfdata_stream_prepend_segment(
	          stream,
	          1,
	          512,
	          128,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_set_mapped_size(
	          stream,
	          2200,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          200,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) 72 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          4096,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test large offset without signed integer overflow
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          0,
	          0,
	          4096,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          0,
	          0,
	          (size64_t) 5000000000000000000ULL,
	          LIBFDATA_RANGE_FLAG_IS_SPARSE,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          (off64_t) 4918494846933117440LL,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) ( 4918494846933117440LL - 4096 ) );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_get_segment_index_at_offset(
	          NULL,
	          0,
	          &segment_index,
	          &segment_data_offset,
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

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          -1,
	          &segment_index,
	          &segment_data_offset,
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

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          0,
	          NULL,
	          &segment_data_offset,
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

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          0,
	          &segment_index,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_segment_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_segment_at_offset(
     void )
{
	libcerror_error_t *error    = NULL;
	libfdata_stream_t *stream   = NULL;
	size64_t segment_size       = 0;
	off64_t segment_data_offset = 0;
	off64_t segment_offset      = 0;
	uint32_t segment_flags      = 0;
	int result                  = 0;
	int segment_file_index      = 0;
	int segment_index           = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 0 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 (int64_t) segment_offset,
	 (int64_t) 1024 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) 2048 );

	FDATA_TEST_ASSERT_EQUAL_UINT32(
	 "segment_flags",
	 (uint32_t) segment_flags,
	 (uint32_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( TODO )
	/* TODO fix libfdata_stream_get_segment_at_offset
	 * libcdata_array_get_entry_by_index: invalid entry index value out of bounds.
	 */
	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          4096,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( TODO ) */

	/* Test error cases
	 */
	result = libfdata_stream_get_segment_at_offset(
	          NULL,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          -1,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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

	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          0,
	          NULL,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_reverse function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_reverse(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	size64_t segment_size     = 0;
	off64_t segment_offset    = 0;
	uint32_t segment_flags    = 0;
	int result                = 0;
	int segment_file_index    = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          2,
	          2048,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfdata_stream_reverse(
	          stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_get_segment_by_index(
	          stream,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 2 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 (int64_t) segment_offset,
	 (int64_t) 2048 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) 1024 );

	/* Test error cases
	 */
	result = libfdata_stream_reverse(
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
	result = libfdata_stream_free(
	          &stream,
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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_read_buffer(
     void )
{
	uint8_t data[ 128 ];

	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	off64_t offset            = 0;
	ssize_t read_count        = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          &fdata_test_stream_create_segment,
	          &fdata_test_stream_read_segment_data,
	          &fdata_test_stream_write_segment_data,
	          &fdata_test_stream_seek_segment_offset,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          2048,
	          64,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases: within segment 0, spanning segment 0->1, truncated at EOF, at EOF, 0 bytes
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	FDATA_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 0 ]",
	 data[ 0 ],
	 0x10 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              64,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	FDATA_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 0 ]",
	 data[ 0 ],
	 0x10 );

	FDATA_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 32 ]",
	 data[ 32 ],
	 0x11 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Truncated read at EOF
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              64,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 32 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read at EOF returns 0
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read with mapped_size set and 0 size
	 */
	result = libfdata_stream_set_mapped_size(
	          stream,
	          96,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              0,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 0 );

	result = libfdata_stream_set_mapped_size(
	          stream,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	read_count = libfdata_stream_read_buffer(
	              NULL,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              NULL,
	              32,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing read_segment_data
	 */
	( (libfdata_internal_stream_t *) stream )->read_segment_data = NULL;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->read_segment_data = &fdata_test_stream_read_segment_data;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Missing seek_segment_offset
	 */
	( (libfdata_internal_stream_t *) stream )->seek_segment_offset = NULL;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->seek_segment_offset = &fdata_test_stream_seek_segment_offset;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Negative current_offset
	 */
	( (libfdata_internal_stream_t *) stream )->current_offset = -1;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->current_offset = 128;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Seek to 0, then fail initial seek
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_seek_segment_offset_fail_after = 0;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	fdata_test_stream_seek_segment_offset_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Fail read_segment_data
	 */
	fdata_test_stream_read_segment_data_fail_after = 0;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              32,
	              0,
	              &error );

	fdata_test_stream_read_segment_data_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Fail seek_segment_offset on segment transition (after 1st seek succeeds)
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          32,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 32 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_seek_segment_offset_fail_after = 1;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              64,
	              0,
	              &error );

	fdata_test_stream_seek_segment_offset_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	fdata_test_stream_read_segment_data_fail_after   = -1;
	fdata_test_stream_seek_segment_offset_fail_after = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_read_buffer_at_offset(
     void )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	ssize_t read_count        = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          &fdata_test_stream_create_segment,
	          &fdata_test_stream_read_segment_data,
	          &fdata_test_stream_write_segment_data,
	          &fdata_test_stream_seek_segment_offset,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          64,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          2048,
	          64,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	read_count = libfdata_stream_read_buffer_at_offset(
	              stream,
	              NULL,
	              data,
	              64,
	              32,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libfdata_stream_read_buffer_at_offset(
	              NULL,
	              NULL,
	              data,
	              32,
	              0,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfdata_stream_read_buffer_at_offset(
	              stream,
	              NULL,
	              NULL,
	              32,
	              0,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfdata_stream_read_buffer_at_offset(
	              stream,
	              NULL,
	              data,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfdata_stream_read_buffer_at_offset(
	              stream,
	              NULL,
	              data,
	              32,
	              -1,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_write_buffer function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_write_buffer(
     void )
{
	uint8_t data[ 128 ];

	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	off64_t offset            = 0;
	ssize_t write_count       = 0;
	int result                = 0;

	if( memory_set(
	     data,
	     0xaa,
	     128 ) == NULL )
	{
		goto on_error;
	}

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
	          &fdata_test_stream_create_segment,
	          &fdata_test_stream_read_segment_data,
	          &fdata_test_stream_write_segment_data,
	          &fdata_test_stream_seek_segment_offset,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases:
	 * 1) 0-byte write
	 * 2) create_segment returns 0 on empty stream -> returns 0
	 * 3) write to empty stream -> creates segment 0 (64 bytes), writes 32 bytes
	 * 4) write 64 bytes -> crosses segment 0 boundary, creates segment 1 (64 bytes)
	 * 5) seek back to 0 and overwrite 96 bytes across existing segments 0 and 1
	 * 6) write 64 bytes when create_segment returns 0 at boundary -> partial write
	 */
	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               0,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 0 );

	fdata_test_stream_create_segment_zero_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	fdata_test_stream_create_segment_zero_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 0 );

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 32 );

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               64,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 64 );

	/* Overwrite across existing segments 0 and 1
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               96,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 96 );

	/* Cross end of segment 1 when create_segment returns 0
	 */
	fdata_test_stream_create_segment_zero_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               64,
	               0,
	               &error );

	fdata_test_stream_create_segment_zero_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) 32 );

	/* Test error cases
	 */
	write_count = libfdata_stream_write_buffer(
	               NULL,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               NULL,
	               32,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               (size_t) SSIZE_MAX + 1,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Missing callbacks
	 */
	( (libfdata_internal_stream_t *) stream )->create_segment = NULL;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->create_segment = &fdata_test_stream_create_segment;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	( (libfdata_internal_stream_t *) stream )->write_segment_data = NULL;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->write_segment_data = &fdata_test_stream_write_segment_data;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	( (libfdata_internal_stream_t *) stream )->seek_segment_offset = NULL;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->seek_segment_offset = &fdata_test_stream_seek_segment_offset;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Negative current_offset
	 */
	( (libfdata_internal_stream_t *) stream )->current_offset = -1;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->current_offset = 0;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* create_segment fails at EOF (before write loop)
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_END,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 128 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_create_segment_fail_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	fdata_test_stream_create_segment_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* seek_segment_offset fails initially
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_seek_segment_offset_fail_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	fdata_test_stream_seek_segment_offset_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* write_segment_data fails
	 */
	fdata_test_stream_write_segment_data_fail_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               32,
	               0,
	               &error );

	fdata_test_stream_write_segment_data_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* seek_segment_offset fails on segment transition
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          32,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 32 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_seek_segment_offset_fail_after = 1;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               64,
	               0,
	               &error );

	fdata_test_stream_seek_segment_offset_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* create_segment fails on segment transition in write loop
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          96,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 96 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fdata_test_stream_create_segment_fail_after = 0;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               64,
	               0,
	               &error );

	fdata_test_stream_create_segment_fail_after = -1;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fdata_test_stream_create_segment_fail_after      = -1;
	fdata_test_stream_create_segment_zero_after      = -1;
	fdata_test_stream_write_segment_data_fail_after  = -1;
	fdata_test_stream_seek_segment_offset_fail_after = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_seek_offset(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	off64_t offset            = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases: SEEK_SET, same offset, SEEK_CUR, SEEK_END, mapped_size
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          512,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 512 );

	offset = libfdata_stream_seek_offset(
	          stream,
	          512,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 512 );

	offset = libfdata_stream_seek_offset(
	          stream,
	          256,
	          SEEK_CUR,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 768 );

	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_END,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 2048 );

	offset = libfdata_stream_seek_offset(
	          stream,
	          -512,
	          SEEK_END,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 1536 );

	result = libfdata_stream_set_mapped_size(
	          stream,
	          1024,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_END,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 1024 );

	/* Test error cases
	 */
	offset = libfdata_stream_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          -1,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          -1,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	( (libfdata_internal_stream_t *) stream )->current_offset = -1;

	offset = libfdata_stream_seek_offset(
	          stream,
	          0,
	          SEEK_SET,
	          &error );

	( (libfdata_internal_stream_t *) stream )->current_offset = 0;

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_offset function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_offset(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	off64_t offset            = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_offset(
	          stream,
	          &offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfdata_stream_get_offset(
	          NULL,
	          &offset,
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

	result = libfdata_stream_get_offset(
	          stream,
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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfdata_stream_get_size function
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_get_size(
     void )
{
	libcerror_error_t *error  = NULL;
	libfdata_stream_t *stream = NULL;
	size64_t size             = 0;
	int result                = 0;
	int segment_index         = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &stream,
	          NULL,
	          &fdata_test_stream_data_handle_free_function,
	          &fdata_test_stream_data_handle_clone_function,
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

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          stream,
	          &segment_index,
	          1,
	          1024,
	          2048,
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
	result = libfdata_stream_get_size(
	          stream,
	          &size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 2048 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases with mapped_size and LIBFDATA_FLAG_CALCULATE_MAPPED_RANGES
	 */
	result = libfdata_stream_prepend_segment(
	          stream,
	          1,
	          512,
	          512,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_get_size(
	          stream,
	          &size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 2560 );

	result = libfdata_stream_set_mapped_size(
	          stream,
	          1024,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_get_size(
	          stream,
	          &size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 1024 );

	/* Test error cases
	 */
	result = libfdata_stream_get_size(
	          NULL,
	          &size,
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

	result = libfdata_stream_get_size(
	          stream,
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

	/* Calculate mapped ranges failure on unset segment
	 */
	result = libfdata_stream_resize(
	          stream,
	          3,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_get_size(
	          stream,
	          &size,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_FDATA_TEST_MEMORY )

/* Test data handle free function that counts the frees of a cloned data handle
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_data_handle_free_function_count(
     intptr_t **data_handle,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	if( *data_handle == (intptr_t *) &fdata_test_stream_data_handle_clone_value )
	{
		fdata_test_stream_data_handle_free_count++;
	}
	*data_handle = NULL;

	return( 1 );
}

/* Test data handle clone function that sets the destination data handle
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_data_handle_clone_function_copy(
     intptr_t **destination_data_handle,
     intptr_t *source_data_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( source_data_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	*destination_data_handle = (intptr_t *) &fdata_test_stream_data_handle_clone_value;

	fdata_test_stream_data_handle_clone_count++;

	return( 1 );
}

/* Tests the libfdata_stream_clone function with failing memory allocations
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_clone_memory_failure(
     void )
{
	libcerror_error_t *error              = NULL;
	libfdata_stream_t *destination_stream = NULL;
	libfdata_stream_t *source_stream      = NULL;
	int data_handle_value                 = 1;
	int result                            = 0;
	int segment_index                     = 0;
	int test_number                       = 0;

	/* Initialize test
	 */
	result = libfdata_stream_initialize(
	          &source_stream,
	          (intptr_t *) &data_handle_value,
	          &fdata_test_stream_data_handle_free_function_count,
	          &fdata_test_stream_data_handle_clone_function_copy,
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

	result = libfdata_stream_append_segment(
	          source_stream,
	          &segment_index,
	          1,
	          1024,
	          1024,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          source_stream,
	          &segment_index,
	          1,
	          2048,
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
		fdata_test_stream_data_handle_clone_count = 0;
		fdata_test_stream_data_handle_free_count  = 0;
		fdata_test_malloc_attempts_before_fail    = test_number;

		result = libfdata_stream_clone(
		          &destination_stream,
		          source_stream,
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
		 "destination_stream",
		 destination_stream );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		/* Every cloned data handle is freed
		 */
		FDATA_TEST_ASSERT_EQUAL_INT(
		 "fdata_test_stream_data_handle_free_count",
		 fdata_test_stream_data_handle_free_count,
		 fdata_test_stream_data_handle_clone_count );
	}
	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "destination_stream",
	 destination_stream );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &destination_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &source_stream,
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
	if( destination_stream != NULL )
	{
		libfdata_stream_free(
		 &destination_stream,
		 NULL );
	}
	if( source_stream != NULL )
	{
		libfdata_stream_free(
		 &source_stream,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

/* Test create segment callback that returns an invalid segment offset
 * for the segment index in the data handle and higher
 * Returns 1 if successful
 */
int fdata_test_stream_create_invalid_segment(
     intptr_t *data_handle,
     intptr_t *file_io_handle FDATA_TEST_ATTRIBUTE_UNUSED,
     int segment_index,
     int *segment_file_index,
     off64_t *segment_offset,
     size64_t *segment_size,
     uint32_t *segment_flags,
     libcerror_error_t **error FDATA_TEST_ATTRIBUTE_UNUSED )
{
	FDATA_TEST_UNREFERENCED_PARAMETER( file_io_handle )
	FDATA_TEST_UNREFERENCED_PARAMETER( error )

	*segment_file_index = 1;
	*segment_offset     = ( segment_index < *( (int *) data_handle ) ) ? 0 : -1;
	*segment_size       = 64;
	*segment_flags      = 0;

	return( 1 );
}

/* Tests the libfdata_stream_write_buffer function with a create segment callback that returns an invalid segment
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_write_buffer_invalid_segment(
     void )
{
	uint8_t data[ 96 ];

	libcerror_error_t *error     = NULL;
	libfdata_stream_t *stream    = NULL;
	ssize_t write_count          = 0;
	int number_of_segments       = 0;
	int number_of_valid_segments = 0;
	int result                   = 0;

	if( memory_set(
	     data,
	     0,
	     96 ) == NULL )
	{
		goto on_error;
	}
	/* The invalid segment is created at the start of the write and when the write crosses a segment boundary
	 */
	for( number_of_valid_segments = 0;
	     number_of_valid_segments < 2;
	     number_of_valid_segments++ )
	{
		result = libfdata_stream_initialize(
		          &stream,
		          (intptr_t *) &number_of_valid_segments,
		          NULL,
		          NULL,
		          &fdata_test_stream_create_invalid_segment,
		          NULL,
		          &fdata_test_stream_write_segment_data,
		          &fdata_test_stream_seek_segment_offset,
		          0,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FDATA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		write_count = libfdata_stream_write_buffer(
		               stream,
		               NULL,
		               data,
		               96,
		               0,
		               &error );

		FDATA_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) -1 );

		FDATA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfdata_stream_get_number_of_segments(
		          stream,
		          &number_of_segments,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FDATA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "number_of_segments",
		 number_of_segments,
		 number_of_valid_segments );

		result = libfdata_stream_free(
		          &stream,
		          &error );

		FDATA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

/* Initializes a stream with 2 segments of 64 bytes
 * Returns 1 if successful or -1 on error
 */
int fdata_test_stream_initialize_with_segments(
     libfdata_stream_t **stream,
     libcerror_error_t **error )
{
	int segment_index = 0;

	if( libfdata_stream_initialize(
	     stream,
	     NULL,
	     NULL,
	     NULL,
	     &fdata_test_stream_create_segment,
	     &fdata_test_stream_read_segment_data,
	     &fdata_test_stream_write_segment_data,
	     &fdata_test_stream_seek_segment_offset,
	     0,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libfdata_stream_append_segment(
	     *stream,
	     &segment_index,
	     1,
	     0,
	     64,
	     0,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libfdata_stream_append_segment(
	     *stream,
	     &segment_index,
	     1,
	     64,
	     64,
	     0,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( *stream != NULL )
	{
		libfdata_stream_free(
		 stream,
		 NULL );
	}
	return( -1 );
}

/* Tests the libfdata_stream functions with an inconsistent internal state
 * Returns 1 if successful or 0 if not
 */
int fdata_test_stream_internal_errors(
     void )
{
	uint8_t data[ 96 ] = { 0 };

	libcdata_array_t *array         = NULL;
	libcerror_error_t *error        = NULL;
	libfdata_list_t *list           = NULL;
	libfdata_stream_t *empty_stream = NULL;
	libfdata_stream_t *stream       = NULL;
	libfdata_stream_t *unset_stream = NULL;
	off64_t offset                  = 0;
	off64_t saved_offset            = 0;
	off64_t segment_data_offset     = 0;
	off64_t segment_offset          = 0;
	size64_t saved_size             = 0;
	size64_t segment_size           = 0;
	ssize_t read_count              = 0;
	ssize_t write_count             = 0;
	uint32_t segment_flags          = 0;
	int result                      = 0;
	int segment_file_index          = 0;
	int segment_index               = 0;

	/* Initialize test
	 */
	result = fdata_test_stream_initialize_with_segments(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The mapped ranges of the list are an unset range followed by a range at offset 1000
	 */
	result = libfdata_list_initialize(
	          &list,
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

	result = libfdata_list_set_mapped_offset(
	          list,
	          1000,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_resize(
	          list,
	          1,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element(
	          list,
	          &segment_index,
	          1,
	          0,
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

	result = libfdata_stream_initialize(
	          &empty_stream,
	          NULL,
	          NULL,
	          NULL,
	          &fdata_test_stream_create_segment,
	          &fdata_test_stream_read_segment_data,
	          &fdata_test_stream_write_segment_data,
	          &fdata_test_stream_seek_segment_offset,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The unset stream has 3 unset segments
	 */
	result = libfdata_stream_initialize(
	          &unset_stream,
	          NULL,
	          NULL,
	          NULL,
	          &fdata_test_stream_create_segment,
	          &fdata_test_stream_read_segment_data,
	          &fdata_test_stream_write_segment_data,
	          &fdata_test_stream_seek_segment_offset,
	          0,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_resize(
	          unset_stream,
	          3,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Calculate the mapped ranges
	 */
	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          100,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 1 );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "segment_data_offset",
	 (int64_t) segment_data_offset,
	 (int64_t) 36 );

	/* Mapped ranges array is missing when searching an offset
	 */
	array = ( (libfdata_internal_stream_t *) stream )->mapped_ranges_array;
	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = NULL;

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          100,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Mapped range is unset when searching an offset upwards
	 */
	array = ( (libfdata_internal_stream_t *) stream )->mapped_ranges_array;
	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = ( (libfdata_internal_stream_t *) unset_stream )->mapped_ranges_array;

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          100,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Mapped range is unset when searching an offset downwards
	 */
	array = ( (libfdata_internal_stream_t *) stream )->mapped_ranges_array;
	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = ( (libfdata_internal_list_t *) list )->mapped_ranges_array;

	result = libfdata_stream_get_segment_index_at_offset(
	          stream,
	          100,
	          &segment_index,
	          &segment_data_offset,
	          &error );

	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segment is missing when retrieving the segment at an offset
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) empty_stream )->segments_array;

	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segment is unset when retrieving the segment at an offset
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) unset_stream )->segments_array;

	result = libfdata_stream_get_segment_at_offset(
	          stream,
	          0,
	          &segment_index,
	          &segment_data_offset,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Current segment is missing when reading
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) empty_stream )->segments_array;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              16,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Current segment is unset when reading
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) unset_stream )->segments_array;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              16,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Current segment is missing when writing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) empty_stream )->segments_array;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               16,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Current segment is unset when writing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) unset_stream )->segments_array;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               16,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segment data offset is less than zero when reading
	 */
	saved_offset = ( (libfdata_internal_stream_t *) stream )->segment_data_offset;
	( (libfdata_internal_stream_t *) stream )->segment_data_offset = -1;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              16,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->segment_data_offset = saved_offset;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segment data offset is less than zero when writing
	 */
	saved_offset = ( (libfdata_internal_stream_t *) stream )->segment_data_offset;
	( (libfdata_internal_stream_t *) stream )->segment_data_offset = -1;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               16,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->segment_data_offset = saved_offset;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segments array is missing when writing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = NULL;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               16,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segments array is missing when seeking past the end
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = NULL;

	offset = libfdata_stream_seek_offset(
	          stream,
	          256,
	          SEEK_SET,
	          &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          64,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 64 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Next segment is missing when reading
	 */
	saved_size = ( (libfdata_internal_stream_t *) stream )->size;
	( (libfdata_internal_stream_t *) stream )->size = 192;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              96,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          64,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 64 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read to retrieve the current segment
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              1,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Next segment is unset when reading
	 */
	saved_size = ( (libfdata_internal_stream_t *) stream )->size;
	( (libfdata_internal_stream_t *) stream )->size = 192;

	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) unset_stream )->segments_array;

	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              96,
	              0,
	              &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;
	( (libfdata_internal_stream_t *) stream )->size = saved_size;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          64,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 64 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read to retrieve the current segment
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              1,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Next segment is unset when writing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = ( (libfdata_internal_stream_t *) unset_stream )->segments_array;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               96,
	               0,
	               &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segments array is missing when reversing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = NULL;

	result = libfdata_stream_reverse(
	          stream,
	          &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          128,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 128 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Segment index mismatch when writing past the last segment
	 */
	( (libfdata_internal_stream_t *) stream )->current_segment_index = 5;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               96,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fdata_test_stream_initialize_with_segments(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libfdata_stream_seek_offset(
	          stream,
	          65,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 65 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read to retrieve the current segment
	 */
	read_count = libfdata_stream_read_buffer(
	              stream,
	              NULL,
	              data,
	              1,
	              0,
	              &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Segment index mismatch when the write crosses the end of the last segment
	 */
	( (libfdata_internal_stream_t *) stream )->current_segment_index = 5;

	write_count = libfdata_stream_write_buffer(
	               stream,
	               NULL,
	               data,
	               96,
	               0,
	               &error );

	FDATA_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fdata_test_stream_initialize_with_segments(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_resize(
	          stream,
	          4,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Segment is unset when seeking
	 */
	offset = libfdata_stream_seek_offset(
	          stream,
	          32,
	          SEEK_SET,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Mapped ranges array is missing when resizing
	 */
	array = ( (libfdata_internal_stream_t *) stream )->mapped_ranges_array;
	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = NULL;

	result = libfdata_stream_resize(
	          stream,
	          6,
	          &error );

	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Segments array is missing when emptying
	 */
	array = ( (libfdata_internal_stream_t *) stream )->segments_array;
	( (libfdata_internal_stream_t *) stream )->segments_array = NULL;

	result = libfdata_stream_empty(
	          stream,
	          &error );

	( (libfdata_internal_stream_t *) stream )->segments_array = array;

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FDATA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Mapped ranges array is missing when emptying
	 */
	array = ( (libfdata_internal_stream_t *) stream )->mapped_ranges_array;
	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = NULL;

	result = libfdata_stream_empty(
	          stream,
	          &error );

	( (libfdata_internal_stream_t *) stream )->mapped_ranges_array = array;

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
	result = libfdata_stream_free(
	          &stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &empty_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_free(
	          &unset_stream,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FDATA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &list,
	          &error );

	FDATA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( stream != NULL )
	{
		libfdata_stream_free(
		 &stream,
		 NULL );
	}
	if( empty_stream != NULL )
	{
		libfdata_stream_free(
		 &empty_stream,
		 NULL );
	}
	if( unset_stream != NULL )
	{
		libfdata_stream_free(
		 &unset_stream,
		 NULL );
	}
	if( list != NULL )
	{
		libfdata_list_free(
		 &list,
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
	 "libfdata_stream_initialize",
	 fdata_test_stream_initialize );

	FDATA_TEST_RUN(
	 "libfdata_stream_free",
	 fdata_test_stream_free );

	FDATA_TEST_RUN(
	 "libfdata_stream_clone",
	 fdata_test_stream_clone );

	FDATA_TEST_RUN(
	 "libfdata_stream_empty",
	 fdata_test_stream_empty );

	FDATA_TEST_RUN(
	 "libfdata_stream_resize",
	 fdata_test_stream_resize );

	FDATA_TEST_RUN(
	 "libfdata_stream_reverse",
	 fdata_test_stream_reverse );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_number_of_segments",
	 fdata_test_stream_get_number_of_segments );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_segment_by_index",
	 fdata_test_stream_get_segment_by_index );

	FDATA_TEST_RUN(
	 "libfdata_stream_set_segment_by_index",
	 fdata_test_stream_set_segment_by_index );

	FDATA_TEST_RUN(
	 "libfdata_stream_prepend_segment",
	 fdata_test_stream_prepend_segment );

	FDATA_TEST_RUN(
	 "libfdata_stream_append_segment",
	 fdata_test_stream_append_segment );

	FDATA_TEST_RUN(
	 "libfdata_stream_set_mapped_size",
	 fdata_test_stream_set_mapped_size );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_segment_mapped_range",
	 fdata_test_stream_get_segment_mapped_range );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_segment_index_at_offset",
	 fdata_test_stream_get_segment_index_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_segment_at_offset",
	 fdata_test_stream_get_segment_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_stream_read_buffer",
	 fdata_test_stream_read_buffer );

	FDATA_TEST_RUN(
	 "libfdata_stream_read_buffer_at_offset",
	 fdata_test_stream_read_buffer_at_offset );

	FDATA_TEST_RUN(
	 "libfdata_stream_write_buffer",
	 fdata_test_stream_write_buffer );

	FDATA_TEST_RUN(
	 "libfdata_stream_seek_offset",
	 fdata_test_stream_seek_offset );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_offset",
	 fdata_test_stream_get_offset );

	FDATA_TEST_RUN(
	 "libfdata_stream_get_size",
	 fdata_test_stream_get_size );

#if defined( HAVE_FDATA_TEST_MEMORY )

	FDATA_TEST_RUN(
	 "libfdata_stream_clone (memory failure)",
	 fdata_test_stream_clone_memory_failure );

#endif /* defined( HAVE_FDATA_TEST_MEMORY ) */

	FDATA_TEST_RUN(
	 "libfdata_stream_write_buffer (invalid segment)",
	 fdata_test_stream_write_buffer_invalid_segment );

#if defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT )

	FDATA_TEST_RUN(
	 "libfdata_stream functions (internal errors)",
	 fdata_test_stream_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBFDATA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

