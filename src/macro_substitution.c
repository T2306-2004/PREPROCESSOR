
#include "../include/preprocessor.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MACROS 100
#define MAX_NAME 100
#define MAX_VALUE 500
#define MAX_PARAMS 10
#define MAX_LINE 1000
#define MAX_OUTPUT 4000

struct Macro
{
    char name[MAX_NAME];
    char value[MAX_VALUE];

    char params[MAX_PARAMS][MAX_NAME];
    int param_count;

    int is_function;
};

/* Skip whitespace */
char *skip_spaces(char *p)
{
    while (isspace((unsigned char)*p))
        p++;

    return p;
}

/* Check identifier characters */
int is_identifier_char(char ch)
{
    return isalnum((unsigned char)ch) || ch == '_';
}

/* Append text safely */
void append_text(char *dest, int size, const char *src)
{
    int used = strlen(dest);

    if (used < size - 1)
        strncat(dest, src, size - used - 1);
}

/* Remove leading and trailing spaces */
void trim(char *str)
{
    int start = 0;
    int end = strlen(str);

    while (isspace((unsigned char)str[start]))
        start++;

    while (end > start && isspace((unsigned char)str[end - 1]))
        end--;

    memmove(str, str + start, end - start);
    str[end - start] = '\0';
}

/* Read macro definitions */
int read_macro_definition(char *line, struct Macro macros[], int count)
{
    char *p = skip_spaces(line);

    if (strncmp(p, "#define", 7) != 0 ||
        !isspace((unsigned char)p[7]))
        return count;

    p += 7;
    p = skip_spaces(p);

    char name[MAX_NAME];
    int i = 0;

    while (is_identifier_char(*p) && i < MAX_NAME - 1)
        name[i++] = *p++;

    name[i] = '\0';

    if (i == 0)
        return count;

    if (count >= MAX_MACROS)
    {
        printf("Maximum macro limit reached\n");
        return count;
    }

    struct Macro *m = &macros[count];

    strcpy(m->name, name);
    m->param_count = 0;
    m->is_function = 0;

    /* Function-like macro: no whitespace before '(' */
    if (*p == '(')
    {
        m->is_function = 1;
        p++;

        p = skip_spaces(p);

        while (*p != ')' && *p != '\0')
        {
            if (m->param_count >= MAX_PARAMS)
            {
                printf("Too many macro parameters: %s\n", name);
                return count;
            }

            i = 0;

            while (is_identifier_char(*p) && i < MAX_NAME - 1)
                m->params[m->param_count][i++] = *p++;

            m->params[m->param_count][i] = '\0';

            if (i == 0)
                return count;

            m->param_count++;
            p = skip_spaces(p);

            if (*p == ',')
            {
                p++;
                p = skip_spaces(p);
            }
            else if (*p != ')')
            {
                return count;
            }
        }

        if (*p != ')')
            return count;

        p++;
    }

    p = skip_spaces(p);

    strncpy(m->value, p, MAX_VALUE - 1);
    m->value[MAX_VALUE - 1] = '\0';

    /* Remove newline */
    m->value[strcspn(m->value, "\n")] = '\0';

    count++;

    return count;
}

/* Parse arguments from a macro call */
int parse_arguments(
    const char *line,
    int open,
    char args[MAX_PARAMS][MAX_VALUE],
    int *arg_count)
{
    int i = open + 1;
    int depth = 0;
    int length = 0;
    char current[MAX_VALUE];

    char quote = '\0';
    *arg_count = 0;

    current[0] = '\0';

    while (line[i] != '\0')
    {
        char ch = line[i];

        if (quote != '\0')
        {
            if (length < MAX_VALUE - 1)
                current[length++] = ch;

            if (ch == '\\' && line[i + 1] != '\0')
            {
                if (length < MAX_VALUE - 1)
                    current[length++] = line[++i];
            }
            else if (ch == quote)
            {
                quote = '\0';
            }
        }
        else if (ch == '"' || ch == '\'')
        {
            quote = ch;

            if (length < MAX_VALUE - 1)
                current[length++] = ch;
        }
        else if (ch == '(')
        {
            depth++;

            if (length < MAX_VALUE - 1)
                current[length++] = ch;
        }
        else if (ch == ')')
        {
            if (depth == 0)
            {
                current[length] = '\0';
                trim(current);

                if (length > 0 || *arg_count > 0)
                {
                    if (*arg_count >= MAX_PARAMS)
                        return -1;

                    strcpy(args[*arg_count], current);
                    (*arg_count)++;
                }

                return i + 1;
            }

            depth--;

            if (length < MAX_VALUE - 1)
                current[length++] = ch;
        }
        else if (ch == ',' && depth == 0)
        {
            current[length] = '\0';
            trim(current);

            if (*arg_count >= MAX_PARAMS)
                return -1;

            strcpy(args[*arg_count], current);
            (*arg_count)++;

            length = 0;
            current[0] = '\0';
        }
        else
        {
            if (length < MAX_VALUE - 1)
                current[length++] = ch;
        }

        i++;
    }

    return -1;
}

/* Replace macro parameters with actual arguments */
void replace_parameters(
    struct Macro *m,
    char args[MAX_PARAMS][MAX_VALUE],
    char *result)
{
    int i = 0;
    char word[MAX_NAME];

    result[0] = '\0';

    while (m->value[i] != '\0')
    {
        if (isalpha((unsigned char)m->value[i]) ||
            m->value[i] == '_')
        {
            int j = 0;

            while (is_identifier_char(m->value[i]))
            {
                if (j < MAX_NAME - 1)
                    word[j++] = m->value[i];

                i++;
            }

            word[j] = '\0';

            int replaced = 0;

            for (int k = 0; k < m->param_count; k++)
            {
                if (strcmp(word, m->params[k]) == 0)
                {
                    append_text(result, MAX_OUTPUT, args[k]);
                    replaced = 1;
                    break;
                }
            }

            if (!replaced)
                append_text(result, MAX_OUTPUT, word);
        }
        else
        {
            char temp[2] = {m->value[i], '\0'};
            append_text(result, MAX_OUTPUT, temp);
            i++;
        }
    }
}

/* Perform macro substitution */
void macro_substitution(FILE *fp, FILE *out)
{
    struct Macro macros[MAX_MACROS];
    int count = 0;

    char line[MAX_LINE];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Check for macro definition */
        if (strncmp(skip_spaces(line), "#define", 7) == 0)
        {
            count = read_macro_definition(line, macros, count);
            continue;
        }

        char output[MAX_OUTPUT];
        output[0] = '\0';

        int i = 0;

        while (line[i] != '\0')
        {
            /* Do not expand inside string or character literals */
            if (line[i] == '"' || line[i] == '\'')
            {
                char quote = line[i];
                char temp[2] = {line[i++], '\0'};

                append_text(output, MAX_OUTPUT, temp);

                while (line[i] != '\0')
                {
                    char ch = line[i++];
                    temp[0] = ch;
                    append_text(output, MAX_OUTPUT, temp);

                    if (ch == '\\' && line[i] != '\0')
                    {
                        temp[0] = line[i++];
                        append_text(output, MAX_OUTPUT, temp);
                    }
                    else if (ch == quote)
                    {
                        break;
                    }
                }

                continue;
            }

            /* Identify a complete C identifier */
            if (isalpha((unsigned char)line[i]) || line[i] == '_')
            {
                char word[MAX_NAME];
                int j = 0;

                while (is_identifier_char(line[i]))
                {
                    if (j < MAX_NAME - 1)
                        word[j++] = line[i];

                    i++;
                }

                word[j] = '\0';

                int replaced = 0;

                for (int k = 0; k < count; k++)
                {
                    if (strcmp(word, macros[k].name) != 0)
                        continue;

                    if (macros[k].is_function)
                    {
                        int open = i;

                        while (isspace((unsigned char)line[open]))
                            open++;

                        if (line[open] != '(')
                            continue;

                        char args[MAX_PARAMS][MAX_VALUE];
                        int arg_count = 0;

                        int end = parse_arguments(
                            line, open, args, &arg_count);

                        if (end == -1 ||
                            arg_count != macros[k].param_count)
                            continue;

                        char replacement[MAX_OUTPUT];

                        replace_parameters(
                            &macros[k], args, replacement);

                        append_text(output, MAX_OUTPUT, replacement);

                        i = end;
                        replaced = 1;
                        break;
                    }
                    else
                    {
                        append_text(output, MAX_OUTPUT, macros[k].value);
                        replaced = 1;
                        break;
                    }
                }

                if (!replaced)
                    append_text(output, MAX_OUTPUT, word);
            }
            else
            {
                char temp[2] = {line[i++], '\0'};
                append_text(output, MAX_OUTPUT, temp);
            }
        }

        fputs(output, out);
    }
}
