#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"helpfunctions.h"
#include"Tablefunctions.h"
#include"IndexFunctions.h"




int main(){
	int sizeTable[2];
	//int* ptrSizeTable;
	//ptrSizeTable=&sizeTable[0];
	WORT* wordTable=createTable(sizeTable);
	WORT** ptrTable;
	ptrTable=&wordTable;
	int sizeIndex[2];
	
	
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
	
		
		case 'a' : woerterEingabe(sizeTable, wordTable, ptrTable, ptrIndex, sizeIndex); break;
		case 'b' : woerterAusgabe(sizeTable, wordTable); break;
		case 'c' : saveWordlist(sizeTable, wordTable); saveSize(sizeTable); saveIndex(sizeIndex, Index); break;
		case 'e' : freeIndex(Index, sizeIndex);free(wordTable); exit(0);
		case 'd' : printIndex(Index, sizeIndex);break;
		case 'f' : searchElement(wordTable, Index, sizeTable, sizeIndex);break;
		case 'g' : deleteElement(wordTable, Index, sizeTable , sizeIndex); break;
		default: printf("Wrong Choice. Enter again\n");
                    break;
	}//switch
	
} while (menu!= 'e');
	








return 0;
}
