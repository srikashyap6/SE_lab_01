#include <string.h>
#include <ctype.h>
#include "student.h"


int isValidName(char *name) 
{
    for (int i = 0; name[i] != '\0'; i++) 
    {
        if (!isalpha(name[i]) && name[i] != ' ' && name[i] != '\r' && name[i] != '\n') 
        {
            return 0; 
        }
    }
    return 1;
}


int isValidRoll(char *roll) 
{
    for (int i = 0; roll[i] != '\0'; i++) 
    {
        if (!isalnum(roll[i])) 
        {
            return 0; 
        }
    }
    return 1;
}


int isDuplicate(char *roll, char seenRolls[][15], int count) 
{
    for (int i = 0; i < count; i++) 
    {
        if (strcmp(seenRolls[i], roll) == 0) 
        {
            return 1; 
        }
    }
    return 0;
}
