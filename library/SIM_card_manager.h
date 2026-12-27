// Generates and displays SIM Cards.

void simCardManager()
{
	srand(time(NULL));
	while (1)
	{
		showMainMenu();
	}
}

void showMainMenu()
{
	system("cls");
	printf("1. Generate SIM Cards\n");
	printf("2. Display All SIM Cards\n");
	printf("3. Exit\n");
	printf("Enter your choice: ");
	int choice;
	scanf("%d", &choice);
	switch (choice)
	{
		case 1:
			generateSIMCards();
			break;
		case 2:
			displayAllSIMCardRecords();
			break;
		case 3:
			exit(0);
		default:
			printf("Invalid choice! Please try again.\n");
			system("pause");
	}
}

int chooseServiceProvider(SIMCard *sim_card)
{
	system("cls");
	printf("--------SERVICE PROVIDER MENU--------\n\n");
	printf("Username: %s\n", sim_card->username);
	printf("Select a service provider:\n");
	printf("1. %s\n", Service_Provider_1);
	printf("2. %s\n", Service_Provider_2);
	printf("3. %s\n", Service_Provider_3);
	printf("Enter your choice: ");
	int service_provider_choice;
	scanf("%d", &service_provider_choice);
	switch (service_provider_choice)
	{
		case 1:
			strcpy(sim_card->service_provider, Service_Provider_1);
			break;
		case 2:
			strcpy(sim_card->service_provider, Service_Provider_2);
			break;
		case 3:
			strcpy(sim_card->service_provider, Service_Provider_3);
			break;
		default:
			printf("Invalid choice! Please try again.\n");
			system("pause");
			return 1;
	}
	return 0;
}

void generateSIMCardId(SIMCard *sim_card)
{
    static int id = 0;
    if (id == 0)
    {
        FILE *sim_card_records = fopen(SIM_CARD_RECORDS_FILE_PATH, "rb");
        if (sim_card_records != NULL)
        {
            fseek(sim_card_records, 0, SEEK_END);
            long file_position = ftell(sim_card_records) - sizeof(SIMCard);
            if (file_position >= 0)
            {
                SIMCard last_sim_card;
                fseek(sim_card_records, file_position, SEEK_SET);
                if (fread(&last_sim_card, sizeof(SIMCard), 1, sim_card_records) == 1)
                {
                    id = atoi(last_sim_card.SIMCardId);
                }
            }
            fclose(sim_card_records);
        }
    }
    id++;
    snprintf(sim_card->SIMCardId, sizeof(sim_card->SIMCardId), "%0*d", SIM_CARD_ID_LENGTH, id);
}

void generateSIMCards()
{
	FILE *phone_number_records = fopen(PHONE_NUMBERS_FILE_PATH, "a+");
	if (phone_number_records == NULL)
	{
		fileErrorMessage("phone_number_records");
		return;
	}
	FILE *sim_card_records = fopen(SIM_CARD_RECORDS_FILE_PATH, "ab+");
	if (sim_card_records == NULL)
	{
		fileErrorMessage("sim_card_records");
		fclose(phone_number_records);
		return;
	}
	fseek(sim_card_records, 0, SEEK_END);
	long sim_card_file_position = ftell(sim_card_records); // Stores the current position in the sim_card_records file to display newly generated records later.
	simCardGenerationHeader();
	int sim_cards_count, sim_cards_counter, digit_counter;
	printf("Enter the count of the SIM's to be generated: ");
	scanf("%d", &sim_cards_count);
	if (sim_cards_count <= 0)
	{
		printf("Invalid count! Please enter a positive integer.\n");
		system("pause");
		fclose(phone_number_records);
		fclose(sim_card_records);
		return;
	}
	SIMCard sim_card;
	char phone_number[PHONE_NUMBER_LENGTH + 1];
	sim_cards_counter = 0;
	while (sim_cards_counter < sim_cards_count)
	{
		simCardGenerationHeader();
		sim_card = (SIMCard){ "", "", "", "" };
		generateSIMCardId(&sim_card);
		printf("Enter username %d of %d: ", sim_cards_counter + 1, sim_cards_count);
		getchar();
		fgets(sim_card.username, sizeof(sim_card.username), stdin);
		sim_card.username[strcspn(sim_card.username, "\n")] = '\0';
		int selection_status = 1;
		while (selection_status != 0)
		{
			selection_status = chooseServiceProvider(&sim_card);
		}
		phone_number[0] = '6' + rand() % 4;
	    for (digit_counter = 1; digit_counter < PHONE_NUMBER_LENGTH; digit_counter++)
	    {
			phone_number[digit_counter] = '0' + rand() % 10;
	    }
	    phone_number[PHONE_NUMBER_LENGTH] = '\0';
	    char full_phone_number[FULL_PHONE_NUMBER_LENGTH];
	    snprintf(full_phone_number, sizeof(full_phone_number), "%s%s", COUNTRY_CODE, phone_number);
	    if (!checkDuplicate(full_phone_number, phone_number_records))
	    {
	        strcpy(sim_card.phone_number, full_phone_number);
	        fseek(sim_card_records, 0, SEEK_END);
			fseek(phone_number_records, 0, SEEK_END);
			if (fprintf(phone_number_records, "%s\n", full_phone_number) < 0)
			{
			    fileErrorMessage("phone_number_records");
			    fclose(phone_number_records);
			    fclose(sim_card_records);
			    return;
			}
			if (fwrite(&sim_card, sizeof(SIMCard), 1, sim_card_records) != 1)
			{
				fileErrorMessage("sim_card_records");
				fclose(phone_number_records);
				fclose(sim_card_records);
				return;
			}
			sim_cards_counter++;
	    }
	}
	fclose(phone_number_records);
	fclose(sim_card_records);
	simCardGenerationHeader();
	printf("Successfully generated %d SIM cards:\n\n", sim_cards_count);
	displaySIMCardRecords(sim_card_file_position);
}

int checkDuplicate(char phone_number[], FILE *phone_number_records)
{
    char existing_number[FULL_PHONE_NUMBER_LENGTH + 1]; // Stores a phone number, newline, and null terminator.
    rewind(phone_number_records);
    while (fgets(existing_number, sizeof(existing_number), phone_number_records) != NULL)
    {
        existing_number[strcspn(existing_number, "\n")] = '\0';
        if (strcmp(phone_number, existing_number) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void displaySIMCardRecords(long file_position)
{
    FILE *sim_card_records = fopen(SIM_CARD_RECORDS_FILE_PATH, "rb");
    if (sim_card_records == NULL)
    {
        fileErrorMessage("sim_card_records");
        return;
    }
    fseek(sim_card_records, file_position, SEEK_SET);
    SIMCard sim_card;
	while (fread(&sim_card, sizeof(SIMCard), 1, sim_card_records) == 1)
    {
    	printf("SIM Card Id: %s\n", sim_card.SIMCardId);
		printf("Username: %s\n", sim_card.username);
		printf("Service Provider: %s\n", sim_card.service_provider);
		printf("Phone Number: %s\n\n", sim_card.phone_number);
    }
    system("pause");
    fclose(sim_card_records);
}

void displayAllSIMCardRecords()
{
    system("cls");
    printf("--------SIM CARD RECORDS--------\n\n");
    displaySIMCardRecords(0);
}
