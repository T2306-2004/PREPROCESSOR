
#include "../include/preprocessor.h"

void remove_comments(FILE *fp, FILE *out)
{
    int ch, next;
    int state = 0;

    /*
       States:
       0 = Normal code
       1 = Single-line comment
       2 = Multi-line comment
       3 = String literal
       4 = Character literal
    */

    while ((ch = fgetc(fp)) != EOF)
    {
        switch (state)
        {
            case 0:
                if (ch == '"')
                {
                    fputc(ch, out);
                    state = 3;
                }
                else if (ch == '\'')
                {
                    fputc(ch, out);
                    state = 4;
                }
                else if (ch == '/')
                {
                    next = fgetc(fp);

                    if (next == '/')
                    {
                        state = 1;
                    }
                    else if (next == '*')
                    {
                        state = 2;
                    }
                    else
                    {
                        fputc(ch, out);

                        if (next != EOF)
                            ungetc(next, fp);
                    }
                }
                else
                {
                    fputc(ch, out);
                }
                break;

            case 1:
                /* Single-line comment */
                if (ch == '\n')
                {
                    fputc('\n', out);
                    state = 0;
                }
                break;

            case 2:
                /* Multi-line comment */
                if (ch == '*')
                {
                    next = fgetc(fp);

                    if (next == '/')
                    {
                        state = 0;
                    }
                    else
                    {
                        if (ch == '\n')
                            fputc('\n', out);

                        if (next != EOF)
                            ungetc(next, fp);
                    }
                }
                else if (ch == '\n')
                {
                    fputc('\n', out);
                }
                break;

            case 3:
            case 4:
                /* String and character literals */
                fputc(ch, out);

                if (ch == '\\')
                {
                    next = fgetc(fp);

                    if (next != EOF)
                        fputc(next, out);
                }
                else if ((state == 3 && ch == '"') ||
                         (state == 4 && ch == '\''))
                {
                    state = 0;
                }
                break;
        }
    }
}
