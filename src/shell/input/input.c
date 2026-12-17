#include "input.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GROWTH_FACTOR 2

#define TRY_REALLOC(ptr_type, ptr, cap, pos, realloc_status) do {		    \
	assert(ptr);								    \
	if (pos >= *(cap)) {							    \
		size_t temp_cap = (*(cap) == 0) ? 2 : (*(cap) * GROWTH_FACTOR);     \
		ptr_type temp = (ptr_type) realloc(ptr, temp_cap);                  \
                                                                                    \
		if (!temp) {                                                        \
			perror("input realloc");                                    \
			*(realloc_status) = true;				    \
		} else {							    \
			ptr = temp;                                                 \
			*(cap) = temp_cap;                                          \
		}                                                                   \
	}                                                                           \
} while (0)

char* inp_read_line()
{
        size_t cap = 64;
        char* line = (char*) malloc(sizeof(cap));

        if (!line) {
                perror("input malloc");
                return NULL;
        }

        size_t pos = 0;

        for (int c = 0; (c = getchar()) != '\n' && c != EOF;) {
		bool status = true;
		TRY_REALLOC(char*, line, &cap, pos, &status);

		if (!status) {	// maybe caller should recover?
			fprintf(stderr, "Error occured with reallocation.\n");
			free(line);
			return NULL;
		}

                line[pos++] = c;
        }

        line[pos] = '\0';
        return line;
}

bool inp_split_args(userargs_t* uargs, char* line)
{
        size_t cap = 12;
        char** tokens = (char**) malloc(cap * sizeof(char*));

        if (!tokens) {
                perror("input malloc");
                return false;
        }

        char* token = strtok(line, " ");
        size_t pos = 0;

        for (; token; ++pos) {
		bool status = true;
		TRY_REALLOC(char**, tokens, &cap, pos, &status);

		if (!status) {	// maybe caller should recover?
			fprintf(stderr, "Error occured with reallocation.\n");
			inp_cleanup(line, uargs);
			return false;
		}

                tokens[pos] = token;
                token = strtok(NULL, " ");
        }

        uargs->args = tokens;
        uargs->size = pos;

        return true;
}

void inp_cleanup(char* line, userargs_t* uargs)
{
        free(line);
        free(uargs->args);
        uargs->size = 0;
}
