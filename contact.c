#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook) 
{
    int option;
    
    do {
        printf("Choose display option:\n");
        printf("1. A to Z \n");
        printf("2. Z to A \n");
        printf("3. Normally \n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        // Perform sorting or direct printing based on user choice
        switch (option) 
        {
            case 1:
            {
                // Sort contacts A to Z
                for (int i = 0; i < addressBook->contactCount - 1; i++) 
                {
                    for (int j = i + 1; j < addressBook->contactCount; j++) 
                    {
                        if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0) 
                        {
                            // Swap the contacts
                            Contact temp = addressBook->contacts[i];
                            addressBook->contacts[i] = addressBook->contacts[j];
                            addressBook->contacts[j] = temp;
                        }
                    }
                }
                break;
            }
            case 2:
            {
                // Sort contacts Z to A
                for (int i = 0; i < addressBook->contactCount - 1; i++) 
                {
                    for (int j = i + 1; j < addressBook->contactCount; j++) 
                    {
                        if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) < 0) 
                        {
                            // Swap the contacts
                            Contact temp = addressBook->contacts[i];
                            addressBook->contacts[i] = addressBook->contacts[j];
                            addressBook->contacts[j] = temp;
                        }
                    }
                }
                break;
            }
            case 3:
                // Do nothing, just print as they are stored
                break;
            default:
                printf("Invalid option. Please try again.\n");
                continue; // Restart the loop for invalid option
        }
        
        // Print the contacts
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            printf("Name  : %s\nPhone : %s\nEmail : %s\n", 
                    addressBook->contacts[i].name, 
                    addressBook->contacts[i].phone, 
                    addressBook->contacts[i].email);
        }
    } while (option < 1 || option > 3); // Repeat until a valid option is selected
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a contact */
    //declaration
    char newName[20];
    char newPhone[15];
    char newEmail[30];
    int flag;

    // Input and validate Name
    flag = 1;
    while (flag) //consider flag is 1
    {
        flag = 0;
        //prompt the user to read new name
        printf("Enter a name: ");
        scanf(" %[^\n]", newName);
        //check if the entered name only contain alphabet or not by calling isalpha function  
        for (int i = 0; newName[i] != '\0'; i++) 
        {
            if (!isalpha(newName[i]) && newName[i] != ' ') 
            {
                flag = 1;
                printf("Name must contain only alphabets\n");
                break;
            }
        }
    }
    //copy the new name to addressbook using strcpy function
    strcpy(addressBook->contacts[addressBook->contactCount].name, newName);

    // Input and validate Phone number
    flag = 1;
    while (flag)//consider flag is 1 
    {
        flag = 0;
        //prompt the user to read new phone
        printf("Enter a phone number: ");
        scanf(" %[^\n]", newPhone);
        //check if the newphone number contain only 10 digits or not by calling strlen function and also if it contain only digits
        int length = strlen(newPhone);
        if (length != 10) 
        {
            flag = 1;
            printf("Phone number must contain exactly 10 digits.\n");
        } 
        else 
        {
            for (int i = 0; newPhone[i] != '\0'; i++) 
            {
                if (!isdigit(newPhone[i])) 
                {
                    flag = 1;
                    printf("Phone number must contain only digits\n");
                    break;
                }
            }
        }

        // Check if phone number already exists
        if (!flag) 
        {
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].phone, newPhone) == 0) 
                {
                    flag = 1;
                    printf("Phone number already exists. Please enter again\n");
                    break;
                }
            }
        }
    }
    //copy the new phone number to addressbook using strcpy function
    strcpy(addressBook->contacts[addressBook->contactCount].phone, newPhone);

    // Input and validate Email
    flag = 1;
    while (flag) //consider flag is 1
    {
        flag = 0;
        //prompt the user and read new email id
        printf("Enter an email: ");
        scanf(" %[^\n]", newEmail);
        //ckeck if the email is in correct format or not(eg:janu@gmail.com)
        int atFound = 0, dotComFound = 0, charBetween = 0;
        for (int i = 0; newEmail[i] != '\0'; i++) 
        {
            if (newEmail[i] == '@') 
            {
                atFound = 1;
            }
            else if (atFound && newEmail[i] != '.' && newEmail[i + 1] == '.') 
            {
                charBetween = 1;
            }
            if (atFound && strcmp(&newEmail[i], ".com") == 0) 
            {
                dotComFound = 1;
                break;
            }
        }

        if (!atFound || !dotComFound || !charBetween) 
        {
            flag = 1;
            printf("Email format is wrong.\n");
        }

        // Check if email already exists
        if (!flag) 
        {
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcmp(addressBook->contacts[i].email, newEmail) == 0) 
                {
                    flag = 1;
                    printf("Email ID already exists. Please enter again\n");
                    break;
                }
            }
        }
    }
    //copy the new email id to addressbook using strcpy function
    strcpy(addressBook->contacts[addressBook->contactCount].email, newEmail);

    // Increment the contact count after adding the contact successfully
    addressBook->contactCount++;

    // Print confirmation message
    printf("Contact successfully created.\n");
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char Search_name[50];
    printf("Enter the name to search: ");
    scanf(" %[^\n]", Search_name);  

    int flag = 0;  
    int Index = -1;  // To store the index of the contact found
    int Count = 0;  // To count the number of times the name is repeated

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcasecmp(addressBook->contacts[i].name, Search_name) == 0) 
        {
            if (flag == 1) 
            {
                Count++;
                Index = i;
            }
            else
            {
                Index = i;
                flag = 1;
            }
        }
    }

    if (flag == 1) 
    {
        if (Count > 1) 
        {
            // Name is repeated, prompt for phone number to refine search
            char Search_phone[20];
            printf("Name is repeated. Enter the phone number to refine search: ");
            scanf(" %[^\n]", Search_phone);

            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcasecmp(addressBook->contacts[i].name, Search_name) == 0 && strcmp(addressBook->contacts[i].phone, Search_phone) == 0) 
                {
                    Index = i;
                    break;
                }
            }
        }

        // Print the contact details for the matched index
        printf("Contact found:\n");
        printf("Name: %s\nPhone: %s\nEmail: %s\n\n", 
            addressBook->contacts[Index].name,
            addressBook->contacts[Index].phone,
            addressBook->contacts[Index].email);
    } 
    else 
    {
        printf("Contact not found.\n");
    }
}
void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */

    int option;
    printf("edit option : \n");
    printf("1.Edit name\n");
    printf("2.Edit phone\n");
    printf("3.Edit email\n");
    printf("Enter the option : ");
    scanf("%d", &option);
    
    switch (option)
    {
        case 1:
        {
            char editname[100];
            printf("Enter the name want to edit : ");
            scanf(" %[^\n]", editname);
            int flag = 0, x = 0, j = 0;

            /* Loop through all contacts to find the matching name */
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(editname, addressBook->contacts[i].name) == 0)
                {
                    x++;
                    j = i;
                }
            }

            /* If exactly one matching name is found, proceed to edit */
            if (x == 1)
            {
                flag = 1;
                char name1[20];
                printf("Enter new name\n");
                scanf(" %[^\n]", name1);
                (strcpy(addressBook->contacts[j].name, name1));
                printf("name edited successfully\n");
            }
            /* If multiple matches are found, confirm by phone number */
            else if (x >= 1)
            {
                flag = 0;
                char phone[20];
                printf("Enter the phone number to comfirm : ");
                scanf(" %[^\n]", phone);

                /* Loop through all contacts to find the matching phone number */
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(phone, addressBook->contacts[i].phone) == 0)
                    {
                        char name1[50];
                        flag = 1;

                        printf("Enter new name : ");
                        scanf(" %[^\n]", name1);

                        /* Check if the new name contains only alphabets and spaces */
                        if ((isalpha(name1[i]) || name1[i] == ' ') != 0)
                        {
                            (strcpy(addressBook->contacts[j].name, name1));
                            printf("name edited successfully\n");
                        }
                        else
                        {
                            printf("name should contain only alphabets");
                            editContact(addressBook);
                        }
                    }
                }

                if (flag == 0)
                {
                    printf("Number not found in list to edit, try again\n");
                    editContact(addressBook);
                }
            }
        }
        break;

        case 2:
        {
            char phone[15];
            int flag = 0;
            printf("Enter the phone number want to edit : ");
            scanf(" %[^\n]", phone);
            getchar();

            /* Loop through all contacts to find the matching phone number */
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(phone, addressBook->contacts[i].phone) == 0)
                {
                    char name2[15];
                    flag = 1;
                    printf("Enter new phone number : ");
                    scanf(" %[^\n]", name2);

                    /* Check if the new phone number has exactly 10 digits */
                    if (strlen(name2) == 10)
                    {
                        (strcpy(addressBook->contacts[i].phone, name2));
                        printf("phone number edited successfully\n");
                    }
                    else
                    {
                        printf("phone number is not having 10 digits, Try again\n");
                        editContact(addressBook);
                    }
                }
            }

            if (flag == 0)
            {
                printf("number not found, please try again\n");
                editContact(addressBook);
            }
        }
        break;

        case 3:
        {
            char email[40];
            int emailFound = 0;

            printf("Enter the email id you want to edit : ");
            scanf(" %[^\n]", email);
            getchar();

            /* Loop through all contacts to find the matching email */
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(email, addressBook->contacts[i].email) == 0)
                {
                    emailFound = 1;

                    char newemail[50];
                    printf("Enter the new email id : ");
                    scanf(" %[^\n]", newemail);

                    /* Check if the new email contains "@" and ends with ".com" */
                    if (strstr(newemail, "@") && strstr(newemail, ".com"))
                    {
                        strcpy(addressBook->contacts[i].email, newemail);
                        printf("Email updated successfully.\n");
                    }
                    else
                    {
                        printf("Invalid email address. Please try again.\n");
                    }
                    break;
                }
            }

            if (!emailFound)
            {
                printf("Email not found in the list.\n");
            }
        }
        break;

        default:
            return;
    } // switch
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    char Delete_name[50];
    printf("Enter the name of the contact to delete: ");
    scanf(" %[^\n]", Delete_name);

    int flag = 0;
    int Index = -1;  // To store the index of the contact found
    int Count = 0;  // To count the number of times the name is repeated

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcasecmp(addressBook->contacts[i].name, Delete_name) == 0) 
        {
            if (flag == 1) 
            {
                Count++;
                Index = i;
            }
            else
            {
                Index = i;
                flag = 1;
            }
        }
    }

    if (flag == 1) 
    {
        if (Count > 1) 
        {
            // Name is repeated, prompt for phone number to refine deletion
            char Delete_phone[20];
            printf("Name is repeated. Enter the phone number to refine deletion: ");
            scanf(" %[^\n]", Delete_phone);

            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (strcasecmp(addressBook->contacts[i].name, Delete_name) == 0 && strcmp(addressBook->contacts[i].phone, Delete_phone) == 0) 
                {
                    Index = i;
                    break;
                }
            }
        }

        // Shift contacts up to remove the matched index
        for (int j = Index; j < addressBook->contactCount - 1; j++) 
        {
            addressBook->contacts[j] = addressBook->contacts[j + 1];
        }

        addressBook->contactCount--;
        printf("Contact '%s' deleted successfully.\n", Delete_name);
    } 
    else 
    {
        printf("No contact matched the provided name.\n");
    }
}
