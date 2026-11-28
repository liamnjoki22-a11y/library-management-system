#include <ctype.h>
#include <stddef.h>

int contains_case_insensitive(const char *text, const char *pattern)
{
    if (text == NULL || pattern == NULL)
        return 0;

    if (*pattern == '\0')
        return 1;

    while (*text != '\0')
    {
        const char *t = text;
        const char *p = pattern;

        while (*t != '\0' && *p != '\0' &&
               tolower((unsigned char)*t) ==
               tolower((unsigned char)*p))
        {
            t++;
            p++;
        }

        if (*p == '\0')
            return 1;

        text++;
    }

    return 0;
}
