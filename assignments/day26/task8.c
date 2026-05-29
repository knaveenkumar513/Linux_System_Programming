#include <stdio.h>

int main()
{
    FILE *fp;
    char data[100];

    // Open file in read/write mode
    // If file does not exist, create it
    fp = fopen("data.txt", "w+");

    if(fp == NULL)
    {
        printf("File cannot be opened\n");
        return 1;
    }

    // Write into file
    fprintf(fp, "Hello, File Handling in C!");

    // Move file pointer to beginning
    rewind(fp);

    // Read data from file
    fgets(data, sizeof(data), fp);

    // Print data
    printf("File Content: %s\n", data);

    // Close file
    fclose(fp);

    return 0;
}