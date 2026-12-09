# Makefile for P4


# Flags -MMD and -MP make sure that if token.h is changed the compiler knows to recompile the dependent files
CC 		= g++
CFLAGS 	= -g -Wall -std=c++11 -MMD -MP
OBJS 	= main.o scanner.o testTree.o
TARGET 	= P4


$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)


main.o:	main.cpp
	$(CC) $(CFLAGS) -c main.cpp


scanner.o: scanner.cpp
	$(CC) $(CFLAGS) -c scanner.cpp


testTree.o: testTree.cpp
	$(CC) $(CFLAGS) -c testTree.cpp


# Used to delete the object, dependency, and temporary files
clean:
	/bin/rm -f *.o *.d $(TARGET) inputFile