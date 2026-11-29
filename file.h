#ifndef FILE_H
#define FILE_H

#include "contact.h"
//need to pass addres of structure
void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif
