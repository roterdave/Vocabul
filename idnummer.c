#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#include<inttypes.h>
#include "helpfunctions.h"
#include "IndexFunctions.h"
#include "idnummer.h"





/*int main (){
	SERVICETOOL* servicetool;
	
	size_t size = sizeof(SERVICETOOL);
	servicetool = generic_malloc( size, 1);
	  
	generic_initializer(servicetool, size, 1);
	
	servicetool->ID_Nummer=10;
	askID_Nummer(servicetool);
	printf("%" PRId64 "\n", servicetool->ID_Nummer);
	incrementID_Nummer(servicetool);
	printf("%" PRId64 "\n", servicetool->ID_Nummer);
	
	free(servicetool);
	
	
return 0;
}*/

int saveServicetool(SERVICETOOL* servicetool){
	FILE *f;
	f = fopen("Servicetool.txt", "w");
	if (f == NULL)
    {
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }
	
	
    
		fprintf(f, " %" PRId64 " \n", servicetool->ID_Nummer);
		fprintf(f, " %" PRId64 " %" PRId64 "\n", servicetool->sizeWordtable[0], servicetool->sizeWordtable[1]);
		fprintf(f, " %" PRId64 " %" PRId64 "\n", servicetool->sizeIndex[0], servicetool->sizeIndex[1]);
		fprintf(f, " %" PRId64 " \n", servicetool->sizeLehrmittel);
		
	
		
	
	 
        fclose(f);
        return 0;
	};

int openServicetool(SERVICETOOL* servicetool){
	
	char line[200];
	memset(line, '\0', 200);
	char* token;
	
	
	FILE *f;
	f = fopen("Servicetool.txt", "r");
	if (f == NULL)
	{
        fprintf(stderr, "\nError opening file\n");
        exit (1);
    }  
	
		
		fgets(line, 200, f);
		token = strtok(line, " ");
		token[strcspn(token, "\n")] = 0; //remove \n at the end of the input string
		servicetool->ID_Nummer = atoi(token);
		
		fgets(line, 200, f);
		token = strtok(line, " ");
		token[strcspn(token, "\n")] = 0;
		servicetool->sizeWordtable[0] = atoi(token);
		token = strtok (NULL, " ");
		servicetool->sizeWordtable[1] = atoi(token);
		
		fgets(line, 200, f);
		token = strtok(line, " ");
		token[strcspn(token, "\n")] = 0;
		servicetool->sizeIndex[0] = atoi(token);
		token = strtok (NULL, " ");
		servicetool->sizeIndex[1] = atoi(token);
		
		fgets(line, 200, f);
		token = strtok(line, " ");
		token[strcspn(token, "\n")] = 0;
		servicetool->sizeLehrmittel = atoi(token);
		
			
	
	
	fclose(f);
	return 0;
	};

SERVICETOOL* getServicetool(SERVICETOOL* servicetool){
		
	size_t size = sizeof(SERVICETOOL);
	servicetool = generic_malloc(size, 1);
	generic_initializer(servicetool, size, 1);
	openServicetool(servicetool);
	
	return servicetool;
	};


int incrementID_Nummer(SERVICETOOL* servicetool){
	servicetool->ID_Nummer++;
	return 0; 
	};
	
int decrementID_Nummer(SERVICETOOL*servicetool){
	servicetool -> ID_Nummer--;
	return 0;
	}
	
int64_t askID_Nummer(SERVICETOOL* servicetool){
	return servicetool->ID_Nummer;
};

int takeSizefromServicetool(SERVICETOOL* servicetool, int* size, int* sizeIndex){
		
	size[0] = servicetool->sizeWordtable[0];
	size[1] = servicetool->sizeWordtable[1];
	
	sizeIndex[0] = servicetool ->sizeIndex[0];
	sizeIndex[1] = servicetool ->sizeIndex[1];
	return 0;
}
 int saveSizeinServicetool(SERVICETOOL* servicetool, int* size, int* sizeIndex){
	servicetool->sizeWordtable[0] = size[0];
	servicetool->sizeWordtable[1] = size[1];
	servicetool->sizeIndex[0] = sizeIndex[0];
	servicetool->sizeIndex[1] = sizeIndex[1];
	return 0;
 }


