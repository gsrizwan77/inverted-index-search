#include "inverted.h"

// Display all words in the database
void displayIndex() {
    int empty = 1;

    printf("\n%-8s %-20s %-15s %-20s %-10s\n", "Index", "Word", "File Count", "File Name", "Word Count");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        WordNode *current = hashTable[i];
        while (current) {
            empty = 0;

            // ✅ Calculate index based on first alphabet
            char first = current->word[0];
            int indexVal = 0;
            if (first >= 'a' && first <= 'z')  
                indexVal = first - 'a';
            else if(first >= 'A' && first <= 'a')
                indexVal = first - 'A';
            else //if(!(first >= 'a' && first <= 'z') )
                indexVal = 26; // for[] non-alphabetic words like "@$" or "./ok"
        
            // Count how many files contain this word
            int fileCount = 0;
            FileNode *temp = current->fileList;
            while (temp) {
                fileCount++;
                temp = temp->next;
            }

            // Print one line per file
            FileNode *f = current->fileList;
            while (f) 
            {
                printf("%-8d %-20s %-15d %-20s %-10d\n",
                       indexVal, current->word, fileCount, f->filename, f->count);
                f = f->next;
            }

            current = current->next;
        }
    }

    if (empty)
        printf("⚠ Database is empty. Please create or update it first.\n");
}

// Save database to a file
void saveDatabase(const char *outputFile) 
{
    // Validate extension
    const char *dot = strrchr(outputFile, '.');
    if (!dot || strcmp(dot, ".txt") != 0) 
    {
        printf("INFO : %s => This file is not a .txt file\n", outputFile);
        return;
    }

    FILE *fp = fopen(outputFile, "w");
    if (!fp) 
    {
        printf("Error: Cannot save database to %s\n", outputFile);
        return;
    }
    
    for (int i = 0; i < TABLE_SIZE; i++) 
    {
        WordNode *current = hashTable[i];
        while (current) 
        {
             char first = current->word[0];
            int indexVal = 0;
            if (first >= 'a' && first <= 'z')  
                indexVal = first - 'a';
            else if(first >= 'A' && first <= 'a')
                indexVal = first - 'A';
            else //if(!(first >= 'a' && first <= 'z') )
                indexVal = 26; // for[] non-alphabetic words like "@$" or "./ok"
        
            fprintf(fp, "# %d ; %s ; ", indexVal,current->word);
            FileNode *f = current->fileList;
            
            int fileCount = 0;
            FileNode *temp = current->fileList;
            while (temp) 
            {
                fileCount++;
                temp = temp->next;
            }
            fprintf(fp, "%d ;",fileCount);
            while (f) 
            {
                fprintf(fp, "%s ;  %d ;",f->filename, f->count);
                f = f->next;
            }
            fprintf(fp, "\n");
            current = current->next;
        }
    }
    fclose(fp);
    printf("Database successfully saved to %s\n", outputFile);
}