#ifndef YORT_H
#define YORT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Type system */
typedef enum {
    YORT_TYPE_INT,
    YORT_TYPE_STRING,
    YORT_TYPE_BOOL,
    YORT_TYPE_ARRAY,
    YORT_TYPE_HASH,
    YORT_TYPE_NULL
} yort_type_t;

/* Forward declarations */
typedef struct yort_value yort_value_t;
typedef struct yort_array yort_array_t;
typedef struct yort_hash yort_hash_t;

/* Value structure - tagged union for runtime values */
struct yort_value {
    yort_type_t type;
    union {
        int64_t int_val;
        char* str_val;
        int bool_val;
        yort_array_t* array_val;
        yort_hash_t* hash_val;
    } data;
    int ref_count;
};

/* Array structure */
struct yort_array {
    yort_value_t** elements;
    size_t length;
    size_t capacity;
    int ref_count;
};

/* Hash table structure */
struct yort_hash {
    char** keys;
    yort_value_t** values;
    size_t length;
    size_t capacity;
    int ref_count;
};

/* I/O Functions */
void yort_print_int(int64_t value);
void yort_print_string(const char* str);
void yort_print_bool(int value);
void yort_print_array(yort_array_t* arr);
void yort_print_hash(yort_hash_t* hash);
void yort_print_space(void);
void yort_print_newline(void);

char* yort_input(void);
char* yort_input_prompt(const char* prompt);
int64_t yort_input_int(const char* prompt);

/* Value management */
yort_value_t* yort_value_create_int(int64_t value);
yort_value_t* yort_value_create_string(const char* str);
yort_value_t* yort_value_create_bool(int value);
yort_value_t* yort_value_create_null(void);
void yort_value_retain(yort_value_t* value);
void yort_value_release(yort_value_t* value);

/* Array functions */
yort_array_t* yort_array_create(void);
void yort_array_push(yort_array_t* arr, yort_value_t* value);
yort_value_t* yort_array_get(yort_array_t* arr, size_t index);
size_t yort_array_len(yort_array_t* arr);
yort_array_t* yort_array_first(yort_array_t* arr);
yort_array_t* yort_array_rest(yort_array_t* arr);
void yort_array_retain(yort_array_t* arr);
void yort_array_release(yort_array_t* arr);

/* Hash functions */
yort_hash_t* yort_hash_create(void);
void yort_hash_set(yort_hash_t* hash, const char* key, yort_value_t* value);
yort_value_t* yort_hash_get(yort_hash_t* hash, const char* key);
size_t yort_hash_len(yort_hash_t* hash);
void yort_hash_retain(yort_hash_t* hash);
void yort_hash_release(yort_hash_t* hash);

/* Standard library functions */
int64_t yort_len(yort_value_t* obj);
yort_value_t* yort_first(yort_value_t* obj);
yort_value_t* yort_rest(yort_value_t* obj);
yort_value_t* yort_push(yort_value_t* arr_val, yort_value_t* elem);

/* Memory cleanup - called at program exit */
void yort_cleanup(void);

#ifdef __cplusplus
}
#endif

#endif /* YORT_H */

