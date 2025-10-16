#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// Function to display contact list menu and allow sorting
void listContacts(AddressBook *addressBook) // Display Contact List
{
    int listflag;
    do
    {
    // Display menu options for sorting and back
    list_menu: // Label for retry
        printf("\n====================================\n");
        printf("|        Contact List Menu          |\n");
        printf("====================================\n");
        printf("| 1. Sort By Name                   |\n");
        printf("| 2. Sort By Phone Number           |\n");
        printf("| 3. Sort By Email                  |\n");
        printf("| 4. Back                           |\n");
        printf("====================================\n");
        printf("Enter your choice: ");

        // Read input safely
        if (scanf("%d", &listflag) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            } // flush invalid input

            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");

            goto list_menu; // Retry
        }

        // Call appropriate sorting functions
        switch (listflag)
        {
        case 1:
            SortByName(addressBook); // Sort and display by name
            break;
        case 2:
            SortByNumber(addressBook); // Sort and display by phone number
            break;
        case 3:
            SortByEmail(addressBook); // Sort and display by email
            break;
        case 4:
            break; // Go back
        default:
            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");

            break;
        }
    } while (listflag != 4); // Repeat until back is selected
}

// Function to initialize address book
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;     // Start with zero contacts
    loadContactsFromFile(addressBook); // Load contacts from file at startup
}

// Function to save contacts and exit the program
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

// Function to create a new contact
void createContact(AddressBook *addressBook)
{
    // --- Name Input and Validation ---
    char nameflag = 0;
    do
    {
        char username[50];
        printf("\nEnter the username : ");
        getchar();
        scanf("%[^\n]", username);

        if (validateName(username))
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, username); // Copy valid name
            nameflag = 1;                                                            // Exit loop
        }
        else // Display invalid input
        {
            printf("\n====================================\n");
            printf("|        ❌ Invalid Username!      |\n");
            printf("====================================\n");
        }
    } while (nameflag == 0);

    // --- Phone Number Input and Validation ---
    char phoneflag = 0;
    do
    {
        char phoneNumber[20];
        printf("Enter the phone number : ");
        scanf("%s", phoneNumber);

        int a = validatePhoneNumber(phoneNumber, addressBook); // Check validity and duplicates
        if (a == 2)                                            // Duplicate number
        {
            printf("\n====================================\n");
            printf("|       Number Already Exists!      |\n");
            printf("====================================\n");
        }
        else if (a == 1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phoneNumber); // Copy valid phone

            phoneflag = 1; // Exit loop
        }
        else // Invalid format
        {
            printf("\n====================================\n");
            printf("|     ❌ Invalid Phone Number!     |\n");
            printf("====================================\n");
        }
    } while (phoneflag == 0);

    // --- Email Input and Validation ---
    char emailflag = 0;
    do
    {
        char email[50];
        printf("Enter the Email : ");
        scanf("%s", email);
        int a = validateemail(email, addressBook);
        if (a == 1)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].email, email); // Copy valid email
            emailflag = 1;
            printf("\n======================================\n");
            printf("|   ✅ Contact Created Successfully!  |\n");
            printf("======================================\n");
            addressBook->contactCount++; // Increase contact count after success
        }
        else if (a == 2) // Duplicate email
        {
            printf("\n====================================\n");
            printf("|        Email Already Exist!      |\n");
            printf("====================================\n");
        }
        else // Invalid format
        {
            printf("\n====================================\n");
            printf("|         ❌ Invalid Email!         |\n");
            printf("====================================\n");
        }
    } while (emailflag == 0);
}

// Function to display search menu and handle search options
void searchContact(AddressBook *addressBook, int b)
{
    int searchflag;
    do
    {

    search_menu: // Label for retry
        printf("\n====================================\n");
        printf("|        Contact Search Menu        |\n");
        printf("====================================\n");
        printf("| 1. Search By Name                 |\n");
        printf("| 2. Search By Phone Number         |\n");
        printf("| 3. Search By Email                |\n");
        printf("| 4. Back                           |\n");
        printf("====================================\n");
        printf("Enter your choice: ");

        // Read input safely
        if (scanf("%d", &searchflag) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            } // flush invalid input

            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");

            goto search_menu; // Retry
        }

        // Call appropriate search function
        switch (searchflag)
        {
        case 1:
            SearchByName(addressBook, b);
            if (b == 3 || b == 4)
                searchflag = '4'; // Exit after edit/delete
            break;
        case 2:
            SearchByPhone(addressBook, b);
            if (b == 3 || b == 4)
                searchflag = '4';
            break;
        case 3:
            SearchByEmail(addressBook, b);
            if (b == 3 || b == 4)
                searchflag = '4';
            break;
        case 4:
            break; // Go back
        default:
            printf("\n=======================================\n");
            printf("| ❌ Invalid choice. Please try again. |\n");
            printf("=======================================\n");

            break;
        }
    } while (searchflag != 4); // Repeat until back is selected
}

// Function to validate names (letters and space only)
int validateName(char *username)
{
    int i = 0;
    while (username[i] != '\0')
    {
        if ((username[i] >= 'A' && username[i] <= 'Z') ||
            (username[i] >= 'a' && username[i] <= 'z') ||
            username[i] == 32) // allow space
        {
            i++;
        }
        else
        {
            return 0; // Invalid character
        }
    }
    return 1; // Valid name
}

// Function to validate phone number (10 digits, not starting with 0, no duplicates)
int validatePhoneNumber(char *phoneNumber, AddressBook *addressBook)
{
    int a = strlen(phoneNumber);
    int i = 0;
    if (phoneNumber[0] == '0')
        return 0; // Cannot start with 0

    // Check for duplicates
    for (int j = 0; j < addressBook->contactCount; j++)
    {
        if (strcmp(phoneNumber, addressBook->contacts[j].phone) == 0)
        {
            return 2; // Already exists
        }
    }

    // Check all digits and length
    while (phoneNumber[i] != '\0')
    {
        if (a == 10 && (phoneNumber[i] >= '0' && phoneNumber[i] <= '9'))
            i++;
        else
            return 0; // Invalid phone
    }

    return 1; // Valid phone
}

// Function to validate email (format check and no duplicates)
int validateemail(char *email, AddressBook *addressBook)
{
    int i = 0;
    char count = 0; // Count '@' characters
    int length = strlen(email);

    // Check duplicates
    for (int j = 0; j < addressBook->contactCount; j++)
    {
        if (strcmp(email, addressBook->contacts[j].email) == 0)
        {
            return 2; // Already exists
        }
    }

    while (i < length)
    {
        if ((email[i] >= 'A' && email[i] <= 'Z') || email[i] == 32)
            return 0; // Invalid: uppercase letters or spaces not allowed

        if (email[i] == '@')
            count++; // Count '@'
        i++;
    }

    // Check format: must end with ".com" and not start with '@' or '.'
    if (email[length - 4] != '.' || email[length - 3] != 'c' ||
        email[length - 2] != 'o' || email[length - 1] != 'm' ||
        email[0] == '@' || email[0] == '.')
        return 0;

    if (count == 0 || count > 1)
        return 0; // Must have exactly one '@'

    // At least one character before ".com"
    if (email[length - 5] >= 'a' && email[length - 5] <= 'z')
        return 1;
    else
        return 0;

    return 1;
}

// -------------------- Sorting Functions --------------------

// Sort contacts alphabetically by name
void SortByName(AddressBook *addressBook)
{
    int i = 0;
    do
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)
                {
                    Contact swap = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = swap;
                }
            }
        }
        // Display sorted contacts
        printf("\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    } while (i != 0);
}

// Sort contacts by phone number
void SortByNumber(AddressBook *addressBook)
{
    int i = 0;
    do
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone) > 0)
                {
                    Contact swap = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = swap;
                }
            }
        }
        // Display sorted contacts
        printf("\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    } while (i != 0);
}

// Sort contacts by email
void SortByEmail(AddressBook *addressBook)
{
    int i = 0;
    do
    {
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[i].email, addressBook->contacts[j].email) > 0)
                {
                    Contact swap = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = swap;
                }
            }
        }
        // Display sorted contacts
        printf("\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                   i + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    } while (i != 0);
}

// -------------------- Search Functions --------------------

// Search contacts by name
void SearchByName(AddressBook *addressBook, int b)
{
    int a = 0;       // Array index counter
    int flag = 0;    // Loop control flag
    int arr[10];     // Store matched indices
    char search[50]; // Input search string
    int i;
    do
    {
        printf("Enter the name : ");
        getchar();
        scanf("%[^\n]", search);
        printf("\n");
        int len = strlen(search);

        // Searching animation
        printf("Searching");
        for (int k = 0; k < 3; k++)
        {
            printf(".");
            fflush(stdout);
            sleep(1);
        }
        printf("\n\n");

        int foundIndex = -1; // Track if any contact is found

        // Compare search string with contact names
        for (i = 0; i < addressBook->contactCount; i++)
        {
            int j = 0;
            int count = 0;
            while (search[j] != '\0')
            {
                if ((search[j] == addressBook->contacts[i].name[j]))
                    count++;
                if (count == len) // Match found
                {
                    printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                           i + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    arr[a++] = i; // Save index
                    foundIndex = i;
                }
                j++;
            }
        }

        // If not found, show message
        if (foundIndex == -1)
        {
            printf("\n===================================\n");
            printf("|         User Not Found!          |\n");
            printf("===================================\n");
        }

        // If found and edit/delete option, call respective functions
        if (foundIndex != -1 && b == 3)
            edit(addressBook, foundIndex, arr, a);
        if (foundIndex != -1 && b == 4)
            delete(addressBook, foundIndex, arr, a);

        flag = 1; // End loop
    } while (flag != 1);
}

// Search contacts by phone
void SearchByPhone(AddressBook *addressBook, int b)
{
    int flag = 0;
    char search[50];
    int arr[10];
    int a = 0;
    int i;
    do
    {
        printf("Enter the number : ");
        getchar();
        scanf("%[^\n]", search);
        printf("\n");
        int len = strlen(search);

        printf("Searching");
        for (int k = 0; k < 3; k++)
        {
            printf(".");
            fflush(stdout);
            sleep(1);
        }
        printf("\n\n");
        int foundIndex = -1;

        for (i = 0; i < addressBook->contactCount; i++)
        {
            int j = 0;
            int count = 0;
            while (search[j] != '\0')
            {
                if ((search[j] == addressBook->contacts[i].phone[j]))
                    count++;
                if (count == len)
                {
                    printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                           i + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    arr[a++] = i;
                    foundIndex = i;
                }
                j++;
            }
        }

        if (foundIndex == -1)
        {
            printf("\n===================================\n");
            printf("|         User Not Found!          |\n");
            printf("===================================\n");
        }

        if (foundIndex != -1 && b == 3)
            edit(addressBook, foundIndex, arr, a);
        if (foundIndex != -1 && b == 4)
            delete(addressBook, foundIndex, arr, a);

        flag = 1;
    } while (flag != 1);
}

// Search contacts by email
void SearchByEmail(AddressBook *addressBook, int b)
{
    int flag = 0;
    int a = 0;
    int arr[10];
    char search[50];
    int i;
    do
    {
        printf("Enter the email : ");
        getchar();
        scanf("%[^\n]", search);
        printf("\n");
        int len = strlen(search);

        printf("Searching");
        for (int k = 0; k < 3; k++)
        {
            printf(".");
            fflush(stdout);
            sleep(1);
        }
        printf("\n\n");
        int foundIndex = -1;

        for (i = 0; i < addressBook->contactCount; i++)
        {
            int j = 0;
            int count = 0;
            while (search[j] != '\0')
            {
                if ((search[j] == addressBook->contacts[i].email[j]))
                    count++;
                if (count == len)
                {
                    printf("[%2d] %-25s |📞 %-12s |✉️  %-30s\n",
                           i + 1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    arr[a++] = i;
                    foundIndex = i;
                }
                j++;
            }
        }

        if (foundIndex == -1)
        {
            printf("\n===================================\n");
            printf("|         User Not Found!          |\n");
            printf("===================================\n");
        }

        if (foundIndex != -1 && b == 3)
            edit(addressBook, foundIndex, arr, a);
        if (foundIndex != -1 && b == 4)
            delete(addressBook, foundIndex, arr, a);

        flag = 1;

    } while (flag != 1);
}
