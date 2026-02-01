#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<inttypes.h>
#include<time.h>
#include"helpfunctions.h"
#include"Tablefunctions.h"
#include"IndexFunctions.h"
#include"idnummer.h"
#include"abfrage.h"



int main(){
	
	SERVICETOOL * servicetool = 0;
	servicetool = getServicetool(servicetool);
	
	int sizeTable[2];
	sizeTable[0] = servicetool->sizeWordtable[0];
	sizeTable[1] = servicetool->sizeWordtable[1];
	//int* ptrSizeTable;
	//ptrSizeTable=&sizeTable[0];
	WORT* wordTable=createTable(servicetool);
	WORT** ptrTable;
	ptrTable=&wordTable;
	
	int sizeIndex[2];
	sizeIndex[0] = servicetool->sizeIndex[0];
	sizeIndex[1] = servicetool->sizeIndex[1];
	
	HEAD* Index=createIndex(sizeIndex);
	HEAD** ptrIndex;
	ptrIndex=&Index;
	char  menu; 
	char* ptrMenu;
	ptrMenu=&menu;
do{
	
	menu ='\0';
	
	printf("\nMenu:  Schreiben (a), Anzeigen (b), Speichern (c), Verlassen (e), Index Anzeigen (d), Element suchen (f)\n");
	
	secure_Char_Input(ptrMenu);
	
	
	switch (menu){
	
		
		case 'a' : woerterEingabe(servicetool, wordTable, ptrTable, ptrIndex); break;
		case 'b' : woerterAusgabe(servicetool, wordTable); break;
		case 'c' : saveWordlist(servicetool, wordTable); saveServicetool(servicetool); saveIndex(servicetool, Index); break;
		case 'e' : freeIndex(Index, servicetool);free(wordTable); free(servicetool); exit(0);
		case 'd' : printIndex(Index, servicetool);break;
		case 'f' : searchElement(wordTable, Index, servicetool);break;
		case 'g' : deleteElement(wordTable, Index, servicetool); break;
		case 'h' : abfrage (wordTable, Index, servicetool);break;
		default: printf("Wrong Choice. Enter again\n");
                    break;
	}//switch
	
} while (menu!= 'e');
	








return 0;
}
