#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    printf("\n%-25s %-15s %-30s\n", "Name", "Phone", "Email");
    printf("--------------------------------------------------------------------------\n");

    for(int i = 0;i<addressBook->contactCount;i++)
    {
        //used width and left allign criteria here
        printf("%-25s %-15s %-30s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }
    printf("\n........................................................................\n");
}

void initialize(AddressBook *addressBook)
 {
    //initialize address book with dummy contacts
   // populateAddressBook(addressBook);
    // loading real saved contacts 
    loadContactsFromFile(addressBook);

    //not loading dummy contacts
    //if (addressBook->contactCount == 0)
   // {
        //populateAddressBook(addressBook);
    //}

  }

void saveAndExit(AddressBook *addressBook) {
}

void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    /* logic to create a Contacts */
    int index = addressBook->contactCount;

    printf("Enter the contact name: ");
    scanf(" %49[^\n]", addressBook->contacts[index].name);

    //Phone validation:exactly 10 digits
    while (1)
    {
        printf("Enter phone: ");
        scanf(" %[^\n]", addressBook->contacts[index].phone);

        int valid = 1;
        int len = strlen(addressBook->contacts[index].phone);

        if (len != 10)
        {
            valid = 0;
        }
        else
        {
            for (int i = 0; i < len; i++)
            {
                char c = addressBook->contacts[index].phone[i];
                if (c < '0' || c > '9') 
                {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid)
        {
            break;   // phone valid, we can exit this loop
        }

        printf("Invalid phone number. It must be exactly 10 digits.\n");
        printf("\n.........................................................\n");
    }

    // Email validation: it should ccontain '@' and ".com" after it 
    while (1)
    {
        printf("Enter email: ");
        scanf(" %49[^\n]", addressBook->contacts[index].email);

        char *atSign = strchr(addressBook->contacts[index].email, '@');
        char *dotCom = strstr(addressBook->contacts[index].email, ".com");

        if (atSign != NULL && dotCom != NULL && dotCom > atSign)
        {
            break;   // valid email, we can exit this loop
        }

        printf("Invalid email. It must contain '@' and end with '.com' after it.\n");
        printf("\n.........................................................\n");
    }

    addressBook->contactCount++;

    printf("Contact added successfully!\n");
    printf("\n");
}


void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    /* searching existing contact based on name or phone 
       or email and print complete contact details */

    int choice;
    char var[50];       // variable to store input - name/phone/email
    int found;          // check if contact was found
    int tryAgain;       // 1 = yes, 0 = no

    while (1)   // outer loop: keeps the whole search flow going til user quits by choosing
    {
        found = 0;   

        // keep asking until a valid choice 1, 2, or 3 is entered
        while (1)
        {
            printf("\nSearch by:\n1. Name\n2. Phone\n3. Email\n");
            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            if (choice == 1 || choice == 2 || choice == 3)
            {
                break;  
            }

            printf("Invalid choice. Please try again.\n");
            printf("\n.........................................................\n");
        }

        //choose respective options based on choice
        switch (choice)
        {
            case 1:
                printf("Enter name to search: ");
                scanf(" %49[^\n]", var);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(var, addressBook->contacts[i].name) == 0)
                    {
                        printf("Contact found.\n");
                        printf("Name:%s\n Phone:%s\n E-mail:%s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);
                        printf("\n.........................................................\n");
                        found = 1;
                    }
                }
                break;

            case 2:
                printf("Enter phone to search: ");
                scanf(" %19[^\n]", var);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(var, addressBook->contacts[i].phone) == 0)
                    {
                        printf("Contact found.\n");
                        printf("Name:%s\nPhone:%s\nE-mail:%s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);
                        printf("\n.........................................................\n");
                        found = 1;
                    }
                }
                break;

            case 3:
                printf("Enter email to search: ");
                scanf(" %49[^\n]", var);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(var, addressBook->contacts[i].email) == 0)
                    {
                        printf("Contact found.\n");
                        printf("Name:%s\nPhone:%s\n E-mail:%s\n",
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);
                        printf("\n.........................................................\n");
                        found = 1;
                    }
                }
                break;
        }

        // 6. if contact found, going back to the main menu
        if (found)
        {
            return;
        }

        // 7. if contact not found, asking user whether to try again or not
        printf("Contact not found.\n");
        printf("Do you want to try again?\n1. Yes\n0. No\n");
        printf("Enter your choice: ");
        scanf("%d", &tryAgain);

        if (tryAgain == 0)
        {
            return;   // 0: go back to main menu
        }
        // if tryAgain == 1, outer while(1) loops back,
        // showing Search by: 1. Name 2. Phone 3. Email again
    }
}



void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact 

    1. search for contact based on whether name/ph/mail
    2. if contact found
        read new data
        store in the addressbook
    */

    int choice;
    char var[50];
    int found;
    int tryAgain;   // 1 = yes, 0 = no

    while (1)   //keeps the whole edit flow going til user quits choosing
    {
        found = 0;   

        // 1. keep asking until a valid choice 1, 2, or 3 is entered by user
        while (1)
        {
            printf("\nSearch contact to edit by:\n1. Name\n2. Phone\n3. Email\n");
            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            if (choice == 1 || choice == 2 || choice == 3)
            {
                break;   // valid choice enter,  exit loop
            }

            printf("Invalid choice. Please try again.\n");
            printf("\n.........................................................\n");
        }

        printf("Enter details to edit: ");
        scanf(" %49[^\n]", var);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int match = 0;

            switch (choice)
            {
                case 1:
                    match = (strcmp(var, addressBook->contacts[i].name) == 0);
                    break;
                case 2:
                    match = (strcmp(var, addressBook->contacts[i].phone) == 0);
                    break;
                case 3:
                    match = (strcmp(var, addressBook->contacts[i].email) == 0);
                    break;
            }

            if (match)
            {
                found = 1;

                printf("Contact found:\n");
                printf("Name: %s\nPhone:%s\nE-mail:%s\n",
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
                printf("\n");

                printf("Enter new name: ");
                scanf(" %[^\n]", addressBook->contacts[i].name);

                printf("Enter new phone: ");
                scanf(" %[^\n]", addressBook->contacts[i].phone);

                printf("Enter new email: ");
                scanf(" %[^\n]", addressBook->contacts[i].email);

                printf("Contact updated successfully!\n");
                printf("\n.........................................................\n");
                break;  
            }
        }

        // if contact found and edited, go back to main menu
        if (found)
        {
            return;
        }

        // if contact not found, ask whether to try again
        printf("Contact not found.\n");
        printf("Do you want to try again?\n1. Yes\n0. No\n");
        printf("Enter your choice: ");
        scanf("%d", &tryAgain);

        if (tryAgain == 0)
        {
            return;   // 0 -> go back to main menu
        }
        // if tryAgain == 1, outer while(1) loops back,
        // showing Search contact to edit by: 1. Name 2. Phone 3. Email again
    }
}


void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    /*
    1. search contact based on name/ph/mail
    2. if contact is found delete it
        the next contact details should overwritten 
    to delete contact in 1st ind,
     copy contact in 2nd ind to 1st
     copy contact in 3rd to 2nd
     ...... next index cont copy to previous position

    contactCount--;
    */

    int choice;
    char var[50];
    int found;
    int tryAgain;   // 1 = yes, 0 = no

    while (1)   //keeps the whole delete flow going til user quits by choosing option
    {
        found = 0;   // reset for each attempt

        // keep asking until a valid choice 1, 2, or 3 is entered
        while (1)
        {
            printf("\nSearch contact to delete by:\n1. Name\n2. Phone\n3. Email\n");
            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            if (choice == 1 || choice == 2 || choice == 3)
            {
                break;   // valid choice entered, exit the loop
            }

            printf("Invalid choice. Please try again.\n");
            printf("\n.........................................................\n");
        }

        printf("Enter details to delete: ");
        scanf(" %49[^\n]", var);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int match = 0;

            switch (choice)
            {
                case 1:
                    match = (strcmp(var, addressBook->contacts[i].name) == 0);
                    break;
                case 2:
                    match = (strcmp(var, addressBook->contacts[i].phone) == 0);
                    break;
                case 3:
                    match = (strcmp(var, addressBook->contacts[i].email) == 0);
                    break;
            }

            if (match)
            {
                found = 1;

                printf("Contact found and will be deleted:\n");
                printf("Name: %sPhone: %s E-mail: %s\n",
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);

                // shift every contact after index i back by one position
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }

                addressBook->contactCount--;

                printf("Contact deleted successfully!\n");
                printf("\n.........................................................\n");
                break; 
            }
        }

        // if contact found and deleted, go back to main menu
        if (found)
        {
            return;
        }

        // if contact not found, ask whether to try again
        printf("Contact not found.\n");
        printf("Do you want to try again?\n1. Yes\n0. No\n");
        printf("Enter your choice: ");
        scanf("%d", &tryAgain);

        if (tryAgain == 0)
        {
            return;   // 0 -> go back to main menu
        }
        // if tryAgain == 1, outer while(1) loops back,
        // showing Search contact to delete by: 1. Name 2. Phone 3. Email again
    }
}
