# 05 — Build e ambiente

## Arduino IDE

1. Instale o core **esp32 by Espressif 3.x** (o CI usa **3.1.1**).
2. Instale as bibliotecas da Tabela 1 pelo Library Manager.
3. Placa: **ESP32 Dev Module**. *Partition Scheme*: **Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)**.

**Tabela 1 — Bibliotecas (fixadas em `sketch_ota_oled_menu/sketch.yaml`)**

| Biblioteca | Versão |
| --- | --- |
| Adafruit GFX Library | 1.11.11 |
| Adafruit SSD1306 | 2.5.13 |
| Adafruit BusIO | 1.16.2 |
| `ArduinoOTA`, `HTTPUpdate`, `WiFiClientSecure`, `esp_ota_ops` | vêm com o core |

## `secrets.h`

Copie `sketch_ota_oled_menu/secrets_example.h` para `secrets.h` (ignorado pelo Git) e preencha:

| Define | Para quê |
| --- | --- |
| `WIFI_SSID`, `WIFI_SENHA` | Rede 2,4 GHz |
| `OTA_HOSTNAME` | Nome na rede (porta `esp32-ota-menu at <IP>` na IDE) |
| `OTA_SENHA` | Senha pedida pela IDE antes do upload |
| `OTA_URL_BIN` | *(opcional)* URL de um `.bin`; vazio esconde o item *Atualizar URL* |

## Partições: por que dois slots OTA

O OTA grava o firmware novo **no slot que não está rodando** e só troca depois de validar a imagem. Por isso a tabela de partição precisa de dois slots de aplicação:

```
Default 4MB with spiffs        Huge APP (3MB No OTA)
├── nvs       20 KB            ├── nvs
├── otadata    8 KB            ├── app0   3 MB   ← único slot: OTA impossível
├── app0    1,25 MB  ◄─┐       └── spiffs
├── app1    1,25 MB  ◄─┘ alterna a cada OTA
└── spiffs  1,4 MB
```

- O firmware confere no boot com `esp_ota_get_next_update_partition()`: sem slot livre, a Info mostra `SEM OTA!` e o Modo OTA avisa.
- A Info mostra a partição em execução: depois de um upload, `app0` vira `app1` (e vice-versa).
- O firmware precisa caber em **1,25 MB**.
- O `sketch.yaml` fixa `fqbn: esp32:esp32:esp32:PartitionScheme=default` para o CI compilar igual.

## Primeira gravação e uploads seguintes

1. **Primeira vez:** pelo cabo USB, como qualquer sketch.
2. **Depois:** no menu, escolha **Modo OTA**. Na IDE, em *Ferramentas → Porta*, aparece `esp32-ota-menu at <IP>`. Clique em **Carregar** e digite a `OTA_SENHA`.
3. Linha de comando: o core traz o `espota.py` → `python espota.py -i <IP> -a <senha> -f firmware.bin`.

Lembre de subir `FW_VERSAO` em `versao.h` a cada versão, para conferir na tela Info que o firmware novo entrou.

## Atualizar por URL (GitHub Releases)

1. Na IDE: *Sketch → Exportar binário compilado*; anexe o `.bin` a um Release.
2. Preencha `OTA_URL_BIN` com o link do asset (`https://github.com/<user>/<repo>/releases/download/<tag>/<arquivo>.bin`).
3. Menu → **Atualizar URL** → **Sim**.

## Compilar pela linha de comando (igual ao CI)

```bash
cp sketch_ota_oled_menu/secrets_example.h sketch_ota_oled_menu/secrets.h
arduino-cli compile --profile ci sketch_ota_oled_menu
```

O perfil `ci` instala o core e as bibliotecas nas versões do `sketch.yaml`.

## Segurança

- **Senha OTA** em `secrets.h`, nunca versionado. Sem ela, qualquer um na rede poderia gravar firmware.
- **Janela limitada:** fora do Modo OTA, a porta 3232 fica fechada.
- **Atualizar URL** usa `setInsecure()` em HTTPS (não valida certificado) e não confere assinatura do `.bin`. Use só URLs suas, em rede confiável; para algo sério, fixe o certificado raiz e assine as imagens.
