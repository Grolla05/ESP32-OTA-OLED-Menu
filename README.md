<div align="center">

<img src="docs/prints/esquematico.png" alt="Esquemático do OTA OLED Menu" width="720">

# OTA OLED Menu

**Atualizador de firmware por Wi-Fi para ESP32, com menu na OLED e 3 botões: abra uma janela OTA de 5 minutos protegida por senha e acompanhe o upload numa barra de progresso.**

[![CI](https://github.com/Grolla05/ESP32-OTA-OLED-Menu/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-OTA-OLED-Menu/actions/workflows/ci.yml)
![ESP32](https://img.shields.io/badge/placa-ESP32-red)
![Arduino](https://img.shields.io/badge/framework-Arduino%20(C%2B%2B)-teal)
![LTspice](https://img.shields.io/badge/esquem%C3%A1tico-LTspice-blue)
[![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-green)](LICENSE)

[**🔌 Esquemático**](Esquemático/ota_oled_menu.asc) · [**📖 Documentação**](docs/README.md) · [**🛠️ Guia de montagem**](docs/02-guia-de-montagem.md)

</div>

---

## 👋 Bem-vindo

O **OTA OLED Menu** faz o ESP32 receber firmware novo **pelo Wi-Fi**, sem cabo USB. Um menu na OLED mostra o estado da placa e decide quando ela aceita atualização: o `ArduinoOTA` só escuta durante uma janela de 5 minutos e pede senha. É o projeto de infraestrutura do roadmap **ESP32 Projects**: a partir dele, os outros projetos sobem por OTA.

## 📸 Telas

| Esquemático (LTspice) | Menu principal |
| :---: | :---: |
| ![Esquemático](docs/prints/esquematico.png) | ![Menu principal na OLED](docs/prints/oled_menu.png) |
| **Info** | **Modo OTA (contagem regressiva)** |
| ![Tela Info](docs/prints/oled_info.png) | ![Tela Modo OTA](docs/prints/oled_modo_ota.png) |
| **Confirmação de reinício** | **Upload em andamento** |
| ![Tela de confirmação](docs/prints/oled_confirmar.png) | ![Barra de progresso](docs/prints/oled_progresso.png) |

> Todos os prints estão em [docs/prints/](docs/prints/). As telas da OLED são ilustrações geradas por [`tools/oled_preview.py`](tools/oled_preview.py) com o mesmo layout do firmware. Fotos da montagem real ficam em [circuit_images/](circuit_images/) (pendente).

## ✨ Destaques

- `ArduinoOTA` com hostname e senha, ligado só numa **janela de 5 min** com contagem regressiva
- Menu de 3 botões: **Info** (IP, RSSI, versão, heap, uptime, partição `app0`/`app1`), **Modo OTA**, **Reiniciar** com confirmação
- **Barra de progresso** no `onProgress`, redesenhada só quando o percentual muda
- Opcional: **Atualizar URL** com `HTTPUpdate` (ex.: `.bin` do GitHub Releases)
- Confere no boot se a partição tem **2 slots OTA** (`esp_ota_get_next_update_partition`)
- Lógica pura em C++ com **55 testes Unity** e CI que compila o firmware a cada push

## 🚀 Começar

**Montar:** 3 botões e uma OLED I2C numa protoboard, seguindo o [guia de montagem](docs/02-guia-de-montagem.md).

**Gravar:** copie `sketch_ota_oled_menu/secrets_example.h` para `secrets.h`, abra `sketch_ota_oled_menu/sketch_ota_oled_menu.ino` no Arduino IDE (placa *ESP32 Dev Module*, core 3.x, partição *Default 4MB with spiffs*) e envie. Bibliotecas e versões em [docs/05-build-e-ambiente.md](docs/05-build-e-ambiente.md).

**Testar no PC:** `make -C tests` (Linux/CI) ou `mingw32-make -C tests` (Windows/MSYS2).

## 📚 Documentação

Toda a parte técnica está em [**docs/**](docs/README.md): [visão geral](docs/01-visao-geral.md), [guia de montagem](docs/02-guia-de-montagem.md), [hardware e esquemático](docs/03-hardware-e-esquematico.md), [arquitetura do firmware](docs/04-arquitetura.md), [build e ambiente](docs/05-build-e-ambiente.md), [testes](docs/06-testes.md), [solução de problemas](docs/07-solucao-de-problemas.md) e [como contribuir](docs/09-contribuindo.md).

## 👥 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Parte do portfólio **ESP32 Projects** · [Licença MIT](LICENSE)

</div>
