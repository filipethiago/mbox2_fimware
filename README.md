
# Mbox2Mini STM32 Audio Interface (DIY)

Este projeto tem como objetivo substituir o controlador original da interface **Digidesign Mbox2 Mini** por um microcontrolador **STM32F411CEU6**, mantendo os conversores originais **CS5361 (ADC)** e **CS4392 (DAC)**, comunicando-se com o computador via **USB Audio Class 1.0** com suporte estéreo, 24-bit, 48 kHz.

## 🎧 Especificações Técnicas

- 🎛️ **Microcontrolador**: STM32F411CEU6
- 🎚️ **ADC**: CS5361
- 🔊 **DAC**: CS4392
- 🔌 **Comunicação USB**: USB Audio Class 1.0 (TinyUSB)
- 🎙️ **Áudio**: Estéreo Full-Duplex, 24-bit, 48 kHz
- 📡 **Protocolo de áudio**: I2S
- 🔧 **Controle dos CODECs**: I²C
- 🧠 **Framework USB**: TinyUSB
- 🛠️ **Ambiente de desenvolvimento**: PlatformIO + STM32Cube HAL

## 📁 Estrutura do Projeto

```
mbox2_firmware/
├── include/
│   ├── audio.h
│   ├── i2s.h
│   ├── i2c.h
│   ├── usb_descriptors.h
│   └── usbd_audio_if.h
├── src/
│   ├── main.c
│   ├── audio.c
│   ├── i2s.c
│   ├── i2c.c
│   ├── usb_descriptors.c
│   ├── usbd_audio_if.c
│   └── stm32f4xx_hal_msp.c
├── platformio.ini
└── README.md
```

## 🧠 Funcionamento Geral

- **USB Audio**: O STM32 se apresenta como um dispositivo UAC1, compatível com qualquer sistema operacional moderno sem drivers.
- **Transmissão de áudio**:
  - O áudio capturado pelo ADC (CS5361) via I2S é enviado para o computador via USB (USB IN).
  - O áudio vindo do computador via USB (USB OUT) é transmitido via I2S para o DAC (CS4392).
- **I2C**: Usado para configurar os registradores do CS5361 e CS4392, como sample rate, modo estéreo, ganho etc.
- **DMA**: Utilizado para comunicação contínua dos dados I2S, reduzindo o uso de CPU.

## ⚙️ Configurações USB

- **Fabricante USB**: Digidesign  
- **Produto USB**: Mbox2mini  
- **Classe USB**: Audio (0x01)
- **Subclasse**: Audio Streaming (0x02)
- **Versão UAC**: 1.0 (compatível com DAWs e sistemas operacionais modernos)
- **Taxa de amostragem**: Fixa em 48kHz
- **Profundidade de bits**: Fixa em 24 bits
- **Canais**: 2 (Estéreo)

## 🚀 Como Compilar

1. Instale o [PlatformIO](https://platformio.org/) no VS Code.
2. Clone este repositório:
   ```bash
   git clone https://github.com/seuusuario/mbox2_firmware.git
   cd mbox2_firmware
   ```
3. Conecte sua placa STM32F411CEU6.
4. Compile e envie o firmware:
   ```bash
   pio run --target upload
   ```

## 🧪 Status do Projeto

✅ USB Audio funcionando em 24-bit/48kHz  
✅ Comunicação I2S entre STM32 ↔ CS5361/CS4392  
✅ Buffers DMA operacionais  
🚧 I2C para configuração dinâmica dos codecs (em progresso)  
🚧 Sincronização precisa de clocks (em análise)

## 📌 Requisitos de Hardware

- Cristal de 25 MHz no STM32
- Fonte 3.3V estável para os componentes digitais
- CODECs CS5361 (ADC) e CS4392 (DAC) soldados corretamente
- Conexões corretas I2C e I2S entre STM32 e os codecs

## 📖 Créditos

Este projeto é uma recriação livre da funcionalidade da interface Mbox2 Mini, com o intuito de aprendizado e exploração de áudio digital com microcontroladores STM32.

Fabricante original: **Digidesign**  
Interface original: **Mbox2 Mini**
