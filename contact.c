#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

int index1[100];
int matchcount = 0;

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
printf("===================================================================================\n");
    printf("%19s %20s %15s %20s\n","Sr no.","Name","Phone","email");
printf("===================================================================================\n");

    for(int i=0;i<addressBook->contactCount;i++){
        printf("%15d %20s %20s %20s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        //printf("Not Data found");
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{

      if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is Full!\n");
        return;
    }

    int index = addressBook->contactCount;
	/* Define the logic to create a Contacts */

    int valid=0;
    int attempts=0;

    while(attempts<3){
    printf("Enter the Name:\n");   
    scanf(" %[^\n]",addressBook->contacts[index].name);

    if(addressBook->contacts[index].name[0] >= '0' &&  
         addressBook->contacts[index].name[0] <= '9') {
       valid =1;
        printf("Error Invalid input\n");
          attempts++;
        }   
    else
        {
            valid = 1;
            break;
        }
        
          if(attempts==3){
        printf("attempt completed try again\n");
        return;
    }
}

// phone number input
   attempts = 0 ;
    while (attempts <3){
    printf("Enter the Phone Number\n");
    scanf("%s",addressBook->contacts[index].phone);

    //validating the input
    if((addressBook->contacts[index].phone[0] != '6' &&
        addressBook->contacts[index].phone[0] != '7' &&
        addressBook->contacts[index].phone[0] != '8' &&
        addressBook->contacts[index].phone[0] != '9' )||
        strlen(addressBook->contacts[index].phone)!=10){
        printf("Invalid input Try again\n");
        attempts++;
        continue;
        }
        int duplicate=0;

        for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != index &&
            strcmp(addressBook->contacts[i].phone,
                   addressBook->contacts[index].phone) == 0)
                   {
            duplicate=1;
            break;
        }
    }
    if(duplicate){
        printf("Phone number is already existsTry again\n");
        attempts++;
    
    if(attempts==3){
        printf("attempt completed try again\n");
        return ;
}
                continue;
}
        break;
   
    }
 //Taking Email as input;
attempts =0;
valid=1;
while(attempts<3){

    printf("Enter the email\n");
    scanf(" %s",addressBook->contacts[index].email);
    valid=1;

    //validating the input

         char str[]=".com";
                if(strstr(addressBook->contacts[index].email,str)==NULL)
                {
                    printf("Invalid input Try again .com shoulde be present\n");
                    valid=0;
                }
                if (strchr(addressBook->contacts[index].email, '@') == NULL)
                {
                    printf("Invalid input: @ is missing\n");
                    valid = 0;
                    }
                    
                    if(addressBook->contacts[index].email[0]>='A'&& 
                       addressBook->contacts[index].email[0]<= 'Z')//str2[0] >='a'&&str[20]<='z')
                    {
                        printf("Invalid input first letter should be lowercase\n");
                        valid =0;
                    }

   //checking duplicate contact present  or not
    int duplicate=0;
    for (int i = 0;i<addressBook->contactCount; i++)
    {     
            if (i != index &&
                strcmp(addressBook->contacts[i].email,
                    addressBook->contacts[index].email) == 0)
                    {
                duplicate=1;
            }
    }
            if(duplicate){
                        printf("Email is already exists Try again\n");
                        valid =0;
                }

                if(valid==1)
                {
                    break;
                }
                attempts++;
            if(attempts ==3 ){
                        printf("Attempt completed Try again\n");
                        return;
                    }
                }
            
       printf("Contact Added Successfully");
       addressBook->contactCount++;
}


void searchContact(AddressBook *addressBook)
{
    matchcount=0;
    int valid =0;
   
    int attempts = 0;
   

    printf("\n1.Search by name\n2.Search by Phone number\n3.Search by email ID\n4.Exit");
    int choice;
    printf("\nEnter the choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
     case 1:
{
    char str[50];
    attempts = 0;
    matchcount = 0;
    valid = 0;

    while (attempts < 3)
    {
        printf("Enter the Name:\n");
        scanf(" %49[^\n]", str);

        if (str[0] >= '0' && str[0] <= '9')
        {
            printf("Error: Invalid input\n");
            attempts++;
        }
        else
        {
            valid = 1;
            break;
        }
    }

    if (valid == 0)
    {
        printf("Attempts completed. Try again later.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, str) == 0)
        {
            printf("\nContact found!\n");
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);

            index1[matchcount] = i;
            matchcount++;
        }
    }

    if (matchcount == 0)
    {
        printf("Contact not found!\n");
        return;
    }

    break;
}

        case 2:
        {
            char str1[20];

            while (attempts < 3)
            {
                printf("Enter the Phone Number:\n");
                scanf("%s", str1);

                if ((str1[0] != '6' && str1[0] != '7' &&
                     str1[0] != '8' && str1[0] != '9') ||
                    strlen(str1) != 10)
                {
                    printf("Invalid input. Try again.\n");
                    attempts++;
                }
                else
                {
                    valid = 1;
                    break;
                }
            }

            if (attempts == 3)
            {
                printf("Attempts completed. Try again later.\n");
                return ;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].phone, str1) == 0)
                {
                    printf("\nContact found!\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);

                    index1[matchcount] = i;
                    matchcount++;
                    //found = 1;
                }
            }
            break;
        }
        break;

        case 3:
        {
            char str2[50];

            while (attempts < 3)
            {
                printf("Enter the email:\n");
                scanf("%s", str2);

                if (strchr(str2, '@') == NULL ||
                    strstr(str2, ".com") == NULL)
                {
                    printf("Invalid input. Try again.\n");
                    attempts++;
                }
                else
                {
                    valid = 1;
                    break;
                }
            }

            if (attempts== 3)
            {
                printf("Attempts completed. Try again later.\n");
                return ;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].email, str2) == 0)
                {
                    printf("\nContact found!\n");
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);

                    index1[matchcount] = i;
                    matchcount++;
                    //found = 1;
                }
            }
            break;
        }

        case 4:
            printf("Exit the search.\n");
            return ;

        default:
            printf("Invalid choice.\n");
            return ;
    }

}


void editContact(AddressBook *addressBook)
{
    char search[50];
    int matchCount = 0;
    int searchChoice;

    // Search menu
    printf("\nSearch contact by:\n");
    printf("1. Name\n");
    printf("2. Phone number\n");
    printf("3. Email\n");
    printf("Enter your choice: ");

    if (scanf("%d", &searchChoice) != 1)
    {
        printf("Invalid choice\n");
        return;
    }

    // Take search input
    switch (searchChoice)
    {
        case 1:
            printf("Enter the name to search: ");
            scanf(" %[^\n]", search);
            break;

        case 2:
            printf("Enter the phone number to search: ");
            scanf("%s", search);
            break;

        case 3:
            printf("Enter the email to search: ");
            scanf("%s", search);
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    // Search for matching contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;

        switch (searchChoice)
        {
            case 1:
                if (strcmp(addressBook->contacts[i].name, search) == 0)
                    match = 1;
                break;

            case 2:
                if (strcmp(addressBook->contacts[i].phone, search) == 0)
                    match = 1;
                break;

            case 3:
                if (strcmp(addressBook->contacts[i].email, search) == 0)
                    match = 1;
                break;
        }

        if (match)
        {
            index1[matchCount] = i;
            matchCount++;

            printf("%d. %s %s %s\n",
                   matchCount,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }

    if (matchCount == 0)
    {
        printf("Contact not found\n");
        return;
    }

    // Select contact
    int choice = 1;

    if (matchCount > 1)
    {
        printf("Select contact to edit: ");

        if (scanf("%d", &choice) != 1 ||
            choice < 1 || choice > matchCount)
        {
            printf("Invalid choice\n");
            return;
        }
    }

    int index = index1[choice - 1];
    int field;

    printf("\n1. Edit name\n");
    printf("2. Edit phone\n");
    printf("3. Edit email\n");
    printf("Enter your choice: ");

    if (scanf("%d", &field) != 1)
    {
        printf("Invalid choice\n");
        return;
    }

    int valid = 0;
    int attempts = 0;
    char temp[50];

    switch (field)
    {
        case 1:
            attempts = 0;

            while (attempts < 3)
            {
                printf("Enter new name: ");
                scanf(" %[^\n]", temp);

                if (temp[0] >= '0' && temp[0] <= '9')
                {
                    printf("Invalid name\n");
                    attempts++;
                }
                else
                {
                    strcpy(addressBook->contacts[index].name, temp);
                    valid = 1;
                    break;
                }
            }
            break;

        case 2:
            attempts = 0;

            while (attempts < 3)
            {
                printf("Enter new phone: ");
                scanf("%s", temp);

                if (strlen(temp) != 10 ||
                    (temp[0] != '6' &&
                     temp[0] != '7' &&
                     temp[0] != '8' &&
                     temp[0] != '9'))
                {
                    printf("Invalid phone number\n");
                    attempts++;
                    continue;
                }

                int digitCheck = 1;

                for (int i = 0; i < 10; i++)
                {
                    if (temp[i] < '0' || temp[i] > '9')
                    {
                        digitCheck = 0;
                        break;
                    }
                }

                if (!digitCheck)
                {
                    printf("Phone number must contain only digits\n");
                    attempts++;
                    continue;
                }

                strcpy(addressBook->contacts[index].phone, temp);
                valid = 1;
                break;
            }
            break;

        case 3:
            attempts = 0;

            while (attempts < 3)
            {
                printf("Enter new email: ");
                scanf("%s", temp);

                if (strstr(temp, ".com") == NULL ||
                    strchr(temp, '@') == NULL ||
                    temp[0] < 'a' || temp[0] > 'z')
                {
                    printf("Invalid email\n");
                    attempts++;
                    continue;
                }

                strcpy(addressBook->contacts[index].email, temp);
                valid = 1;
                break;
            }
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    if (valid)
    {
        printf("Contact updated successfully\n");
    }
    else
    {
        printf("Maximum attempts completed\n");
    }
}



void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   
    searchContact(addressBook);

    // Step 1: Check whether any contact was found
    if (matchcount == 0)
    {
        return;
    }

    int index;

    // Step 2: If only one contact is found
    if (matchcount == 1)
    {
        index = index1[0];
    }
    // Step 3: If multiple contacts are found
    else
    {
        int selected;

        printf("\nMultiple contacts found:\n");

        for (int i = 0; i < matchcount; i++)
        {
            printf("%d. %s | %s | %s\n",
                   i + 1,
                   addressBook->contacts[index1[i]].name,
                   addressBook->contacts[index1[i]].phone,
                   addressBook->contacts[index1[i]].email);
        }

        printf("Enter the serial number to delete: ");
        scanf("%d", &selected);

        if (selected < 1 || selected > matchcount)
        {
            printf("Invalid selection.\n");
            return;
        }

        index = index1[selected - 1];
    }

    // Step 4: Shift contacts left
    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] =
            addressBook->contacts[i + 1];
    }

    // Step 5: Reduce contact count
    addressBook->contactCount--;
    

    printf("Contact deleted successfully.\n");
}


