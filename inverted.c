#include "inverted.h"

// Hash table to store the linked list of words
WordNode *hashTable[TABLE_SIZE] = {NULL};

// ---------------------------
// Function: hashFunction
// Description: Generates a hash index for a given word using a simple hash algorithm.
// ---------------------------
unsigned int hashFunction(const char *word) 
{
    unsigned int hash = 0;
    while (*word) 
    {
        hash = (hash * 27) + *word++;  // Multiply current hash and add ASCII of character
    }
    return hash % TABLE_SIZE;  // Return index within table size range
}

// ---------------------------
// Function: insertWord
// Description: Inserts a word and its associated filename into the hash table.
// If the word already exists, increments the count in the corresponding file node.
// ---------------------------
void insertWord(const char *word, const char *filename) 
{
    unsigned int index = hashFunction(word);   // Get hash index
    WordNode *current = hashTable[index];      // Get head of the linked list at that index

    // Check if the word already exists in the list
    while (current) 
    {
        if (strcmp(current->word, word) == 0)  // If word matches
        {
            FileNode *f = current->fileList;
            // Check if the filename already exists in file list
            while (f) {
                if (strcmp(f->filename, filename) == 0) 
                {
                    f->count++;   // Increment occurrence count
                    return;
                }
                f = f->next;
            }
            // If file not found, create a new FileNode
            FileNode *newFile = malloc(sizeof(FileNode));
            newFile->filename = strdup(filename);
            newFile->count = 1;
            newFile->next = current->fileList;
            current->fileList = newFile;
            return;
        }
        current = current->next;
    }

    // If word not found, create new WordNode and add to hash table
    WordNode *newWord = malloc(sizeof(WordNode));
    newWord->word = strdup(word);
    newWord->fileList = NULL;
    newWord->next = hashTable[index];
    hashTable[index] = newWord;

    // Create first FileNode for this new word
    FileNode *newFile = malloc(sizeof(FileNode));
    newFile->filename = strdup(filename);
    newFile->count = 1;
    newFile->next = NULL;
    newWord->fileList = newFile;
}

// ---------------------------
// Function: processFile
// Description: Opens a file, reads all words, and inserts them into the hash table.
// ---------------------------
void processFile(const char *filename) 
{
    FILE *fp = fopen(filename, "r");   // Open file for reading
    if (!fp) return;                   // Exit if file can't be opened

    char word[WORD_SIZE];
    while (fscanf(fp, "%49s", word) == 1)    // Read each word from file
    {
        for (int i = 0; word[i]; i++) 
        {
            word[i] = (unsigned char)word[i];  // Normalize characters (optional)
            // The following lines can be used to remove punctuation if desired
            // if (ispunct((unsigned char)word[i])) {
            //     word[i] = '\0';
            //     break;
            // }
        }

        if (strlen(word) > 0)   // Insert non-empty words only
        {
            insertWord(word, filename);
        }
    }
    fclose(fp);  // Close the file after processing
}

// ---------------------------
// Function: searchWord
// Description: Searches for a given word in the hash table and displays all files where it appears.
// ---------------------------
void searchWord(const char *word) 
{
    unsigned int index = hashFunction(word);  // Get hash index for the word
    WordNode *current = hashTable[index];     // Get list head at that index

    // Traverse list to find the word
    while (current) 
    {
        if (strcmp(current->word, word) == 0)  // If match found
        {
            printf("Word '%s' found in:\n", word);
            FileNode *f = current->fileList;
            // Print all files and occurrence counts
            while (f) 
            {
                printf("  %s (%d times)\n", f->filename, f->count);
                f = f->next;
            }
            return;
        }
        current = current->next;
    }

    // If word not found
    printf("Word '%s' not found in database.\n", word);
}
