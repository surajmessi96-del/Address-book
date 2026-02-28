#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validation.h"
#include "search.h"

int validate_name(char name[])
{
    int name_flag = 0; 

    if(!((name[0] >= 'A' && name[0] <= 'Z') || (name[0] >= 'a' && name[0] <= 'z')))
        {
            printf("Error : The first letter should not be space or any special character\n");
            return 0;
        } 
    for(int i = 1; name[i] != '\0' ; i++)
    {
        if (((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') ||(name[i] == ' ')))
        {
            name_flag = 1;
        }
        else
        {
            printf("Error : Name only contain Alphabets\n");
            name_flag = 0;
            break;
        }
    }
    return name_flag;
}

int validate_number(char number[], AddressBook *addressBook)
{
    int len = strlen(number);

    if(len != 10)
    {
        printf("Error : Mobile number must contain exactly 10 digits\n");
        return 0;
    }

    // Check digits only
    for(int i = 0; number[i] != '\0'; i++)
    {
        if(number[i] < '0' || number[i] > '9')
        {
            printf("Error : Mobile number must contain only digits 0 to 9\n");
            return 0;
        }
    }

    // Check duplicate number in existing contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, number) == 0)
        {
            printf("Error : This phone number already exists. Enter a unique number.\n");
            return 0;
        }
    }

    return 1;   // Valid and unique
}


int validate_gmail(char gmail[], AddressBook *addressBook)
{
    for(int i = 0; gmail[i] != '\0'; i++)
    {
        if(gmail[i] == ' ')
        {
            printf("Error: Email id does not contain spaces.\n");
            return 0;
        }
        if(gmail[i] >= 'A' && gmail[i] <= 'Z')
        {
            printf("Invalid Gmail : Email id does not contain Capital letters\n");
            return 0;
        }
    }
    int gmail_posi;
    int A_count = 0;
    for(int i = 0; gmail[i] != '\0'; i++)
    {
        if(gmail[i] == '@')
        {
            gmail_posi = i;
            A_count++;
        }
        
    }
    if(A_count > 1)
            {
                printf("@ found %d times\n",A_count);
                return 0;
            }
        if(gmail_posi == 0)
            {
                printf("Invalid gmail : Gmail must Contain id before \"@gmail.com\"\n");
                return 0;
            }
    if(strcmp(gmail+gmail_posi,"@gmail.com") != 0)
    {
        printf("Invalid Email id : id must contain @gamil.com\n");
        return 0;
    }

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, gmail) == 0)
        {
            printf("Error : This email already exists. Enter a unique number.\n");
            return 0;
        }
    }

    return 1;
}
