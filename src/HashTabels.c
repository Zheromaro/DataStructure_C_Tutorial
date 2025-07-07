


int hash(char *string)
{
    int i = 0, hashNumber= 0;
    for (i = 0 ; string[i] != '\0' ; i++)
    {
        hashNumber += string[i];
    }
    hashNumber %= 100;
    return hashNumber;
}