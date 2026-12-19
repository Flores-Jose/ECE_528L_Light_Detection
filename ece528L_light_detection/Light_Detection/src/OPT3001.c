#include "../inc/OPT3001.h"

typedef enum
{
    RESULT          = 0x00,
    CONFIG          = 0x01,
    LOW_LIMIT       = 0x02,
    HIGH_LIMIT      = 0x03,
    MANUFACTURER_ID = 0x7E,
    DEVICE_ID       = 0x7F
} OPT3001_Commands;

typedef union
{
    struct
    {
        uint8_t FaultCount:                 2;
        uint8_t MaskExponent:               1;
        uint8_t Polarity:                   1;
        uint8_t Latch:                      1;
        uint8_t FlagLow:                    1;
        uint8_t FlagHigh:                   1;
        uint8_t ConversionReady:            1;
        uint8_t OverflowFlag:               1;
        uint8_t ModeOfConversionOperation:  2;
        uint8_t ConversionTime:             1;
        uint8_t RangeNumber:                4;
    };
    uint16_t RawData;
} OPT3001_Config;

OPT3001_Config Read_Sensor_Configuration;

static void OPT3001_Write_Data(OPT3001_Commands command)
{
    EUSCI_B1_I2C_Send_Multiple_Bytes(OPT3001_ADDRESS,
                                     (uint8_t *)&command, 1);
}

static void OPT3001_Read_Data(uint16_t *data)
{
    uint8_t buffer[2];

    EUSCI_B1_I2C_Receive_Multiple_Bytes(OPT3001_ADDRESS, buffer, 2);
    *data = (uint16_t)buffer[1] | ((uint16_t)buffer[0] << 8);
}

static OPT3001_Result OPT3001_Read_Register(OPT3001_Commands command)
{
    OPT3001_Result result;

    OPT3001_Write_Data(command);
    OPT3001_Read_Data(&result.RawData);
    return result;
}

static void OPT3001_Write_Register(uint8_t register_address,
                                   uint16_t register_data)
{
    uint8_t buffer[] = {
        register_address,
        (uint8_t)((register_data >> 8) & 0xFF),
        (uint8_t)(register_data & 0xFF)
    };

    EUSCI_B1_I2C_Send_Multiple_Bytes(OPT3001_ADDRESS, buffer, sizeof(buffer));
    Clock_Delay1ms(10);
}

static void OPT3001_Write_Configuration(OPT3001_Config config)
{
    OPT3001_Write_Register(CONFIG, config.RawData);
}

static OPT3001_Config OPT3001_Read_Configuration(void)
{
    OPT3001_Config config;

    OPT3001_Write_Data(CONFIG);
    OPT3001_Read_Data(&config.RawData);
    return config;
}

void OPT3001_Init(void)
{
    OPT3001_Config new_config;

    P4->SEL0 &= ~0x24;
    P4->SEL1 &= ~0x24;

    P4->DIR &= ~0x04;
    P4->REN |= 0x04;
    P4->OUT |= 0x04;

    P4->DIR |= 0x20;
    P4->OUT |= 0x20;
    Clock_Delay1ms(1);

    new_config.RawData = 0;
    new_config.RangeNumber = 0xC;
    new_config.ConversionTime = 0;
    new_config.Latch = 1;
    new_config.ModeOfConversionOperation = 3;

    OPT3001_Write_Configuration(new_config);
    Read_Sensor_Configuration = OPT3001_Read_Configuration();
}

OPT3001_Result OPT3001_Read_Light(void)
{
    return OPT3001_Read_Register(RESULT);
}
