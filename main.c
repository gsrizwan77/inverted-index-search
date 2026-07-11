//Name : G.S.Mohammad Rizwan Raza
//Date : 10-10-2025
//Project : Inverted Search
#include <stdio.h>
#include "inverted.h"   // Header file containing function declarations for inverted search operations

int main(int argc, char *argv[]) 
{
    // Check if at least one input file is provided via command line
    if (argc < 2) 
    {
        printf("Usage: %s file1.txt file2.txt ...\n", argv[0]);
        return 1;   // Exit if no files provided
    }

    char validFiles[50][100];  // Array to store names of valid files
    int fileCount = validateFiles(argc, argv, validFiles);  // Validate and count valid files

    // If no valid files are found, exit the program
    if (fileCount == 0) 
    {
        printf("⚠ No valid files provided. Exiting.\n");
        return 1;
    }

    int choice;              // For menu option selection
    char word[WORD_SIZE];    // For storing the search word
    char saveFile[100];      // For storing database filename to save
    int dbCreated = 0;       // Flag to check if database is created
    int flag = 1;            // Used to prevent recreating the database

    // Infinite loop to display menu until user exits
    while (1) 
    {
        printf("\n---- MENU ----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        
        // Validate user input for menu choice
        if (scanf("%d", &choice) != 1) 
        {
            printf("Invalid input. Exiting.\n");
            break;
        }

        // Perform actions based on user choice
        switch (choice) 
        {
            case 1:
                // Create database only once
                if(flag == 1)
                {
                    for (int i = 0; i < fileCount; i++) 
                    {
                        processFile(validFiles[i]);  // Process each valid file
                        flag = 0;
                    }
                    dbCreated = 1;   // Mark database as created
                    printf("Database created successfully.\n");
                }
                else
                {
                    printf("ERROR: Database already created, cannot be created again.\n");
                }
                break;

            case 2:
                // Display database contents if created
                if (!dbCreated) 
                    printf("Please create the database first!\n");
                else 
                    displayIndex();
                break;

            case 3:
                // Search for a specific word in the database
                if (!dbCreated) 
                    printf("Please create the database first!\n");
                else 
                {
                    printf("Enter word to search: ");
                    scanf("%s", word);
                    searchWord(word);
                }
                break;

            case 4: 
            {
                // Update database by adding new files
                int n;
                printf("Enter number of new files to add: ");
                scanf("%d", &n);

                for (int i = 0; i < n; i++) 
                {
                    char newFile[100];
                    printf("Enter filename %d: ", i + 1);
                    scanf("%s", newFile);

                    // Validate and add new file to database
                    if (validateSingleFile(newFile, validFiles, fileCount)) 
                    {
                        strcpy(validFiles[fileCount], newFile);
                        fileCount++;
                        processFile(newFile);
                        dbCreated = 1;
                        printf("File '%s' added to database.\n", newFile);
                    }
                }
                break;
            }

            case 5:
                // Save database to a file
                if (!dbCreated) 
                    printf("Please create the database first!\n");
                else 
                {
                    printf("Enter filename to save database: ");
                    scanf("%s", saveFile);
                    saveDatabase(saveFile);
                }
                break;

            case 6:
                // Exit the program
                return 0;

            default:
                // Handle invalid menu choice
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
