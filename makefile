CC = gcc
OBJECTS = main.o helpfunctions.o  Tablefunctions.o IndexFunctions.o idnummer.o eingabe.o abfrage.o
CFLAGS = -g -Wall -Wextra -std=c11 

all: Vocabul

Vocabul: $(OBJECTS)
	
	$(CC) $(OBJECTS)
	
main.o: main.c
	$(CC) $(CFLAGS) -c main.c 

helpfunctions.o: helpfunctions.c
	$(CC) $(CFLAGS) -c helpfunctions.c 
	
Tablefunctions.o: Tablefunctions.c
	$(CC) $(CFLAGS) -c Tablefunctions.c

IndexFunctions.o: IndexFunctions.c
	$(CC) $(CFLAGS) -c IndexFunctions.c
	
idnummer.o: idnummer.c
	$(CC) $(CFLAGS) -c idnummer.c


eingabe.o: eingabe.c
	$(CC) $(CFLAGS) -c eingabe.c
	
abfrage.o: eingabe.c
	$(CC) $(CFLAGS) -c abfrage.c
 
clean: 
	rm *.o a.out
