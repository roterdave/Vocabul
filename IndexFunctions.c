#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"helpfunctions.h"
#include"Tablefunctions.h"
#include"IndexFunctions.h"


HEAD* createIndex(int* sizeIndex){
	//int sizeIndex = malloc(2*sizeof(int));//free am Ende des main.c
	//&sizeIndex[0]=10;
	//sizeIndex[1]=5;
	static int positionen[3];
	memset(positionen, 0 , 3*sizeof(int));
	
	//int* ptrKontrolle=malloc(sizeof(int));
	//*ptrKontrolle=1;

	
	size_t size= sizeof(HEAD);
	
	getSizeIndex(sizeIndex);
	
	HEAD * Index = malloc_Index(size, sizeIndex);
	initializeIndex(Index, sizeIndex[0]);
		
	openIndex(Index, sizeIndex);
	
	return Index;
}



void getSizeIndex(int*sizeIndex){
	
	
	FILE *f;
	f = fopen("Index.txt", "r");
	if (f == NULL)
	{
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
    fscanf(f, "%d, %d", &sizeIndex[0],&sizeIndex[1]);
    fclose(f);
	}


void openIndex(HEAD* Index, int* sizeIndex){
	int i, temp;
	char line[200];
	memset(line, '\0', 200);
	char* token;
	
	
	FILE *f;
	f = fopen("Index.txt", "r");
	if (f == NULL)
	{
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
    //fscanf(f, "%d %d", &sizeIndex[0],&sizeIndex[1]); //nicht mehr relevant, da sizeIndex jetzt vom Servictool
    
	
	fgets(line, 200, f);//erste Linie auslesen damit sie nicht in den Index gelangt
	
	for (i=0; i<sizeIndex[1]; i++){
		fgets(line, 200, f);
		token = strtok(line, ";");		
		
		token[strcspn(token, "\n")] = 0; //remove \n at the end of the input string
		strcpy(Index[i].Stichwort,token); 
		
		//reCreate_linkedList(Index, i, temp);
		token = strtok (NULL, " ");
		while(token != NULL){
			
			temp = atoi(token);
			if (temp!=0) reCreate_linkedList(Index, i, temp);
			token = strtok (NULL, " ");
		}
	} 
	
	
	
	fclose(f);
	
}


void saveIndex(SERVICETOOL* servicetool, HEAD* Index) {
	int i;
	
	FILE *f;
	f = fopen("Index.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	fprintf(f, " %"PRId64",  %"PRId64" \n", servicetool->sizeIndex[0], servicetool->sizeIndex[1]);
	
    for (i=0;i<servicetool->sizeIndex[1];i++){
		fprintf(f, "%s; ", Index[i].Stichwort);
		//fprintf(f, " %p ", Index[i].next);
		walktrough_linkedList_printFile(Index, i, f);
		fputs("\n", f);
	
		
	 }
	 
        fclose(f);
	
}

void* malloc_Index(size_t size, int* sizeIndex){
	void* temp= (void*) malloc(sizeIndex[0]*size);
	if (temp==NULL) {printf("Der Speicher konnte nicht angelegt werden\n");
	exit(1);}
	return temp;
	}
	
HEAD* realloc_Index(int* sizeIndex, HEAD* original, size_t size){
	int i,j;
		
	 original= realloc(original,(sizeIndex[0]+20)*size);
		if (original==NULL){
			free(original);
			printf("Fehler bei der Speicherreservierung!");
			exit(1);
		}
		//initialisieren der neuen Elemente
		for (i=sizeIndex[0]+1;i<sizeIndex[0]+20;i++){
			for (j=0; j<word_length; j++){
				original[i].Stichwort[j]='\0';
				}
		}
		for(i=sizeIndex[0]+1;i<sizeIndex[0]+20;i++){
			original[i].next=NULL;
			}
		sizeIndex[0]=sizeIndex[0]+20;		
		return original;
}	
void initializeIndex(HEAD* Indexcopy, int n){
	int i;
	int j;
	for (i=0;i<n;i++){
		for (j=0; j<word_length; j++){
			Indexcopy[i].Stichwort[j]='\0';
			}
		}
	for(i=0;i<n;i++){
		Indexcopy[i].next=NULL;
		}
}

void create_linkedList(HEAD* head, int position, int IDNummer){
	TAIL * q, *p, *h;
	q= malloc(sizeof(TAIL));
	if (head[position].next==NULL){
	head[position].next=q;}
	else {	p=head[position].next;
			do{ h=p->next;
				if(h==NULL) break; //if else statement da der do Loop sonst einmal zuviel durchlaufen wird bzw p -> ins Nirvana zeigt
				else p=h;}
			while (h!=NULL);
			p->next=q;}
	
	//printf("Geben Sie eine IDNummer ein\n");
	//q->IDNummer=secureIntInput();
	q->IDNummer= IDNummer;
	q->next=NULL;
	
	}
	
void reCreate_linkedList(HEAD* head, int position, int IDNummer){
	TAIL * q, *p, *h;
	q=(TAIL*) malloc(sizeof(TAIL));
	if (head[position].next==NULL){
	head[position].next=q;}
	else {	p=head[position].next;
			do{ h=p->next;
				if(h==NULL) break; //if else statement da der do Loop sonst einmal zuviel durchlaufen wird bzw p -> ins Nirvana zeigt
				else p=h;}
			while (h!=NULL);
			p->next=q;}
	
	
	q->IDNummer=IDNummer;
	
	q->next=NULL;
	
	}
	

	
void walktrough_linkedList(HEAD* element, int position){
		TAIL* newElement;
		int control = 0;
		if (element[position].next == NULL) {printf("Keine Nummern vorhanden\n");return;}
		else{newElement=element[position].next;}
		printf(" Stichwort %s: IDNummer(n): ", element[position].Stichwort); 
	do{
		if (newElement->next!=NULL) {
			printf(" %" PRId64" ", newElement->IDNummer);
			newElement=newElement->next;
			 } 
		else {printf(" %" PRId64" \n", newElement->IDNummer); control = 1;}
		}
	
	while(control==0);
	
		
}

void walktrough_linkedList_printFile(HEAD* element, int position, FILE* f ){
		TAIL* newElement;
		int control = 0;
		if (element[position].next == NULL) {return;}
		else{newElement=element[position].next;}

		
	do{
		
		
		if (newElement->next!=NULL) {
			fprintf(f, " %" PRId64" ", newElement->IDNummer);
			newElement=newElement->next;	
			}
		else {fprintf(f, " %" PRId64" ", newElement->IDNummer);control = 1;}
			 
		}
	
	while(control==0);
	
}

int walktrough_linkedList_search(HEAD* element, int position, int64_t *listeIDNummern, int64_t** listeIDNummerndptr, int AnzahlIDNummern){
		TAIL* newElement;
		int control = 0;
		int i = 0;
		if (element[position].next == NULL) {printf("Keine Nummern vorhanden\n");return i;}//return i macht keinen Sinn à contrôler
		else{newElement=element[position].next;}
		
	do{
		if (newElement->next!=NULL) {
			if (i>AnzahlIDNummern-2){listeIDNummern = (int64_t*) realloc(listeIDNummern, (AnzahlIDNummern + 10) * sizeof(int64_t));
				
				for (int j = AnzahlIDNummern+1;j<AnzahlIDNummern +10; j++){
					listeIDNummern[j] = 0;
				}
				
				AnzahlIDNummern = AnzahlIDNummern + 10;}
			listeIDNummern[i] = newElement->IDNummer;
			newElement=newElement->next;
			
			i++;
			 } 
		else {listeIDNummern[i] = newElement->IDNummer; control = 1; i= i+1;}
		
		}
	
	while(control==0);
	*listeIDNummerndptr = listeIDNummern; 
	return i;
		
}
int walktrough_linkedList_searchDelete(HEAD* element, int position, int64_t IDNummer){
		TAIL* firstElement; 
		TAIL* secondElement; 
		TAIL* lastElement;
		int control = 0;
		int i = 0;
		if (element[position].next == NULL) {printf("Keine Nummern vorhanden\n");return i;}//return i macht keinen Sinn à contrôler
		else{firstElement=element[position].next;
			//ist die IDNummer im ersten Element der linkedList kabeln wir den Zeiger auf das zweite und befreien
			// das erste Element (da die Liste geordnet ist kommt keine gleiche IDNummer mehr
			if(firstElement->IDNummer == IDNummer){ 
				element[position].next = firstElement->next; 
				
				if(firstElement->next != NULL){i=1;}; //return ist nicht null, indexElement wird nicht gelöscht
				free(firstElement);
			}
			else{
				do{
					if (firstElement->next!=NULL) {
						secondElement = firstElement->next;			//wir gehen zum nächsten Element
						if(secondElement->IDNummer==IDNummer){
											firstElement->next = secondElement->next;	//wir kabeln den Pointer um
											free(secondElement);i= i+1;control =1;  //löschen des betreffenden Elementes
											}
					lastElement = firstElement; 
					firstElement = firstElement->next;
			
					i++;
					} 
					else {free(firstElement); if (lastElement){lastElement->next = NULL;} i= i+1; control = 1; }
		
				}
				while(control==0);
			}
		}
	return i;
		
}
void freeIndex(HEAD* Index, SERVICETOOL* servicetool){
		int i;
		TAIL* newElement = NULL; 
		TAIL* oldElement = NULL;
//Schleife welche den Index durchläuft bis zum letzten vorhandenen Element und alle Zeiger befreit		
	for (i=0; i<servicetool->sizeIndex[0];i++){
		
		if (Index[i].next != NULL) {newElement=Index[i].next;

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
	free(Index);
	
}

void printIndex(HEAD* Index, SERVICETOOL* servicetool){
	int i;
	int size[2];
	int sizeIndex[2];
	takeSizefromServicetool(servicetool, size, sizeIndex);
	for (i=0;i<sizeIndex[1];i++){
		printf("[%d]", i);
		printf("%s ", Index[i].Stichwort);
		walktrough_linkedList(Index, i);
		
	}
}




