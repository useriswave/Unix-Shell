#ifndef BUILTINS_H
#define BUILTINS_H

#include "shell/input/input.h"

#include <stdbool.h>

typedef enum {
        FOUND,
        NOT_FOUND,
        SUCCESS,
        FAILURE
} bltn_status_e;

bltn_status_e bltn_run(const userargs_t* uargs);

#endif
