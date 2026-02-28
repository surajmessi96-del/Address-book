#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"
#include "search.h"



int search_name(AddressBook *addressBook)
{
    int valid,found = 0;
    char search[50];

            do 
            {
                printf("Enter name to search: ");
                scanf("%[^\n]",search);
                getchar();
                valid = validate_name(search);
            }while(valid == 0);
            
                for(int i = 0; i <addressBook->contactCount;i++)
                    {
                        if(strcmp(addressBook->contacts[i].name, search) == 0)
                        {
                            printf("Contact Found!\n");
                            printf("Name   : %s\n", addressBook->contacts[i].name);
                            printf("Number : %s\n", addressBook->contacts[i].phone);
                            printf("Email  : %s\n", addressBook->contacts[i].email);
                            found = 1;
                        }
                    }
                    if(!found)
                    printf("Contact not Found\n");
}

int search_number(AddressBook *addressBook)
{
    int valid,found = 0;
    char search[50];

            do{
                printf("Enter phone number to search: ");
                scanf("%[^\n]",search);
                getchar();
                valid = validate_number(search, addressBook);
            }while (valid == 0);

                for(int i = 0; i <addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, search) == 0)
                    {
                        printf("Contact Found!\n");
                        printf("Name   : %s\n", addressBook->contacts[i].name);
                        printf("Number : %s\n", addressBook->contacts[i].phone);
                        printf("Email  : %s\n", addressBook->contacts[i].email);
                        found = 1;
                    }
                }
                if(!found)
                printf("Contact not Found\n");
}

int search_email(AddressBook *addressBook)
{
    int valid,found = 0;
    char search[50];
            
            do{
                printf("Enter email to search: ");
                scanf("%[^\n]",search);
                getchar();
                valid = validate_gmail(search, addressBook);
            }while(valid == 0);


                for(int i = 0; i <addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].email, search) == 0)
                    {
                        printf("Contact Found!\n");
                        printf("Name   : %s\n", addressBook->contacts[i].name);
                        printf("Number : %s\n", addressBook->contacts[i].phone);
                        printf("Email  : %s\n", addressBook->contacts[i].email);
                        found = 1;
                    }
                }
                if(!found)
                printf("Contact not Found\n");
}

