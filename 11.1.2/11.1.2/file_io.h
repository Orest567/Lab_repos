#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdbool.h>

/* Vyvodyt vmist isnuyuchoho tekstovoho faylu na ekran.
   Povertaye true pry uspishnomu vidkrytti, false - pry pomyltsi. */
bool PrintTXT_C(const char* fname);

/* Pereviryaye, chy ye u tekstovomu fayli vsi litery slova "while" (w, h, i, l, e).
   Povertaye true, yakshcho znaydeno vsi litery, inakshe false. */
bool HasAllLettersOfWhile_C(const char* fname);

#endif