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

/* sp_json_t */
/* JSON parser in C. */
#include "sparrow/c/json.h"

#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include <float.h>
#include <inttypes.h>

/* define our own boolean type */
#ifdef true
#undef true
#endif
#define true ((sp_json_bool_t)1)

#ifdef false
#undef false
#endif
#define false ((sp_json_bool_t)0)

/* define isnan and isinf for ANSI C, if in C99 or above, isnan and isinf has been defined in math.h
 */
#ifndef isinf
#define isinf(d) (isnan((d - d)) && !isnan(d))
#endif
#ifndef isnan
#define isnan(d) (d != d)
#endif

#ifndef NAN
#ifdef _WIN32
#define NAN sqrt(-1.0)
#else
#define NAN 0.0 / 0.0
#endif
#endif

typedef struct {
    const unsigned char *json;
    size_t position;
} error;
static error global_error = {NULL, 0};

SP_JSON_API(const char *) sp_json_error_ptr(void) {
    return (const char *)(global_error.json + global_error.position);
}

SP_JSON_API(char *) sp_json_string_value(const sp_json_t *const item) {
    if (!sp_json_is_string(item)) {
        return NULL;
    }

    return item->valuestring;
}

SP_JSON_API(double) sp_json_number_value(const sp_json_t *const item) {
    if (!sp_json_is_number(item)) {
        return (double)NAN;
    }

    return item->valuedouble;
}

SP_JSON_API(long long) sp_json_int_value(const sp_json_t *const item) {
    if (!sp_json_is_int(item)) {
        return 0;
    }

    return item->valueint;
}

/* This is a safeguard to prevent copy-pasters from using incompatible C and header files */
#if (SP_JSON_VERSION_MAJOR != 1) || (SP_JSON_VERSION_MINOR != 7) || (SP_JSON_VERSION_PATCH != 15)
#error sp_json_t.h and sp_json_t.c have different versions. Make sure that both have the same.
#endif

SP_JSON_API(const char *) sp_json_version(void) {
    static char version[15];
    sprintf(version, "%i.%i.%i", SP_JSON_VERSION_MAJOR, SP_JSON_VERSION_MINOR, SP_JSON_VERSION_PATCH);

    return version;
}

/* Case insensitive string comparison, doesn't consider two NULL pointers equal though */
static int case_insensitive_strcmp(const unsigned char *string1, const unsigned char *string2) {
    if ((string1 == NULL) || (string2 == NULL)) {
        return 1;
    }

    if (string1 == string2) {
        return 0;
    }

    for (; tolower(*string1) == tolower(*string2); (void)string1++, string2++) {
        if (*string1 == '\0') {
            return 0;
        }
    }

    return tolower(*string1) - tolower(*string2);
}

typedef struct sp_json_hooks_impl_t {
    void *(*allocate)(size_t size);
    void (*deallocate)(void *pointer);
    void *(*reallocate)(void *pointer, size_t size);
} sp_json_hooks_impl_t;

#if defined(_MSC_VER)
/* work around MSVC error C2322: '...' address of dllimport '...' is not static */
static void *internal_malloc(size_t size) { return malloc(size); }
static void internal_free(void *pointer) { free(pointer); }
static void *internal_realloc(void *pointer, size_t size) { return realloc(pointer, size); }
#else
#define internal_malloc  malloc
#define internal_free    free
#define internal_realloc realloc
#endif

/* strlen of character literals resolved at compile time */
#define static_strlen(string_literal) (sizeof(string_literal) - sizeof(""))

static sp_json_hooks_impl_t global_hooks = {internal_malloc, internal_free, internal_realloc};

static unsigned char *sp_json_strdup(const unsigned char *string, const sp_json_hooks_impl_t *const hooks) {
    size_t length = 0;
    unsigned char *copy = NULL;

    if (string == NULL) {
        return NULL;
    }

    length = strlen((const char *)string) + sizeof("");
    copy = (unsigned char *)hooks->allocate(length);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, string, length);

    return copy;
}

SP_JSON_API(void) sp_json_init_hooks(sp_json_hooks_t *hooks) {
    if (hooks == NULL) {
        /* Reset hooks */
        global_hooks.allocate = malloc;
        global_hooks.deallocate = free;
        global_hooks.reallocate = realloc;
        return;
    }

    global_hooks.allocate = malloc;
    if (hooks->malloc_fn != NULL) {
        global_hooks.allocate = hooks->malloc_fn;
    }

    global_hooks.deallocate = free;
    if (hooks->free_fn != NULL) {
        global_hooks.deallocate = hooks->free_fn;
    }

    /* use realloc only if both free and malloc are used */
    global_hooks.reallocate = NULL;
    if ((global_hooks.allocate == malloc) && (global_hooks.deallocate == free)) {
        global_hooks.reallocate = realloc;
    }
}

/* Internal constructor. */
static sp_json_t *sp_json_new_item(const sp_json_hooks_impl_t *const hooks) {
    sp_json_t *node = (sp_json_t *)hooks->allocate(sizeof(sp_json_t));
    if (node) {
        memset(node, '\0', sizeof(sp_json_t));
    }

    return node;
}

/* Delete a sp_json_t structure. */
SP_JSON_API(void) sp_json_delete(sp_json_t *item) {
    sp_json_t *next = NULL;
    while (item != NULL) {
        next = item->next;
        if (!(item->type & SP_JSON_IS_REF) && (item->child != NULL)) {
            sp_json_delete(item->child);
        }
        if (!(item->type & SP_JSON_IS_REF) && (item->valuestring != NULL)) {
            global_hooks.deallocate(item->valuestring);
        }
        if (!(item->type & SP_JSON_STRING_IS_CONST) && (item->string != NULL)) {
            global_hooks.deallocate(item->string);
        }
        global_hooks.deallocate(item);
        item = next;
    }
}

/* get the decimal point character of the current locale */
static unsigned char get_decimal_point(void) { return '.'; }

typedef struct {
    const unsigned char *content;
    size_t length;
    size_t offset;
    size_t depth; /* How deeply nested (in arrays/objects) is the input at the current offset. */
    sp_json_hooks_impl_t hooks;
} sp_parse_buf_t;

/* check if the given size is left to read in a given parse buffer (starting with 1) */
#define can_read(buffer, size) ((buffer != NULL) && (((buffer)->offset + size) <= (buffer)->length))
/* check if the buffer can be accessed at the given index (starting with 0) */
#define can_access_at_index(buffer, index)                                                         \
    ((buffer != NULL) && (((buffer)->offset + index) < (buffer)->length))
#define cannot_access_at_index(buffer, index) (!can_access_at_index(buffer, index))
/* get a pointer to the buffer at the position */
#define buffer_at_offset(buffer) ((buffer)->content + (buffer)->offset)

/* Parse the input text to generate a number, and populate the result into item. */
static sp_json_bool_t parse_number(sp_json_t *const item, sp_parse_buf_t *const input_buffer) {

    unsigned char *after_end = NULL;
    unsigned char number_c_string[64];
    unsigned char decimal_point = get_decimal_point();
    size_t i = 0;
    int find_number_e = 0;
    int find_number_dot = 0;
    if ((input_buffer == NULL) || (input_buffer->content == NULL)) {
        return false;
    }

    /* copy the number into a temporary buffer and replace '.' with the decimal point
     * of the current locale (for strtod)
     * This also takes care of '\0' not necessarily being available for marking the end of the input
     */
    for (i = 0; (i < (sizeof(number_c_string) - 1)) && can_access_at_index(input_buffer, i); i++) {
        switch (buffer_at_offset(input_buffer)[i]) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case '+':
        case '-':
            number_c_string[i] = buffer_at_offset(input_buffer)[i];
            break;
        case 'e':
        case 'E':
            number_c_string[i] = buffer_at_offset(input_buffer)[i];
            find_number_e = 1;
            break;

        case '.':
            number_c_string[i] = decimal_point;
            find_number_dot = 1;
            break;

        default:
            goto loop_end;
        }
    }
loop_end:
    number_c_string[i] = '\0';

    if (find_number_dot == 1 || find_number_e == 1) {
        item->valuedouble = strtod((const char *)number_c_string, (char **)&after_end);
        item->valueint = 0;
        item->type = SP_JSON_NUMBER;
    } else {
        item->valueint = strtoll((const char *)number_c_string, (char **)&after_end, 10);
        item->valuedouble = 0;
        item->type = SP_JSON_INT;
    }

    if (number_c_string == after_end) {
        return false; /* parse_error */
    }

    input_buffer->offset += (size_t)(after_end - number_c_string);
    return true;
}

SP_JSON_API(char *) sp_json_set_valuestring(sp_json_t *object, const char *valuestring) {
    char *copy = NULL;
    /* if object's type is not SP_JSON_STRING or is SP_JSON_IS_REF, it should not set valuestring
     */
    if (!(object->type & SP_JSON_STRING) || (object->type & SP_JSON_IS_REF)) {
        return NULL;
    }
    if (strlen(valuestring) <= strlen(object->valuestring)) {
        strcpy(object->valuestring, valuestring);
        return object->valuestring;
    }
    copy = (char *)sp_json_strdup((const unsigned char *)valuestring, &global_hooks);
    if (copy == NULL) {
        return NULL;
    }
    if (object->valuestring != NULL) {
        sp_json_free(object->valuestring);
    }
    object->valuestring = copy;

    return copy;
}

typedef struct {
    unsigned char *buffer;
    size_t length;
    size_t offset;
    size_t depth; /* current nesting depth (for formatted printing) */
    sp_json_bool_t noalloc;
    sp_json_bool_t format; /* is this print a formatted print */
    sp_json_hooks_impl_t hooks;
} sp_print_buf_t;

/* realloc sp_print_buf_t if necessary to have at least "needed" bytes more */
static unsigned char *ensure(sp_print_buf_t *const p, size_t needed) {
    unsigned char *newbuffer = NULL;
    size_t newsize = 0;

    if ((p == NULL) || (p->buffer == NULL)) {
        return NULL;
    }

    if ((p->length > 0) && (p->offset >= p->length)) {
        /* make sure that offset is valid */
        return NULL;
    }

    if (needed > INT_MAX) {
        /* sizes bigger than INT_MAX are currently not supported */
        return NULL;
    }

    needed += p->offset + 1;
    if (needed <= p->length) {
        return p->buffer + p->offset;
    }

    if (p->noalloc) {
        return NULL;
    }

    /* calculate new buffer size */
    if (needed > (INT_MAX / 2)) {
        /* overflow of int, use INT_MAX if possible */
        if (needed <= INT_MAX) {
            newsize = INT_MAX;
        } else {
            return NULL;
        }
    } else {
        newsize = needed * 2;
    }

    if (p->hooks.reallocate != NULL) {
        /* reallocate with realloc if available */
        newbuffer = (unsigned char *)p->hooks.reallocate(p->buffer, newsize);
        if (newbuffer == NULL) {
            p->hooks.deallocate(p->buffer);
            p->length = 0;
            p->buffer = NULL;

            return NULL;
        }
    } else {
        /* otherwise reallocate manually */
        newbuffer = (unsigned char *)p->hooks.allocate(newsize);
        if (!newbuffer) {
            p->hooks.deallocate(p->buffer);
            p->length = 0;
            p->buffer = NULL;

            return NULL;
        }

        memcpy(newbuffer, p->buffer, p->offset + 1);
        p->hooks.deallocate(p->buffer);
    }
    p->length = newsize;
    p->buffer = newbuffer;

    return newbuffer + p->offset;
}

/* calculate the new length of the string in a sp_print_buf_t and update the offset */
static void update_offset(sp_print_buf_t *const buffer) {
    const unsigned char *buffer_pointer = NULL;
    if ((buffer == NULL) || (buffer->buffer == NULL)) {
        return;
    }
    buffer_pointer = buffer->buffer + buffer->offset;

    buffer->offset += strlen((const char *)buffer_pointer);
}

/* securely comparison of floating-point variables */
static sp_json_bool_t compare_double(double a, double b) {
    double maxVal = fabs(a) > fabs(b) ? fabs(a) : fabs(b);
    return (fabs(a - b) <= maxVal * DBL_EPSILON);
}

/* Render the integer nicely from the given item into a string. */
static sp_json_bool_t print_integer(const sp_json_t *const item, sp_print_buf_t *const output_buffer) {
    unsigned char *output_pointer = NULL;
    int length = 0;
    int i = 0;
    unsigned char number_buffer[32] = {0};

    if (output_buffer == NULL) {
        return false;
    }

    length = snprintf((char *)number_buffer, sizeof(number_buffer), "%" PRId64, item->valueint);
    if (length < 0 || length > (int)(sizeof(number_buffer) - 1)) {
        return false;
    }

    /* reserve appropriate space in the output */
    output_pointer = ensure(output_buffer, (size_t)length + sizeof(""));
    if (output_pointer == NULL) {
        return false;
    }

    /* copy the printed number to the output */
    for (i = 0; i < length; i++) {
        output_pointer[i] = number_buffer[i];
    }
    output_pointer[i] = '\0';

    output_buffer->offset += (size_t)length;

    return true;
}

/* Render the number nicely from the given item into a string. */
static sp_json_bool_t print_number(const sp_json_t *const item, sp_print_buf_t *const output_buffer) {
    unsigned char *output_pointer = NULL;
    double d = item->valuedouble;
    int length = 0;
    size_t i = 0;
    unsigned char number_buffer[26] = {0}; /* temporary buffer to print the number into */
    unsigned char decimal_point = get_decimal_point();
    double test = 0.0;

    if (output_buffer == NULL) {
        return false;
    }

    /* This checks for NaN and Infinity */
    if (isnan(d) || isinf(d)) {

        length = sprintf((char *)number_buffer, "null");

    } else if (d == (double)item->valueint) {

        length = sprintf((char *)number_buffer, "%" PRId64, item->valueint);

    } else {

        /* Try 15 decimal places of precision to avoid nonsignificant nonzero digits */
        length = sprintf((char *)number_buffer, "%1.15g", d);

        /* Check whether the original double can be recovered */
        if ((sscanf((char *)number_buffer, "%lg", &test) != 1) ||
            !compare_double((double)test, d)) {
            /* If not, print with 17 decimal places of precision */
            length = sprintf((char *)number_buffer, "%1.17g", d);
        }
    }

    /* sprintf failed or buffer overrun occurred */
    if ((length < 0) || (length > (int)(sizeof(number_buffer) - 1))) {
        return false;
    }

    /* reserve appropriate space in the output */
    output_pointer = ensure(output_buffer, (size_t)length + sizeof(""));
    if (output_pointer == NULL) {
        return false;
    }

    /* copy the printed number to the output and replace locale
     * dependent decimal point with '.' */
    for (i = 0; i < ((size_t)length); i++) {
        if (number_buffer[i] == decimal_point) {
            output_pointer[i] = '.';
            continue;
        }

        output_pointer[i] = number_buffer[i];
    }
    output_pointer[i] = '\0';

    output_buffer->offset += (size_t)length;

    return true;
}

/* parse 4 digit hexadecimal number */
static unsigned parse_hex4(const unsigned char *const input) {
    unsigned int h = 0;
    size_t i = 0;

    for (i = 0; i < 4; i++) {
        /* parse digit */
        if ((input[i] >= '0') && (input[i] <= '9')) {
            h += (unsigned int)input[i] - '0';
        } else if ((input[i] >= 'A') && (input[i] <= 'F')) {
            h += (unsigned int)10 + input[i] - 'A';
        } else if ((input[i] >= 'a') && (input[i] <= 'f')) {
            h += (unsigned int)10 + input[i] - 'a';
        } else /* invalid */
        {
            return 0;
        }

        if (i < 3) {
            /* shift left to make place for the next nibble */
            h = h << 4;
        }
    }

    return h;
}

/* converts a UTF-16 literal to UTF-8
 * A literal can be one or two sequences of the form \uXXXX */
static unsigned char utf16_literal_to_utf8(const unsigned char *const input_pointer,
                                           const unsigned char *const input_end,
                                           unsigned char **output_pointer) {
    long unsigned int codepoint = 0;
    unsigned int first_code = 0;
    const unsigned char *first_sequence = input_pointer;
    unsigned char utf8_length = 0;
    unsigned char utf8_position = 0;
    unsigned char sequence_length = 0;
    unsigned char first_byte_mark = 0;

    if ((input_end - first_sequence) < 6) {
        /* input ends unexpectedly */
        goto fail;
    }

    /* get the first utf16 sequence */
    first_code = parse_hex4(first_sequence + 2);

    /* check that the code is valid */
    if (((first_code >= 0xDC00) && (first_code <= 0xDFFF))) {
        goto fail;
    }

    /* UTF16 surrogate pair */
    if ((first_code >= 0xD800) && (first_code <= 0xDBFF)) {
        const unsigned char *second_sequence = first_sequence + 6;
        unsigned int second_code = 0;
        sequence_length = 12; /* \uXXXX\uXXXX */

        if ((input_end - second_sequence) < 6) {
            /* input ends unexpectedly */
            goto fail;
        }

        if ((second_sequence[0] != '\\') || (second_sequence[1] != 'u')) {
            /* missing second half of the surrogate pair */
            goto fail;
        }

        /* get the second utf16 sequence */
        second_code = parse_hex4(second_sequence + 2);
        /* check that the code is valid */
        if ((second_code < 0xDC00) || (second_code > 0xDFFF)) {
            /* invalid second half of the surrogate pair */
            goto fail;
        }

        /* calculate the unicode codepoint from the surrogate pair */
        codepoint = 0x10000 + (((first_code & 0x3FF) << 10) | (second_code & 0x3FF));
    } else {
        sequence_length = 6; /* \uXXXX */
        codepoint = first_code;
    }

    /* encode as UTF-8
     * takes at maximum 4 bytes to encode:
     * 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx */
    if (codepoint < 0x80) {
        /* normal ascii, encoding 0xxxxxxx */
        utf8_length = 1;
    } else if (codepoint < 0x800) {
        /* two bytes, encoding 110xxxxx 10xxxxxx */
        utf8_length = 2;
        first_byte_mark = 0xC0; /* 11000000 */
    } else if (codepoint < 0x10000) {
        /* three bytes, encoding 1110xxxx 10xxxxxx 10xxxxxx */
        utf8_length = 3;
        first_byte_mark = 0xE0; /* 11100000 */
    } else if (codepoint <= 0x10FFFF) {
        /* four bytes, encoding 1110xxxx 10xxxxxx 10xxxxxx 10xxxxxx */
        utf8_length = 4;
        first_byte_mark = 0xF0; /* 11110000 */
    } else {
        /* invalid unicode codepoint */
        goto fail;
    }

    /* encode as utf8 */
    for (utf8_position = (unsigned char)(utf8_length - 1); utf8_position > 0; utf8_position--) {
        /* 10xxxxxx */
        (*output_pointer)[utf8_position] = (unsigned char)((codepoint | 0x80) & 0xBF);
        codepoint >>= 6;
    }
    /* encode first byte */
    if (utf8_length > 1) {
        (*output_pointer)[0] = (unsigned char)((codepoint | first_byte_mark) & 0xFF);
    } else {
        (*output_pointer)[0] = (unsigned char)(codepoint & 0x7F);
    }

    *output_pointer += utf8_length;

    return sequence_length;

fail:
    return 0;
}

/* Parse the input text into an unescaped cinput, and populate item. */
static sp_json_bool_t parse_string(sp_json_t *const item, sp_parse_buf_t *const input_buffer) {
    const unsigned char *input_pointer = buffer_at_offset(input_buffer) + 1;
    const unsigned char *input_end = buffer_at_offset(input_buffer) + 1;
    unsigned char *output_pointer = NULL;
    unsigned char *output = NULL;

    /* not a string */
    if (buffer_at_offset(input_buffer)[0] != '\"') {
        goto fail;
    }

    {
        /* calculate approximate size of the output (overestimate) */
        size_t allocation_length = 0;
        size_t skipped_bytes = 0;
        while (((size_t)(input_end - input_buffer->content) < input_buffer->length) &&
               (*input_end != '\"')) {
            /* is escape sequence */
            if (input_end[0] == '\\') {
                if ((size_t)(input_end + 1 - input_buffer->content) >= input_buffer->length) {
                    /* prevent buffer overflow when last input character is a backslash */
                    goto fail;
                }
                skipped_bytes++;
                input_end++;
            }
            input_end++;
        }
        if (((size_t)(input_end - input_buffer->content) >= input_buffer->length) ||
            (*input_end != '\"')) {
            goto fail; /* string ended unexpectedly */
        }

        /* This is at most how much we need for the output */
        allocation_length = (size_t)(input_end - buffer_at_offset(input_buffer)) - skipped_bytes;
        output = (unsigned char *)input_buffer->hooks.allocate(allocation_length + sizeof(""));
        if (output == NULL) {
            goto fail; /* allocation failure */
        }
    }

    output_pointer = output;
    /* loop through the string literal */
    while (input_pointer < input_end) {
        if (*input_pointer != '\\') {
            *output_pointer++ = *input_pointer++;
        }
        /* escape sequence */
        else {
            unsigned char sequence_length = 2;
            if ((input_end - input_pointer) < 1) {
                goto fail;
            }

            switch (input_pointer[1]) {
            case 'b':
                *output_pointer++ = '\b';
                break;
            case 'f':
                *output_pointer++ = '\f';
                break;
            case 'n':
                *output_pointer++ = '\n';
                break;
            case 'r':
                *output_pointer++ = '\r';
                break;
            case 't':
                *output_pointer++ = '\t';
                break;
            case '\"':
            case '\\':
            case '/':
                *output_pointer++ = input_pointer[1];
                break;

            /* UTF-16 literal */
            case 'u':
                sequence_length = utf16_literal_to_utf8(input_pointer, input_end, &output_pointer);
                if (sequence_length == 0) {
                    /* failed to convert UTF16-literal to UTF-8 */
                    goto fail;
                }
                break;

            default:
                goto fail;
            }
            input_pointer += sequence_length;
        }
    }

    /* zero terminate the output */
    *output_pointer = '\0';

    item->type = SP_JSON_STRING;
    item->valuestring = (char *)output;

    input_buffer->offset = (size_t)(input_end - input_buffer->content);
    input_buffer->offset++;

    return true;

fail:
    if (output != NULL) {
        input_buffer->hooks.deallocate(output);
    }

    if (input_pointer != NULL) {
        input_buffer->offset = (size_t)(input_pointer - input_buffer->content);
    }

    return false;
}

/* Render the cstring provided to an escaped version that can be printed. */
static sp_json_bool_t print_string_ptr(const unsigned char *const input,
                                   sp_print_buf_t *const output_buffer) {
    const unsigned char *input_pointer = NULL;
    unsigned char *output = NULL;
    unsigned char *output_pointer = NULL;
    size_t output_length = 0;
    /* numbers of additional characters needed for escaping */
    size_t escape_characters = 0;

    if (output_buffer == NULL) {
        return false;
    }

    /* empty string */
    if (input == NULL) {
        output = ensure(output_buffer, sizeof("\"\""));
        if (output == NULL) {
            return false;
        }
        strcpy((char *)output, "\"\"");

        return true;
    }

    /* set "flag" to 1 if something needs to be escaped */
    for (input_pointer = input; *input_pointer; input_pointer++) {
        switch (*input_pointer) {
        case '\"':
        case '\\':
        case '\b':
        case '\f':
        case '\n':
        case '\r':
        case '\t':
            /* one character escape sequence */
            escape_characters++;
            break;
        default:
            if (*input_pointer < 32) {
                /* UTF-16 escape sequence uXXXX */
                escape_characters += 5;
            }
            break;
        }
    }
    output_length = (size_t)(input_pointer - input) + escape_characters;

    output = ensure(output_buffer, output_length + sizeof("\"\""));
    if (output == NULL) {
        return false;
    }

    /* no characters have to be escaped */
    if (escape_characters == 0) {
        output[0] = '\"';
        memcpy(output + 1, input, output_length);
        output[output_length + 1] = '\"';
        output[output_length + 2] = '\0';

        return true;
    }

    output[0] = '\"';
    output_pointer = output + 1;
    /* copy the string */
    for (input_pointer = input; *input_pointer != '\0'; (void)input_pointer++, output_pointer++) {
        if ((*input_pointer > 31) && (*input_pointer != '\"') && (*input_pointer != '\\')) {
            /* normal character, copy */
            *output_pointer = *input_pointer;
        } else {
            /* character needs to be escaped */
            *output_pointer++ = '\\';
            switch (*input_pointer) {
            case '\\':
                *output_pointer = '\\';
                break;
            case '\"':
                *output_pointer = '\"';
                break;
            case '\b':
                *output_pointer = 'b';
                break;
            case '\f':
                *output_pointer = 'f';
                break;
            case '\n':
                *output_pointer = 'n';
                break;
            case '\r':
                *output_pointer = 'r';
                break;
            case '\t':
                *output_pointer = 't';
                break;
            default:
                /* escape and print as unicode codepoint */
                sprintf((char *)output_pointer, "u%04x", *input_pointer);
                output_pointer += 4;
                break;
            }
        }
    }
    output[output_length + 1] = '\"';
    output[output_length + 2] = '\0';

    return true;
}

/* Invoke print_string_ptr (which is useful) on an item. */
static sp_json_bool_t print_string(const sp_json_t *const item, sp_print_buf_t *const p) {
    return print_string_ptr((unsigned char *)item->valuestring, p);
}

/* Predeclare these prototypes. */
static sp_json_bool_t parse_value(sp_json_t *const item, sp_parse_buf_t *const input_buffer);
static sp_json_bool_t print_value(const sp_json_t *const item, sp_print_buf_t *const output_buffer);
static sp_json_bool_t parse_array(sp_json_t *const item, sp_parse_buf_t *const input_buffer);
static sp_json_bool_t print_array(const sp_json_t *const item, sp_print_buf_t *const output_buffer);
static sp_json_bool_t parse_object(sp_json_t *const item, sp_parse_buf_t *const input_buffer);
static sp_json_bool_t print_object(const sp_json_t *const item, sp_print_buf_t *const output_buffer);

/* Utility to jump whitespace and cr/lf */
static sp_parse_buf_t *buffer_skip_whitespace(sp_parse_buf_t *const buffer) {
    if ((buffer == NULL) || (buffer->content == NULL)) {
        return NULL;
    }

    if (cannot_access_at_index(buffer, 0)) {
        return buffer;
    }

    while (can_access_at_index(buffer, 0) && (buffer_at_offset(buffer)[0] <= 32)) {
        buffer->offset++;
    }

    if (buffer->offset == buffer->length) {
        buffer->offset--;
    }

    return buffer;
}

/* skip the UTF-8 BOM (byte order mark) if it is at the beginning of a buffer */
static sp_parse_buf_t *skip_utf8_bom(sp_parse_buf_t *const buffer) {
    if ((buffer == NULL) || (buffer->content == NULL) || (buffer->offset != 0)) {
        return NULL;
    }

    if (can_access_at_index(buffer, 4) &&
        (strncmp((const char *)buffer_at_offset(buffer), "\xEF\xBB\xBF", 3) == 0)) {
        buffer->offset += 3;
    }

    return buffer;
}

SP_JSON_API(sp_json_t *)
sp_json_parse_opts(const char *value, const char **return_parse_end,
                    sp_json_bool_t require_null_terminated) {
    size_t buffer_length;

    if (NULL == value) {
        return NULL;
    }

    /* Adding null character size due to require_null_terminated. */
    buffer_length = strlen(value) + sizeof("");

    return sp_json_parse_length_opts(value, buffer_length, return_parse_end,
                                     require_null_terminated);
}

/* Parse an object - create a new root, and populate. */
SP_JSON_API(sp_json_t *)
sp_json_parse_length_opts(const char *value, size_t buffer_length, const char **return_parse_end,
                          sp_json_bool_t require_null_terminated) {
    sp_parse_buf_t buffer = {0, 0, 0, 0, {0, 0, 0}};
    sp_json_t *item = NULL;

    /* reset error position */
    global_error.json = NULL;
    global_error.position = 0;

    if (value == NULL || 0 == buffer_length) {
        goto fail;
    }

    buffer.content = (const unsigned char *)value;
    buffer.length = buffer_length;
    buffer.offset = 0;
    buffer.hooks = global_hooks;

    item = sp_json_new_item(&global_hooks);
    if (item == NULL) /* memory fail */
    {
        goto fail;
    }

    if (!parse_value(item, buffer_skip_whitespace(skip_utf8_bom(&buffer)))) {
        /* parse failure. ep is set. */
        goto fail;
    }

    /* if we require null-terminated JSON without appended garbage, skip and then check for a null
     * terminator */
    if (require_null_terminated) {
        buffer_skip_whitespace(&buffer);
        if ((buffer.offset >= buffer.length) || buffer_at_offset(&buffer)[0] != '\0') {
            goto fail;
        }
    }
    if (return_parse_end) {
        *return_parse_end = (const char *)buffer_at_offset(&buffer);
    }

    return item;

fail:
    if (item != NULL) {
        sp_json_delete(item);
    }

    if (value != NULL) {
        error local_error;
        local_error.json = (const unsigned char *)value;
        local_error.position = 0;

        if (buffer.offset < buffer.length) {
            local_error.position = buffer.offset;
        } else if (buffer.length > 0) {
            local_error.position = buffer.length - 1;
        }

        if (return_parse_end != NULL) {
            *return_parse_end = (const char *)local_error.json + local_error.position;
        }

        global_error = local_error;
    }

    return NULL;
}

/* Default options for sp_json_parse */
SP_JSON_API(sp_json_t *) sp_json_parse(const char *value) { return sp_json_parse_opts(value, 0, 0); }

SP_JSON_API(sp_json_t *) sp_json_parse_length(const char *value, size_t buffer_length) {
    return sp_json_parse_length_opts(value, buffer_length, 0, 0);
}

#define cjson_min(a, b) (((a) < (b)) ? (a) : (b))

static unsigned char *print(const sp_json_t *const item, sp_json_bool_t format,
                            const sp_json_hooks_impl_t *const hooks) {
    static const size_t default_buffer_size = 256;
    sp_print_buf_t buffer[1];
    unsigned char *printed = NULL;

    memset(buffer, 0, sizeof(buffer));

    /* create buffer */
    buffer->buffer = (unsigned char *)hooks->allocate(default_buffer_size);
    buffer->length = default_buffer_size;
    buffer->format = format;
    buffer->hooks = *hooks;
    if (buffer->buffer == NULL) {
        goto fail;
    }

    /* print the value */
    if (!print_value(item, buffer)) {
        goto fail;
    }
    update_offset(buffer);

    /* check if reallocate is available */
    if (hooks->reallocate != NULL) {
        printed = (unsigned char *)hooks->reallocate(buffer->buffer, buffer->offset + 1);
        if (printed == NULL) {
            goto fail;
        }
        buffer->buffer = NULL;
    } else /* otherwise copy the JSON over to a new buffer */
    {
        printed = (unsigned char *)hooks->allocate(buffer->offset + 1);
        if (printed == NULL) {
            goto fail;
        }
        memcpy(printed, buffer->buffer, cjson_min(buffer->length, buffer->offset + 1));
        printed[buffer->offset] = '\0'; /* just to be sure */

        /* free the buffer */
        hooks->deallocate(buffer->buffer);
    }

    return printed;

fail:
    if (buffer->buffer != NULL) {
        hooks->deallocate(buffer->buffer);
    }

    if (printed != NULL) {
        hooks->deallocate(printed);
    }

    return NULL;
}

/* Render a sp_json_t item/entity/structure to text. */
SP_JSON_API(char *) sp_json_print(const sp_json_t *item) {
    return (char *)print(item, true, &global_hooks);
}

SP_JSON_API(char *) sp_json_print_unformatted(const sp_json_t *item) {
    return (char *)print(item, false, &global_hooks);
}

SP_JSON_API(char *) sp_json_print_buffered(const sp_json_t *item, int prebuffer, sp_json_bool_t fmt) {
    sp_print_buf_t p = {0, 0, 0, 0, 0, 0, {0, 0, 0}};

    if (prebuffer < 0) {
        return NULL;
    }

    p.buffer = (unsigned char *)global_hooks.allocate((size_t)prebuffer);
    if (!p.buffer) {
        return NULL;
    }

    p.length = (size_t)prebuffer;
    p.offset = 0;
    p.noalloc = false;
    p.format = fmt;
    p.hooks = global_hooks;

    if (!print_value(item, &p)) {
        global_hooks.deallocate(p.buffer);
        return NULL;
    }

    return (char *)p.buffer;
}

SP_JSON_API(sp_json_bool_t)
sp_json_print_preallocated(sp_json_t *item, char *buffer, const int length, const sp_json_bool_t format) {
    sp_print_buf_t p = {0, 0, 0, 0, 0, 0, {0, 0, 0}};

    if ((length < 0) || (buffer == NULL)) {
        return false;
    }

    p.buffer = (unsigned char *)buffer;
    p.length = (size_t)length;
    p.offset = 0;
    p.noalloc = true;
    p.format = format;
    p.hooks = global_hooks;

    return print_value(item, &p);
}

/* Parser core - when encountering text, process appropriately. */
static sp_json_bool_t parse_value(sp_json_t *const item, sp_parse_buf_t *const input_buffer) {
    if ((input_buffer == NULL) || (input_buffer->content == NULL)) {
        return false; /* no input */
    }

    /* parse the different types of values */
    /* null */
    if (can_read(input_buffer, 4) &&
        (strncmp((const char *)buffer_at_offset(input_buffer), "null", 4) == 0)) {
        item->type = SP_JSON_NULL;
        input_buffer->offset += 4;
        return true;
    }
    /* false */
    if (can_read(input_buffer, 5) &&
        (strncmp((const char *)buffer_at_offset(input_buffer), "false", 5) == 0)) {
        item->type = SP_JSON_BOOL;
        item->valueint = 0;
        input_buffer->offset += 5;
        return true;
    }
    /* true */
    if (can_read(input_buffer, 4) &&
        (strncmp((const char *)buffer_at_offset(input_buffer), "true", 4) == 0)) {
        item->type = SP_JSON_BOOL;
        item->valueint = 1;
        input_buffer->offset += 4;
        return true;
    }
    /* string */
    if (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == '\"')) {
        return parse_string(item, input_buffer);
    }
    /* number */
    if (can_access_at_index(input_buffer, 0) && ((buffer_at_offset(input_buffer)[0] == '-') ||
                                                 ((buffer_at_offset(input_buffer)[0] >= '0') &&
                                                  (buffer_at_offset(input_buffer)[0] <= '9')))) {
        return parse_number(item, input_buffer);
    }
    /* array */
    if (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == '[')) {
        return parse_array(item, input_buffer);
    }
    /* object */
    if (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == '{')) {
        return parse_object(item, input_buffer);
    }

    return false;
}

/* Render a value to text. */
static sp_json_bool_t print_value(const sp_json_t *const item, sp_print_buf_t *const output_buffer) {
    unsigned char *output = NULL;

    if ((item == NULL) || (output_buffer == NULL)) {
        return false;
    }

    switch ((item->type) & 0xFF) {
    case SP_JSON_NULL:
        output = ensure(output_buffer, 5);
        if (output == NULL) {
            return false;
        }
        strcpy((char *)output, "null");
        return true;

    case SP_JSON_BOOL:
        if (item->valueint == 1) {
            output = ensure(output_buffer, 5);
            if (output == NULL) {
                return false;
            }
            strcpy((char *)output, "true");
        } else {
            output = ensure(output_buffer, 6);
            if (output == NULL) {
                return false;
            }
            strcpy((char *)output, "false");
        }

        return true;

    case SP_JSON_INT:
        return print_integer(item, output_buffer);

    case SP_JSON_NUMBER:
        return print_number(item, output_buffer);

    case SP_JSON_RAW: {
        size_t raw_length = 0;
        if (item->valuestring == NULL) {
            return false;
        }

        raw_length = strlen(item->valuestring) + sizeof("");
        output = ensure(output_buffer, raw_length);
        if (output == NULL) {
            return false;
        }
        memcpy(output, item->valuestring, raw_length);
        return true;
    }

    case SP_JSON_STRING:
        return print_string(item, output_buffer);

    case SP_JSON_ARRAY:
        return print_array(item, output_buffer);

    case SP_JSON_OBJECT:
        return print_object(item, output_buffer);

    default:
        return false;
    }
}

/* Build an array from input text. */
static sp_json_bool_t parse_array(sp_json_t *const item, sp_parse_buf_t *const input_buffer) {
    sp_json_t *head = NULL; /* head of the linked list */
    sp_json_t *current_item = NULL;

    if (input_buffer->depth >= SP_JSON_NESTING_LIMIT) {
        return false; /* to deeply nested */
    }
    input_buffer->depth++;

    if (buffer_at_offset(input_buffer)[0] != '[') {
        /* not an array */
        goto fail;
    }

    input_buffer->offset++;
    buffer_skip_whitespace(input_buffer);
    if (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == ']')) {
        /* empty array */
        goto success;
    }

    /* check if we skipped to the end of the buffer */
    if (cannot_access_at_index(input_buffer, 0)) {
        input_buffer->offset--;
        goto fail;
    }

    /* step back to character in front of the first element */
    input_buffer->offset--;
    /* loop through the comma separated array elements */
    do {
        /* allocate next item */
        sp_json_t *new_item = sp_json_new_item(&(input_buffer->hooks));
        if (new_item == NULL) {
            goto fail; /* allocation failure */
        }

        /* attach next item to list */
        if (head == NULL) {
            /* start the linked list */
            current_item = head = new_item;
        } else {
            /* add to the end and advance */
            current_item->next = new_item;
            new_item->prev = current_item;
            current_item = new_item;
        }

        /* parse next value */
        input_buffer->offset++;
        buffer_skip_whitespace(input_buffer);
        if (!parse_value(current_item, input_buffer)) {
            goto fail; /* failed to parse value */
        }
        buffer_skip_whitespace(input_buffer);
    } while (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == ','));

    if (cannot_access_at_index(input_buffer, 0) || buffer_at_offset(input_buffer)[0] != ']') {
        goto fail; /* expected end of array */
    }

success:
    input_buffer->depth--;

    if (head != NULL) {
        head->prev = current_item;
    }

    item->type = SP_JSON_ARRAY;
    item->child = head;

    input_buffer->offset++;

    return true;

fail:
    if (head != NULL) {
        sp_json_delete(head);
    }

    return false;
}

/* Render an array to text */
static sp_json_bool_t print_array(const sp_json_t *const item, sp_print_buf_t *const output_buffer) {
    unsigned char *output_pointer = NULL;
    size_t length = 0;
    sp_json_t *current_element = item->child;

    if (output_buffer == NULL) {
        return false;
    }

    /* Compose the output array. */
    /* opening square bracket */
    output_pointer = ensure(output_buffer, 1);
    if (output_pointer == NULL) {
        return false;
    }

    *output_pointer = '[';
    output_buffer->offset++;
    output_buffer->depth++;

    while (current_element != NULL) {
        if (!print_value(current_element, output_buffer)) {
            return false;
        }
        update_offset(output_buffer);
        if (current_element->next) {
            length = (size_t)(output_buffer->format ? 2 : 1);
            output_pointer = ensure(output_buffer, length + 1);
            if (output_pointer == NULL) {
                return false;
            }
            *output_pointer++ = ',';
            if (output_buffer->format) {
                *output_pointer++ = ' ';
            }
            *output_pointer = '\0';
            output_buffer->offset += length;
        }
        current_element = current_element->next;
    }

    output_pointer = ensure(output_buffer, 2);
    if (output_pointer == NULL) {
        return false;
    }
    *output_pointer++ = ']';
    *output_pointer = '\0';
    output_buffer->depth--;

    return true;
}

/* Build an object from the text. */
static sp_json_bool_t parse_object(sp_json_t *const item, sp_parse_buf_t *const input_buffer) {
    sp_json_t *head = NULL; /* linked list head */
    sp_json_t *current_item = NULL;

    if (input_buffer->depth >= SP_JSON_NESTING_LIMIT) {
        return false; /* to deeply nested */
    }
    input_buffer->depth++;

    if (cannot_access_at_index(input_buffer, 0) || (buffer_at_offset(input_buffer)[0] != '{')) {
        goto fail; /* not an object */
    }

    input_buffer->offset++;
    buffer_skip_whitespace(input_buffer);
    if (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == '}')) {
        goto success; /* empty object */
    }

    /* check if we skipped to the end of the buffer */
    if (cannot_access_at_index(input_buffer, 0)) {
        input_buffer->offset--;
        goto fail;
    }

    /* step back to character in front of the first element */
    input_buffer->offset--;
    /* loop through the comma separated array elements */
    do {
        /* allocate next item */
        sp_json_t *new_item = sp_json_new_item(&(input_buffer->hooks));
        if (new_item == NULL) {
            goto fail; /* allocation failure */
        }

        /* attach next item to list */
        if (head == NULL) {
            /* start the linked list */
            current_item = head = new_item;
        } else {
            /* add to the end and advance */
            current_item->next = new_item;
            new_item->prev = current_item;
            current_item = new_item;
        }

        /* parse the name of the child */
        input_buffer->offset++;
        buffer_skip_whitespace(input_buffer);
        if (!parse_string(current_item, input_buffer)) {
            goto fail; /* failed to parse name */
        }
        buffer_skip_whitespace(input_buffer);

        /* swap valuestring and string, because we parsed the name */
        current_item->string = current_item->valuestring;
        current_item->valuestring = NULL;

        if (cannot_access_at_index(input_buffer, 0) || (buffer_at_offset(input_buffer)[0] != ':')) {
            goto fail; /* invalid object */
        }

        /* parse the value */
        input_buffer->offset++;
        buffer_skip_whitespace(input_buffer);
        if (!parse_value(current_item, input_buffer)) {
            goto fail; /* failed to parse value */
        }
        buffer_skip_whitespace(input_buffer);
    } while (can_access_at_index(input_buffer, 0) && (buffer_at_offset(input_buffer)[0] == ','));

    if (cannot_access_at_index(input_buffer, 0) || (buffer_at_offset(input_buffer)[0] != '}')) {
        goto fail; /* expected end of object */
    }

success:
    input_buffer->depth--;

    if (head != NULL) {
        head->prev = current_item;
    }

    item->type = SP_JSON_OBJECT;
    item->child = head;

    input_buffer->offset++;
    return true;

fail:
    if (head != NULL) {
        sp_json_delete(head);
    }

    return false;
}

/* Render an object to text. */
static sp_json_bool_t print_object(const sp_json_t *const item, sp_print_buf_t *const output_buffer) {
    unsigned char *output_pointer = NULL;
    size_t length = 0;
    sp_json_t *current_item = item->child;

    if (output_buffer == NULL) {
        return false;
    }

    /* Compose the output: */
    length = (size_t)(output_buffer->format ? 2 : 1); /* fmt: {\n */
    output_pointer = ensure(output_buffer, length + 1);
    if (output_pointer == NULL) {
        return false;
    }

    *output_pointer++ = '{';
    output_buffer->depth++;
    if (output_buffer->format) {
        *output_pointer++ = '\n';
    }
    output_buffer->offset += length;

    while (current_item) {
        if (output_buffer->format) {
            size_t i;
            output_pointer = ensure(output_buffer, output_buffer->depth);
            if (output_pointer == NULL) {
                return false;
            }
            for (i = 0; i < output_buffer->depth; i++) {
                *output_pointer++ = '\t';
            }
            output_buffer->offset += output_buffer->depth;
        }

        /* print key */
        if (!print_string_ptr((unsigned char *)current_item->string, output_buffer)) {
            return false;
        }
        update_offset(output_buffer);

        length = (size_t)(output_buffer->format ? 2 : 1);
        output_pointer = ensure(output_buffer, length);
        if (output_pointer == NULL) {
            return false;
        }
        *output_pointer++ = ':';
        if (output_buffer->format) {
            *output_pointer++ = '\t';
        }
        output_buffer->offset += length;

        /* print value */
        if (!print_value(current_item, output_buffer)) {
            return false;
        }
        update_offset(output_buffer);

        /* print comma if not last */
        length = ((size_t)(output_buffer->format ? 1 : 0) + (size_t)(current_item->next ? 1 : 0));
        output_pointer = ensure(output_buffer, length + 1);
        if (output_pointer == NULL) {
            return false;
        }
        if (current_item->next) {
            *output_pointer++ = ',';
        }

        if (output_buffer->format) {
            *output_pointer++ = '\n';
        }
        *output_pointer = '\0';
        output_buffer->offset += length;

        current_item = current_item->next;
    }

    output_pointer = ensure(output_buffer, output_buffer->format ? (output_buffer->depth + 1) : 2);
    if (output_pointer == NULL) {
        return false;
    }
    if (output_buffer->format) {
        size_t i;
        for (i = 0; i < (output_buffer->depth - 1); i++) {
            *output_pointer++ = '\t';
        }
    }
    *output_pointer++ = '}';
    *output_pointer = '\0';
    output_buffer->depth--;

    return true;
}

/* Get Array size/item / object item. */
SP_JSON_API(int) sp_json_array_size(const sp_json_t *array) {
    sp_json_t *child = NULL;
    size_t size = 0;

    if (array == NULL) {
        return 0;
    }

    child = array->child;

    while (child != NULL) {
        size++;
        child = child->next;
    }

    /* FIXME: Can overflow here. Cannot be fixed without breaking the API */

    return (int)size;
}

static sp_json_t *get_array_item(const sp_json_t *array, size_t index) {
    sp_json_t *current_child = NULL;

    if (array == NULL) {
        return NULL;
    }

    current_child = array->child;
    while ((current_child != NULL) && (index > 0)) {
        index--;
        current_child = current_child->next;
    }

    return current_child;
}

SP_JSON_API(sp_json_t *) sp_json_array_get(const sp_json_t *array, int index) {
    if (index < 0) {
        return NULL;
    }

    return get_array_item(array, (size_t)index);
}

static sp_json_t *get_object_item(const sp_json_t *const object, const char *const name,
                              const sp_json_bool_t case_sensitive) {
    sp_json_t *current_element = NULL;

    if ((object == NULL) || (name == NULL)) {
        return NULL;
    }

    current_element = object->child;
    if (case_sensitive) {
        while ((current_element != NULL) && (current_element->string != NULL) &&
               (strcmp(name, current_element->string) != 0)) {
            current_element = current_element->next;
        }
    } else {
        while ((current_element != NULL) &&
               (case_insensitive_strcmp((const unsigned char *)name,
                                        (const unsigned char *)(current_element->string)) != 0)) {
            current_element = current_element->next;
        }
    }

    if ((current_element == NULL) || (current_element->string == NULL)) {
        return NULL;
    }

    return current_element;
}

SP_JSON_API(sp_json_t *) sp_json_object_get(const sp_json_t *const object, const char *const string) {
    return get_object_item(object, string, false);
}

SP_JSON_API(sp_json_t *)
sp_json_object_get_case(const sp_json_t *const object, const char *const string) {
    return get_object_item(object, string, true);
}

SP_JSON_API(sp_json_bool_t) sp_json_object_has(const sp_json_t *object, const char *string) {
    return sp_json_object_get(object, string) ? 1 : 0;
}

/* Utility for array list handling. */
static void suffix_object(sp_json_t *prev, sp_json_t *item) {
    prev->next = item;
    item->prev = prev;
}

/* Utility for handling references. */
static sp_json_t *create_reference(const sp_json_t *item, const sp_json_hooks_impl_t *const hooks) {
    sp_json_t *reference = NULL;
    if (item == NULL) {
        return NULL;
    }

    reference = sp_json_new_item(hooks);
    if (reference == NULL) {
        return NULL;
    }

    memcpy(reference, item, sizeof(sp_json_t));
    reference->string = NULL;
    reference->type |= SP_JSON_IS_REF;
    reference->next = reference->prev = NULL;
    return reference;
}

static sp_json_bool_t add_item_to_array(sp_json_t *array, sp_json_t *item) {
    sp_json_t *child = NULL;

    if ((item == NULL) || (array == NULL) || (array == item)) {
        return false;
    }

    child = array->child;
    /*
     * To find the last item in array quickly, we use prev in array
     */
    if (child == NULL) {
        /* list is empty, start new one */
        array->child = item;
        item->prev = item;
        item->next = NULL;
    } else {
        /* append to the end */
        if (child->prev) {
            suffix_object(child->prev, item);
            array->child->prev = item;
        }
    }

    return true;
}

/* Add item to array/object. */
SP_JSON_API(sp_json_bool_t) sp_json_array_add(sp_json_t *array, sp_json_t *item) {
    return add_item_to_array(array, item);
}

#if defined(__clang__) ||                                                                          \
    (defined(__GNUC__) && ((__GNUC__ > 4) || ((__GNUC__ == 4) && (__GNUC_MINOR__ > 5))))
#pragma GCC diagnostic push
#endif
#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wcast-qual"
#endif
/* helper function to cast away const */
static void *cast_away_const(const void *string) { return (void *)string; }
#if defined(__clang__) ||                                                                          \
    (defined(__GNUC__) && ((__GNUC__ > 4) || ((__GNUC__ == 4) && (__GNUC_MINOR__ > 5))))
#pragma GCC diagnostic pop
#endif

static sp_json_bool_t add_item_to_object(sp_json_t *const object, const char *const string,
                                     sp_json_t *const item, const sp_json_hooks_impl_t *const hooks,
                                     const sp_json_bool_t constant_key) {
    char *new_key = NULL;
    int new_type = SP_JSON_INVALID;

    if ((object == NULL) || (string == NULL) || (item == NULL) || (object == item)) {
        return false;
    }

    if (constant_key) {
        new_key = (char *)cast_away_const(string);
        new_type = item->type | SP_JSON_STRING_IS_CONST;
    } else {
        new_key = (char *)sp_json_strdup((const unsigned char *)string, hooks);
        if (new_key == NULL) {
            return false;
        }

        new_type = item->type & ~SP_JSON_STRING_IS_CONST;
    }

    if (!(item->type & SP_JSON_STRING_IS_CONST) && (item->string != NULL)) {
        hooks->deallocate(item->string);
    }

    item->string = new_key;
    item->type = new_type;

    return add_item_to_array(object, item);
}

SP_JSON_API(sp_json_bool_t) sp_json_object_add(sp_json_t *object, const char *string, sp_json_t *item) {
    return add_item_to_object(object, string, item, &global_hooks, false);
}

/* Add an item to an object with constant string as key */
SP_JSON_API(sp_json_bool_t) sp_json_object_add_cs(sp_json_t *object, const char *string, sp_json_t *item) {
    return add_item_to_object(object, string, item, &global_hooks, true);
}

SP_JSON_API(sp_json_bool_t) sp_json_array_add_ref(sp_json_t *array, sp_json_t *item) {
    if (array == NULL) {
        return false;
    }

    return add_item_to_array(array, create_reference(item, &global_hooks));
}

SP_JSON_API(sp_json_bool_t)
sp_json_object_add_ref(sp_json_t *object, const char *string, sp_json_t *item) {
    if ((object == NULL) || (string == NULL)) {
        return false;
    }

    return add_item_to_object(object, string, create_reference(item, &global_hooks), &global_hooks,
                              false);
}

SP_JSON_API(sp_json_t *) sp_json_object_add_null(sp_json_t *const object, const char *const name) {
    sp_json_t *null = sp_json_null_new();
    if (add_item_to_object(object, name, null, &global_hooks, false)) {
        return null;
    }

    sp_json_delete(null);
    return NULL;
}

SP_JSON_API(sp_json_t *) sp_json_object_add_true(sp_json_t *const object, const char *const name) {
    sp_json_t *true_item = sp_json_bool_new(1);
    if (add_item_to_object(object, name, true_item, &global_hooks, false)) {
        return true_item;
    }

    sp_json_delete(true_item);
    return NULL;
}

SP_JSON_API(sp_json_t *) sp_json_object_add_false(sp_json_t *const object, const char *const name) {
    sp_json_t *false_item = sp_json_bool_new(0);
    if (add_item_to_object(object, name, false_item, &global_hooks, false)) {
        return false_item;
    }

    sp_json_delete(false_item);
    return NULL;
}

SP_JSON_API(sp_json_t *)
sp_json_object_add_bool(sp_json_t *const object, const char *const name, const sp_json_bool_t boolean) {
    sp_json_t *bool_item = sp_json_bool_new(boolean);
    if (add_item_to_object(object, name, bool_item, &global_hooks, false)) {
        return bool_item;
    }

    sp_json_delete(bool_item);
    return NULL;
}

SP_JSON_API(sp_json_t *)
sp_json_object_add_int(sp_json_t *const object, const char *const name, const long long number) {
    sp_json_t *number_item = sp_json_int_new(number);
    if (add_item_to_object(object, name, number_item, &global_hooks, false)) {
        return number_item;
    }

    sp_json_delete(number_item);
    return NULL;
}

SP_JSON_API(sp_json_t *)
sp_json_object_add_number(sp_json_t *const object, const char *const name, const double number) {
    sp_json_t *number_item = sp_json_number_new(number);
    if (add_item_to_object(object, name, number_item, &global_hooks, false)) {
        return number_item;
    }

    sp_json_delete(number_item);
    return NULL;
}

SP_JSON_API(sp_json_t *)
sp_json_object_add_string(sp_json_t *const object, const char *const name, const char *const string) {
    sp_json_t *string_item = sp_json_string_new(string);
    if (add_item_to_object(object, name, string_item, &global_hooks, false)) {
        return string_item;
    }

    sp_json_delete(string_item);
    return NULL;
}

SP_JSON_API(sp_json_t *)
sp_json_object_add_raw(sp_json_t *const object, const char *const name, const char *const raw) {
    sp_json_t *raw_item = sp_json_raw_new(raw);
    if (add_item_to_object(object, name, raw_item, &global_hooks, false)) {
        return raw_item;
    }

    sp_json_delete(raw_item);
    return NULL;
}

SP_JSON_API(sp_json_t *) sp_json_object_add_object(sp_json_t *const object, const char *const name) {
    sp_json_t *object_item = sp_json_object_new();
    if (add_item_to_object(object, name, object_item, &global_hooks, false)) {
        return object_item;
    }

    sp_json_delete(object_item);
    return NULL;
}

SP_JSON_API(sp_json_t *) sp_json_object_add_array(sp_json_t *const object, const char *const name) {
    sp_json_t *array = sp_json_array_new();
    if (add_item_to_object(object, name, array, &global_hooks, false)) {
        return array;
    }

    sp_json_delete(array);
    return NULL;
}

SP_JSON_API(sp_json_t *) sp_json_detach_ptr(sp_json_t *parent, sp_json_t *const item) {
    if ((parent == NULL) || (item == NULL)) {
        return NULL;
    }

    if (item != parent->child) {
        /* not the first element */
        item->prev->next = item->next;
    }
    if (item->next != NULL) {
        /* not the last element */
        item->next->prev = item->prev;
    }

    if (item == parent->child) {
        /* first element */
        parent->child = item->next;
    } else if (item->next == NULL) {
        /* last element */
        parent->child->prev = item->prev;
    }

    /* make sure the detached item doesn't point anywhere anymore */
    item->prev = NULL;
    item->next = NULL;

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_array_detach(sp_json_t *array, int which) {
    if (which < 0) {
        return NULL;
    }

    return sp_json_detach_ptr(array, get_array_item(array, (size_t)which));
}

SP_JSON_API(void) sp_json_array_delete_item(sp_json_t *array, int which) {
    sp_json_delete(sp_json_array_detach(array, which));
}

SP_JSON_API(sp_json_t *) sp_json_object_detach(sp_json_t *object, const char *string) {
    sp_json_t *to_detach = sp_json_object_get(object, string);

    return sp_json_detach_ptr(object, to_detach);
}

SP_JSON_API(sp_json_t *) sp_json_object_detach_case(sp_json_t *object, const char *string) {
    sp_json_t *to_detach = sp_json_object_get_case(object, string);

    return sp_json_detach_ptr(object, to_detach);
}

SP_JSON_API(void) sp_json_object_delete_item(sp_json_t *object, const char *string) {
    sp_json_delete(sp_json_object_detach(object, string));
}

SP_JSON_API(void) sp_json_object_delete_item_case(sp_json_t *object, const char *string) {
    sp_json_delete(sp_json_object_detach_case(object, string));
}

/* Replace array/object items with new ones. */
SP_JSON_API(sp_json_bool_t) sp_json_array_insert(sp_json_t *array, int which, sp_json_t *newitem) {
    sp_json_t *after_inserted = NULL;

    if (which < 0) {
        return false;
    }

    after_inserted = get_array_item(array, (size_t)which);
    if (after_inserted == NULL) {
        return add_item_to_array(array, newitem);
    }

    newitem->next = after_inserted;
    newitem->prev = after_inserted->prev;
    after_inserted->prev = newitem;
    if (after_inserted == array->child) {
        array->child = newitem;
    } else {
        newitem->prev->next = newitem;
    }
    return true;
}

SP_JSON_API(sp_json_bool_t)
sp_json_replace_ptr(sp_json_t *const parent, sp_json_t *const item, sp_json_t *replacement) {
    if ((parent == NULL) || (parent->child == NULL) || (replacement == NULL) || (item == NULL)) {
        return false;
    }

    if (replacement == item) {
        return true;
    }

    replacement->next = item->next;
    replacement->prev = item->prev;

    if (replacement->next != NULL) {
        replacement->next->prev = replacement;
    }
    if (parent->child == item) {
        if (parent->child->prev == parent->child) {
            replacement->prev = replacement;
        }
        parent->child = replacement;
    } else { /*
              * To find the last item in array quickly, we use prev in array.
              * We can't modify the last item's next pointer where this item was the parent's child
              */
        if (replacement->prev != NULL) {
            replacement->prev->next = replacement;
        }
        if (replacement->next == NULL) {
            parent->child->prev = replacement;
        }
    }

    item->next = NULL;
    item->prev = NULL;
    sp_json_delete(item);

    return true;
}

SP_JSON_API(sp_json_bool_t) sp_json_array_replace(sp_json_t *array, int which, sp_json_t *newitem) {
    if (which < 0) {
        return false;
    }

    return sp_json_replace_ptr(array, get_array_item(array, (size_t)which), newitem);
}

static sp_json_bool_t replace_item_in_object(sp_json_t *object, const char *string, sp_json_t *replacement,
                                         sp_json_bool_t case_sensitive) {
    if ((replacement == NULL) || (string == NULL)) {
        return false;
    }

    /* replace the name in the replacement */
    if (!(replacement->type & SP_JSON_STRING_IS_CONST) && (replacement->string != NULL)) {
        sp_json_free(replacement->string);
    }
    replacement->string = (char *)sp_json_strdup((const unsigned char *)string, &global_hooks);
    if (replacement->string == NULL) {
        return false;
    }
    replacement->type &= ~SP_JSON_STRING_IS_CONST;

    return sp_json_replace_ptr(object, get_object_item(object, string, case_sensitive),
                                       replacement);
}

SP_JSON_API(sp_json_bool_t)
sp_json_object_replace(sp_json_t *object, const char *string, sp_json_t *newitem) {
    return replace_item_in_object(object, string, newitem, false);
}

SP_JSON_API(sp_json_bool_t)
sp_json_object_replace_case(sp_json_t *object, const char *string, sp_json_t *newitem) {
    return replace_item_in_object(object, string, newitem, true);
}

/* Create basic types: */
SP_JSON_API(sp_json_t *) sp_json_null_new(void) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_NULL;
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_bool_new(sp_json_bool_t boolean) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_BOOL;
        item->valueint = boolean;
        item->valuedouble = 0;
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_int_new(long long num) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_INT;
        item->valueint = num;
        item->valuedouble = 0;
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_number_new(double num) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_NUMBER;
        item->valueint = 0;
        item->valuedouble = num;
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_string_new(const char *string) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_STRING;
        item->valuestring = (char *)sp_json_strdup((const unsigned char *)string, &global_hooks);
        if (!item->valuestring) {
            sp_json_delete(item);
            return NULL;
        }
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_string_ref_new(const char *string) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item != NULL) {
        item->type = SP_JSON_STRING | SP_JSON_IS_REF;
        item->valuestring = (char *)cast_away_const(string);
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_object_ref_new(const sp_json_t *child) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item != NULL) {
        item->type = SP_JSON_OBJECT | SP_JSON_IS_REF;
        item->child = (sp_json_t *)cast_away_const(child);
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_array_ref_new(const sp_json_t *child) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item != NULL) {
        item->type = SP_JSON_ARRAY | SP_JSON_IS_REF;
        item->child = (sp_json_t *)cast_away_const(child);
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_raw_new(const char *raw) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_RAW;
        item->valuestring = (char *)sp_json_strdup((const unsigned char *)raw, &global_hooks);
        if (!item->valuestring) {
            sp_json_delete(item);
            return NULL;
        }
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_array_new(void) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_ARRAY;
    }

    return item;
}

SP_JSON_API(sp_json_t *) sp_json_object_new(void) {
    sp_json_t *item = sp_json_new_item(&global_hooks);
    if (item) {
        item->type = SP_JSON_OBJECT;
    }

    return item;
}

/* Create Arrays: */
SP_JSON_API(sp_json_t *) sp_json_int_array_new(const long long *numbers, int count) {
    size_t i = 0;
    sp_json_t *n = NULL;
    sp_json_t *p = NULL;
    sp_json_t *a = NULL;

    if ((count < 0) || (numbers == NULL)) {
        return NULL;
    }

    a = sp_json_array_new();

    for (i = 0; a && (i < (size_t)count); i++) {
        n = sp_json_int_new(numbers[i]);
        if (!n) {
            sp_json_delete(a);
            return NULL;
        }
        if (!i) {
            a->child = n;
        } else {
            suffix_object(p, n);
        }
        p = n;
    }

    if (a && a->child) {
        a->child->prev = n;
    }

    return a;
}

SP_JSON_API(sp_json_t *) sp_json_float_array_new(const float *numbers, int count) {
    size_t i = 0;
    sp_json_t *n = NULL;
    sp_json_t *p = NULL;
    sp_json_t *a = NULL;

    if ((count < 0) || (numbers == NULL)) {
        return NULL;
    }

    a = sp_json_array_new();

    for (i = 0; a && (i < (size_t)count); i++) {
        n = sp_json_number_new((double)numbers[i]);
        if (!n) {
            sp_json_delete(a);
            return NULL;
        }
        if (!i) {
            a->child = n;
        } else {
            suffix_object(p, n);
        }
        p = n;
    }

    if (a && a->child) {
        a->child->prev = n;
    }

    return a;
}

SP_JSON_API(sp_json_t *) sp_json_double_array_new(const double *numbers, int count) {
    size_t i = 0;
    sp_json_t *n = NULL;
    sp_json_t *p = NULL;
    sp_json_t *a = NULL;

    if ((count < 0) || (numbers == NULL)) {
        return NULL;
    }

    a = sp_json_array_new();

    for (i = 0; a && (i < (size_t)count); i++) {
        n = sp_json_number_new(numbers[i]);
        if (!n) {
            sp_json_delete(a);
            return NULL;
        }
        if (!i) {
            a->child = n;
        } else {
            suffix_object(p, n);
        }
        p = n;
    }

    if (a && a->child) {
        a->child->prev = n;
    }

    return a;
}

SP_JSON_API(sp_json_t *) sp_json_string_array_new(const char *const *strings, int count) {
    size_t i = 0;
    sp_json_t *n = NULL;
    sp_json_t *p = NULL;
    sp_json_t *a = NULL;

    if ((count < 0) || (strings == NULL)) {
        return NULL;
    }

    a = sp_json_array_new();

    for (i = 0; a && (i < (size_t)count); i++) {
        n = sp_json_string_new(strings[i]);
        if (!n) {
            sp_json_delete(a);
            return NULL;
        }
        if (!i) {
            a->child = n;
        } else {
            suffix_object(p, n);
        }
        p = n;
    }

    if (a && a->child) {
        a->child->prev = n;
    }

    return a;
}

/* Duplication */
SP_JSON_API(sp_json_t *) sp_json_dup(const sp_json_t *item, sp_json_bool_t recurse) {
    sp_json_t *newitem = NULL;
    sp_json_t *child = NULL;
    sp_json_t *next = NULL;
    sp_json_t *newchild = NULL;

    /* Bail on bad ptr */
    if (!item) {
        goto fail;
    }
    /* Create new item */
    newitem = sp_json_new_item(&global_hooks);
    if (!newitem) {
        goto fail;
    }
    /* Copy over all vars */
    newitem->type = item->type & (~SP_JSON_IS_REF);
    newitem->valueint = item->valueint;
    newitem->valuedouble = item->valuedouble;
    if (item->valuestring) {
        newitem->valuestring =
            (char *)sp_json_strdup((unsigned char *)item->valuestring, &global_hooks);
        if (!newitem->valuestring) {
            goto fail;
        }
    }
    if (item->string) {
        newitem->string = (item->type & SP_JSON_STRING_IS_CONST)
                              ? item->string
                              : (char *)sp_json_strdup((unsigned char *)item->string, &global_hooks);
        if (!newitem->string) {
            goto fail;
        }
    }
    /* If non-recursive, then we're done! */
    if (!recurse) {
        return newitem;
    }
    /* Walk the ->next chain for the child. */
    child = item->child;
    while (child != NULL) {
        newchild = sp_json_dup(
            child, true); /* Duplicate (with recurse) each item in the ->next chain */
        if (!newchild) {
            goto fail;
        }
        if (next != NULL) {
            /* If newitem->child already set, then crosswire ->prev and ->next and move on */
            next->next = newchild;
            newchild->prev = next;
            next = newchild;
        } else {
            /* Set newitem->child and move to it */
            newitem->child = newchild;
            next = newchild;
        }
        child = child->next;
    }
    if (newitem && newitem->child) {
        newitem->child->prev = newchild;
    }

    return newitem;

fail:
    if (newitem != NULL) {
        sp_json_delete(newitem);
    }

    return NULL;
}

static void skip_oneline_comment(char **input) {
    *input += static_strlen("//");

    for (; (*input)[0] != '\0'; ++(*input)) {
        if ((*input)[0] == '\n') {
            *input += static_strlen("\n");
            return;
        }
    }
}

static void skip_multiline_comment(char **input) {
    *input += static_strlen("/*");

    for (; (*input)[0] != '\0'; ++(*input)) {
        if (((*input)[0] == '*') && ((*input)[1] == '/')) {
            *input += static_strlen("*/");
            return;
        }
    }
}

static void minify_string(char **input, char **output) {
    (*output)[0] = (*input)[0];
    *input += static_strlen("\"");
    *output += static_strlen("\"");

    for (; (*input)[0] != '\0'; (void)++(*input), ++(*output)) {
        (*output)[0] = (*input)[0];

        if ((*input)[0] == '\"') {
            (*output)[0] = '\"';
            *input += static_strlen("\"");
            *output += static_strlen("\"");
            return;
        } else if (((*input)[0] == '\\') && ((*input)[1] == '\"')) {
            (*output)[1] = (*input)[1];
            *input += static_strlen("\"");
            *output += static_strlen("\"");
        }
    }
}

SP_JSON_API(void) sp_json_minify(char *json) {
    char *into = json;

    if (json == NULL) {
        return;
    }

    while (json[0] != '\0') {
        switch (json[0]) {
        case ' ':
        case '\t':
        case '\r':
        case '\n':
            json++;
            break;

        case '/':
            if (json[1] == '/') {
                skip_oneline_comment(&json);
            } else if (json[1] == '*') {
                skip_multiline_comment(&json);
            } else {
                json++;
            }
            break;

        case '\"':
            minify_string(&json, (char **)&into);
            break;

        default:
            into[0] = json[0];
            json++;
            into++;
        }
    }

    /* and null-terminate. */
    *into = '\0';
}

SP_JSON_API(sp_json_bool_t) sp_json_is_invalid(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_INVALID;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_bool(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_BOOL;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_null(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_NULL;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_int(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_INT;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_number(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_NUMBER;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_string(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_STRING;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_array(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_ARRAY;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_object(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_OBJECT;
}

SP_JSON_API(sp_json_bool_t) sp_json_is_raw(const sp_json_t *const item) {
    if (item == NULL) {
        return false;
    }

    return (item->type & 0xFF) == SP_JSON_RAW;
}

SP_JSON_API(sp_json_bool_t)
sp_json_compare(const sp_json_t *const a, const sp_json_t *const b, const sp_json_bool_t case_sensitive) {
    if ((a == NULL) || (b == NULL) || ((a->type & 0xFF) != (b->type & 0xFF))) {
        return false;
    }

    /* check if type is valid */
    switch (a->type & 0xFF) {
    case SP_JSON_BOOL:
    case SP_JSON_NULL:
    case SP_JSON_INT:
    case SP_JSON_NUMBER:
    case SP_JSON_STRING:
    case SP_JSON_ARRAY:
    case SP_JSON_OBJECT:
    case SP_JSON_RAW:
        break;

    default:
        return false;
    }

    /* identical objects are equal */
    if (a == b) {
        return true;
    }

    switch (a->type & 0xFF) {
    /* in these cases and equal type is enough */
    case SP_JSON_NULL:
        return true;

    case SP_JSON_BOOL:
    case SP_JSON_INT:
        if (a->valueint == b->valueint) {
            return true;
        }
        return false;

    case SP_JSON_NUMBER:
        if (compare_double(a->valuedouble, b->valuedouble)) {
            return true;
        }
        return false;

    case SP_JSON_STRING:
    case SP_JSON_RAW:
        if ((a->valuestring == NULL) || (b->valuestring == NULL)) {
            return false;
        }
        if (strcmp(a->valuestring, b->valuestring) == 0) {
            return true;
        }

        return false;

    case SP_JSON_ARRAY: {
        sp_json_t *a_element = a->child;
        sp_json_t *b_element = b->child;

        for (; (a_element != NULL) && (b_element != NULL);) {
            if (!sp_json_compare(a_element, b_element, case_sensitive)) {
                return false;
            }

            a_element = a_element->next;
            b_element = b_element->next;
        }

        /* one of the arrays is longer than the other */
        if (a_element != b_element) {
            return false;
        }

        return true;
    }

    case SP_JSON_OBJECT: {
        sp_json_t *a_element = NULL;
        sp_json_t *b_element = NULL;
        SP_JSON_ARRAY_FOREACH(a_element, a) {
            /* TODO This has O(n^2) runtime, which is horrible! */
            b_element = get_object_item(b, a_element->string, case_sensitive);
            if (b_element == NULL) {
                return false;
            }

            if (!sp_json_compare(a_element, b_element, case_sensitive)) {
                return false;
            }
        }

        /* doing this twice, once on a and b to prevent true comparison if a subset of b
         * TODO: Do this the proper way, this is just a fix for now */
        SP_JSON_ARRAY_FOREACH(b_element, b) {
            a_element = get_object_item(a, b_element->string, case_sensitive);
            if (a_element == NULL) {
                return false;
            }

            if (!sp_json_compare(b_element, a_element, case_sensitive)) {
                return false;
            }
        }

        return true;
    }

    default:
        return false;
    }
}

SP_JSON_API(void *) sp_json_malloc(size_t size) { return global_hooks.allocate(size); }

SP_JSON_API(void) sp_json_free(void *object) { global_hooks.deallocate(object); }
