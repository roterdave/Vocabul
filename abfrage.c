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



int abfrage(WORT* table, HEAD* index, SERVICETOOL* servicetool){
		ABFRAGE_ELEMENT* wordlist;
		char Sprache [word_length];
		char Lehrmittel [word_length];
		char Lektion [word_length];
		int AnzahlIDNummern = 0;
		int AnzahlIDNummern1 = 0;
		int AnzahlIDNummern2 = 0;
		int AnzahlIDNummern3 = 0;
		int i;

		memset(Sprache, '\0', word_length);
		memset(Lehrmittel, '\0', word_length);
		memset(Lektion, '\0', word_length);
		
		
		
		wordlist = generic_malloc(sizeof(ABFRAGE_ELEMENT), 5);
		generic_initializer(wordlist, sizeof(ABFRAGE_ELEMENT), 5);
		
		
		
		
		printf("Geben Sie eine Sprache ein.\n");
		
		int num = 1;
		int* ptrNum = &num;
		
		SPRACHEN* languageTable = getSprachen(ptrNum);
	
		spracheAuswaehlen(languageTable, Sprache, num);
		
		
		
		printf("Geben Sie ein Lehrmittel ein.\n");
		
		LEHRMITTEL* lehrmittel = 0; 
        lehrmittel = getLehrmittel(servicetool);
        
        i = lehrmittelAuswaehlen(lehrmittel, Lehrmittel, servicetool);
        
		walktrough_linkedListLehrmittel(lehrmittel, i);
		
		
		
		printf("Geben Sie die Lektion ein. \n");
		
		secureCharInput(Lektion, word_length);
		free(languageTable);
		freeLehrmittel(lehrmittel, servicetool);
		
		
		int64_t* listeIDNummern1 = malloc(sizeof(int64_t)*10);
		for (i=0;i<10;i++){
			listeIDNummern1[i] = 0;
		}
		int64_t** listeIDNummerndptr1 = &listeIDNummern1;
		
		
		AnzahlIDNummern1 = searchAbfrage(index, Sprache, listeIDNummern1, listeIDNummerndptr1, servicetool);
		
		int64_t* listeIDNummern2 = malloc(sizeof(int64_t)*10);
		for (i=0;i<10;i++){
			listeIDNummern2[i] = 0;
		}
		int64_t** listeIDNummerndptr2 = &listeIDNummern2;
		
		
		AnzahlIDNummern2 = searchAbfrage(index, Lehrmittel, listeIDNummern2, listeIDNummerndptr2, servicetool);
		
		int64_t* listeIDNummern3 = malloc(sizeof(int64_t)*10);
		for (i=0;i<10;i++){
			listeIDNummern3[i] = 0;
		}
		int64_t** listeIDNummerndptr3 = &listeIDNummern3;
		
		
		AnzahlIDNummern3 = searchAbfrage(index, Lektion, listeIDNummern3, listeIDNummerndptr3, servicetool);
		
		//eine Funktion, welche aus allen listeIDNummern jene IDNummern heraussucht, die gemeinsam sind
		//welches ist der kleinste Array
		int kleinsterArray = kleinsteZahl(AnzahlIDNummern1, AnzahlIDNummern2, AnzahlIDNummern3);
		
		
		
		switch (kleinsterArray){
				
				case 1 : AnzahlIDNummern = AnzahlIDNummern1;
				case 2 : AnzahlIDNummern = AnzahlIDNummern2;
				case 3 : AnzahlIDNummern = AnzahlIDNummern3;
		}
		
		int64_t* listeIDNummern = malloc(sizeof(int64_t)*AnzahlIDNummern);
			for (i=0; i<AnzahlIDNummern; i++){
				listeIDNummern[i] = 0;
			}
		
		
		switch (kleinsterArray){
				 	
				case 1 :		AnzahlIDNummern = mergeArrays(AnzahlIDNummern1, AnzahlIDNummern2, AnzahlIDNummern3, listeIDNummern, listeIDNummern1, listeIDNummern2, listeIDNummern3);			 	
				case 2 :		AnzahlIDNummern = mergeArrays(AnzahlIDNummern2, AnzahlIDNummern1, AnzahlIDNummern3, listeIDNummern, listeIDNummern2, listeIDNummern1, listeIDNummern3);				 	
				case 3 :		AnzahlIDNummern = mergeArrays(AnzahlIDNummern3, AnzahlIDNummern2, AnzahlIDNummern1, listeIDNummern, listeIDNummern3, listeIDNummern2, listeIDNummern1);
		}
		
	
		int result = 0;
		int kontrolle = 1;
		int* ptr = &kontrolle;
		
		if(AnzahlIDNummern>5){
		
		size_t sizeAbfrage = sizeof(ABFRAGE_ELEMENT);
		wordlist = generic_realloc(wordlist, sizeAbfrage, AnzahlIDNummern);}
		
		for(i=0;i<AnzahlIDNummern;i++){
		
			result = searchTable(table, listeIDNummern[i], servicetool->sizeWordtable[1], ptr); 
			strcpy (wordlist[i].Wort_Sprache_1, table[result].Wort_Sprache_1);
			strcpy (wordlist[i].Wort_Sprache_2, table[result].Wort_Sprache_2);
		
			
		}
		
		for (i=0; i<AnzahlIDNummern;i++){
		printf(" %s, %s \n", wordlist[i].Wort_Sprache_1, wordlist[i].Wort_Sprache_2);}
		
	
	
	shuffle_list(i, wordlist);
	testList(i, wordlist);
	
	
	
		
		free(wordlist);
		free(listeIDNummern);
		free(listeIDNummern1);
		free(listeIDNummern2);
		free(listeIDNummern3);
		return 0;


}
//welches ist der kleinste Array
		int kleinsteZahl(int a, int b, int c){
		if(a<b){
				if(a<c){ return 1;}			
				else{  return 3;}
				}
			else { if (b<c){ return 2;}
					else {return 3;}
				}
		}
		
		
int mergeArrays (int sizeArray1, int sizeArray2, int sizeArray3, int64_t* array, int64_t* array1, int64_t* array2, int64_t* array3){
			int sizeArray = 0;	
			int sizeZwischenspeicher = 0;
			int64_t zwischenspeicher [sizeArray1];
			generic_initializer(zwischenspeicher, 0, sizeArray1);
			
			sizeZwischenspeicher = gemeinsameElemente (sizeZwischenspeicher, sizeArray1, sizeArray2, zwischenspeicher, array1, array2);
			sizeArray = gemeinsameElemente (sizeArray, sizeZwischenspeicher, sizeArray3, array, zwischenspeicher, array3);
			
			return sizeArray;
}	

int gemeinsameElemente (int sizeArray, int sizeArray1, int sizeArray2, int64_t* array, int64_t* array1, int64_t* array2){
			int i = 0;
			int j = 0;
			
			for (i=0; i<sizeArray1; i++){
				for (j=0; j<sizeArray2; j++){
					if (array1[i] == array2[j]){ array[i] = array1[i]; sizeArray ++;}
					}
			}
			return sizeArray;
		}


int zufall(int min, int max){
   return min + rand() / (RAND_MAX / (max - min + 1) + 1);//eine Zufallnummer wird mit dieser Funktion generiert
}

int shuffle_list(int num, ABFRAGE_ELEMENT* wordlist){
	int min=0;
	int max=num-1;
	
	int i;
	ABFRAGE_ELEMENT hilfsvariable;
	int z;
	
	//Initialisierung des Zufallgenerators mit der Uhrzeit
	srand((unsigned)time(NULL));
	
	
	for (i=0; i<num; i++){
		//Wert von wordlist[i] wird in hilfsvarible zwischengespeichert
		hilfsvariable=wordlist[i];
		//min=i+1;//untere Grenze des Zufallwertes wird festgelegt (bereits geshuffelte Elemente werden nicht mehr bearbeitet)
		z=zufall(min, max);//Zufallszahl wird generiert
		
		wordlist[i]=wordlist[z];//Element a[i] nimmt den Wert von a[z] an
		wordlist[z]=hilfsvariable;//Element a[z] erhält den ursprünglichen Wert von a[i]
	}		
		return 1;
}
int deleteListElement(int listlength, int i, ABFRAGE_ELEMENT* wordlist){
	int j;
	for (j=i; j<listlength-1; j++){
		wordlist[j] = wordlist[j+1];
	}
	return listlength = listlength - 1;
}

int testList(int num, ABFRAGE_ELEMENT* wordlist){
	int listlength = num;
	int i, j, result, counter; 
	int geloeschteElemente[num];
	char eingabe[word_length];
	char quit[]= "quit";
	
	do{	
		memset(eingabe, '\0', word_length);
		for(i=0;i<listlength; i++){
			geloeschteElemente[i] = 0;
		}
		for (i=0;i<listlength; i++){
			printf("Drücken Sie <ENTER> um weiterzumachen oder schreiben Sie 'quit' um die Abfrage zu verlassen\n");
			while( getchar() != '\n' );
			system("clear");
			printf("Geben Sie das entsprechende in Sprache 2 ein:\n");
			printf("%s\n", wordlist[i].Wort_Sprache_1);
			secureCharInput(eingabe, word_length);
			result = strcmp(eingabe, wordlist[i].Wort_Sprache_2);
			if (result != 0) {
				printf("Ihre Eingabe ist falsch. Die richtige Antwort lautet:\n");
				printf("%s\n", wordlist[i].Wort_Sprache_2);
			}
			//system("clear");
			if(result == 0){geloeschteElemente[i]=1;
				printf("Ihre Eingabe ist richtig!\n");
			} 
			result = strcmp(eingabe, quit);
				if(result == 0)return 1;
		}
		counter = listlength;
		for (i=0;i<listlength;i++){
			
			//i wird der neuen Position der Element angepasst, nachdem ihre Nachbarn gelöscht wurden
			j= i - (listlength-counter);
			if (geloeschteElemente[i] == 1) {counter = deleteListElement(counter, j, wordlist);}
		}
		//die Liste wird eingekürzt
		listlength = counter;
		shuffle_list(listlength, wordlist);
		
	}while (listlength > 0);
	
	return 1;
	
}
