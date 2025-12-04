#include "yort.h"
#include <stdlib.h>
#include <string.h>

/* Standard library functions */

int64_t yort_len(yort_value_t* obj) {
    if (!obj) return 0;
    
    switch (obj->type) {
        case YORT_TYPE_STRING:
            return obj->data.str_val ? (int64_t)strlen(obj->data.str_val) : 0;
        
        case YORT_TYPE_ARRAY:
            return obj->data.array_val ? (int64_t)obj->data.array_val->length : 0;
        
        case YORT_TYPE_HASH:
            return obj->data.hash_val ? (int64_t)obj->data.hash_val->length : 0;
        
        default:
            return 0;
    }
}

yort_value_t* yort_first(yort_value_t* obj) {
    if (!obj || obj->type != YORT_TYPE_ARRAY) {
        return yort_value_create_null();
    }
    
    yort_array_t* arr = obj->data.array_val;
    if (!arr || arr->length == 0) {
        return yort_value_create_null();
    }
    
    /* Return the first element */
    yort_value_t* first_val = arr->elements[0];
    if (first_val) {
        yort_value_retain(first_val);
    }
    return first_val ? first_val : yort_value_create_null();
}

yort_value_t* yort_rest(yort_value_t* obj) {
    if (!obj || obj->type != YORT_TYPE_ARRAY) {
        return yort_value_create_null();
    }
    
    yort_array_t* arr = obj->data.array_val;
    if (!arr) {
        return yort_value_create_null();
    }
    
    /* Create new array with all elements except the first */
    yort_array_t* rest = yort_array_rest(arr);
    
    yort_value_t* rest_val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!rest_val) {
        yort_array_release(rest);
        return yort_value_create_null();
    }
    
    rest_val->type = YORT_TYPE_ARRAY;
    rest_val->data.array_val = rest;
    rest_val->ref_count = 1;
    
    return rest_val;
}

yort_value_t* yort_push(yort_value_t* arr_val, yort_value_t* elem) {
    if (!arr_val || arr_val->type != YORT_TYPE_ARRAY) {
        return yort_value_create_null();
    }
    
    yort_array_t* arr = arr_val->data.array_val;
    if (!arr) {
        return yort_value_create_null();
    }
    
    /* Create a new array with the new element */
    yort_array_t* new_arr = yort_array_create();
    if (!new_arr) {
        return yort_value_create_null();
    }
    
    /* Copy all existing elements */
    for (size_t i = 0; i < arr->length; i++) {
        yort_array_push(new_arr, arr->elements[i]);
    }
    
    /* Add the new element */
    yort_array_push(new_arr, elem);
    
    /* Create value wrapper */
    yort_value_t* new_val = (yort_value_t*)malloc(sizeof(yort_value_t));
    if (!new_val) {
        yort_array_release(new_arr);
        return yort_value_create_null();
    }
    
    new_val->type = YORT_TYPE_ARRAY;
    new_val->data.array_val = new_arr;
    new_val->ref_count = 1;
    
    return new_val;
}

