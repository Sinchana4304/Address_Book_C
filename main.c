#include <stdio.h>
#include "contact.h"

int main() {
    int user_choice;
    AddressBook A1;
    initialize(&A1);
    do
    {
    printf("\nAddressbook Menu:\n");
    printf("1. Create Contact\n");
    printf("2. Search Contact\n");
    printf("3. Edit Contact\n");
    printf("4. Delete Contact\n");
    printf("5. List all Contact\n");
    printf("6. Save Contact\n");
    printf("7. Exit Addressbook\n");

    printf("Enter your choice: ");
    scanf("%d",&user_choice);
   printf("\n");
    switch(user_choice)
    {
        case 1:
          printf("Selected Create Contact\n");
          createContact(&A1);
          break;

        case 2:
          printf("Selected Search Contact\n");
          searchContact(&A1);
          break;

        case 3:
          printf("Selected Edit Contact\n"); 
          editContact(&A1);
          break;

        case 4:
          printf("Selected Delete Contact\n");
          deleteContact(&A1);
          break;

        case 5:
          printf("Selected List Contact\n");
          listContacts(&A1);
          break;

        case 6:
          printf("Selected Save Contact\n");
          saveContactsToFile(&A1);
          break;

        case 7:
          printf("Application Exited\n");
          break;
          
        default:
        
           printf("Invalid Choice\n");
           printf("Enter Again\n");
           break;
    
        }
           
    }while(user_choice!=7);
    

    return 0;
}
