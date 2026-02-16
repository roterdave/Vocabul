#ifndef IDNUMMER_H
#define IDNUMMER_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>
#include<inttypes.h>
#include<time.h>
#include "helpfunctions.h"
#include "IndexFunctions.h"


typedef struct {
	int64_t		ID_Nummer;
	int64_t sizeWordtable[2];
	int64_t sizeIndex[2];
	int64_t sizeLehrmittel;
	
} SERVICETOOL;

typedef struct {
	int64_t ID_Nummer;
	int Table_Number;
	
	}IDNUMMERTABLE;
	
typedef struct {
	int Table_Number;
	void* tablepointer;
	} TABLEPOINTERLIST;
	           



int incrementID_Nummer(SERVICETOOL* servicetool);

int decrementID_Nummer(SERVICETOOL*servicetool);

int64_t askID_Nummer(SERVICETOOL* servicetool);

SERVICETOOL* getServicetool(SERVICETOOL* servicetool);

int saveServicetool(SERVICETOOL* servicetool);

int openServicetool(SERVICETOOL* servicetool);

int takeSizefromServicetool(SERVICETOOL* servicetool, int* size, int* sizeIndex);

int saveSizeinServicetool(SERVICETOOL* servicetool, int* size, int* sizeIndex);


#endif
