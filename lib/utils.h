#ifndef UTILS_H
#define UTILS_H

#define COLOR_RESET   "\x1b[0m"
#define COLOR_NODE    "\x1b[32m"
#define COLOR_LEFT    "\x1b[34m"
#define COLOR_RIGHT   "\x1b[31m"
#define COLOR_ERROR   "\x1b[31m"
#define COLOR_SUCCESS "\x1b[32m"
#define COLOR_INFO    "\x1b[36m"

void printSuccess(const char *msg);
void printError(const char *msg);
void printInfo(const char *msg);

#endif // UTILS_H
