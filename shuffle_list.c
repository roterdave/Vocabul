#include <stdio.h>
#include <stdlib.h>
#include "time.h"

int zufall(int min, int max){
   return min + rand() / (RAND_MAX / (max - min + 1) + 1);//eine Zufallnummer wird mit dieser Funktion generiert
}

int main (void){
	int min=1;
	int max=9;
	int a[10]={1,2,3,4,5,6,7,8,9,10};//Array der geshuffelt wird
	int i;
	int hilfsvariable;
	int z;
	srand((unsigned)time(NULL));//Initialisierung des Zufallgenerators mit der Uhrzeit
	
	printf("ursprüngliche Liste:\n");
	for (i=0;i<10;i++)
		printf("[%d] %d \n",i,a[i]);
	
	for (i=0; i<9; i++){
		hilfsvariable=a[i];//Wert von a[i] wird in hilfsvarible zwischengespeichert
		min=i+1;//untere Grenze des Zufallwertes wird festgelegt (bereits geshuffelte Elemente werden nicht mehr bearbeitet)
		z=zufall(min, max);//Zufallszahl wird generiert
		printf("[%d] z:%d; a[z]:%d ",i ,z, a[z]);//Kontrollausdruck fürs Fehlersuchen
		a[i]=a[z];//Element a[i] nimmt den Wert von a[z] an
		a[z]=hilfsvariable;//Element a[z] erhält den ursprünglichen Wert von a[i]
	}	
	
	printf("\nneue Liste:\n");
	for (i=0; i<10; i++)
		printf("[%d] %d\n", i, a[i]);
		
return 0;
}
