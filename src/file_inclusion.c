
#include "../include/preprocessor.h"
#include <stdio.h>
#include <string.h>

void file_inclusion(FILE *fp, FILE *out)
{
    char line[500];
    char filename[200];
    FILE *header;
    int ch;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Check for user-defined header files */
        if (sscanf(line, " #include \"%199[^\"]\"", filename) == 1)
        {
            header = fopen(filename, "r");

            if (header == NULL)
            {
                printf("Unable to open header file: %s\n", filename);
                continue;
            }

            /* Copy header file contents into output */
            while ((ch = fgetc(header)) != EOF)
            {
                fputc(ch, out);
            }

            fclose(header);
        }

        /* Preserve system header directives */
        else if (strstr(line, "#include <") != NULL)
        {
            fputs(line, out);
        }

        /* Copy normal source code */
        else
        {
            fputs(line, out);
        }
    }
}
