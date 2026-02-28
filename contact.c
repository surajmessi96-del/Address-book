#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"
#include "search.h"
#include "edit_contact.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    for(int i = 0 ; i < addressBook->contactCount ; i++)
    {
        printf("\nContact No %d\n",i+1);
        printf("Name : %s\n",addressBook->contacts[i].name);
        printf("Number : %s\n",addressBook->contacts[i].phone);
        printf("Gmail : %s\n",addressBook->contacts[i].email);
        printf("--------------------------\n");
    }
    
}



void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}



void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}



void createContact(AddressBook *addressBook)
{
    int result_name;
    int result_number;
    int result_gmail;

    char name[50];
    char number[50];
    char gmail[50];

    //enter name
    do{
        printf("Enter the name : ");
        scanf(" %[^\n]",name);
        getchar();
        result_name = validate_name(name);
    }while(result_name == 0);

    //enter number
    do{
        printf("Enter the number : ");
        scanf("%[^\n]",number);
        getchar();
        result_number = validate_number(number, addressBook);

    }while(result_number == 0);

    //enter email
    do{
        printf("Enter the email id : ");
        scanf("%[^\n]",gmail);
        getchar();
        result_gmail = validate_gmail(gmail, addressBook);
    }while(result_gmail == 0);    

    //store contact in structure
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,number);
    strcpy(addressBook->contacts[addressBook->contactCount].email,gmail);
    addressBook->contactCount++; 

    printf("\x1b[31mContact created successfull !\x1b[0m\n");
}




void searchContact(AddressBook *addressBook) 
{
    int choice;
    char search[50];
    int found = 0;

    printf("Search Contact : \n");
    printf("1. search by Name\n");
    printf("2. search by Number\n");
    printf("3. search by Email\n");
    printf("--------------------------\n");
    printf("Enter your Choice: ");
    scanf("%d", &choice);
    getchar();

    //search contact based on choice  
    switch(choice)
    {
        case 1:
            search_name(addressBook);               //by name
            break;
        case 2:
            search_number(addressBook);             //by number
            break;
        case 3:
            search_email(addressBook);              //by email
            break;
        default:
            printf("invalid search!\n");
    }
}



void editContact(AddressBook *addressBook)
{
    char search[50];
    int found_name[50];
    int temp = 0;

    printf("Enter name to search: ");
    scanf(" %[^\n]", search);
    getchar();

    // Search only by name
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, search) == 0)
        {
            found_name[temp++] = i;
        }
    }

    if (temp == 0)
    {
        printf("contact not found \n");
        return;
    }

    int index;

    //found 1 time
    if (temp == 1)
    {
        index = found_name[0];

        printf("\nContact Found:\n");
        printf("Name : %s\n", addressBook->contacts[index].name);
        printf("Number : %s\n", addressBook->contacts[index].phone);
        printf("Email : %s\n", addressBook->contacts[index].email);
        printf("--------------------------\n");
    }
    else
    {
        //found multiple contacts
        printf("Multiple Contacts Found:\n");
        for (int i = 0; i < temp;i++)
        {
            printf("Contact no %d\n", i + 1);
            printf(" Name  : %s\n", addressBook->contacts[found_name[i]].name);
            printf(" Number: %s\n", addressBook->contacts[found_name[i]].phone);
            printf(" Email : %s\n", addressBook->contacts[found_name[i]].email);
            printf("--------------------------\n");

        }

        int select;
        printf("Select contact to edit: \n");
        scanf("%d", &select);
        getchar();

        if (select < 1 || select > temp)
        {
            printf("Invalid selection.\n");
            return;
        }

        index = found_name[select - 1];
    }

    // edit by
    int choice;
    printf("1. Edit Name\n");
    printf("2. Edit Number\n");
    printf("3. Edit Email\n");
    printf("--------------------------\n");
    printf("Enter edit : ");
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
        case 1:
            edit_name(addressBook, index);
            break;

        case 2:
            edit_number(addressBook, index);
            break;

        case 3:
            edit_email(addressBook, index);
            break;

        default:
            printf("Invalid choice.\n");
    }
}




void deleteContact(AddressBook *addressBook)
{
    char search[50];
    int found_indices[50];
    int found_count = 0;

    printf("Enter name to delete: ");
    scanf(" %[^\n]", search);
    getchar();

    // Search by name
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, search) == 0)
        {
            found_indices[found_count++] = i;
        }
    }

    if (found_count == 0)
    {
        printf("No contact found with that name.\n");
        return;
    }

    int index;

    // If only one match found
    if (found_count == 1)
    {
        index = found_indices[0];
        printf("\nContact Found:\n");
        printf(" Name  : %s\n", addressBook->contacts[index].name);
        printf(" Number: %s\n", addressBook->contacts[index].phone);
        printf(" Email : %s\n", addressBook->contacts[index].email);
        printf("--------------------------\n");
    }
    else
    {
        // Multiple contacts found
        printf("\nMultiple contacts found with the name \"%s\":\n", search);

        for (int i = 0; i < found_count; i++)
        {
            int idx = found_indices[i];
            printf("\nContact %d\n", i + 1);
            printf("  Name  : %s\n", addressBook->contacts[idx].name);
            printf("  Number: %s\n", addressBook->contacts[idx].phone);
            printf("  Email : %s\n", addressBook->contacts[idx].email);
            printf("--------------------------\n");
        }

        int choice;
        printf("Select which contact to delete (1-%d): ", found_count);
        scanf("%d", &choice);
        getchar();

        if (choice < 1 || choice > found_count)
        {
            printf("Invalid selection.\n");
            return;
        }

        index = found_indices[choice - 1];
    }

    // Confirm deletion
    char confirm;
    printf("Are you sure you want to delete this contact? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    // Shift contacts to remove the selected entry
    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}

