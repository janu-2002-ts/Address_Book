#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exits\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            case 7:
               {
                    char continueChoice;
                    printf("Do you want to continue (y/n)? ");
                    scanf(" %c", &continueChoice); 
                    if (continueChoice == 'y' || continueChoice == 'Y') 
                    {
                        choice = 0; // Reset choice to loop again
                    } 
                    else if(continueChoice == 'N' || continueChoice == 'n')
                    {
                        choice = 8; // Set choice to exit
                    }
                }
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } 
    while (choice != 8);
    
       return 0;
}
