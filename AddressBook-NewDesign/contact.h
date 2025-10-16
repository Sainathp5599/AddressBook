#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct
{
    int contactCount;
    Contact contacts[100];
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook,int b);
void editContact(AddressBook *addressBook,int b);
void deleteContact(AddressBook *addressBook,int b);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
int validateName(char* userName);
int validatePhoneNumber(char* phoneNumber, AddressBook* addressBook);
int validateemail(char* email,AddressBook* addressBook);
void SortByName(AddressBook* addressBook);
void SortByNumber(AddressBook* addressBook);
void SortByEmail(AddressBook* addressBook);
void SearchByName(AddressBook* addressBook,int b);
void SearchByPhone(AddressBook* addressBook,int b);
void SearchByEmail(AddressBook* addressBook,int b);
void editName(AddressBook* addressBook,int index);
void edit(AddressBook *addressBook, int foundeindex,int* arr,int a);
void editPhoneNumber(AddressBook* addressBook,int index);
void editEmail(AddressBook* addressBook,int index);
int present(int *arr,int a,int index);
void delete(AddressBook *addressBook, int index, int *arr, int a);


#endif
