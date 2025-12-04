#include "yort.h"
#include <stdlib.h>

/* Global cleanup - can be extended if we maintain a global allocation list */
void yort_cleanup(void) {
    /* Currently, cleanup is handled by reference counting */
    /* This function can be called at program exit for any global cleanup */
    /* In the future, we might maintain a list of all allocations here */
}

