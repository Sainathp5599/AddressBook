#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// Function to delete a contact by searching first
void deleteContact(AddressBook *addressBook, int b)
{
    searchContact(addressBook, b); // Search contact before deletion
}

// Function to handle deletion of a contact
// index: contact index to delete
// arr: array of valid indices from search results
// a: number of valid indices in arr
void delete(AddressBook *addressBook, int index, int *arr, int a)
{
    char check = '1';
    char flag='1';
do{
    // If multiple search results, ask user for index
    if (a > 1)
    {
        printf("\nEnter the Index : ");
        scanf("%d", &index);
        --index; // Convert to 0-based index
        getchar();
        printf("\n1. Delete\n2. Back\n");
        scanf("%c", &flag); 
        getchar();
    }
    else
    {
        // Display simple options if only one result found
        getchar();
        printf("\n1. Delete\n2. Back\n");
        scanf("%c", &check); // Get user's choice
    }

    // If user chooses to delete
    if (check == '1')
    {
        
        // Check if selected index is valid
        if(flag=='1')
        {
        if (present(arr, a, index))
        {
            // Shift all contacts after the deleted one to fill the gap
            for (int i = index; i < addressBook->contactCount; i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i + 1];
            }
            addressBook->contactCount--; // Decrement contact count

            // Show deleting animation
            printf("Deleting");
            for (int k = 0; k < 3; k++)
            {
                printf(".");
                fflush(stdout);
                sleep(1);
            }

            // Display success message in a box
            printf("\n====================================\n");
            printf("| ✅ Contact deleted successfully!   |\n");
            printf("====================================\n");
            check='2';
        }
        else
        {
            // Display error message if index is invalid
            printf("\n===============================================\n");
            printf("| ❌ Invalid Serial Number! No contact deleted. |\n");
            printf("===============================================\n");
        }
    }
    else
    {
        check='2';
    }
    
    }
    if(check>'2')
    {
        printf("\n=====================\n");
        printf("| ❌ Invalid Case    |\n");
        printf("=====================\n");
    }
}
    while(check!='2');
}
