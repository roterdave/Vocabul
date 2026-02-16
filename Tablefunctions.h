#ifndef TABLEFUNCTIONS_H
#define TABLEFUNCTIONS_H
#define WORTLAENGE 2

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<inttypes.h>
#include"helpfunctions.h"
#include"IndexFunctions.h"
#include"eingabe.h"
#include"idnummer.h"

typedef struct {
	
	char Lehrmittel [word_length];
	
	struct lektion * next;
}LEHRMITTEL;

typedef struct lektion {
	char Lektion [word_length];

	struct lektion * next;
}LEKTION; 




typedef struct {
	
	char Wort_Sprache_1[word_length];
	char Wort_Sprache_2[word_length];
	
}ABFRAGE_ELEMENT;



typedef struct {
	
	int64_t		ID_Nummer;
	char	Wort_Sprache_1[word_length];
	char	Wort_Sprache_2[word_length];
	char	Sprache_1[word_length];
	char	Sprache_2[word_length];
	char    Lehrmittel[word_length];
	char	Lektion[word_length];
	char	Autor[word_length];
	time_t  Datum;
} WORT;



 WORT* speicherWort(int64_t size);
 
 WORT* reallocWordlist(SERVICETOOL* servicetool, WORT* original);
 
 void woerterEingabe(SERVICETOOL* servicetool, WORT* woerterListe, WORT** ptr,  HEAD** Index);
 
 SPRACHEN* getSprachen(int* num);
 
 int neueSpracheEingeben(SPRACHEN* languageTable, SPRACHEN** languageTabledptr, char* Sprache, int num);
 
 int spracheAuswaehlen(SPRACHEN* languagetable, char* Sprache, int num );
 
 int lehrmittelAuswaehlen(LEHRMITTEL* lehrmittel, char* Lehrmittel, SERVICETOOL* servicetool );
 
 void walktrough_linkedListLehrmittel(LEHRMITTEL* element, int position);
 
 void woerterAusgabe(SERVICETOOL* servicetool, WORT* woerterListe);
 
 void saveWordlist(SERVICETOOL* servicetool, WORT* woerterListe);
 
 void openWordlist( int64_t size , WORT* woerterListe);
 
  
 WORT* createTable(SERVICETOOL* servicetool);
 
 HEAD* indexingEntry(int element, WORT* woerterliste, HEAD** Index, int* sizeIndex);
 
 void searchElement (WORT* table, HEAD* Index, SERVICETOOL* servicetool);
 
 int searchAbfrage (HEAD* Index, char* Sprache, int64_t* listeIDNummern, int64_t** listeIDNummerndptr, SERVICETOOL* servicetool);
 
 int searchTable(WORT* table, int64_t IDNummer, int n, int* ptr);
 
 void deleteElement(WORT* table, HEAD* index, SERVICETOOL* servicetool);
 
 void deleteTableElement(WORT* table, int IDNummer, SERVICETOOL* servicetool, int*ptr);

void deleteIndexElement(WORT* table, HEAD* index, int IDNummer, SERVICETOOL* servictool);

char *strremove(char *str, const char *sub);

void openLehrmittel(LEHRMITTEL* lehrmittel, SERVICETOOL* servicetool);

LEHRMITTEL* getLehrmittel(SERVICETOOL* servicetool);

void freeLehrmittel(LEHRMITTEL* lehrmittel, SERVICETOOL* servicetool);

void reCreate_linkedListLehrmittel(LEHRMITTEL* lehrmittel, int position, char* Lektion);

void create_linkedListLehrmittel(LEHRMITTEL* lehrmittel, int position, char* Lektion);

void saveLehrmittel(SERVICETOOL* servicetool, LEHRMITTEL* lehrmittel);

void walktrough_linkedList_printFileLehrmittel(LEHRMITTEL* element, int position, FILE* f );


#endif
