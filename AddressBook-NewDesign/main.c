/*
Name       : Patil Sainath Mukundrao
Batch Id   : 25021_307
Project    : AddressBook Management System
Date       : 17/09/2025

Description:
This project implements a simple AddressBook that allows users to:
- Create contacts with Name, Phone, and Email
- Search contacts by Name, Phone, or Email
- Edit existing contacts
- Delete contacts
- List all contacts with optional sorting
- Save contacts to a CSV file and load them automatically on startup

Input:  
- User selects options from the menu
- Provides Name, Phone, and Email when creating or editing contacts

Sample Menu:
========================
 Address Book Menu
========================
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
========================
Enter your choice : 

Output:
- Confirmation messages on creating, editing, deleting contacts
- Sorted contact list when listing
- Search results for matching contacts
- Error messages for invalid input or duplicates
- Automatic saving and loading of contacts

*/

#include <stdio.h>
#include <unistd.h>
#include "contact.h"

int main()
{
    int choice;              // Variable to store user's menu choice
    AddressBook addressBook;  // Main address book structure
    initialize(&addressBook); // Initialize the address book (load from file if exists)

    do
    {
    up: // Label for invalid choice retry
        // Display main menu
        printf("\n====================================\n");
        printf("|        Address Book Menu          |\n");
        printf("====================================\n");
        printf("| 1. Create contact                 |\n");
        printf("| 2. Search contact                 |\n");
        printf("| 3. Edit contact                   |\n");
        printf("| 4. Delete contact                 |\n");
        printf("| 5. List all contacts              |\n");
        printf("| 6. Save contacts                  |\n");
        printf("| 7. Exit                           |\n");
        printf("====================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)   // check if input was an int
        {
            // clear invalid input
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }

            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");
            goto up;
        }

        switch (choice)
        {
        case 1:
            createContact(&addressBook); // Add new contact
            break;
        case 2:
            searchContact(&addressBook, 2); // Search contacts (normal search)
            break;
        case 3:
            editContact(&addressBook, 3); // Edit selected contact
            break;
        case 4:
            deleteContact(&addressBook, 4); // Delete selected contact
            break;
        case 5:
            listContacts(&addressBook); // List all contacts
            break;
        case 6:
            // Display saving animation
            printf("Saving ");
            for (int k = 0; k < 3; k++)
            {
                printf(".");
                fflush(stdout); // Force immediate output
                sleep(1);       // Wait 1 second
            }
            printf("\n");

            // Display success message in a box
            printf("=====================================\n");
            printf("|       ✅ Contacts Saved!          |\n");
            printf("=====================================\n");

            saveContactsToFile(&addressBook); // Save contacts to file
            break;
        case 7:
            // Exit program
            break;
        default:
            // Invalid input handling
            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");

            //goto up; // Return to menu
        }
    } while (choice != 7); // Loop until user chooses Exit

    return 0; // End of program
}
