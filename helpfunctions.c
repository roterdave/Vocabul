#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "helpfunctions.h"
#include "IndexFunctions.h"



int secureIntInput(void){ 
	char *p, s[100];
    long n;

    while (fgets(s, sizeof(s), stdin)) {
        n = strtol(s, &p, 10);
        if (p == s || *p != '\n') {
            printf("Please enter an integer: ");
        } else break;
    }
    printf("You entered: %ld\n", n);
    return n;
}	
char *secureCharInput(char*str, size_t wortlaenge){
	char buff[300];
	//char c;//hack char um den \n im stream zu fressen
	size_t laenge = wortlaenge;
	unsigned i = 0;
	memset( buff, '\0', sizeof( buff ));
	//setvbuf(stdin, buff, _IOFBF, 300);
	//fflush(stdin);	
	//scanf("%c", &c);//vor fgets das \n aus dem stream entfernen setvbuf führt zu memory corruption
	//if (c != '\n') {buff[0] = c;};
	
	fgets(buff, 299, stdin);
	
	//while ((getchar()) != '\n');
	
	do { 	if (buff[i] != '\n'){ i++;}
			else {break;}
		}while(buff[i] != '\n');
	
	
	if (i>laenge-1){
		printf(" Ihre Eingabe ist zu lange. Sie dürfen nicht mehr als %zu Buchstaben verwenden\n", laenge);
		secureCharInput(str, wortlaenge);
		}
	
	memcpy(str, buff, laenge);
	str[strcspn(str, "\n")] = 0; //remove \n at the end of the input string
	 
	return str;
}

char *secure_Char_Input(char*c){
	char* buffer = malloc(sizeof(char)*3);
	char d;
	fgets(buffer, 2, stdin);
	
	while ((getchar()) != '\n');
	
		d = buffer[0];
		if(isalpha(d)) {*c=d;}
		else {printf("Please enter a letter");
			secure_Char_Input(c);}
		free(buffer);
	return c;			
	}
  











int searchString(HEAD* arraycopy, char* objective, int* positionen, int n, int* ptr){
	int position=0;
	int previousPosition=0;
	int upperLimit=n-1;
	int lowerLimit=0;
	int result=0;
	*ptr=1;
	int i=0;
	do{	i++;
		previousPosition=position;
		
		
		
		position=lowerLimit + ((upperLimit-lowerLimit)/2);
			
		
		if ((n-1)-previousPosition==1 && lowerLimit==position){position=position+1;}//damit die Iteration auf das letzte Element springt(int 1/2 = 0
		
		result=strcmp(arraycopy[position].Stichwort, objective);
		
		if (result==0) break;//Wort ist bereits vorhanden
		
		if (position==previousPosition){*ptr=0; break;}//Position des neuen Wortes wurde gefunden
		printf("upperLimit %d \nlowerLimit %d \nposition %d \n", upperLimit, lowerLimit, position);	
		
		if (result>0 && position==upperLimit){*ptr=0; break;}//um das vorletzte (n-2) Element zu ermitteln
		
		if (result>0) {upperLimit=position;} //Wort in der oberen Hälfte des Arrays suchen
																						
		if (result<0) {lowerLimit=position;} //Wort in der unteren Hälfte des Arrays suchen
																			
		
	}
		while(result!=0);
		
		positionen[0]=lowerLimit;
		positionen[1]=position;
		positionen[2]=upperLimit;
		
	printf("Durchläufe: %d \n", i);
	return position;
}
int insertElement(HEAD*arraycopy, int n, int*ptr, int IDNummer, char* word){
	//char element[30];
	int kontrolle=0;
	int i;
	int letztesElement=n-1;
	int position[3];
	int laenge = n;
	TAIL * zwischenablage; 
	//size_t structurSize=sizeof(HEAD);
	//printf("Geben Sie einen Namen ein:");
	//secureCharInput(element, 30);
	int result=searchString(arraycopy, word, position, n , ptr);
	kontrolle=*ptr;
	if(kontrolle==1){printf("Ihre Eingabe ist bereits an Position [%d] vorhanden\n", result);
					create_linkedList(arraycopy, result, IDNummer); return laenge;}
					
	if(kontrolle==0){	 	
							if(position[0]== (n-1)){strcpy(arraycopy[n].Stichwort, word);
								 create_linkedList(arraycopy, result+1, IDNummer); laenge= n + 1;return laenge;} //falls neues Wort ans Ende des Arrays soll
							if(n == 0){strcpy(arraycopy[position[n]].Stichwort, word);
								create_linkedList(arraycopy, result, IDNummer);
								laenge = n + 1; return laenge;} //falls Liste noch leer ist
								
							else {for(i=letztesElement;i>=position[2];i--){//Platz machen für das neue Element
								
							
										arraycopy[i+1] = arraycopy[i]; //Stichwort verschieben
										zwischenablage = arraycopy[i].next; // Pointer verschieben
										arraycopy[i+1].next = zwischenablage;
										arraycopy[i].next = NULL;
									};
							//	if(position[1]==0) arraycopy[1]=arraycopy[0];//falls das neue Element an den Anfang des Arrays soll
				
				
								strcpy(arraycopy[position[2]].Stichwort, word);
							}
				
							create_linkedList(arraycopy, position[2], IDNummer);
				
					}
		for(i=0;i<(n+1);i++){
					//printf("[%d] %s \n", i, arraycopy[i].Stichwort);
					walktrough_linkedList(arraycopy, i);
				} 
		laenge = n + 1;
		return laenge;			
}
void* generic_malloc( size_t sizeData, int num){
	
	void* data = malloc (sizeData*num);
	if (data==NULL) {printf("Der Speicher konnte nicht angelegt werden\n");
	exit(1);}
	
	return data;
}

void* generic_realloc(void* data, size_t sizeData, int num){
	
	data = realloc( data, sizeData * num);
	if (data==NULL) {printf("Der Speicher konnte nicht angelegt werden\n");
	exit(1);}
	
	return data;
}


int generic_initializer(void* tab, size_t sizeData, int num){
	memset(tab, 0, num*sizeData);
	
	return 1;
}
int createFile(void) {
	int size=10;
	
	FILE *f;
	f = fopen("LanguageList.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	fwrite(&size,sizeof(int),1,f);
    
	 
        fclose(f);
	return (0);
}

void openLanguageList( int num , SPRACHEN* tab){
	
	int i;
	
	FILE *f;
	f = fopen("LanguageList.txt", "r");
	if (f== NULL)
	{
		fprintf(stderr, "\n Error opening file\n");
		createFile();
		openLanguageList(num, tab);
	}
		
		for(i=0;i<num;i++)
		//fread(&tab[i], sizeof(SPRACHEN),1,f);
		fscanf(f,"%s",tab[i].Sprache);
		
		fclose(f);		
	}
void saveLanguageList(int num, SPRACHEN* tab) {
	int i;
	
	FILE *f;
	f = fopen("LanguageList.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	
    for (i=0;i<num;i++){
		//fwrite (&tab[i], sizeof(SPRACHEN), 1, f);
		fprintf(f, "%s \n", tab[i].Sprache);
	 }
	 
        fclose(f);
	
}

void saveNum(int num) {
	
	
	FILE *f;
	f = fopen("Num.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
	}
		fprintf(f, "%d", num);
		//fwrite(&num,sizeof(int),1,f);
		
     fclose(f);
	 }
	 
int getNum(int num){
		
		FILE *f;
	f = fopen("Num.txt", "r");
	if (f== NULL){
		fprintf(stderr, "\n Error opening file\n");
		num = 1;
		saveNum(num);
		exit (1);}
		fscanf(f, "%d ", &num);
		//fread(&num, sizeof(int),1,f);
		
		fclose(f);
		
		return num;
	} 
