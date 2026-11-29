#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");

    if (fp == NULL)
    {
        printf("Could not open contacts.txt file.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved to file successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "r");

    addressBook->contactCount = 0;   

    if (fp == NULL)
    {
        printf("contacts.txt file notfound.\n");
        return;
    }

    int i = 0;
    while (i < MAX_CONTACTS &&
           fscanf(fp, " %49[^,],%19[^,],%49[^\n]",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email) == 3)
    {
        i++;
    }

    addressBook->contactCount = i;

    fclose(fp);
    printf("Loaded %d contact(s) from file.\n", addressBook->contactCount);
}