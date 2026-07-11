#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 1000
#define WORD_SIZE 50

// Data Structures
typedef struct FileNode 
{
    char *filename;
    int count;
    struct FileNode *next;
} FileNode;

typedef struct WordNode 
{
    char *word;
    FileNode *fileList;
    struct WordNode *next;
} WordNode;

extern WordNode *hashTable[TABLE_SIZE];

// Core Functions
unsigned int hashFunction(const char *word);
void insertWord(const char *word, const char *filename);
void processFile(const char *filename);
void searchWord(const char *word);
void displayIndex();
void saveDatabase(const char *outputFile);

// Validation Functions (moved to validation.c)
int validateFiles(int argc, char *argv[], char validFiles[][100]);
int validateSingleFile(const char *filename, char validFiles[][100], int validCount);

#endif
