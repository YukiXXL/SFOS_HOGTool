#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <libgen.h>
#include <time.h>

// HELP functions
void HOG_Help ()
{
    printf("'-p <FOLDER>' for packing into HOG.\n");
    printf("'-u <FILE.HOG>' for unpacking HOG.\n");
}

// PACK functions
void open_dir (DIR ** directory, char const * directory_name)
{
    printf("Opening directory: %s\n", directory_name);

    // Opening check
    *directory = opendir (directory_name);
    if (directory == NULL)
    {
        printf("Failed to open directory '%s'\n", directory_name);
        exit(1);
    }
}

void read_dir (DIR * directory)
{
    struct dirent * pDirent;
    // Process entrys
    while ((pDirent = readdir(directory)) != NULL)
    {
        if(strcmp(pDirent->d_name,".") == 0 || strcmp(pDirent->d_name,"..") == 0 || (*pDirent->d_name) == '.' )
        {}
        else
        {
            printf("Processing: %s\n", pDirent->d_name);
        }
    }
}

void open_file (FILE ** file, char * filename)
{
    *file = fopen (filename, "wb");
    if (file == NULL)
    {
        printf("Failed to create a file: %s", filename);
        exit(1);
    }
}

void write_timestamp (FILE * file)
{
    // 32-bit
    //fprintf(stdout, "%u\n", (unsigned)time(NULL));
    // 64-bit
    fprintf(file, "%lu\n", (unsigned long)time(NULL));
}

void HOG_Pack (char const *argv[])
{
    DIR *pDir = NULL;

    open_dir(&pDir, argv[1]);

    // Get base name
    char const *base = basename(argv[1]);
    printf("Base name: %s\n", base);

    // Get file name extension
    char const *filename = ("%s.HOG", base);
    printf("File name: %s\n", filename);

    // Create file
    FILE *fptr1 = NULL;
    open_file(&fptr1, filename);
    
    // Write
    write_timestamp(fptr1);

    // Reading the directory and getting number of items
    read_dir(pDir);

    closedir(pDir);
    fclose(fptr1);
}

// UNPACK functions

// Extra main functions
void switch_argument (char const *argv[])
{
    while (*argv != NULL)
    {
        if ((*argv)[0] == '-')
        {
            switch ((*argv)[1])
            {
                case 'p':
                    printf("Packing...\n");
                    HOG_Pack(argv);
                    break;
                case 'u':
                    printf("Unpacking...\n");
                    break;
                default:
                    HOG_Help();
            }
        }
        ++argv;
    }
}

int main (int argc, char const *argv[])
{
    // Check for 3 arguments
    if (argc >= 3)
    {
        switch_argument(argv);
    }
    else
    {
        printf("Too few arguments.\n");
        HOG_Help();
    }

    return 0;
}
