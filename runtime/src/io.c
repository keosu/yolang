#define _GNU_SOURCE
#include "yort.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

/* Print functions */
void yort_print_int(int64_t value) {
    printf("%ld", value);
}

void yort_print_string(const char* str) {
    if (str) {
        printf("%s", str);
    } else {
        printf("null");
    }
}

void yort_print_bool(int value) {
    printf("%s", value ? "true" : "false");
}

void yort_print_array(yort_array_t* arr) {
    if (!arr) {
        printf("null");
        return;
    }
    
    printf("[");
    for (size_t i = 0; i < arr->length; i++) {
        if (i > 0) printf(", ");
        
        yort_value_t* val = arr->elements[i];
        if (!val) {
            printf("null");
            continue;
        }
        
        switch (val->type) {
            case YORT_TYPE_INT:
                printf("%ld", val->data.int_val);
                break;
            case YORT_TYPE_STRING:
                printf("%s", val->data.str_val ? val->data.str_val : "null");
                break;
            case YORT_TYPE_BOOL:
                printf("%s", val->data.bool_val ? "true" : "false");
                break;
            case YORT_TYPE_ARRAY:
                yort_print_array(val->data.array_val);
                break;
            case YORT_TYPE_HASH:
                yort_print_hash(val->data.hash_val);
                break;
            default:
                printf("null");
                break;
        }
    }
    printf("]");
}

void yort_print_hash(yort_hash_t* hash) {
    if (!hash) {
        printf("null");
        return;
    }
    
    printf("{");
    size_t printed = 0;
    for (size_t i = 0; i < hash->capacity; i++) {
        if (hash->keys[i] == NULL) continue;
        
        if (printed > 0) printf(", ");
        
        printf("%s: ", hash->keys[i]);
        
        yort_value_t* val = hash->values[i];
        if (!val) {
            printf("null");
        } else {
            switch (val->type) {
                case YORT_TYPE_INT:
                    printf("%ld", val->data.int_val);
                    break;
                case YORT_TYPE_STRING:
                    printf("%s", val->data.str_val ? val->data.str_val : "null");
                    break;
                case YORT_TYPE_BOOL:
                    printf("%s", val->data.bool_val ? "true" : "false");
                    break;
                case YORT_TYPE_ARRAY:
                    yort_print_array(val->data.array_val);
                    break;
                case YORT_TYPE_HASH:
                    yort_print_hash(val->data.hash_val);
                    break;
                default:
                    printf("null");
                    break;
            }
        }
        printed++;
    }
    printf("}");
}

void yort_print_space(void) {
    printf(" ");
}

void yort_print_newline(void) {
    printf("\n");
}

/* Input functions */
char* yort_input(void) {
#ifdef _WIN32
    /* Windows: use fgets as getline is not available */
    char buffer[4096];
    if (fgets(buffer, sizeof(buffer), stdin)) {
        size_t len = strlen(buffer);
        /* Remove trailing newline if present */
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
            len--;
        }
        if (len > 0 && buffer[len-1] == '\r') {
            buffer[len-1] = '\0';
        }
        char* line = (char*)malloc(strlen(buffer) + 1);
        if (line) {
            strcpy(line, buffer);
        }
        return line;
    }
    return NULL;
#else
    /* Linux/Unix: use getline */
    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    
    read = getline(&line, &len, stdin);
    if (read == -1) {
        if (line) free(line);
        return NULL;
    }
    
    /* Remove trailing newline if present */
    if (read > 0 && line[read - 1] == '\n') {
        line[read - 1] = '\0';
    }
    
    return line;
#endif
}

char* yort_input_prompt(const char* prompt) {
    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }
    return yort_input();
}

int64_t yort_input_int(const char* prompt) {
    char* line = yort_input_prompt(prompt);
    if (!line) {
        return 0;
    }
    
    int64_t value = 0;
    sscanf(line, "%ld", &value);
    free(line);
    
    return value;
}

