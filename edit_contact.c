#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"
#include "search.h"
#include "edit_contact.h"


void edit_name(AddressBook *addressBook, int index)
{
    char newName[50];
    int valid;

    do {
        printf("Enter new name: ");
        scanf(" %[^\n]", newName);
        getchar();
        valid = validate_name(newName);
    } while (!valid);

    strcpy(addressBook->contacts[index].name, newName);
    printf("Name updated successfully!\n");
}

void edit_number(AddressBook *addressBook, int index)
{
    char newNumber[50];
    int valid;

    do {
        printf("Enter new number: ");
        scanf(" %[^\n]", newNumber);
        getchar();
        valid = validate_number(newNumber, addressBook);
    } while (!valid);

    strcpy(addressBook->contacts[index].phone, newNumber);
    printf("Number updated successfully!\n");
}

void edit_email(AddressBook *addressBook, int index)
{
    char newEmail[50];
    int valid;

    do {
        printf("Enter new email: ");
        scanf(" %[^\n]", newEmail);
        getchar();
        valid = validate_gmail(newEmail , addressBook);
    } while (!valid);

    strcpy(addressBook->contacts[index].email, newEmail);
    printf("Email updated successfully!\n");
}