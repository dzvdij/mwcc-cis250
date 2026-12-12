#include <stdio.h>
#include <ctype.h> // toupper/tolower
#include <string.h> // strcmp
#include <fcntl.h> // open
#include <unistd.h> // close
#include <sys/mman.h> //mmap/munmap
#include <sys/stat.h> // fstat

int main(int argc, char *argv[])
{
	int fd;
	struct stat file_info;
	char *mapped_file;
	int i;

	// Checking the amount of arguments that are entered.
	if (argc != 3)
	{
		fprintf(stderr, "How to use: %s upper/lower filename \n", argv[0]);
		return 1;
	}

	// Checking if user entered upper or lower. 
	if (strcmp(argv[1], "upper") != 0 && strcmp(argv[1], "lower") != 0)
	{
		fprintf(stderr, "Invalid input. Use upper or lower. \n");
		return 1;
	}
	
	// Opens file as read only.
	fd = open(argv[2], O_RDONLY);
	if (fd == -1)
	{
		perror("Error opening file");
		return 1;
	}

	// Getting file info.
	if (fstat(fd, &file_info) == -1)
	{
		perror("Error getting file size");
		close(fd);
		return 1;
	}

	// Closes file and quits if file info is empty.
	if (file_info.st_size == 0)
	{
		close(fd);
		return 0;
	}

	// Creates a map of file into memory without changing orignal text file.
	mapped_file = mmap(NULL, file_info.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
	
	// Throws error and quits if mapping failed. 
	if (mapped_file == MAP_FAILED)
	{
		perror("Error mapping file");
		close(fd);
		return 1;
	}

	// Traverses through each char in mapped file and converts to upper/lower.
	for (i = 0; i < file_info.st_size; i++)
	{
		// Doing conversion here:
		unsigned char character = mapped_file[i];
		if (strcmp(argv[1], "upper") == 0)
		{
			putchar(toupper(character));
		}
		else
		{
			putchar(tolower(character));
		}
	}

	// If an error was found in printing, closes and quits. 
	if (ferror(stdout))
	{
		fprintf(stderr, "Error writing to standard output.\n");
		munmap(mapped_file, file_info.st_size);
		close(fd);
		return 1;
	}
	
	// Releasing memory map and closing file. 
	munmap(mapped_file, file_info.st_size);
	close(fd);
	return 0;
}
