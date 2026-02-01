#ifndef ABFRAGE_H
#define ABFRAGE_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#include<inttypes.h>
#include<time.h>
#include "Tablefunctions.h"
#include "helpfunctions.h"
#include "IndexFunctions.h"
#include "idnummer.h"



int abfrage(WORT* table, HEAD* index, SERVICETOOL* servicetool);

int kleinsteZahl(int a, int b, int c);

int mergeArrays (int sizeArray1, int sizeArray2, int sizeArray3, int64_t* array, int64_t* array1, int64_t* array2, int64_t* array3);

int gemeinsameElemente (int sizeArray, int sizeArray1, int sizeArray2, int64_t* array, int64_t* array1, int64_t* array2);

int zufall(int min, int max);

int shuffle_list(int num, ABFRAGE_ELEMENT* wordlist);

int deleteListElement(int listlength, int i, ABFRAGE_ELEMENT* wordlist);

int testList(int num, ABFRAGE_ELEMENT* wordlist);
#endif
