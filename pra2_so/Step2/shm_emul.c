#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "shm_emul.h"
#include "errors.h"

int shm_file;



/******************************************************************************/
/* Function name:	init_shm_emulation														*/
/* Description:   Initializatio of shared memory emulation, creates the shm 	*/
/*						file.																			*/
/* Parameters:    None																			*/
/* Returns:			Nothing. 																	*/
/******************************************************************************/

void init_shm_emulation()
{
	// Open shared memory file.
	shm_file = open(CSharedMemoryFile, O_CREAT | O_RDWR, 0640);
	if (shm_file<0)
		Error("[shme_emul::init_shm_emulation] Error open shm emulation file.");
}



/******************************************************************************/
/* Function name:	reset_shm																	*/
/* Description:   Resest the shared memory writting 0 in the shm files			*/
/* Parameters:    The size of the shared memory											*/
/* Returns:			Nothing. 																	*/
/******************************************************************************/

void reset_shm(int size)
{
	int x;
	char zero=0;
	
	if (lseek(shm_file, 0, SEEK_SET)<0)
		Error("[shme_emul::reset_shm] Error seeking in shm file.");
	
	for(x=0;x<size;x++)
		if (write(shm_file,&zero,1)<0)
			Error("[shme_emul::reset_shm] Error writing in shm file.");
}
	


/******************************************************************************/
/* Function name:	read_shm																		*/
/* Description:	Reads an integer from the shared memory.					  		*/
/* Parameters:		Position of the shared memory to be read							*/
/* Returns:			Read value																	*/
/******************************************************************************/

int read_shm(int pos)
{
	int value;
	
	if (lseek(shm_file, pos, SEEK_SET)<0)
		Error("[shme_emul::read_shm] Error seeking in shm file.");

	if (read(shm_file, &value, sizeof(int))<0)
		Error("[shme_emul::read_shm] Error reading from shm file.");
	
	return(value);
}



/******************************************************************************/
/* Function name:	write_shm																	*/
/* Description:	Writes an integer value to the shared memory.			  		*/
/* Parameters:		Position of the shared memory to be read							*/
/* Returns:			Nothing																		*/
/******************************************************************************/

void write_shm(int pos, int value)
{
	if (lseek(shm_file, pos, SEEK_SET)<0)
		Error("[shme_emul::write_shm] Error seeking in shm file.");
	
	if (write(shm_file, &value, sizeof(int))<0)
		Error("[shme_emul::write_shm] Error writing in shm file.");
}



/******************************************************************************/
/* Function name:	end_shm_emulation															*/
/* Description:	Finish share memory emulation, closing shm file			  		*/
/* Parameters:		None																			*/
/* Returns:			Nothing																		*/
/******************************************************************************/

void end_shm_emulation()
{
	close(shm_file);
}

