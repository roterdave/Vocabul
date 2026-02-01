#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#include<inttypes.h>
#include<time.h>
#include "helpfunctions.h"
#include "IndexFunctions.h"
#include "idnummer.h"
#include "eingabe.h"

EINGABE* wordInput(SERVICETOOL* servicetool, char* Sprache_1, char* Sprache_2, int* ptrSize){
	struct tm Datum;
	struct tm* ptr;
	ptr = & Datum;
	int i = 0;
	int j = 0;
	EINGABE* eingabe;
	int sizeEingabe = 10;
	char word [word_length];
	memset(word,'\0',word_length);
	size_t sizeStructEingabe = sizeof(EINGABE);
	eingabe = generic_malloc (sizeStructEingabe, sizeEingabe);
	
	
	generic_initializer(eingabe, sizeStructEingabe, sizeEingabe);
	
	
	do{
		system("clear");
		
		eingabe[i].Datum = datumGenerieren();
		
		ptr = datumAbfragen(eingabe[i].Datum);
		
		for (j=0;j<i;j++){
			
			printf("%d     ",j);
		printf("%s      ", eingabe[j].Wort_Sprache_1 );
		
		printf("%s         \n", eingabe[j].Wort_Sprache_2 );
		}
			
			
		
		

		printf("Geben Sie den Begriff in %s ein (oder verlassen Sie die Eingabe mit 'quit') \n", Sprache_1);
		
		secureCharInput(word, word_length);
		if (strcmp(word,"quit") == 0){ i++; break;}
			
		strcpy(eingabe[i].Wort_Sprache_1, word);
		memset(word, '\0', word_length);
		
		printf("Geben Sie den Begriff in %s ein (oder verlassen Sie die Eingabe mit 'quit') \n", Sprache_2);
		
		secureCharInput(word, word_length);
		if (strcmp(word,"quit") == 0){ i++; break;}
		
		strcpy(eingabe[i].Wort_Sprache_2, word);
		memset(word, '\0', word_length);
		
		incrementID_Nummer(servicetool);
		eingabe[i].ID_Nummer = askID_Nummer(servicetool);
		
		
		
		if(i == sizeEingabe-1){ 
			eingabe = (EINGABE*) realloc( eingabe, sizeStructEingabe * (sizeEingabe +10));
			generic_initializer(eingabe + (sizeEingabe*sizeStructEingabe), sizeStructEingabe, 10);
			sizeEingabe = sizeEingabe + 10;
			
			if (eingabe==NULL){
			free(eingabe);
			printf("Fehler bei der Speicherreservierung!");
			exit(1);
			}
			}
			
		
		
		i++;
		
	}while (strcmp(eingabe[i-1].Wort_Sprache_1, "quit") != 0);
	
	// die Eingabe von quit wieder löschen
	
		eingabe[i-1] = eingabe[i];
		
		decrementID_Nummer(servicetool);
		
		i= i-1;
	
	for (j=0; j< i; j++){
		ptr = datumAbfragen(eingabe[j].Datum);
		printf("%d ",j);
		
		printf("%s,  ", asctime(ptr));
		
		printf("%s, ID Nummer %"PRId64"     ", eingabe[j].Wort_Sprache_1, eingabe[j].ID_Nummer);
		
		printf("%s, ID Nummer %"PRId64" \n", eingabe[j].Wort_Sprache_2, eingabe[j].ID_Nummer);
		}
	
	eingabeKorrigieren(eingabe, i);
	
	* ptrSize   = i;
	return eingabe;
};
int eingabeKorrigieren(EINGABE* eingabe, int num){
	int i = 0;
	char x = 'y';
	char* ptrx = &x;
	do{	
		
	
	printf("Möchten Sie Ihre Eingebe korrigieren? y/n \n");
	
	secure_Char_Input(ptrx);
	
	if (x == 'n') break;
	else{
	
	printf ("Geben Sie die Nummer ein, welche Sie korrigieren wollen. \n");
	
	i = secureIntInput();
	
	printf("%d ",i);
		printf("%s, ID Nummer %"PRId64"     ", eingabe[i].Wort_Sprache_1, eingabe[i].ID_Nummer);
		
		printf("%s, ID Nummer %"PRId64" \n", eingabe[i].Wort_Sprache_2, eingabe[i].ID_Nummer);
		
		printf("Geben Sie das erste Wort ein \n");
		
		secureCharInput(eingabe[i].Wort_Sprache_1, word_length);
		
		
		printf("Geben Sie das zweite Wort ein \n");
		
		secureCharInput(eingabe[i].Wort_Sprache_2, word_length);
		
		for (i=0; i< num; i++){
		printf("%d ",i);
		printf("%s, ID Nummer %"PRId64"     ", eingabe[i].Wort_Sprache_1, eingabe[i].ID_Nummer);
		
		printf("%s, ID Nummer %"PRId64" \n", eingabe[i].Wort_Sprache_2, eingabe[i].ID_Nummer);
		}
		}
	}
		
	while(x == 'y');
	return 0;
};	

time_t  datumGenerieren(void){
	
	
	//Variable um das aktuelle Datum zu speichern
	time_t t = 0;
	
	//aktuelles Datum holen
	t = time(NULL);
	
	//wandle es in lokale Zeit um
	
	
	
		
	return t;
};
struct tm* datumAbfragen(time_t Datum){
	
	struct tm*  ptr;
	ptr = localtime(&Datum);
	return ptr;
	};
