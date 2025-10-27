/**
  ******************************************************************************
  * @file    tpm300a.c
  * @brief   TPM-300A V2.2 air quality sensor driver - Based on official manual
  *          Three-in-one sensor: TVOC + CH2O(HCHO) + CO2
  *          Uses USART3 (PC11) to receive data at 9600 baud
  ******************************************************************************
  * Data Frame Format (9 bytes) - From TPM-300A V2.2 Official Manual:
  *   Byte 0 (B1): Module Address 1 (0x2C fixed)
  *   Byte 1 (B2): Module Address 2 (0xE4 fixed)
  *   Byte 2 (B3): TVOC High byte
  *   Byte 3 (B4): TVOC Low byte
  *   Byte 4 (B5): CH2O High byte (Formaldehyde)
  *   Byte 5 (B6): CH2O Low byte
  *   Byte 6 (B7): CO2 High byte
  *   Byte 7 (B8): CO2 Low byte
  *   Byte 8 (B9): Checksum (sum of bytes 0-7, low 8 bits)
  *
  * Data Calculation (from manual):
  *   TVOC (mg/m³) = ((B3 << 8) | B4) * 0.001
  *   CH2O (mg/m³) = ((B5 << 8) | B6) * 0.001
  *   CO2  (ppm)   = ((B7 << 8) | B8) * 1
  *
  * Example: 2C E4 00 0A 00 03 01 68 86
  *   TVOC = (0x00 << 8 | 0x0A) * 0.001 = 0.010 mg/m³
  *   CH2O = (0x00 << 8 | 0x03) * 0.001 = 0.003 mg/m³
  *   CO2  = (0x01 << 8 | 0x68) = 360 ppm
  ******************************************************************************
  */

#include "tpm300a.h"
#include <string.h>

/* TPM-300A handle */
TPM300A_HandleTypeDef htpm300a;

/* Module address according to manual */
#define TPM300A_ADDR1  0x2C  // Fixed module address byte 1
#define TPM300A_ADDR2  0xE4  // Fixed module address byte 2

/**
  * @brief  Initialize TPM-300A sensor driver
  * @retval None
  */
void TPM300A_Init(void)
{
    // Initialize TPM-300A handle
    htpm300a.state = READ_TPM300A_HEADER;
    htpm300a.cnt = 0;
    htpm300a.tvoc = 0.0f;
    htpm300a.ch2o = 0.0f;
    htpm300a.co2 = 0;
    memset(htpm300a.buffer, 0, sizeof(htpm300a.buffer));
    
    extern void u1_printf(char *fmt,...);
    u1_printf("\r\n========================================\r\n");
    u1_printf("[TPM300A] Driver Init - V2.2 Manual\r\n");
    u1_printf("[TPM300A] UART: USART3 (PC11-RX)\r\n");
    u1_printf("[TPM300A] Baud: 9600 bps\r\n");
    u1_printf("[TPM300A] Format: 9 bytes\r\n");
    u1_printf("[TPM300A] Header: 0x2C 0xE4\r\n");
    u1_printf("========================================\r\n");
}

/**
  * @brief  Parse one byte received from TPM-300A sensor
  * @param  byte: Received byte from UART
  * @retval None
  * @note   This function should be called from UART RX interrupt callback
  *         Format based on TPM-300A V2.2 official manual (9 bytes)
  */
void TPM300A_ParseByte(uint8_t byte)
{
    extern void u1_printf(char *fmt,...);
    static uint32_t byte_count = 0;  // Total bytes received for debugging
    static uint32_t last_debug = 0;
    static uint8_t first_byte_received = 0;
    static uint8_t debug_buffer[100];
    static uint8_t debug_idx = 0;
    uint8_t checksum;
    uint16_t tvoc_raw;
    uint16_t hcho_raw;
    uint16_t eco2_raw;
    uint8_t i;
    
    byte_count++;
    
    // Debug: show first byte received
    if(first_byte_received == 0)
    {
        first_byte_received = 1;
        u1_printf("[TPM300A] First byte received: 0x%02X\r\n", byte);
    }
    
    // Collect bytes for debugging (show every 20 bytes)
    debug_buffer[debug_idx++] = byte;
    if(debug_idx >= 20)
    {
        u1_printf("[TPM300A] Raw bytes (%u total): ", byte_count);
        for(i = 0; i < 20; i++)
        {
            u1_printf("%02X ", debug_buffer[i]);
        }
        u1_printf("\r\n");
        debug_idx = 0;
    }
    
    switch(htpm300a.state)
    {
        case READ_TPM300A_HEADER:
            // Check if this is the first header byte (0x2C)
            if(byte == TPM300A_ADDR1)
            {
                htpm300a.buffer[0] = byte;
                htpm300a.state = READ_TPM300A_DATA;
                htpm300a.cnt = 1;
            }
            else
            {
                // Debug: show what we're receiving if not header
                if(byte_count - last_debug > 50)  // Print every 50 bytes
                {
                    u1_printf("[TPM300A] Waiting for 0x2C (got 0x%02X, count=%u)\r\n", 
                             byte, byte_count);
                    last_debug = byte_count;
                }
            }
            break;
            
        case READ_TPM300A_DATA:
            htpm300a.buffer[htpm300a.cnt] = byte;
            htpm300a.cnt++;
            
            // Check second header byte (0xE4)
            if(htpm300a.cnt == 2)
            {
                if(byte != TPM300A_ADDR2)
                {
                    // Invalid second byte, reset
                    u1_printf("[TPM300A] Invalid addr2: 0x%02X (expect 0xE4)\r\n", byte);
                    memset(htpm300a.buffer, 0, sizeof(htpm300a.buffer));
                    htpm300a.state = READ_TPM300A_HEADER;
                    htpm300a.cnt = 0;
                    return;
                }
            }
            
            // According to manual: 9 bytes total (0x2C, 0xE4, 6 data bytes, checksum)
            if(htpm300a.cnt == 8)  // Received bytes 0-7, next is checksum
            {
                htpm300a.state = READ_TPM300A_CHECKSUM;
            }
            break;
            
        case READ_TPM300A_CHECKSUM:
            htpm300a.buffer[htpm300a.cnt] = byte;
            htpm300a.cnt = 0;
            
            // Print received 9-byte packet
            u1_printf("[TPM300A] RX: ");
            for(i = 0; i < 9; i++)
            {
                u1_printf("%02X ", htpm300a.buffer[i]);
            }
            u1_printf("\r\n");
            
            // Calculate checksum: sum of bytes 0-7, take low 8 bits (according to manual)
            checksum = 0;
            for(i = 0; i < 8; i++)
            {
                checksum += htpm300a.buffer[i];
            }
            
            u1_printf("[TPM300A] Checksum: calc=0x%02X recv=0x%02X ", checksum, htpm300a.buffer[8]);
            
            // Verify checksum
            if(checksum == htpm300a.buffer[8])
            {
                u1_printf("OK\r\n");
                
                // Extract data according to official manual format:
                // B1=0x2C, B2=0xE4 (module address)
                // B3-B4: TVOC (unit: 0.001 mg/m³)
                tvoc_raw = (htpm300a.buffer[2] << 8) | htpm300a.buffer[3];
                htpm300a.tvoc = tvoc_raw * 0.001f;
                
                // B5-B6: CH2O/HCHO (unit: 0.001 mg/m³)
                hcho_raw = (htpm300a.buffer[4] << 8) | htpm300a.buffer[5];
                htpm300a.ch2o = hcho_raw * 0.001f;
                
                // B7-B8: CO2 (unit: 1 ppm)
                eco2_raw = (htpm300a.buffer[6] << 8) | htpm300a.buffer[7];
                htpm300a.co2 = eco2_raw;
            }
            else
            {
                u1_printf("FAIL\r\n");
            }
            
            // Clear buffer and reset state
            memset(htpm300a.buffer, 0, sizeof(htpm300a.buffer));
            htpm300a.state = READ_TPM300A_HEADER;
            break;
            
        default:
            htpm300a.state = READ_TPM300A_HEADER;
            htpm300a.cnt = 0;
            break;
    }
}

/**
  * @brief  Get current TVOC value
  * @retval TVOC value in mg/m³
  */
float TPM300A_GetTVOC(void)
{
    return htpm300a.tvoc;
}

/**
  * @brief  Get current CH2O (Formaldehyde) value
  * @retval CH2O value in mg/m³
  */
float TPM300A_GetCH2O(void)
{
    return htpm300a.ch2o;
}

/**
  * @brief  Get current CO2 value
  * @retval CO2 value in PPM
  */
uint16_t TPM300A_GetCO2(void)
{
    return htpm300a.co2;
}

