
#include "../include/preprocessor.h"
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    FILE *fp, *temp1, *temp2, *out;
    char outputfile[256];
    char *extension;

    if (argc != 2)
    {
        printf("Usage: ./mypreprocessor inputfile.c\n");
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("Unable to open input file\n");
        return 1;
    }

    if (strlen(argv[1]) >= sizeof(outputfile))
    {
        printf("Input filename is too long\n");
        fclose(fp);
        return 1;
    }

    strcpy(outputfile, argv[1]);

    extension = strrchr(outputfile, '.');

    if (extension != NULL)
        strcpy(extension, ".i");
    else
        strcat(outputfile, ".i");

    out = fopen(outputfile, "w");

    if (out == NULL)
    {
        printf("Unable to create output file\n");
        fclose(fp);
        return 1;
    }

    temp1 = tmpfile();
    temp2 = tmpfile();

    if (temp1 == NULL || temp2 == NULL)
    {
        printf("Temporary file creation failed\n");

        if (temp1 != NULL)
            fclose(temp1);

        if (temp2 != NULL)
            fclose(temp2);

        fclose(fp);
        fclose(out);
        return 1;
    }

    remove_comments(fp, temp1);
    rewind(temp1);

    file_inclusion(temp1, temp2);
    rewind(temp2);

    macro_substitution(temp2, out);

    fclose(fp);
    fclose(temp1);
    fclose(temp2);
    fclose(out);

    printf("Preprocessing completed!\n");
    printf("Output file: %s\n", outputfile);

    return 0;
}
