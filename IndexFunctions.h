#ifndef INDEXFUNCTIONS_H
#define INDEXFUNCTIONS_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"helpfunctions.h"
#include"idnummer.h"

#define word_length 30


typedef struct tail {
	
	int64_t IDNummer;
	
	struct tail *next; 
	
	}TAIL;
	
HEAD* createIndex(int*SizeIndex);
	
void getSizeIndex(int*sizeIndex);

void openIndex(HEAD* Index, int* sizeIndex);
	
void saveIndex(SERVICETOOL* servicetool, HEAD* Index); 

void* malloc_Index(size_t size, int* sizeIndex);

HEAD* realloc_Index(int* sizeIndex, HEAD* original, size_t size);

void initializeIndex(HEAD* Indexcopy, int n);

void create_linkedList(HEAD* head, int position, int IDNummer);

void reCreate_linkedList(HEAD* head, int position, int IDNUmmer);

void walktrough_linkedList(HEAD* element, int position);

void walktrough_linkedList_printFile(HEAD* element, int position, FILE* f );

int walktrough_linkedList_search(HEAD* element, int position, int64_t*listeIDNummern, int64_t** listeIDNummerndptr, int AnzahlIDNummern);

int walktrough_linkedList_searchDelete(HEAD* element, int position, int64_t IDNummer);

void freeIndex(HEAD* Index, SERVICETOOL* servicetool);

void printIndex(HEAD* Index, SERVICETOOL* servicetool);

#endif
