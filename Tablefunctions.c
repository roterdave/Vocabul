#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<inttypes.h>
#include"helpfunctions.h"
#include"IndexFunctions.h"
#include"eingabe.h"
#include"idnummer.h"
#include"Tablefunctions.h"
#include"abfrage.h"






//Funktion zur Reservierung des Speicherplatzes der Liste
 WORT* speicherWort(int64_t size){
	int i,j;

		
	WORT* woerterListe = (WORT*) malloc(size*sizeof(WORT));
	if (woerterListe==NULL){
		printf("Fehler bei der Speicherreservierung!");
		exit(1);}
		
		
		//Initialisierung der Liste mit 0
		for (i=0;i<size;i++){
			woerterListe[i].ID_Nummer=0;
			woerterListe[i].Datum = 0;
			for (j=0;j<word_length;j++){
			woerterListe[i].Wort_Sprache_1[j]='\0';
			woerterListe[i].Wort_Sprache_2[j]= '\0';
			woerterListe[i].Sprache_1[j]= '\0';
			woerterListe[i].Sprache_2[j]= '\0';
			woerterListe[i].Lehrmittel[j]= '\0';
			woerterListe[i].Lektion[j]= '\0';
			woerterListe[i].Autor[j]= '\0';
			
			}
			
			
		}//for
		return woerterListe;
}//speicherWort

WORT* reallocWordlist(SERVICETOOL* servicetool, WORT* original){
		int i,j;
		
		original=(WORT*) realloc(original,(servicetool->sizeWordtable[0]+20)*sizeof(WORT));
		if (original==NULL){
			free(original);
			printf("Fehler bei der Speicherreservierung!");
			exit(1);
		}
		//Initialisierung der Liste mit 0
		for (i=servicetool->sizeWordtable[0]-1;i<servicetool->sizeWordtable[0]+20;i++){
			original[i].ID_Nummer=0;
			original[i].Datum = 0;
			for (j=0;j<word_length;j++){
			original[i].Wort_Sprache_1[j]='\0';
			original[i].Wort_Sprache_2[j]= '\0';
			original[i].Sprache_1[j]= '\0';
			original[i].Sprache_2[j]= '\0';
			original[i].Lehrmittel[j]= '\0';
			original[i].Lektion[j]= '\0';
			original[i].Autor[j]= '\0';
			}
			
		}
		
	
	
		
		return original;
}

void woerterEingabe(SERVICETOOL* servicetool, WORT* woerterListe, WORT** ptr,  HEAD** Index){
	int i;
	
	int num = 1;
	int* ptrNum = &num;
	
	char	Sprache_1[word_length];
	char	Sprache_2[word_length];
	char Lehrmittel[word_length];
	char Lektion[word_length];
	
	
	int size [2];
	int sizeIndex [2];
	takeSizefromServicetool(servicetool, size, sizeIndex);
	
	memset (Sprache_1, '\0', word_length);
	memset (Sprache_2, '\0', word_length);
	memset (Lehrmittel, '\0', word_length);
	memset (Lektion, '\0', word_length);
	
	SPRACHEN* languageTable = getSprachen(ptrNum);
	
	SPRACHEN** languageTabledptr = &languageTable;
	
	
		spracheAuswaehlen(languageTable, Sprache_1, num);
		
		num = neueSpracheEingeben(languageTable, languageTabledptr, Sprache_1, num);
		
		
			printf("Wählen Sie die zweite Sprache\n");
			
		spracheAuswaehlen(languageTable, Sprache_2, num);
		num = neueSpracheEingeben(languageTable, languageTabledptr, Sprache_2, num);
		
	
			
			
		saveNum(num);
		saveLanguageList(num,languageTable);
		free(languageTable);
		
		
		LEHRMITTEL* lehrmittel = 0; 
        lehrmittel = getLehrmittel(servicetool);
        
        i = lehrmittelAuswaehlen(lehrmittel, Lehrmittel, servicetool);
        
		walktrough_linkedListLehrmittel(lehrmittel, i);
		
				
		printf("Geben Sie die den Namen oder die Nummer der Lektion des Lehrmittels ein \n");
		
		secureCharInput(Lektion, word_length);
		create_linkedListLehrmittel(lehrmittel, i, Lektion);
		
		saveLehrmittel(servicetool, lehrmittel);
		
		freeLehrmittel(lehrmittel, servicetool);
		
		int sizeEingabe = 0;
		int * ptsizeEingabe = & sizeEingabe;
		
		EINGABE* eingabe;
		eingabe = wordInput(servicetool, Sprache_1, Sprache_2, ptsizeEingabe);
		i= 0;
		
	for (i=0; i<sizeEingabe;i++){
		
				strcpy(woerterListe[size[1]].Sprache_1, Sprache_1);
		
				strcpy(woerterListe[size[1]].Wort_Sprache_1, eingabe[i].Wort_Sprache_1);
				
				strcpy(woerterListe[size[1]].Sprache_2, Sprache_2);
		
				strcpy(woerterListe[size[1]].Wort_Sprache_2, eingabe[i].Wort_Sprache_2);
				
				strcpy(woerterListe[size[1]].Lehrmittel, Lehrmittel);
				
				strcpy(woerterListe[size[1]].Lektion, Lektion);
				
				woerterListe[size[1]].Datum = eingabe[i].Datum;
		
				woerterListe[size[1]].ID_Nummer = eingabe[i].ID_Nummer;
				
				
		
		*Index=indexingEntry(size[1], woerterListe, Index, sizeIndex);
		size[1]++;
		
		//Test ob es genug Speicherplatz hat
		if(size[1]+1>=size[0]){*ptr=reallocWordlist(servicetool, woerterListe); size[0]=size[1]+20;}
		woerterListe=*ptr;
	}
	saveSizeinServicetool(servicetool, size, sizeIndex);
	
	free(eingabe);
}//woerterEingabe

SPRACHEN* getSprachen(int* num){
	size_t sizeData = sizeof(SPRACHEN);	
	int size = getNum(*num);
	*num = size;
	SPRACHEN * languageTable = generic_malloc(sizeData, size);
	generic_initializer(languageTable, sizeData, size);
	openLanguageList(size, languageTable);
	return languageTable;
	}

int neueSpracheEingeben(SPRACHEN* languageTable, SPRACHEN** languageTabledptr, char* Sprache, int num){
	
		char yn;
		char* ptryn = &yn;
		int i = 0;
		int result = 0;
		
		printf("Oder möchten Sie eine neue Sprache eingeben (y/n)?");
		
		falscher_Buchstabe:
		
		secure_Char_Input(ptryn);
		
		if (yn!= 'y' && yn!= 'n'){ printf("Geben Sie y oder n ein! "); goto falscher_Buchstabe;}
		
		if (yn=='y'){
		
		secureCharInput(Sprache, word_length);
	
		for (i=0; i<num; i++){
			result = strcmp(Sprache, languageTable[i].Sprache);
			if (result == 0){//ID_Nummer_Sprache = languageTable[i].ID_Nummer; 
				printf(" %s ist bereits in in der Datenbank vorhanden\n", languageTable[i].Sprache);
				break;}
		
		}
		if (result != 0){
			
			printf("Die Sprache, welche Sie eingeben haben, ist noch nicht in der Datenbank.\n");
			printf("Möchten Sie %s der Datenbank hinzufügen? (y/n)\n", Sprache);
		
			falscher_Buchstabe2:
			
			secure_Char_Input(ptryn);
			
			if (yn!= 'y' && yn!= 'n'){ printf("Geben Sie y oder n ein! "); goto falscher_Buchstabe2;}
	
			if (yn == 'y'){ 	
				size_t sizeData = sizeof(SPRACHEN);	
				languageTable = generic_realloc(languageTable, sizeData, num+1);
				* languageTabledptr = languageTable;
			
				strcpy(languageTable[num-1].Sprache, Sprache); 
				}
				num++;
			}
		}
		return num;
}
int spracheAuswaehlen(SPRACHEN* languageTable, char* Sprache, int num ){
	
		int i = 0;
        printf("Wählen Sie die erste Sprache. Geben Sie die entsprechende Nummer ein\n");
		printf("num = %d \n", num);	
	
	for (i=0; i<num; i++){
		printf("[%d]  %s\n", i, languageTable[i].Sprache);
		}
		i = secureIntInput();
		
		strcpy (Sprache, languageTable[i].Sprache);
		
		printf("Sie haben %s gewählt.", Sprache);
		
		return 0;
	}
	
int lehrmittelAuswaehlen(LEHRMITTEL* lehrmittel, char* Lehrmittel, SERVICETOOL* servicetool ){
	
		int i = 0;
        printf("Wählen Sie das Lehrmittel. Geben Sie die entsprechende Nummer ein\n");
		printf("num = %" PRId64" \n", servicetool->sizeLehrmittel);	
	
	for (i=0; i<servicetool->sizeLehrmittel; i++){
		printf("[%d]  %s\n", i, lehrmittel[i].Lehrmittel);
		}
		i = secureIntInput();
		
		strcpy (Lehrmittel, lehrmittel[i].Lehrmittel);
		
		printf("Sie haben %s gewählt.", Lehrmittel);
		
		return i;
	}

void woerterAusgabe(SERVICETOOL* servicetool, WORT* woerterListe){
	int i; 
	
		printf("%" PRId64", %" PRId64 " \n", servicetool->sizeWordtable[0], servicetool->sizeWordtable[1]);	
		printf(" Datum \t ID Nummer \t Sprache 1 \t Wort 1 \t Sprach2 \t Wort 2\n");
		for (i=0;i<servicetool->sizeWordtable[1];i++){
		printf(" %" PRId64"   %"PRId64" %s   %s  %s   %s \n", woerterListe[i].Datum, woerterListe[i].ID_Nummer,  woerterListe[i].Sprache_1, woerterListe[i].Wort_Sprache_1, woerterListe[i].Sprache_2, woerterListe[i].Wort_Sprache_2);
		}//for
			
		
		
		
	
	
}//woerterAusgabe

void saveWordlist(SERVICETOOL* servicetool, WORT* woerterListe) {
	int i;
	
	FILE *f;
	f = fopen("Wordlist.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	
    for (i=0;i<servicetool->sizeWordtable[1];i++){
		fprintf(f,"  %" PRId64" ;  %" PRId64";%s;%s;%s;%s;%s;%s; \n", woerterListe[i].ID_Nummer, woerterListe[i].Datum,woerterListe[i].Wort_Sprache_1, woerterListe[i].Sprache_1, woerterListe[i].Wort_Sprache_2, woerterListe[i].Sprache_2, woerterListe[i].Lehrmittel, woerterListe[i].Lektion);
		
		//fwrite (&woerterListe[i], sizeof(WORT), 1, f);
	 }
	 
        fclose(f);
	
}
void openWordlist( int64_t size , WORT* woerterListe){
	char line[200];
	memset(line, '\0', 200);
	char* token;
	
	typedef struct {
		char string [word_length];
	} ZWISCHENSPEICHER;
	ZWISCHENSPEICHER* zwischenspeicher = malloc(30*sizeof(ZWISCHENSPEICHER));
	generic_initializer(zwischenspeicher, sizeof(ZWISCHENSPEICHER), 30);
	
	int i;
	
	FILE *f;
	f = fopen("Wordlist.txt", "r");
	if (f== NULL)
	{
		fprintf(stderr, "\n Error opening file\n");
		exit (1);
	}
		
		
		for (i=0; i<size; i++){
		fgets(line, 200, f);		
		
		token = strtok(line, ";");
		
		strcpy(zwischenspeicher[0].string, token);
		
		for (int j=1;j<8;j++){
		token = strtok(NULL, ";");
		token[strcspn(token, "\n")] = 0; //remove \n at the end of the input string	
		
		strcpy (zwischenspeicher[j].string, token);}
		
		woerterListe[i].ID_Nummer = atoi(zwischenspeicher[0].string); //cast von char zu int
		
		woerterListe[i].Datum = atoi(zwischenspeicher[1].string);
		
		strcpy(woerterListe[i].Sprache_1, zwischenspeicher[3].string);
		
		strcpy(woerterListe[i].Wort_Sprache_1, zwischenspeicher[2].string);
				
		strcpy(woerterListe[i].Sprache_2, zwischenspeicher[5].string);
		
			
		strcpy(woerterListe[i].Wort_Sprache_2, zwischenspeicher[4].string);
		
		strcpy(woerterListe[i].Lehrmittel, zwischenspeicher[6].string);
		
		strcpy(woerterListe[i].Lektion, zwischenspeicher[7].string);
		
		
		
		
		//token[strcspn(token, "\n")] = 0; //remove \n at the end of the input string
		
		//fscanf(f, "%" SCNd64"  %s  %s", &woerterListe[i].ID_Nummer, woerterListe[i].Wort_Sprache_1, woerterListe[i].Wort_Sprache_2 );
		//fread(&woerterListe[i], sizeof(WORT),1,f);
	}
		fclose(f);
		free(zwischenspeicher);
		for(i=0;i<size;i++)
		printf("  %" PRId64"   %s   %s  %s  %s \n", woerterListe[i].ID_Nummer, woerterListe[i].Sprache_1, woerterListe[i].Wort_Sprache_1, woerterListe[i].Sprache_2, woerterListe[i].Wort_Sprache_2);
		
	}
	
	

WORT* createTable (SERVICETOOL* servicetool) {
	
	
	

	WORT* woerterListe = speicherWort(servicetool->sizeWordtable[0]);//free() im main.c

		
	openWordlist(servicetool->sizeWordtable[1],woerterListe);
	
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
	strcpy(line, woerterliste[element].Sprache_1);
	
	token = strtok (line, " ,.-;:'");
		while(token != NULL){	
			strcpy(word, token);
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}		
			token = strtok (NULL, " ,.-;:'");
		}
		
	strcpy(line, woerterliste[element].Wort_Sprache_1);
	
	token = strtok (line, " ,.-;:'");
		while(token != NULL){	
			strcpy(word, token);
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}		
			token = strtok (NULL, " ,.-;:'");
		}
		strcpy(line, woerterliste[element].Sprache_2);
	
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
		
			strcpy(word, woerterliste[element].Lehrmittel);	
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}
			
			strcpy(word, woerterliste[element].Lektion)	;
			laenge = insertElement(Indexcopy, sizeIndex[1], kontrolle, woerterliste[element].ID_Nummer, word);
			if (laenge>sizeIndex[1]) {sizeIndex[1]=sizeIndex[1]+1;}
			
		
	
	//printIndex(*Index, sizeIndex);	
	return *Index;
}
void deleteIndexElement(WORT* table, HEAD* index, int IDNummer, SERVICETOOL* servicetool){
	int n = servicetool->sizeWordtable[1];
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
	positionIndex = searchString(index, word[i], pos, servicetool->sizeIndex[1], ptr);
	if (kontrolle!=0){ //kontrollieren ob das Wort in der Liste ist
		int check = walktrough_linkedList_searchDelete(index, positionIndex, IDNummer);
		if (check == 0){
						for(j=positionIndex; j<servicetool->sizeIndex[1]; j++){
							zwischenablage = index[j+1].next; // Pointer verschieben
							index[j].next = zwischenablage;
							
							index[j] = index[j+1];//Stichwort verschieben
							
						}
						servicetool->sizeIndex[1]--;
					}
				}
			}
}
int searchAbfrage (HEAD* Index, char* Sprache, int64_t* listeIDNummern, int64_t** listeIDNummerndptr, SERVICETOOL* servicetool){
	char Begriff[word_length];
	memset(Begriff, '\0', word_length);
	strcpy(Begriff, Sprache);
	int position [3] = {0, 0, 0};
	int kontrolle = 1;
	int* ptr = &kontrolle;
	int result = 0;
	int AnzahlIDNummern = 10;
	int size[2];
	int sizeIndex [2];
	takeSizefromServicetool(servicetool, size, sizeIndex);
	
	
	int n =sizeIndex[1];
	
	
	result=searchString(Index, Begriff, position, n, ptr);
	
	if (kontrolle==0){printf("Suchbegriff existiert nicht\n");}
	else{	
		
		AnzahlIDNummern = walktrough_linkedList_search(Index, result, listeIDNummern, listeIDNummerndptr, AnzahlIDNummern);	
	
	}
	return AnzahlIDNummern;
}
void searchElement (WORT* table, HEAD* Index, SERVICETOOL* servicetool){
	char Begriff[word_length];
	memset(Begriff, '\0', word_length);
	int position [3] = {0, 0, 0};
	int kontrolle = 1;
	int* ptr = &kontrolle;
	int result = 0;
	int AnzahlIDNummern = 10;
	int size [2];
	int sizeIndex [2];
	takeSizefromServicetool(servicetool, size, sizeIndex);
	
	int i = 0;
	int n =sizeIndex[1];
	int laengeTabelle = size[1];
	
	printf("Geben Sie einen Suchbegriff ein \n");

	secureCharInput(Begriff, word_length);
	
	result=searchString(Index, Begriff, position, n, ptr);
	
	if (kontrolle==0){printf("Suchbegriff existiert nicht\n");}
	else{	
		int64_t* listeIDNummern = malloc(sizeof(int64_t)*10);
		for (i=0;i<10;i++){
			listeIDNummern[i] = 0;
		}
		int64_t** listeIDNummerndptr = &listeIDNummern;
		
		AnzahlIDNummern = walktrough_linkedList_search(Index, result, listeIDNummern, listeIDNummerndptr, AnzahlIDNummern);
		
		WORT* elemente = speicherWort(size[1]);
	
		for(i=0;i<AnzahlIDNummern;i++){
		
			result = searchTable(table, listeIDNummern[i], laengeTabelle , ptr); 
			elemente[i] = table[result]; //gefährlich wegen des kopierens der Pointer
		
			printf("%s %s \n", elemente[i].Wort_Sprache_1, elemente[i].Wort_Sprache_2);
		}
	free(listeIDNummern);
	free(elemente);
	}
}

int searchTable(WORT* table, int64_t IDNummer, int n, int* ptr){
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

void deleteElement(WORT* table, HEAD* index, SERVICETOOL* servicetool){
	int IDNummer=0;
	int kontrolle = 0;
	int* ptr = &kontrolle;
	int size [2];
	int sizeIndex [2];
	takeSizefromServicetool(servicetool, size, sizeIndex);
	
	
	printf("Geben Sie die IDNummer des zu löschenden Elementes ein\n");
	IDNummer = secureIntInput();
	
	if(IDNummer > size[1]){
		printf("Geben Sie eine vorhandene IDNummer ein\n");return;}
	
	deleteIndexElement(table, index, IDNummer, servicetool);
	deleteTableElement(table, IDNummer, servicetool, ptr);
	
	printf("Element mit IDNummer %d wurde gelöscht \n", IDNummer);
	
	
	
	saveSizeinServicetool(servicetool, size, sizeIndex);
}

void deleteTableElement(WORT* table, int IDNummer, SERVICETOOL* servicetool, int*ptr){
	int n = servicetool->sizeWordtable[1];
	int result = 0;
	int i;
	
	result = searchTable(table, IDNummer, n, ptr);
	for (i=result;i<n;i++){
	
	
	table[i] = table[i+1];
	
	
	}
	servicetool->sizeWordtable[1] = servicetool->sizeWordtable[1]-1;
}

void openLehrmittel(LEHRMITTEL* lehrmittel, SERVICETOOL* servicetool){
	
	int i;
	char line[200];
	memset(line, '\0', 200);
	char* token;
	
	
	FILE *f;
	f = fopen("Lehrmittel.txt", "r");
	if (f == NULL)
	{
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
    //fscanf(f, "%d %d", &sizeIndex[0],&sizeIndex[1]); //nicht mehr relevant, da sizeIndex jetzt vom Servictool
    
	
	//fgets(line, 200, f);//erste Linie auslesen damit sie nicht in den Index gelangt
	
	for (i=0; i<servicetool->sizeLehrmittel; i++){
		fgets(line, 200, f);
		token = strtok(line, ";");		
		
		token[strcspn(token, "\n")] = 0; //remove \n at the end of the input string
		strcpy(lehrmittel[i].Lehrmittel,token); 
		
		//reCreate_linkedList(Index, i, temp);
		token = strtok (NULL, ";");
		//token[strcspn(token, "\n")] = 0;
		while(token != NULL ){
			
			if (strcmp(token, "\n") != 0){
			reCreate_linkedListLehrmittel(lehrmittel, i, token);}
			token = strtok (NULL, ";");
		}
	} 
	
	
	
	fclose(f);
	
}
LEHRMITTEL* getLehrmittel(SERVICETOOL* servicetool){
	LEHRMITTEL* lehrmittel;
	size_t sizeData = sizeof(LEHRMITTEL);
	printf("sizeData %zu\n", sizeData);

	lehrmittel = generic_malloc(sizeData, servicetool->sizeLehrmittel);
	generic_initializer(lehrmittel, sizeData, servicetool->sizeLehrmittel);
	openLehrmittel(lehrmittel, servicetool);
	return lehrmittel;
	}
	
void freeLehrmittel(LEHRMITTEL* lehrmittel, SERVICETOOL* servicetool){
		int i;
		LEKTION* newElement = NULL; 
		LEKTION* oldElement = NULL;
//Schleife welche den Index durchläuft bis zum letzten vorhandenen Element und alle Zeiger befreit		
	for (i=0; i<servicetool->sizeLehrmittel;i++){
		
		if (lehrmittel[i].next != NULL) {newElement=lehrmittel[i].next;

	//Schleife welche alle pointer einer linked list befreit	
			
			do{ 
				
				if (newElement->next!= NULL){
					
					oldElement=newElement;
					newElement=newElement->next;
			
					free(oldElement);}				
				}
			while(newElement->next != NULL);
			free(newElement);
		}
	}
	//free(ptrKontrolle);
	free(lehrmittel);
	
}
void reCreate_linkedListLehrmittel(LEHRMITTEL* lehrmittel, int position, char* Lektion){
	LEKTION * q, *p, *h;
	q=(LEKTION*) malloc(sizeof(LEKTION));
	generic_initializer(q, sizeof(LEKTION),1);
	if (lehrmittel[position].next==NULL){
	lehrmittel[position].next=q;}
	else {	p=lehrmittel[position].next;
			do{ h=p->next;
				if(h==NULL) break; //if else statement da der do Loop sonst einmal zuviel durchlaufen wird bzw p -> ins Nirvana zeigt
				else p=h;}
			while (h!=NULL);
			p->next=q;}
	
	
	strcpy(q->Lektion,Lektion);
	
	q->next=NULL;
	
	}
	
void walktrough_linkedListLehrmittel(LEHRMITTEL* element, int position){
		LEKTION* newElement;
		int control = 0;
		if (element[position].next == NULL) {printf("Keine Nummern vorhanden\n");return;}
		else{newElement=element[position].next;}
		printf(" Stichwort %s: IDNummer(n): ", element[position].Lehrmittel); 
	do{
		if (newElement->next!=NULL) {
			printf(" %s " , newElement->Lektion);
			newElement=newElement->next;
			 } 
		else {printf(" %s \n", newElement->Lektion); control = 1;}
		}
	
	while(control==0);
	
		
}

void create_linkedListLehrmittel(LEHRMITTEL* lehrmittel, int position, char* Lektion){
	LEKTION * q, *p, *h;
	q= malloc(sizeof(LEKTION));
	if (lehrmittel[position].next==NULL){
	lehrmittel[position].next=q;}
	else {	p=lehrmittel[position].next;
			do{ h=p->next;
				if(h==NULL) break; //if else statement da der do Loop sonst einmal zuviel durchlaufen wird bzw p -> ins Nirvana zeigt
				else p=h;}
			while (h!=NULL);
			p->next=q;}
	
	strcpy (q->Lektion, Lektion);
	
	q->next=NULL;
	
	}
	
void saveLehrmittel(SERVICETOOL* servicetool, LEHRMITTEL* lehrmittel) {
	
	int i;
	
	FILE *f;
	f = fopen("Lehrmittel.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	
	
    for (i=0;i<servicetool->sizeLehrmittel;i++){
		fprintf(f, "%s;", lehrmittel[i].Lehrmittel);
		
		walktrough_linkedList_printFileLehrmittel(lehrmittel, i, f);
	
	
		
	 }
	 
        fclose(f);
	
}

void walktrough_linkedList_printFileLehrmittel(LEHRMITTEL* element, int position, FILE* f ){
		LEKTION* newElement;
		int control = 0;
		if (element[position].next == NULL) {return;}
		else{newElement=element[position].next;}

		
	do{
		
		
		if (newElement->next!=NULL) {
			fprintf(f, "%s;", newElement->Lektion);
			newElement=newElement->next;	
			}
		else {fprintf(f, "%s;\n", newElement->Lektion);control = 1;}
			 
		}
	
	while(control==0);
	
}
