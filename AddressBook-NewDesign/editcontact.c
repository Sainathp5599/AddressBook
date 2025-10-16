#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// Function to edit a contact by searching first
void editContact(AddressBook *addressBook, int b)
{
    searchContact(addressBook, b); // Search contact before editing
}

// Function to handle editing of a contact
// index: contact index to edit
// arr: array of valid indices from search results
// a: number of valid indices in arr
void edit(AddressBook *addressBook, int index, int *arr, int a)
{
    int editflag;

    do
    {
    // Display the contact edit menu
    edit_menu: // Label for invalid choice retry
        printf("\n====================================\n");
        printf("|        Contact Edit Menu          |\n");
        printf("====================================\n");
        printf("| 1. Edit Name                      |\n");
        printf("| 2. Edit Phone Number              |\n");
        printf("| 3. Edit Email                     |\n");
        printf("| 4. Back                           |\n");
        printf("====================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &editflag) != 1)
        {
            // Flush invalid input
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }

            // Show error message in a box
            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");
            goto edit_menu; // Go back to menu
        }

        if (editflag > 4)
            goto lable;
        if (editflag == 4)
            goto lable1;

        // If multiple contacts found, ask user for index
        if (a > 1)
        {
            printf("Enter the Index : ");
            scanf("%d", &index);
            --index; // Convert to 0-based index
        }

        // Check if the selected index is valid
        if (present(arr, a, index))
        {
            switch (editflag)
            {
            case 1:
                editName(addressBook, index); // Edit contact name
                editflag = 4;                 // Exit menu after edit
                break;
            case 2:
                editPhoneNumber(addressBook, index); // Edit contact phone
                editflag = 4;
                break;
            case 3:
                editEmail(addressBook, index); // Edit contact email
            lable1:
                editflag = 4;
                break;
            case 4:
                break; // Go back to previous menu
            default:
            lable:
                printf("\n=======================================\n");
                printf("| ❌ Invalid choice. Please try again. |\n");
                printf("=======================================\n"); // Invalid input
            }
        }
        else
        {
            printf("\n=======================================\n");
            printf("|     ❌ Invalid Serial Number.       |\n");
            printf("=======================================\n");

            // Index not in search results
        }

    } while (editflag != 4);
}

// Function to edit the contact's name
void editName(AddressBook *addressBook, int index)
{
    char nameflag = 0;
    do
    {
        char username[50];
        printf("Enter the new name : ");
        getchar(); // Clear input buffer
        scanf("%[^\n]", username);

        // Validate the username
        if (validateName(username))
        {
            strcpy(addressBook->contacts[index].name, username); // Copy valid username
            nameflag = 1;

            // Show updating animation
            printf("Updating");
            for (int k = 0; k < 3; k++)
            {
                printf(".");
                fflush(stdout);
                sleep(1);
            }

            // Display success message
            printf("\n====================================\n");
            printf("|   Contact Edited Successfully!   |\n");
            printf("====================================\n");
        }
        else
        {
            printf("\n=======================================\n");
            printf("|        ❌ Invalid Username!         |\n");
            printf("=======================================\n");
            // Invalid input message
        }
    } while (nameflag == 0);
}

// Function to edit the contact's phone number
void editPhoneNumber(AddressBook *addressBook, int index)
{
    int phoneflag = 0;
    do
    {
        char phoneNumber[20];
        printf("Enter the phone number : ");
        scanf("%s", phoneNumber);

        int a = validatePhoneNumber(phoneNumber, addressBook); // Validate phone number
        if (a == 2)
        {
            printf("\n=======================================\n");
            printf("|      ❌ Number Already Exist!      |\n");
            printf("=======================================\n");
            // Duplicate number
        }
        else if (a == 1)
        {
            strcpy(addressBook->contacts[index].phone, phoneNumber); // Copy valid phone number
            phoneflag = 1;

            // Show updating animation
            printf("Updating");
            for (int k = 0; k < 3; k++)
            {
                printf(".");
                fflush(stdout);
                sleep(1);
            }

            // Display success message
            printf("\n====================================\n");
            printf("|  ✅ Contact Edited Successfully!  |\n");
            printf("====================================\n");
        }
        else
        {
            printf("\n=======================================\n");
            printf("|     ❌ Invalid Phone Number!     |\n");
            printf("=======================================\n");
            // Invalid phone number
        }
    } while (phoneflag == 0);
}

// Function to edit the contact's email
void editEmail(AddressBook *addressBook, int index)
{
    int emailflag = 0;
    do
    {
        char email[50];
        printf("Enter the Email : ");
        scanf("%s", email);

        int a = validateemail(email, addressBook); // Validate email
        if (a == 1)
        {
            strcpy(addressBook->contacts[index].email, email); // Copy valid email
            emailflag = 1;

            // Show updating animation
            printf("Updating");
            for (int k = 0; k < 3; k++)
            {
                printf(".");
                fflush(stdout);
                sleep(1);
            }

            // Display success message
            printf("\n====================================\n");
            printf("|   Contact Edited Successfully!   |\n");
            printf("====================================\n");
        }
        else if (a == 2)
        {
            printf("\n=======================================\n");
            printf("|      ❌ Email Already Exist      |\n");
            printf("=======================================\n");
            // Duplicate email
        }
        else
        {
            printf("\n=======================================\n");
            printf("|         ❌ Invalid Email!          |\n");
            printf("=======================================\n");
            // Invalid email
        }
    } while (emailflag == 0);
}

// Function to check if a given index exists in the array
int present(int *arr, int a, int index)
{
    for (int i = 0; i < a; i++)
    {
        if (index == arr[i])
            return 1; // Index found
    }
    return 0; // Index not found
}
