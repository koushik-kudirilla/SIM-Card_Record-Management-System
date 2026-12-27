// user-defined function declarations

void simCardManager();
void showMainMenu();
int chooseServiceProvider(SIMCard *sim_card);
void generateSIMCardId(SIMCard *sim_card);
void generateSIMCards();
int checkDuplicate(char phone_number[], FILE *targetFile);
void displaySIMCardRecords(long file_position);
void displayAllSIMCardRecords();
void fileErrorMessage(const char *file_name);
void memoryAllocationErrorMessage();
void simCardGenerationHeader();
