#ifndef HELPFUNCTIONS_H
#define HELPFUNCTIONS_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define word_length 30

typedef struct node {
	
	char Stichwort[30];
	
	struct tail * next;
	
}HEAD;

typedef struct {
	int		ID_Nummer;
	char	Sprache[word_length];
	char	Schrift[word_length];
} SPRACHEN;


/* Function to read securely Integers from the concole (instead of scanf)
 * It requests no input other than the console and it gives back an integer*/
int secureIntInput(void);

/* Function to read securely Strings from the console (instead of scanf or gets)
 * It requests a pointer to a string and the maximal size of this string in size_t*/
char *secureCharInput(char*str, size_t wortlaenge);
char *secure_Char_Input(char*c);

/* Function to search for a string in an array of strings
 * It requests a pointer to an array of strings, a pointer to a string that shall be searched
 * an integer that stores the number of elements of the array and a pointer to a control variable
 * It gives back the position of the searched string within the array if found
 * The array has to be an array of structs and the searched string has to be called "Stichwort" like
 * struct{ ... char Stichwort [word_length] ...}*/
int searchString(HEAD* arraycopy, char* objective, int* positionen,int n, int* ptr);

int insertElement(HEAD*arraycopy, int n, int*ptr, int IDNummer, char* word);
/*a generic malloc function to malloc any array of structs. It takes the size of the struct sizeData
 * and the desired size of the array num and allocates the respective space in memory*/

void* generic_malloc( size_t sizeData, int num);

/*a generic realloc function to realloc any array of structs. It takes the size of the struct sizeData
 * the size of the array num and the pointer to the existing array of structs data to reallocate the memory*/

void* generic_realloc(void* data, size_t sizeData, int num);

/* a generic initializer function to initialize any array of structs.*/

int generic_initializer(void* tab, size_t sizeData, int num);

int createFile(void);

void openLanguageList( int num , SPRACHEN* tab);
void saveLanguageList(int num, SPRACHEN* tab);
void saveNum(int num);
int getNum(int num);

#endif
