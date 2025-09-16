#include <stdio.h>
#include "utils.h"

void printSuccess(const char *msg) {
    printf(COLOR_SUCCESS "%s" COLOR_RESET "\n", msg);
}

void printError(const char *msg) {
    printf(COLOR_ERROR "%s" COLOR_RESET "\n", msg);
}

void printInfo(const char *msg) {
    printf(COLOR_INFO "%s" COLOR_RESET "\n", msg);
}
