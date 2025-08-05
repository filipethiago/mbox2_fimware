#include "stm32f4xx_hal.h"
#include "tusb.h"
#include "main.h"
#include "codec.h"

// Protótipos
void SystemClock_Config(void);
void Error_Handler(void);
void MX_GPIO_Init(void);
void MX_USB_DEVICE_Init(void);

int main(void)
{
    // Inicializa HAL
    HAL_Init();

    // Configura o clock do sistema
    SystemClock_Config();

    // Inicializa GPIO (LED onboard etc)
    MX_GPIO_Init();

    // Inicializa USB (TinyUSB)
    MX_USB_DEVICE_Init();

    // Inicializa I2C1 (para comunicação com codecs)
    MX_I2C1_Init();

    // Inicializa I2S3 (para transmissão/recepção de áudio) 
    MX_I2S3_Init();      

    // Inicia fluxo de áudio (looping ou DMA)
 Audio_Start();                   
    
    // Inicializa o codec CS5361 e CS4392
    Codec_Init();                      

    // Loop principal
    while (1)
    {
        // Executa tarefas USB TinyUSB
        tud_task();
        
        // Processa o áudio (pode ser por DMA, interrupção etc.)
        Audio_Process();             
        
        // Aqui pode colocar outras tarefas, como processar áudio I2S, etc.
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    // Configura o oscilador externo (cristal 25 MHz)
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    // PLL para gerar 84 MHz CPU clock (ajuste conforme necessário)
    RCC_OscInitStruct.PLL.PLLM = 25;   
    RCC_OscInitStruct.PLL.PLLN = 336;  
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 7;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    // Configura clocks do sistema e buses
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_HCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK; // 84 MHz
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1; // 84 MHz
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;  // 42 MHz
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;  // 84 MHz

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Configura pino PA5 (LED onboard da Blackpill)
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // Liga o LED para teste
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
}

void MX_USB_DEVICE_Init(void)
{
    tusb_init();
}

void Error_Handler(void)
{
    while(1)
    {
        // Piscar o LED rápido para indicar erro
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        HAL_Delay(100);
    }
}
