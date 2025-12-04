#define _GNU_SOURCE
#include "yort.h"
#include <stdlib.h>
#include <string.h>

/* Value creation functions */
yort_value_t* yort_value_create_int(int64_t value) {
    yort_value_t* val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!val) return NULL;
    
    val->type = YORT_TYPE_INT;
    val->data.int_val = value;
    val->ref_count = 1;
    
    return val;
}

yort_value_t* yort_value_create_string(const char* str) {
    yort_value_t* val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!val) return NULL;
    
    val->type = YORT_TYPE_STRING;
    if (str) {
        val->data.str_val = strdup(str);
    } else {
        val->data.str_val = NULL;
    }
    val->ref_count = 1;
    
    return val;
}

yort_value_t* yort_value_create_bool(int value) {
    yort_value_t* val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!val) return NULL;
    
    val->type = YORT_TYPE_BOOL;
    val->data.bool_val = value ? 1 : 0;
    val->ref_count = 1;
    
    return val;
}

yort_value_t* yort_value_create_null(void) {
    yort_value_t* val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!val) return NULL;
    
    val->type = YORT_TYPE_NULL;
    val->ref_count = 1;
    
    return val;
}

/* Reference counting */
void yort_value_retain(yort_value_t* value) {
    if (value) {
        value->ref_count++;
    }
}

void yort_value_release(yort_value_t* value) {
    if (!value) return;
    
    value->ref_count--;
    if (value->ref_count <= 0) {
        /* Free resources based on type */
        switch (value->type) {
            case YORT_TYPE_STRING:
                if (value->data.str_val) {
                    free(value->data.str_val);
                }
                break;
            case YORT_TYPE_ARRAY:
                if (value->data.array_val) {
                    yort_array_release(value->data.array_val);
                }
                break;
            case YORT_TYPE_HASH:
                if (value->data.hash_val) {
                    yort_hash_release(value->data.hash_val);
                }
                break;
            default:
                break;
        }
        free(value);
    }
}

