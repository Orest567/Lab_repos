#define _CRT_SECURE_NO_WARNINGS
#include "file_io.h"
#include <stdio.h>

bool PrintTXT_C(const char* fname)
{
    FILE* f = fopen(fname, "r"); // vidkryvayemo fayl lyshe dlya zchytuvannya
    if (f == NULL)
    {
        return false;
    }

    printf("\n--- Vmist faylu \"%s\" ---\n", fname);
    int ch;
    while ((ch = fgetc(f)) != EOF) // chytayemo fayl posymvolno do kintsya
    {
        putchar(ch);
    }
    printf("\n------------------------------\n");

    fclose(f); // obov'yazkovo zakryvayemo fayl
    return true;
}

bool HasAllLettersOfWhile_C(const char* fname)
{
    FILE* f = fopen(fname, "r");
    if (f == NULL)
    {
        return false;
    }

    bool hasW = false;
    bool hasH = false;
    bool hasI = false;
    bool hasL = false;
    bool hasE = false;

    int ch;
    while ((ch = fgetc(f)) != EOF)
    {
        if (ch == 'w' || ch == 'W') hasW = true;
        else if (ch == 'h' || ch == 'H') hasH = true;
        else if (ch == 'i' || ch == 'I') hasI = true;
        else if (ch == 'l' || ch == 'L') hasL = true;
        else if (ch == 'e' || ch == 'E') hasE = true;

        /* Yakshcho vsi 5 liter uzhe znaydeno - mozhemo zavershyty dosrokovo */
        if (hasW && hasH && hasI && hasL && hasE)
        {
            fclose(f);
            return true;
        }
    }

    fclose(f);
    return hasW && hasH && hasI && hasL && hasE;
}