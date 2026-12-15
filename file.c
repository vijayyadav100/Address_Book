#include <stdio.h>
#include "file.h"



void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp;
    fp=fopen("contact.txt","w");
    if (fp ==NULL){
            printf("File Doesnot Found");
            return;
    }
    

   for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s|%s|%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(fp);
  
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contact.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    while (addressBook->contactCount < MAX_CONTACTS &&
           fscanf(fp, " %[^|]|%[^|]|%[^\n]",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fp);
}
