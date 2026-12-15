#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "trans.h"
#include "errors.h"

/* Constant Definitions */
#define  CTypeOnlyQuerys 0
#define  CTypeOnlyUpdates 1
#define  CTypeQuerysUpdates 2

#define  CDefaultType CTypeQuerysUpdates

/* Functions prototypes*/
void show_help(char *err_message);



int main(int argc, char *argv[])
{
	char *File_name, operation[100];
	long int N_operations;
	int Type, file, x;
	int opr_account, opr_amount, opr_type; 
	
	if (argc<3)
	{
		show_help("gen_trans: Missing Arguments");
		exit(1);
	}
	
	File_name = argv[1];
	N_operations = atol(argv[2]);
	if (argc>3)
		Type = atoi(argv[3]);
	else
		Type = CDefaultType;
	
	srand(getpid());
	
	file = open(File_name, O_CREAT | O_TRUNC | O_WRONLY, 0640);
	if (file<0)
		Error("Main::Error in transactions file creation.");
	
	for (x=0;x<N_operations;x++)
	{
		opr_account = (((float)rand()/(float)RAND_MAX)*CMaxAccounts)+1;
		opr_amount =  ((int)(((float)rand()/(float)RAND_MAX)*(float)CMaxAmount)-(CMaxAmount*0.5))*10;
		if (Type==CTypeQuerysUpdates)
			opr_type = (((float)rand()/(float)RAND_MAX)*2);
		else
			opr_type = Type;
			
		sprintf(operation,"%d %d %d.\n",opr_account, opr_type, opr_amount); 
		if (write(file,operation,strlen(operation))<0)
			Error("Main::Error writting transactions file.");
	}
	
	close(file);
	
	exit(EXIT_SUCCESS);
}


/******************************************************************************/
/* Function name:		show_help																*/
/* Description:     	Shows the error message and the program usage 				*/
/*							instructions															*/
/* Parameters:    	The error message.													*/
/******************************************************************************/

void show_help(char *err_message)
{
	printMessage(err_message, COLOR_YELLOW);
	printMessage("Usage: gen_trans FileName Number_operations [Type].", COLOR_YELLOW);
	printMessage("       Type: 0 (read), 1 (write) and 2 (read/write).", COLOR_YELLOW);
}

