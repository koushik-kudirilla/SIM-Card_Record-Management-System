// General functions

void fileErrorMessage(const char *file_name)
{
    printf("Error: Unable to access the file '%s'.\n", file_name);
    system("pause");
}

void memoryAllocationErrorMessage()
{
    printf("Error: Memory allocation failed\n. Please check your system resources.\n");
    system("pause");
}

void simCardGenerationHeader()
{
    system("cls");
    printf("--------SIM CARD GENERATION--------\n\n");
}
