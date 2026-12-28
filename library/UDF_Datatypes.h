// User-Defined-DataTypes

// SIM Card
typedef struct {
    char SIMCardId[SIM_CARD_ID_LENGTH+1];
    char username[USER_NAME_LENGTH+1];
    char service_provider[SERVICE_PROVIDER_LENGTH+1];
    char phone_number[FULL_PHONE_NUMBER_LENGTH];
} SIMCard;
