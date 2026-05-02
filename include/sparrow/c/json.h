/*
  Copyright (c) 2009-2017 Dave Gamble and sp_json_t contributors

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
  THE SOFTWARE.
*/

#ifndef SPARROW_C_JSON_H_
#define SPARROW_C_JSON_H_

#ifdef __cplusplus
extern "C" {
#endif


#define SP_JSON_API(type) type

/* project version */
#define SP_JSON_VERSION_MAJOR 1
#define SP_JSON_VERSION_MINOR 7
#define SP_JSON_VERSION_PATCH 15

#include <stddef.h>

/* sp_json_t Types: */
#define SP_JSON_INVALID (0)
#define SP_JSON_BOOL (1 << 0)
#define SP_JSON_NULL    (1 << 1)
#define SP_JSON_INT (1 << 2)
#define SP_JSON_NUMBER  (1 << 3)
#define SP_JSON_STRING  (1 << 4)
#define SP_JSON_ARRAY   (1 << 5)
#define SP_JSON_OBJECT  (1 << 6)
#define SP_JSON_RAW     (1 << 7) /* raw json */

#define SP_JSON_IS_REF   256
#define SP_JSON_STRING_IS_CONST 512

/* The sp_json_t structure: */
typedef struct sp_json_t {
    /* next/prev allow you to walk array/object chains. Alternatively, use
     * GetArraySize/GetArrayItem/GetObjectItem */
    struct sp_json_t *next;
    struct sp_json_t *prev;
    /* An array or object item will have a child pointer pointing to a chain of the items in the
     * array/object. */
    struct sp_json_t *child;

    /* The type of the item, as above. */
    int type;

    /* The item's string, if type==SP_JSON_STRING  and type == SP_JSON_RAW */
    char *valuestring;
    /* The item's value, if type==SP_JSON_INT, SP_JSON_BOOL */
    long long valueint;
    /* The item's number, if type==SP_JSON_NUMBER */
    double valuedouble;

    /* The item's name string, if this item is the child of, or is in the list of subitems of an
     * object. */
    char *string;
} sp_json_t;

typedef struct sp_json_hooks_t {
    /* malloc/free are CDECL on Windows regardless of the default calling convention of the
     * compiler, so ensure the hooks allow passing those functions directly. */
    void *(*malloc_fn)(size_t sz);
    void (*free_fn)(void *ptr);
} sp_json_hooks_t;

typedef int sp_json_bool_t;

/* Limits how deeply nested arrays/objects can be before sp_json_t rejects to parse them.
 * This is to prevent stack overflows. */
#ifndef SP_JSON_NESTING_LIMIT
#define SP_JSON_NESTING_LIMIT 1000
#endif

/* returns the version of sp_json_t as a string */
SP_JSON_API(const char *) sp_json_version(void);

/* Supply malloc, realloc and free functions to sp_json_t */
SP_JSON_API(void) sp_json_init_hooks(sp_json_hooks_t *hooks);

/* Memory Management: the caller is always responsible to free the results from all variants of
 * sp_json_parse (with sp_json_delete) and sp_json_print (with stdlib free, sp_json_hooks_t.free_fn, or
 * sp_json_free as appropriate). The exception is sp_json_print_preallocated, where the caller has full
 * responsibility of the buffer. */
/* Supply a block of JSON, and this returns a sp_json_t object you can interrogate. */
SP_JSON_API(sp_json_t *) sp_json_parse(const char *value);
SP_JSON_API(sp_json_t *) sp_json_parse_length(const char *value, size_t buffer_length);
/* ParseWithOpts allows you to require (and check) that the JSON is null terminated, and to retrieve
 * the pointer to the final byte parsed. */
/* If you supply a ptr in return_parse_end and parsing fails, then return_parse_end will contain a
 * pointer to the error so will match sp_json_error_ptr(). */
SP_JSON_API(sp_json_t *)
sp_json_parse_opts(const char *value, const char **return_parse_end,
                    sp_json_bool_t require_null_terminated);
SP_JSON_API(sp_json_t *)
sp_json_parse_length_opts(const char *value, size_t buffer_length, const char **return_parse_end,
                          sp_json_bool_t require_null_terminated);

/* Render a sp_json_t entity to text for transfer/storage. */
SP_JSON_API(char *) sp_json_print(const sp_json_t *item);
/* Render a sp_json_t entity to text for transfer/storage without any formatting. */
SP_JSON_API(char *) sp_json_print_unformatted(const sp_json_t *item);
/* Render a sp_json_t entity to text using a buffered strategy. prebuffer is a guess at the final size.
 * guessing well reduces reallocation. fmt=0 gives unformatted, =1 gives formatted */
SP_JSON_API(char *) sp_json_print_buffered(const sp_json_t *item, int prebuffer, sp_json_bool_t fmt);
/* Render a sp_json_t entity to text using a buffer already allocated in memory with given length.
 * Returns 1 on success and 0 on failure. */
/* NOTE: sp_json_t is not always 100% accurate in estimating how much memory it will use, so to be safe
 * allocate 5 bytes more than you actually need */
SP_JSON_API(sp_json_bool_t)
sp_json_print_preallocated(sp_json_t *item, char *buffer, const int length, const sp_json_bool_t format);
/* Delete a sp_json_t entity and all subentities. */
SP_JSON_API(void) sp_json_delete(sp_json_t *item);

/* Returns the number of items in an array (or object). */
SP_JSON_API(int) sp_json_array_size(const sp_json_t *array);
/* Retrieve item number "index" from array "array". Returns NULL if unsuccessful. */
SP_JSON_API(sp_json_t *) sp_json_array_get(const sp_json_t *array, int index);
/* Get item "string" from object. Case insensitive. */
SP_JSON_API(sp_json_t *) sp_json_object_get(const sp_json_t *const object, const char *const string);
SP_JSON_API(sp_json_t *)
sp_json_object_get_case(const sp_json_t *const object, const char *const string);
SP_JSON_API(sp_json_bool_t) sp_json_object_has(const sp_json_t *object, const char *string);
/* For analysing failed parses. This returns a pointer to the parse error. You'll probably need to
 * look a few chars back to make sense of it. Defined when sp_json_parse() returns 0. 0 when
 * sp_json_parse() succeeds. */
SP_JSON_API(const char *) sp_json_error_ptr(void);

/* Check item type and return its value */
SP_JSON_API(char *) sp_json_string_value(const sp_json_t *const item);
SP_JSON_API(double) sp_json_number_value(const sp_json_t *const item);
SP_JSON_API(long long) sp_json_int_value(const sp_json_t *const item);

/* These functions check the type of an item */
SP_JSON_API(sp_json_bool_t) sp_json_is_invalid(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_bool(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_null(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_int(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_number(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_string(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_array(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_object(const sp_json_t *const item);
SP_JSON_API(sp_json_bool_t) sp_json_is_raw(const sp_json_t *const item);

/* These calls create a sp_json_t item of the appropriate type. */
SP_JSON_API(sp_json_t *) sp_json_null_new(void);
SP_JSON_API(sp_json_t *) sp_json_bool_new(sp_json_bool_t boolean);
SP_JSON_API(sp_json_t *) sp_json_int_new(long long num);
SP_JSON_API(sp_json_t *) sp_json_number_new(double num);
SP_JSON_API(sp_json_t *) sp_json_string_new(const char *string);
/* raw json */
SP_JSON_API(sp_json_t *) sp_json_raw_new(const char *raw);
SP_JSON_API(sp_json_t *) sp_json_array_new(void);
SP_JSON_API(sp_json_t *) sp_json_object_new(void);

/* Create a string where valuestring references a string so
 * it will not be freed by sp_json_delete */
SP_JSON_API(sp_json_t *) sp_json_string_ref_new(const char *string);
/* Create an object/array that only references it's elements so
 * they will not be freed by sp_json_delete */
SP_JSON_API(sp_json_t *) sp_json_object_ref_new(const sp_json_t *child);
SP_JSON_API(sp_json_t *) sp_json_array_ref_new(const sp_json_t *child);

/* These utilities create an Array of count items.
 * The parameter count cannot be greater than the number of elements in the number array, otherwise
 * array access will be out of bounds.*/
SP_JSON_API(sp_json_t *) sp_json_int_array_new(const long long *numbers, int count);
SP_JSON_API(sp_json_t *) sp_json_float_array_new(const float *numbers, int count);
SP_JSON_API(sp_json_t *) sp_json_double_array_new(const double *numbers, int count);
SP_JSON_API(sp_json_t *) sp_json_string_array_new(const char *const *strings, int count);

/* Append item to the specified array/object. */
SP_JSON_API(sp_json_bool_t) sp_json_array_add(sp_json_t *array, sp_json_t *item);
SP_JSON_API(sp_json_bool_t) sp_json_object_add(sp_json_t *object, const char *string, sp_json_t *item);
/* Use this when string is definitely const (i.e. a literal, or as good as), and will definitely
 * survive the sp_json_t object. WARNING: When this function was used, make sure to always check that
 * (item->type & SP_JSON_STRING_IS_CONST) is zero before writing to `item->string` */
SP_JSON_API(sp_json_bool_t) sp_json_object_add_cs(sp_json_t *object, const char *string, sp_json_t *item);
/* Append reference to item to the specified array/object. Use this when you want to add an existing
 * sp_json_t to a new sp_json_t, but don't want to corrupt your existing sp_json_t. */
SP_JSON_API(sp_json_bool_t) sp_json_array_add_ref(sp_json_t *array, sp_json_t *item);
SP_JSON_API(sp_json_bool_t)
sp_json_object_add_ref(sp_json_t *object, const char *string, sp_json_t *item);

/* Remove/Detach items from Arrays/Objects. */
SP_JSON_API(sp_json_t *) sp_json_detach_ptr(sp_json_t *parent, sp_json_t *const item);
SP_JSON_API(sp_json_t *) sp_json_array_detach(sp_json_t *array, int which);
SP_JSON_API(void) sp_json_array_delete_item(sp_json_t *array, int which);
SP_JSON_API(sp_json_t *) sp_json_object_detach(sp_json_t *object, const char *string);
SP_JSON_API(sp_json_t *) sp_json_object_detach_case(sp_json_t *object, const char *string);
SP_JSON_API(void) sp_json_object_delete_item(sp_json_t *object, const char *string);
SP_JSON_API(void) sp_json_object_delete_item_case(sp_json_t *object, const char *string);

/* Update array items. */
SP_JSON_API(sp_json_bool_t)
sp_json_array_insert(sp_json_t *array, int which,
                        sp_json_t *newitem); /* Shifts pre-existing items to the right. */
SP_JSON_API(sp_json_bool_t)
sp_json_replace_ptr(sp_json_t *const parent, sp_json_t *const item, sp_json_t *replacement);
SP_JSON_API(sp_json_bool_t) sp_json_array_replace(sp_json_t *array, int which, sp_json_t *newitem);
SP_JSON_API(sp_json_bool_t)
sp_json_object_replace(sp_json_t *object, const char *string, sp_json_t *newitem);
SP_JSON_API(sp_json_bool_t)
sp_json_object_replace_case(sp_json_t *object, const char *string, sp_json_t *newitem);

/* Duplicate a sp_json_t item */
SP_JSON_API(sp_json_t *) sp_json_dup(const sp_json_t *item, sp_json_bool_t recurse);
/* Duplicate will create a new, identical sp_json_t item to the one you pass, in new memory that will
 * need to be released. With recurse!=0, it will duplicate any children connected to the item.
 * The item->next and ->prev pointers are always zero on return from Duplicate. */
/* Recursively compare two sp_json_t items for equality. If either a or b is NULL or invalid, they will
 * be considered unequal. case_sensitive determines if object keys are treated case sensitive (1) or
 * case insensitive (0) */
SP_JSON_API(sp_json_bool_t)
sp_json_compare(const sp_json_t *const a, const sp_json_t *const b, const sp_json_bool_t case_sensitive);

/* Minify a strings, remove blank characters(such as ' ', '\t', '\r', '\n') from strings.
 * The input pointer json cannot point to a read-only address area, such as a string constant,
 * but should point to a readable and writable address area. */
SP_JSON_API(void) sp_json_minify(char *json);

/* Helper functions for creating and adding items to an object at the same time.
 * They return the added item or NULL on failure. */
SP_JSON_API(sp_json_t *) sp_json_object_add_null(sp_json_t *const object, const char *const name);
SP_JSON_API(sp_json_t *) sp_json_object_add_true(sp_json_t *const object, const char *const name);
SP_JSON_API(sp_json_t *) sp_json_object_add_false(sp_json_t *const object, const char *const name);
SP_JSON_API(sp_json_t *)
sp_json_object_add_bool(sp_json_t *const object, const char *const name, const sp_json_bool_t boolean);
SP_JSON_API(sp_json_t *)
sp_json_object_add_int(sp_json_t *const object, const char *const name, const long long number);
SP_JSON_API(sp_json_t *)
sp_json_object_add_number(sp_json_t *const object, const char *const name, const double number);
SP_JSON_API(sp_json_t *)
sp_json_object_add_string(sp_json_t *const object, const char *const name, const char *const string);
SP_JSON_API(sp_json_t *)
sp_json_object_add_raw(sp_json_t *const object, const char *const name, const char *const raw);
SP_JSON_API(sp_json_t *) sp_json_object_add_object(sp_json_t *const object, const char *const name);
SP_JSON_API(sp_json_t *) sp_json_object_add_array(sp_json_t *const object, const char *const name);

/* When assigning an integer value, it needs to be propagated to valuedouble too. */
#define sp_json_set_int_value(object, number)                                                      \
    ((object != NULL) ? (object)->valueint = (number) : (number))
/* helper for the sp_json_set_number_value macro */
#define sp_json_set_number_value(object, number)                                                       \
    ((object != NULL) ? (object)->valuedouble = (number) : (number))
/* Change the valuestring of a SP_JSON_STRING object, only takes effect when type of object is
 * SP_JSON_STRING */
SP_JSON_API(char *) sp_json_set_valuestring(sp_json_t *object, const char *valuestring);

/* Macro for iterating over an array or object */
#define SP_JSON_ARRAY_FOREACH(element, array)                                                         \
    for (element = (array != NULL) ? (array)->child : NULL; element != NULL;                       \
         element = element->next)

/* malloc/free objects using the malloc/free functions that have been set with sp_json_init_hooks */
SP_JSON_API(void *) sp_json_malloc(size_t size);
SP_JSON_API(void) sp_json_free(void *object);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // SPARROW_C_JSON_H_
