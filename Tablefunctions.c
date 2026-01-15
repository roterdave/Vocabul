#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include"helpfunctions.h"
#include"IndexFunctions.h"
#include"eingabe.h"
#include"idnummer.h"
#include"Tablefunctions.h"





//Funktion zur Reservierung des Speicherplatzes der Liste
 WORT* speicherWort(int size[0]){
	int i,j;

		
	WORT* woerterListe = (WORT*) malloc(size[0]*sizeof(WORT));
	if (woerterListe==NULL){
		printf("Fehler bei der Speicherreservierung!");
		exit(1);}
		
		
		//Initialisierung der Liste mit 0
		for (i=0;i<size[0];i++){
			woerterListe[i].ID_Nummer=0;
			for (j=0;j<word_length;j++){
			woerterListe[i].Wort_Sprache_1[j]='\0';
			woerterListe[i].Wort_Sprache_2[j]= '\0';
			woerterListe[i].Sprache_1[j]= '\0';
			woerterListe[i].Sprache_2[j]= '\0';
			woerterListe[i].Lehrmittel[j]= '\0';
			woerterListe[i].Lektion[j]= '\0';
			woerterListe[i].Autor[j]= '\0';
			}
			woerterListe[i].Tag=0;
			woerterListe[i].Monat=0;
			woerterListe[i].Jahr=0;
			
		}//for
		return woerterListe;
}//speicherWort

WORT* reallocWordlist(int* size, WORT* original){
		int i,j;
		
		original=(WORT*) realloc(original,(size[0]+20)*sizeof(WORT));
		if (original==NULL){
			free(original);
			printf("Fehler bei der Speicherreservierung!");
			exit(1);
		}
		//Initialisierung der Liste mit 0
		for (i=size[0]-1;i<size[0]+20;i++){
			original[i].ID_Nummer=0;
			for (j=0;j<word_length;j++){
			original[i].Wort_Sprache_1[j]='\0';
			original[i].Wort_Sprache_2[j]= '\0';
			original[i].Sprache_1[j]= '\0';
			original[i].Sprache_2[j]= '\0';
			original[i].Lehrmittel[j]= '\0';
			original[i].Lektion[j]= '\0';
			original[i].Autor[j]= '\0';
			}
			original[i].Tag=0;
			original[i].Monat=0;
			original[i].Jahr=0;
		}
		
	
	
		
		return original;
}

void woerterEingabe(int* size, WORT* woerterListe, WORT** ptr,  HEAD** Index, int* sizeIndex){
	int i, result = 1;
	int num = 1;
	int ID_Nummer_Sprache = 0;
	char	Sprache_1[word_length];
	char	Sprache_2[word_length];
	//char eingabe [word_length];
	char yn;
	char* ptryn = &yn;
	//char quit [] = {"quit"};
	memset (Sprache_1, '\0', word_length);
	memset (Sprache_2, '\0', word_length);
	SPRACHEN* languageTable;
	size_t sizeData = sizeof(SPRACHEN);
	printf("sizeData %zu\n", sizeData);
	num = getNum(num);
	languageTable = generic_malloc(sizeData, num);
	generic_initializer(languageTable, sizeData, num);
	openLanguageList(num, languageTable);
	
		printf("Wählen Sie die erste Sprache\n");
		printf("num = %d", num);	
	
	for (i=0; i<num; i++){
		printf(" %s\n", languageTable[i].Sprache);
		}
	
		secureCharInput(Sprache_1, word_length);
	
		for (i=0; i<num; i++){
			result = strcmp(Sprache_1, languageTable[i].Sprache);
			if (result == 0){ID_Nummer_Sprache = languageTable[i].ID_Nummer; 
				printf(" %s ist bereits in in der Datenbank vorhanden\n", languageTable[i].Sprache);
				break;}
		
		}
		if (result != 0){
			
		printf("Die Sprache, welche Sie eingeben haben, ist noch nicht in der Datenbank.\n");
		printf("Möchten Sie %s der Datenbank hinzufügen? (y/n)\n", Sprache_1);
		
		secure_Char_Input(ptryn);
	
		if (yn == 'y'){ 		
			languageTable = generic_realloc(languageTable, sizeData, num+1);
			
			strcpy(languageTable[num-1].Sprache, Sprache_1); }
			num++;
		}
			printf("Wählen Sie die zweite Sprache\n");
		
	for (i=0; i<num; i++){
		printf(" %s\n", languageTable[i].Sprache);
		}
	
		secureCharInput(Sprache_2, word_length);
	
		for (i=0; i<num; i++){
			result = strcmp(Sprache_2, languageTable[i].Sprache);
			if (result == 0){ID_Nummer_Sprache = languageTable[i].ID_Nummer; 
					printf(" %s ist bereits in in der Datenbank vorhanden\n", languageTable[i].Sprache);
					break;}
		}
		
		if (result != 0){
		printf("Die Sprache, welche Sie eingeben haben, ist noch nicht in der Datenbank.\n");
		printf("Möchten Sie %s der Datenbank hinzufügen? (y/n)\n", Sprache_2);
		
		secure_Char_Input(ptryn);
		
		if (yn == 'y'){ 			
			languageTable = generic_realloc(languageTable, sizeData, num+1);
			
			strcpy(languageTable[num-1].Sprache, Sprache_2); }
			num++;
		}	
			
			
		saveNum(num);
		saveLanguageList(num,languageTable);
		free(languageTable);
		
		int sizeEingabe = 0;
		int * ptsizeEingabe = & sizeEingabe;
		SERVICETOOL* servicetool;
		servicetool = getServicetool(servicetool);
		EINGABE* eingabe;
		eingabe = wordInput(servicetool, Sprache_1, Sprache_2, ptsizeEingabe);
		i= 0;
	for (i=0; i<sizeEingabe;i++){
		//printf("Geben Sie den Begriff in %s ein (oder verlassen Sie die Eingabe mit 'quit') \n", Sprache_1);
		
		//secureCharInput(eingabe, word_length);
		//result = strcmp(eingabe, quit);
				//if(result == 0)break ;
				strcpy(woerterListe[size[1]].Wort_Sprache_1, eingabe[i].Wort_Sprache_1);
		//memset(eingabe, '\0', word_length);			
		//printf("Geben Sie den Begriff in %s ein (oder verlassen Sie die Eingabe mit 'quit')\n", Sprache_2);
		//secureCharInput(eingabe, word_length);
		//result = strcmp(eingabe, quit);
				//if(result == 0)break ;
				strcpy(woerterListe[size[1]].Wort_Sprache_2, eingabe[i].Wort_Sprache_2);
		//memset(eingabe, '\0', word_length);			
		
		woerterListe[size[1]].ID_Nummer=100000+size[1];
		*Index=indexingEntry(size[1], woerterListe, Index, sizeIndex);
		size[1]++;
		//Test ob es genug Speicherplatz hat
		if(size[1]+1>=size[0]){*ptr=reallocWordlist(size, woerterListe); size[0]=size[1]+20;}
		woerterListe=*ptr;
	}
	
	free(servicetool);
	free(eingabe);
}//woerterEingabe

void woerterAusgabe(int size[1], WORT* woerterListe){
	int i; 
	
		printf(" %d, %d \n", size[0], size[1]);	
		printf("  ID Nummer Wort 1 	Wort 2\n");
		for (i=0;i<size[1];i++){
		printf("  %d         %s        %s \n", woerterListe[i].ID_Nummer,(woerterListe +i) -> Wort_Sprache_1, woerterListe[i].Wort_Sprache_2);
		}//for
			
		
		
		
	
	
}//woerterAusgabe

void saveWordlist(int size[0], WORT* woerterListe) {
	int i;
	
	FILE *f;
	f = fopen("Wordlist.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	
    for (i=0;i<size[0];i++){
		fwrite (&woerterListe[i], sizeof(WORT), 1, f);
	 }
	 
        fclose(f);
	
}
void openWordlist( int* size , WORT* woerterListe){
	
	int i;
	
	FILE *f;
	f = fopen("Wordlist.txt", "r");
	if (f== NULL)
	{
		fprintf(stderr, "\n Error opening file\n");
		exit (1);
	}
		
		for(i=0;i<size[0];i++)
		fread(&woerterListe[i], sizeof(WORT),1,f);
		
		fclose(f);
		
		for(i=0;i<size[1];i++)
		printf("%s %s \n", woerterListe[i].Wort_Sprache_1, woerterListe[i].Wort_Sprache_2);
		
	}
	
	void saveSize(int* size) {
	
	int i;
	FILE *f;
	f = fopen("Size.bin", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
	}
		for (i=0;i<2;i++){
		fwrite(&size[i],sizeof(int),1,f);
		}
     fclose(f);
	 }

	
	int* getSize(int*size){
		int i;
		FILE *f;
	f = fopen("Size.bin", "r");
	if (f== NULL)
	{
		fprintf(stderr, "\n Error opening file\n");
		exit (1);
	}
		for (i=0;i<2;i++){
		fread(&size[i], sizeof(int),1,f);
		}
		fclose(f);
		
		return size;
	}

WORT* createTable (int* size) {
	
	
	
	
	
	size=getSize(size);
	

	WORT* woerterListe = speicherWort(size);//free() im main.c

		
	openWordlist(size,woerterListe);
	
	return woerterListe;
	
}
//Funktion zum Indexieren eines Eintrages. Sie ruft insertElement und create_LinkedList auf
HEAD* indexingEntry(int element, WORT* woerterliste, HEAD** Index, int* sizeIndex){
	char line[word_length];
	char word[word_length];	
	char* token={'\0'};
	int kontrolle[2];
	int laenge=0;
    HEAD* Indexcopy=*Index;
	size_t size = sizeof(HEAD);
	
	if (sizeIndex[0]-sizeIndex[1]<10){ *Index=realloc_Index(sizeIndex, Indexcopy, size);}
	Indexcopy=*Index;
	strcpy(line, woerterliste[element].Wort_Sprache_1);
	
	token = strtok (line, " ,.-;:'");
		while(token != NULL){	
			strcpy(word, token);
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}		
			token = strtok (NULL, " ,.-;:'");
		}
	strcpy(line, woerterliste[element].Wort_Sprache_2);
	
	token = strtok (line, " ,.-;:'");
		while(token != NULL){	
			strcpy(word, token);
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}
			token = strtok (NULL, " ,.-;:'");
		}
	
	//printIndex(*Index, sizeIndex);	
	return *Index;
}
void deleteIndexElement(WORT* table, HEAD* index, int IDNummer, int* sizeTable, int* sizeIndex){
	int n = sizeTable[1];
	int i = 0;
	int j = 0;
	int kontrolle = 1;
	int positionTable, positionIndex;
	int pos[3] = {0,0,0};
	int* ptr = &kontrolle;
	char word [7][word_length];
	TAIL* zwischenablage;
	for (i=0;i<7;i++){
		memset(word[i], '\0', word_length);}
	
	positionTable = searchTable(table, IDNummer, n, ptr);
	
	strcpy(word[0], table[positionTable].Wort_Sprache_1);
	strcpy(word[1], table[positionTable].Wort_Sprache_2);
	strcpy(word[2], table[positionTable].Sprache_1);
	strcpy(word[3], table[positionTable].Sprache_2);
	strcpy(word[4], table[positionTable].Lehrmittel);
	strcpy(word[5], table[positionTable].Lektion);
	strcpy(word[6], table[positionTable].Autor);
	for(i=0;i<7;i++){
	positionIndex = searchString(index, word[i], pos, sizeIndex[1], ptr);
	if (kontrolle!=0){ //kontrollieren ob das Wort in der Liste ist
		int check = walktrough_linkedList_searchDelete(index, positionIndex, IDNummer);
		if (check == 0){
						for(j=positionIndex; j<sizeIndex[1]; j++){
							zwischenablage = index[j+1].next; // Pointer verschieben
							index[j].next = zwischenablage;
							
							index[j] = index[j+1];//Stichwort verschieben
							
						}
						sizeIndex[1]--;
					}
				}
			}
}
void searchElement (WORT* table, HEAD* Index, int*sizeTable, int* sizeIndex){
	char Begriff[word_length];
	memset(Begriff, '\0', word_length);
	int position [3] = {0, 0, 0};
	int kontrolle = 1;
	int* ptr = &kontrolle;
	int result = 0;
	int size[2] = {0,0};
	int i = 0;
	int n =sizeIndex[1];
	int laengeTabelle = sizeTable[1];
	
	printf("Geben Sie einen Suchbegriff ein \n");

	secureCharInput(Begriff, word_length);
	
	result=searchString(Index, Begriff, position, n, ptr);
	
	if (kontrolle==0){printf("Suchbegriff existiert nicht\n");}
	else{	
		int* listeIDNummern = malloc(sizeof(int)*10);
		for (i=0;i<10;i++){
			listeIDNummern[i] = 0;
		}
		size[0] = walktrough_linkedList_search(Index, result, listeIDNummern);
		
		WORT* elemente = speicherWort(size);
	
		for(i=0;i<size[0];i++){
		
			result = searchTable(table, listeIDNummern[i], laengeTabelle , ptr); 
			elemente[i] = table[result]; //gefährlich wegen des kopierens der Pointer
		
			printf("%s %s \n", elemente[i].Wort_Sprache_1, elemente[i].Wort_Sprache_2);
		}
	free(listeIDNummern);
	free(elemente);
	}
}

int searchTable(WORT* table, int IDNummer, int n, int* ptr){
	int position=0;
	int previousPosition=0;
	int upperLimit=n-1;
	int lowerLimit=0;
	int control=1;
	
	do{	
		previousPosition=position;
				
		position=lowerLimit + ((upperLimit-lowerLimit)/2);
			
		
		if ((n-1)-previousPosition==1 && lowerLimit==position){position=position+1;}//damit die Iteration auf das letzte Element springt(int 1/2 = 0
			
		if (IDNummer==table[position].ID_Nummer){ control=0; return position;}//Wort ist bereits vorhanden
		
		if (position==previousPosition){*ptr=0; control=0; return position;}//Position des neuen Wortes wurde gefunden
				
		if (IDNummer>table[position].ID_Nummer && position==upperLimit){ control=0; return position;}//um das vorletzte (n-2) Element zu ermitteln
		
		if (IDNummer>table[position].ID_Nummer) {lowerLimit=position;} //Wort in der oberen Hälfte des Arrays suchen
																						
		if (IDNummer<table[position].ID_Nummer) {upperLimit=position;} //Wort in der unteren Hälfte des Arrays suchen
																			
		
	}
		while(control!=0);
		
		
	return position;
}

void deleteElement(WORT* table, HEAD* index, int* sizetable, int* sizeIndex){
	int IDNummer=0;
	int kontrolle = 0;
	int* ptr = &kontrolle;
	printf("Geben Sie die IDNummer des zu löschenden Elementes ein\n");
	IDNummer = secureIntInput();
	
	if(IDNummer <100000 || IDNummer > 100000+sizetable[1]){
		printf("Geben Sie eine vorhandene IDNummer ein\n");return;}
	
	deleteIndexElement(table, index, IDNummer, sizetable, sizeIndex);
	deleteTableElement(table, IDNummer, sizetable, ptr);
	
	printf("Element mit IDNummer %d wurde gelöscht \n", IDNummer);
}

void deleteTableElement(WORT* table, int IDNummer, int* sizeTable, int*ptr){
	int n = sizeTable[1];
	int result = 0;
	int i;
	//WORT* zwischenablage;
	//Position des zu löschenden Elementes ermitteln
	result = searchTable(table, IDNummer, n, ptr);
	for (i=result;i<n;i++){
	//pointer separat transferieren
	//zwischenablage->Wort_Sprache_1 	= table[i].Wort_Sprache_1;
	//zwischenablage->Wort_Sprache_2	= table[i].Wort_Sprache_2;
	//zwischenablage->Sprache_1 		= table[i].Sprache_1;
	//zwischenablage->Sprache_2 		= table[i].Sprache_2;
	//zwischenablage->Lehrmittel 		= table[i].Lehrmittel;
	//zwischenablage->Lektion 		= table[i].Lektion;
	//zwischenablage->Autor 			= table[i].Autor;
	
	table[i] = table[i+1];
	
	//table[i].Wort_Sprache_1;	= zwischenablage->Wort_Sprache_1;
	//table[i].Wort_Sprache_2;	= zwischenablage->Wort_Sprache_2;
	//table[i].Sprache_1;			= zwischenablage->Sprache_1;
	//table[i].Sprache_2;			= zwischenablage->Sprache_2;
	//table[i].Lehrmittel;		= zwischenablage->Lehrmittel;
	//table[i].Lektion;			= zwischenablage->Lektion;
	//table[i].Autor;				= zwischenablage->Autor;
	}
	sizeTable[1] = sizeTable[1]-1;
}
