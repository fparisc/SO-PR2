
#ifndef ERRORS_HEADER
#define ERRORS_HEADER

#include <stdbool.h>

// Types definitions:
typedef enum {
    TOk, TErrorGeneric, TErrorLockCS, TErrorUnlockCS, TErrorRequestNotFound
} TError, PtrError;


/* Constant Definitions */
#define DMAXSTR 256
#define DEBUG false
#define DDebugColor COLOR_YELLOW_B

// Global variables
extern char MsgError[DMAXSTR];

// Colors codes
extern char *COLOR_BLACK;
extern char *COLOR_RED;
extern char *COLOR_RED_B;
extern char *COLOR_GREEN;
extern char *COLOR_GREEN_B;
extern char *COLOR_YELLOW;
extern char *COLOR_YELLOW_B;
extern char *COLOR_BLUE;
extern char *COLOR_BLUE_B;
extern char *COLOR_MAGENTA;
extern char *COLOR_CYAN;
extern char *COLOR_CYAN_B;
extern char *COLOR_RESET;

// Functions Prototypes
void Error(char *msg);
TError ErrorCode(TError errorId, char *msg);
void printMessage(char *msg, char *color);
void print(char *msg);
void printDebugMsg(char *msg);
void read_string(char *message, char *addr);
void write_string(char *message, char *buffer);
void write_string2(char *message, char *buffer);

#endif //ERRORS_HEADER
