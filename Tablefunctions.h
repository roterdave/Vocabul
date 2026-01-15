#ifndef TABLEFUNCTIONS_H
#define TABLEFUNCTIONS_H
#define WORTLAENGE 2

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include"helpfunctions.h"
#include"IndexFunctions.h"
#include"eingabe.h"
#include"idnummer.h"



typedef struct {
	
	int		ID_Nummer;
	char	Wort_Sprache_1[word_length];
	char	Wort_Sprache_2[word_length];
	char	Sprache_1[word_length];
	char	Sprache_2[word_length];
	char    Lehrmittel[word_length];
	char	Lektion[word_length];
	char	Autor[word_length];
	int		Tag;
	int		Monat;
	int		Jahr;
} WORT;



 WORT* speicherWort(int size[0]);
 
 WORT* reallocWordlist(int size[0], WORT* original);
 
 void woerterEingabe(int* size, WORT* woerterListe, WORT** ptr,  HEAD** Index, int* sizeIndex);
 
 void woerterAusgabe(int size[1], WORT* woerterListe);
 
 void saveWordlist(int size[0], WORT* woerterListe);
 
 void openWordlist( int* size , WORT* woerterListe);
 
 void saveSize(int* size);
 
 int* getSize(int*size);
 
 WORT* createTable(int* sizeTable);
 
 HEAD* indexingEntry(int element, WORT* woerterliste, HEAD** Index, int* sizeIndex);
 
 void searchElement (WORT* table, HEAD* Index, int* siztTable, int* sizeIndex);
 
 int searchTable(WORT* table, int IDNummer, int n, int* ptr);
 
 void deleteElement(WORT* table, HEAD* index, int* sizeTable, int* sizeIndex);
 
 void deleteTableElement(WORT* table, int IDNummer, int* sizeTable, int*ptr);

void deleteIndexElement(WORT* table, HEAD* index, int IDNummer, int* sizeTable, int* sizeIndex);

#endif
