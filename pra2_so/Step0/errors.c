//
// Created by Fernando Cores Prado on 4/12/23.
//

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>
#include <fcntl.h>

#include "errors.h"

#include <signal.h>

// Constants
char *COLOR_BLACK   = "\033[0;30m";
char *COLOR_RED     = "\033[0;31m";
char *COLOR_RED_B   = "\033[1;31m";
char *COLOR_GREEN   = "\033[0;32m";
char *COLOR_GREEN_B = "\033[1;32m";
char *COLOR_YELLOW  = "\033[0;33m";
char *COLOR_YELLOW_B= "\033[1;93m";
char *COLOR_BLUE    = "\033[0;34m";
char *COLOR_BLUE_B  = "\033[1;34m";
char *COLOR_MAGENTA = "\033[0;35m";
char *COLOR_CYAN    = "\033[0;36m";
char *COLOR_CYAN_B  = "\033[1;36m";
char *COLOR_RESET   = "\033[0m";



// Global variables
char MsgError[DMAXSTR];

/*
* Show an Error message in red and finish the application
*/
void Error(char *msg)
{
    char infoColorError[DMAXSTR];

    sprintf(infoColorError, "%s%s: %s%s\n", COLOR_RED_B, msg, strerror(errno), COLOR_RESET);
    int cerr = write(STDERR_FILENO, infoColorError, strlen(infoColorError));
    if (cerr<0) exit(cerr);

    exit(errno);
}

/*
* Show an Error message in red and and returns the error id code.
*/
TError ErrorCode(TError errorId, char *msg)
{
    char infoColorError[DMAXSTR];

    sprintf(infoColorError, "%s%s (error id:%d): %s%s\n", COLOR_RED_B, msg, errorId, strerror(errno), COLOR_RESET);
    int cerr = write(STDERR_FILENO, infoColorError, strlen(infoColorError));
    if (cerr<0)
        Error("[Error2] Error writing to STDERR_FILENO: %s");

    exit(errorId);

    return errorId;
}

/*
* Show a message with the desired color
*/
void printMessage(char *msg, char *color)
{
    char infoColorMsg[DMAXSTR];

    sprintf(infoColorMsg, "%s%s%s\n", color, msg, COLOR_RESET);
    int cerr = write(STDOUT_FILENO, infoColorMsg, strlen(infoColorMsg));
    if (cerr<0) exit(cerr);
}


/*
* Show a message
*/
void print(char *msg)
{
    printMessage(msg, COLOR_GREEN);
}

/*
* Show a message
*/
void printDebugMsg(char *msg)
{
    if (DEBUG)
    {
        char Msg[DMAXSTR];
        sprintf(Msg, "[Pid %d]%s",getpid(), msg);
        printMessage(Msg, DDebugColor);
        fsync(STDOUT_FILENO);
    }
}