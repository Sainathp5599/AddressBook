#include <stdio.h>
#include "file.h"

// Function to save all contacts from AddressBook to a CSV file
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr;
    fptr = fopen("new.csv", "w+"); // Open file in write mode (creates or overwrites)

    // First line: store the number of contacts
    fprintf(fptr, "%d\n", addressBook->contactCount);

    // Write each contact in CSV format: name,phone,email
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fptr); // Close the file
}

// Function to load contacts from CSV file into AddressBook
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr;
    fptr = fopen("new.csv", "r+"); // Open file in read/write mode

    // Read the number of contacts (first line)
    fscanf(fptr, "%d", &addressBook->contactCount);

    // Read each contact from CSV: name,phone,email
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, " %[^,],%[^,],%[^\n]",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    fclose(fptr); // Close the file
}
