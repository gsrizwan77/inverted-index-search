#include "inverted.h"

// ---------------------------
// Function: validateFiles
// Description: Validates multiple files passed via command-line arguments.
// It checks each file for extension, duplicates, existence, and emptiness.
// Stores valid filenames into validFiles array and returns count.
// ---------------------------
int validateFiles(int argc, char *argv[], char validFiles[][100]) 
{
    int validCount = 0;  // Counter for valid files

    // Start from argv[1] because argv[0] is the program name
    for (int i = 1; i < argc; i++) 
    {
        // Validate each file individually
        if (validateSingleFile(argv[i], validFiles, validCount)) 
        {
            strcpy(validFiles[validCount], argv[i]);  // Store valid file name
            validCount++;  // Increment valid file counter
        }
    }
    return validCount;  // Return total number of valid files
}

// ---------------------------
// Function: validateSingleFile
// Description: Performs checks for a single file:
//  1. Must have ".txt" extension
//  2. Should not be duplicate
//  3. Must exist and be accessible
//  4. Must not be empty
// Returns 1 if valid, otherwise 0.
// ---------------------------
int validateSingleFile(const char *filename, char validFiles[][100], int validCount) 
{
    // 1️⃣ Check for .txt extension
    char *dot = strrchr(filename, '.');  // Find last '.' in filename
    if (!dot || strcmp(dot, ".txt") != 0) 
    {
        printf("Skipping '%s': Invalid extension (must be .txt)\n", filename);
        return 0;
    }

    // 2️⃣ Check for duplicate filenames
    for (int j = 0; j < validCount; j++) 
    {
        if (strcmp(validFiles[j], filename) == 0) 
        {
            printf("Skipping '%s': Duplicate file\n", filename);
            return 0;
        }
    }

    // 3️⃣ Check if file exists and is accessible
    FILE *fp = fopen(filename, "r");
    if (!fp) 
    {
        printf("Skipping '%s': File not found\n", filename);
        return 0;
    }

    // 4️⃣ Check if file is empty
    fseek(fp, 0, SEEK_END);   // Move to end of file
    if (ftell(fp) == 0)       // If position is 0, file is empty
    {
        printf("Skipping '%s': File is empty\n", filename);
        fclose(fp);
        return 0;
    }

    rewind(fp);   // Reset file pointer
    fclose(fp);   // Close the file after checking

    return 1;  // ✅ All checks passed — file is valid
}
