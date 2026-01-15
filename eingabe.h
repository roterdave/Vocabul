#ifndef EINGABE_H
#define EINGABE_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#include<inttypes.h>
#include<time.h>
#include "helpfunctions.h"
#include "IndexFunctions.h"
#include "idnummer.h"

typedef struct {
	int64_t		ID_Nummer;
	
	char	Wort_Sprache_1[word_length];
	char	Wort_Sprache_2[word_length];
	time_t  Datum;
	
} EINGABE;

EINGABE* wordInput(SERVICETOOL* servicetool, char* Sprache_1, char* Sprache_2, int* ptrSize);
int eingabeKorrigieren(EINGABE* eingabe, int num);
time_t datumGenerieren(void);
struct tm* datumAbfragen(time_t Datum);



#endif
