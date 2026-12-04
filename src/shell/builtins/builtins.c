#include "builtins.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define DEBUG_NAME(name) (printf("------------------------------RUNNING %s------------------------------\n", name))

#define MAX_BUFF_SIZE 256
#define READONLY ("r")

static bltn_status_e cat(const userargs_t* uargs)
{
        if (uargs->size < 2) {
                fprintf(stderr, "cat: Invalid args.\n");
                return FAILURE;
        }

        for (int i = 1; i < uargs->size; ++i) {
                FILE* fptr = fopen(uargs->args[i], READONLY);

                if (!fptr) {
                        perror("bltn fopen");
                        return FAILURE;
                }

                for (char buff[MAX_BUFF_SIZE]; fgets(buff, sizeof buff, fptr);) {
                        printf("%s", buff);
                }

                fclose(fptr);
        }

        return SUCCESS;
}

static bltn_status_e cd(const userargs_t* uargs)
{
        if (uargs->size != 2) {
                fprintf(stderr, "cd: Invalid args.\n");
                return FAILURE;
        }

        if (chdir(uargs->args[1]) < 0) {
                perror("chdir");
                return FAILURE;
        }

        return SUCCESS;
}

static bltn_status_e ls(const userargs_t* uargs)
{
        if (uargs->size != 1) {
                fprintf(stderr, "ls: Invalid args.\n");
                return FAILURE;
        }

        DIR* dirp = opendir(".");

        if (!dirp) {
                perror("ls opendir");
                return FAILURE;
        }

        errno = 0;

        struct dirent* entry = NULL;
        while ((entry = readdir(dirp))) {
                if (*entry->d_name != '.')
                        printf("%s\n", entry->d_name);
        }

        if (errno != 0) {
                perror("readdir");
                return FAILURE;
        }

        closedir(dirp);
        return SUCCESS;
}

static bltn_status_e echo(const userargs_t* uargs)
{
        if (uargs->size < 1) {
                fprintf(stderr, "echo: Invalid args.\n");
                return FAILURE;
        }

        if (uargs->size == 1) {
                puts("");
                return SUCCESS;
        }

        if (*(uargs->args[1]) == '\"') {
                ++(uargs->args[1]);

                if (*(uargs->args[uargs->size - 1] + strlen(uargs->args[uargs->size - 1]) - 1) == '\"')
                        *(uargs->args[uargs->size - 1] + strlen(uargs->args[uargs->size - 1])) = '\b';
        }

        for (size_t i = 1; i < uargs->size; ++i)
                printf("%s ", uargs->args[i]);
        puts("");

        return SUCCESS;
}

static bltn_status_e pwd(const userargs_t* uargs)
{
        if (uargs->size != 1) {
                return FAILURE;
        }

        char cwd[MAX_BUFF_SIZE];

        if (!getcwd(cwd, sizeof cwd)) {
                perror("pwd getcwd");
                return FAILURE;
        }

        printf("%s\n", cwd);
        return SUCCESS;
}

static bltn_status_e touch(const userargs_t* uargs)
{
        if (uargs->size < 2) {
                printf("touch: missing file operand(s).\n");
                return FAILURE;
        }

        for (size_t i = 0; i < uargs->size; ++i) {
                FILE* fptr = fopen(uargs->args[i], "a");

                if (!fptr) {
                        perror("touch fopen");
                        return FAILURE;
                }

                fclose(fptr);
        }

        return SUCCESS;
}

bltn_status_e bltn_run(const userargs_t* uargs)
{
        if (strncmp("ls", *uargs->args, 2) == 0) {
                DEBUG_NAME("LS");
                return ls(uargs) == FAILURE ? FAILURE : FOUND;
        }

        if (strncmp("cd", *uargs->args, 2) == 0) {
                DEBUG_NAME("CD");
                return cd(uargs) == FAILURE ? FAILURE : FOUND;
        }

        if (strncmp("cat", *uargs->args, 3) == 0) {
                DEBUG_NAME("CAT");
                return cat(uargs) == FAILURE ? FAILURE : FOUND;
        }

        if (strncmp("echo", *uargs->args, 4) == 0) {
                DEBUG_NAME("ECHO");
                return echo(uargs) == FAILURE ? FAILURE : FOUND;
        }

        if (strncmp("pwd", *uargs->args, 3) == 0) {
                DEBUG_NAME("PWD");
                return pwd(uargs) == FAILURE ? FAILURE : FOUND;
        }

        if (strncmp("touch", *uargs->args, 5) == 0) {
                DEBUG_NAME("TOUCH");
                return touch(uargs) == FAILURE ? FAILURE : FOUND;
        }

        return NOT_FOUND;
}
