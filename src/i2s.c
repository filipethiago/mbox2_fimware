#include "i2s.h"
#include "stm32f4xx_hal.h"

// Handle do I2S e DMA
I2S_HandleTypeDef hi2s2;
DMA_HandleTypeDef hdma_spi2_tx;
DMA_HandleTypeDef hdma_spi2_rx;

// Buffers de áudio
uint16_t i2s_rx_buffer[I2S_BUFFER_SIZE] = {0};
uint16_t i2s_tx_buffer[I2S_BUFFER_SIZE] = {0};

void i2s_init(void)
{
    // Habilita relógio SPI2
    __HAL_RCC_SPI2_CLK_ENABLE();

    // Configura I2S2 para full duplex master (TX e RX)
    hi2s2.Instance = SPI2;
    hi2s2.Init.Mode = I2S_MODE_MASTER_FULLDUPLEX;  // Full duplex
    hi2s2.Init.Standard = I2S_STANDARD_PHILIPS;
    hi2s2.Init.DataFormat = I2S_DATAFORMAT_24B;
    hi2s2.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
    hi2s2.Init.AudioFreq = I2S_AUDIOFREQ_48K;
    hi2s2.Init.CPOL = I2S_CPOL_LOW;
    hi2s2.Init.ClockSource = I2S_CLOCK_PLL;

    if (HAL_I2S_Init(&hi2s2) != HAL_OK)
    {
        // Tratar erro
        while(1);
    }

    // Configurar DMA para TX e RX (normalmente feito via CubeMX, aqui exemplo básico)
    // Configurações DMA devem ser feitas no arquivo HAL_MspInit ou diretamente aqui

    // Ative as interrupções DMA para TX e RX e configure prioridades aqui

    // Iniciar as transferências DMA para RX e TX
    i2s_start_rx();
    i2s_start_tx();
}

void i2s_start_rx(void)
{
    // Inicia recepção via DMA
    if (HAL_I2S_Receive_DMA(&hi2s2, i2s_rx_buffer, I2S_BUFFER_SIZE) != HAL_OK)
    {
        // Erro de recepção
        while(1);
    }
}

void i2s_start_tx(void)
{
    // Inicia transmissão via DMA
    if (HAL_I2S_Transmit_DMA(&hi2s2, i2s_tx_buffer, I2S_BUFFER_SIZE) != HAL_OK)
    {
        // Erro de transmissão
        while(1);
    }
}

// Callbacks que devem ser ligados nas rotinas de interrupção DMA
void i2s_rx_complete_callback(void)
{
    // Chamado quando a recepção via DMA estiver completa
    // Aqui pode-se processar dados recebidos do ADC ou sinalizar buffer pronto
}

void i2s_tx_complete_callback(void)
{
    // Chamado quando a transmissão via DMA estiver completa
    // Aqui pode-se preparar o próximo buffer para enviar ao DAC
}
