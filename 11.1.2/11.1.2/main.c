#define _CRT_SECURE_NO_WARNINGS
#include "file_io.h"
#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    char fname[100];
    printf("Vvedit im'ya isnuyuchoho faylu (napryklad, t.txt): ");
    if (scanf("%99s", fname) != 1)
    {
        return 1;
    }

    if (!PrintTXT_C(fname))
    {
        fprintf(stderr, "Pomylka: ne vdalosya vidkryty fayl \"%s\".\n", fname);
        return 1;
    }

    bool foundAll = HasAllLettersOfWhile_C(fname);

    if (foundAll)
    {
        printf("U fayli ye vsi litery slova \"while\".\n");
    }
    else
    {
        printf("U fayli NE vystachaye deyakhykh liter slova \"while\".\n");
    }

    return 0;
}