#define _GNU_SOURCE
#include "yort.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_ARRAY_CAPACITY 8
#define INITIAL_HASH_CAPACITY 16

/* ===== Array Implementation ===== */

yort_array_t* yort_array_create(void) {
    yort_array_t* arr = (yort_array_t*)malloc(sizeof(yort_array_t));
    if (!arr) return NULL;
    
    arr->elements = (yort_value_t**)malloc(INITIAL_ARRAY_CAPACITY * sizeof(yort_value_t*));
    if (!arr->elements) {
        free(arr);
        return NULL;
    }
    
    arr->length = 0;
    arr->capacity = INITIAL_ARRAY_CAPACITY;
    arr->ref_count = 1;
    
    return arr;
}

void yort_array_push(yort_array_t* arr, yort_value_t* value) {
    if (!arr) return;
    
    /* Resize if needed */
    if (arr->length >= arr->capacity) {
        size_t new_capacity = arr->capacity * 2;
        yort_value_t** new_elements = (yort_value_t**)realloc(
            arr->elements, 
            new_capacity * sizeof(yort_value_t*)
        );
        if (!new_elements) return; /* Failed to resize */
        
        arr->elements = new_elements;
        arr->capacity = new_capacity;
    }
    
    /* Add element and retain reference */
    arr->elements[arr->length] = value;
    if (value) {
        yort_value_retain(value);
    }
    arr->length++;
}

yort_value_t* yort_array_get(yort_array_t* arr, size_t index) {
    if (!arr || index >= arr->length) {
        return yort_value_create_null();
    }
    
    return arr->elements[index];
}

size_t yort_array_len(yort_array_t* arr) {
    return arr ? arr->length : 0;
}

yort_array_t* yort_array_first(yort_array_t* arr) {
    if (!arr || arr->length == 0) {
        return NULL;
    }
    
    /* Return first element wrapped as a value */
    return arr; /* This is handled in stdlib.c */
}

yort_array_t* yort_array_rest(yort_array_t* arr) {
    if (!arr || arr->length == 0) {
        return yort_array_create();
    }
    
    yort_array_t* rest = yort_array_create();
    if (!rest) return NULL;
    
    /* Copy all elements except the first */
    for (size_t i = 1; i < arr->length; i++) {
        yort_array_push(rest, arr->elements[i]);
    }
    
    return rest;
}

void yort_array_retain(yort_array_t* arr) {
    if (arr) {
        arr->ref_count++;
    }
}

void yort_array_release(yort_array_t* arr) {
    if (!arr) return;
    
    arr->ref_count--;
    if (arr->ref_count <= 0) {
        /* Release all elements */
        for (size_t i = 0; i < arr->length; i++) {
            if (arr->elements[i]) {
                yort_value_release(arr->elements[i]);
            }
        }
        
        free(arr->elements);
        free(arr);
    }
}

/* ===== Hash Table Implementation ===== */

yort_hash_t* yort_hash_create(void) {
    yort_hash_t* hash = (yort_hash_t*)malloc(sizeof(yort_hash_t));
    if (!hash) return NULL;
    
    hash->keys = (char**)malloc(INITIAL_HASH_CAPACITY * sizeof(char*));
    hash->values = (yort_value_t**)malloc(INITIAL_HASH_CAPACITY * sizeof(yort_value_t*));
    
    if (!hash->keys || !hash->values) {
        if (hash->keys) free(hash->keys);
        if (hash->values) free(hash->values);
        free(hash);
        return NULL;
    }
    
    /* Initialize to NULL */
    for (size_t i = 0; i < INITIAL_HASH_CAPACITY; i++) {
        hash->keys[i] = NULL;
        hash->values[i] = NULL;
    }
    
    hash->length = 0;
    hash->capacity = INITIAL_HASH_CAPACITY;
    hash->ref_count = 1;
    
    return hash;
}

void yort_hash_set(yort_hash_t* hash, const char* key, yort_value_t* value) {
    if (!hash || !key) return;
    
    /* Check if key already exists */
    for (size_t i = 0; i < hash->capacity; i++) {
        if (hash->keys[i] && strcmp(hash->keys[i], key) == 0) {
            /* Update existing key */
            if (hash->values[i]) {
                yort_value_release(hash->values[i]);
            }
            hash->values[i] = value;
            if (value) {
                yort_value_retain(value);
            }
            return;
        }
    }
    
    /* Find empty slot */
    for (size_t i = 0; i < hash->capacity; i++) {
        if (hash->keys[i] == NULL) {
            hash->keys[i] = strdup(key);
            hash->values[i] = value;
            if (value) {
                yort_value_retain(value);
            }
            hash->length++;
            return;
        }
    }
    
    /* If we get here, we need to resize (simplified version - just fail for now) */
    /* In a production version, we would resize the hash table here */
}

yort_value_t* yort_hash_get(yort_hash_t* hash, const char* key) {
    if (!hash || !key) {
        return yort_value_create_null();
    }
    
    for (size_t i = 0; i < hash->capacity; i++) {
        if (hash->keys[i] && strcmp(hash->keys[i], key) == 0) {
            return hash->values[i];
        }
    }
    
    return yort_value_create_null();
}

size_t yort_hash_len(yort_hash_t* hash) {
    return hash ? hash->length : 0;
}

void yort_hash_retain(yort_hash_t* hash) {
    if (hash) {
        hash->ref_count++;
    }
}

void yort_hash_release(yort_hash_t* hash) {
    if (!hash) return;
    
    hash->ref_count--;
    if (hash->ref_count <= 0) {
        /* Release all keys and values */
        for (size_t i = 0; i < hash->capacity; i++) {
            if (hash->keys[i]) {
                free(hash->keys[i]);
            }
            if (hash->values[i]) {
                yort_value_release(hash->values[i]);
            }
        }
        
        free(hash->keys);
        free(hash->values);
        free(hash);
    }
}

