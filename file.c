#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    // Open the file in write mode ("w")
    FILE *fptr = fopen("data.txt", "w");

    // Check if the file exists
    if (fptr == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    // Write the number of contacts at the beginning of the file
    fprintf(fptr, "%d\n", addressBook->contactCount);

    // Write each contact's information to the file
    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    // Close the file after saving
    fclose(fptr);
}

// Function to load contacts from a file
int loadContactsFromFile(AddressBook *addressBook)
{
    // Open the file in read mode ("r")
    FILE *fptr = fopen("data.txt", "r");

    // Check if the file exists
    if (fptr == NULL) {
        printf("File does not exist or cannot be opened.\n");
        return 1;  // Return an error code
    }

    // Read the number of contacts
    int count;
    fscanf(fptr, "%d\n", &count);  
    addressBook->contactCount = count;

    // Read each contact's information from the file
    for (int i = 0; i < count; i++) {
        fscanf(fptr, " %[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    // Close the file after reading
    fclose(fptr);

    return 0;  // Return 
}