<div align="center">

# 📡 OTA OLED Menu

**Atualizador de firmware por Wi-Fi para ESP32, com menu na OLED: veja IP, sinal, versão, heap e uptime, abra uma janela OTA de 5 minutos e acompanhe o upload numa barra de progresso**

[![Arduino](https://img.shields.io/badge/Arduino-ESP32-00979D?style=for-the-badge&logo=Arduino&logoColor=white)](https://www.arduino.cc/)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![CI](https://github.com/Grolla05/ESP32-OTA-OLED-Menu/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-OTA-OLED-Menu/actions/workflows/ci.yml)

</div>

---

> **Status:** 🟡 software pronto. Firmware, esquemático e **55 testes automatizados** da lógica estão prontos, e o CI compila o firmware para ESP32 a cada push. **Falta só** montar o circuito com base no esquemático LTspice e testar na placa real.

## 📋 Descrição

O **OTA OLED Menu** é a base de infraestrutura dos meus projetos com ESP32: depois da primeira gravação pelo cabo, todo firmware novo sobe **pelo Wi-Fi**. Um menu na OLED SSD1306 de 128×64, controlado por três botões (cima, baixo e OK), mostra o estado da placa e controla quando ela aceita atualizações.

Por segurança, o `ArduinoOTA` **não fica escutando o tempo todo**: ele só é ligado quando você escolhe **Modo OTA** no menu, que abre uma janela de 5 minutos com contagem regressiva. O upload ainda exige a senha definida em `secrets.h`. Enquanto o firmware chega, a OLED mostra uma barra de progresso com percentual e bytes recebidos.

Opcionalmente, o item **Atualizar URL** baixa um `.bin` de um endereço HTTP(S), por exemplo um asset do GitHub Releases, usando o `HTTPUpdate` do core.

---

## ⚙️ Componentes Utilizados

| Quantidade | Componente | Especificação |
|:---:|---|---|
| 1x | ESP32 DevKit | ESP32-WROOM-32, flash de 4 MB, Wi-Fi 2,4 GHz |
| 1x | Display OLED SSD1306 | 128×64, I2C (GPIO21 = SDA, GPIO22 = SCL), endereço `0x3C` |
| 3x | Push button | Cima (GPIO25), Baixo (GPIO26) e OK (GPIO27) |
| 2x | Resistores 4,7 kΩ *(opcional)* | Pull-up de SDA/SCL (muitos módulos já trazem) |
| — | Protoboard, jumpers, cabo USB | — |

---

## 🔌 Pinagem

```
ESP32 DevKit
├── GPIO21 ↔ SDA da OLED
├── GPIO22 → SCL da OLED
├── GPIO25 ← botão CIMA   [INPUT_PULLUP, outro terminal em GND]
├── GPIO26 ← botão BAIXO  [INPUT_PULLUP, outro terminal em GND]
├── GPIO27 ← botão OK     [INPUT_PULLUP, outro terminal em GND]
├── 3V3    → VCC da OLED
├── GND    → GND comum (OLED e botões)
└── USB    → alimentação 5 V
```

Os botões ficam em GPIOs sem função de *strapping* (0, 2, 12 e 15 são evitados) e com pull-up interno, então não precisam de resistor externo.

---

## 🖼️ Esquemático

O arquivo `Esquemático/ota_oled_menu.asc` abre no **LTspice** e traz o esquema dividido em módulos (alimentação, botões, ESP32, OLED), ligados por rótulos de rede (`UP`, `DOWN`, `OK`, `SDA`, `SCL`, `V33`: mesmo nome = mesmo fio), com uma legenda "COMO MONTAR" na própria folha. O ESP32, a OLED e os botões são símbolos próprios (`.asy`) e a simulação usa modelos simplificados (`modelos_simulacao.lib`); **mantenha todos esses arquivos na mesma pasta** `Esquemático/`. Como o circuito é só digital/I2C, a simulação (`.op`) serve para conferir as tensões de alimentação e o nível dos botões (3,3 V soltos, 0 V apertados).

Coloque as fotos e capturas do projeto em `circuit_images/`.

---

## 🧭 Menu

| Item | O que faz |
|---|---|
| **Info** | IP, RSSI, versão do firmware, heap livre, uptime (64 bits, não zera em 49 dias) e partição em execução (`app0`/`app1`) |
| **Modo OTA** | Liga o `ArduinoOTA` por 5 min, com contagem regressiva e barra de tempo. OK fecha antes. Se o Wi-Fi ainda não conectou, a janela espera por ele |
| **Atualizar URL** | *(só aparece com `OTA_URL_BIN` preenchida)* Baixa e grava o `.bin` da URL, com confirmação |
| **Reiniciar** | Pede confirmação (Não/Sim, começa em **Não**) e reinicia o ESP32 |

- **Navegação:** cima/baixo movem o cursor com volta (*wrap*); OK seleciona.
- **Inatividade:** depois de 30 s sem botão, Info e confirmação voltam ao menu principal (a confirmação é cancelada) e a tela escurece. O primeiro toque só acende a tela.
- **Durante o upload:** a janela nunca expira; se o upload falhar (senha errada, queda de conexão), a contagem recomeça cheia para tentar de novo e a OLED mostra o motivo.

---

## 💻 Como Funciona

### Primeira gravação e uploads seguintes

1. Copie `sketch_ota_oled_menu/secrets_example.h` para `secrets.h` e preencha Wi-Fi, `OTA_HOSTNAME` e `OTA_SENHA`.
2. No Arduino IDE, escolha **ESP32 Dev Module** e, em *Ferramentas → Partition Scheme*, **Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)**. Grave pelo cabo USB.
3. Nas próximas vezes: no menu, escolha **Modo OTA**; na IDE, em *Ferramentas → Porta*, aparece `esp32-ota-menu at <IP>`. Clique em Carregar e digite a senha OTA.

Via linha de comando, o core traz o `espota.py`: `python espota.py -i <IP> -a <senha> -f firmware.bin`.

### Partições: por que dois slots OTA

O OTA grava o firmware novo **no slot que não está rodando** e só troca de slot depois de validar a imagem. Por isso a tabela de partição precisa de dois slots de aplicação:

```
Default 4MB with spiffs        Huge APP (3MB No OTA)
├── nvs       20 KB            ├── nvs
├── otadata    8 KB            ├── app0   3 MB   ← único slot: OTA impossível
├── app0    1,25 MB  ◄─┐       └── spiffs
├── app1    1,25 MB  ◄─┘ alterna a cada OTA
└── spiffs  1,4 MB
```

O firmware confere isso no boot com `esp_ota_get_next_update_partition()`: se não houver slot livre, a tela Info mostra `SEM OTA!` e o Modo OTA avisa. A tela Info mostra em qual slot ele está rodando, então dá para ver `app0` virar `app1` depois de um upload. O `sketch.yaml` fixa `PartitionScheme=default` para o CI compilar com o mesmo esquema.

### Callbacks do ArduinoOTA

```cpp
ArduinoOTA.onStart([]()   { janela.inicioUpload(); limitador.reiniciar(); });
ArduinoOTA.onProgress([](unsigned feito, unsigned total) {
  desenharProgresso("RECEBENDO OTA", feito, total);   // só redesenha quando o % muda
});
ArduinoOTA.onError([](ota_error_t e) { janela.fimUpload(false, millis()); /* mensagem */ });
```

Durante o upload o `ArduinoOTA.handle()` fica ocupado recebendo dados, então a barra é desenhada **de dentro do callback**. Cada quadro da OLED custa ~25 ms de I2C; o `LimitadorProgresso` só redesenha quando o percentual muda (no máximo 101 quadros), para não deixar o upload lento.

### Lógica testável

O `.ino` só lê botões, chama a lógica e desenha. Tudo o que decide fica em C++ puro, sem `Arduino.h`, com o tempo entrando como parâmetro:

- `menu.h/.cpp`: máquina de estados (`PRINCIPAL`, `INFO`, `OTA`, `CONFIRMA`), navegação com *wrap*, confirmação, timeout de inatividade; devolve uma `Acao` (`ABRIR_OTA`, `FECHAR_OTA`, `REINICIAR`, `ATUALIZAR_URL`).
- `janela_ota.h/.cpp`: janela de 5 min, pausa durante o upload, recomeço após erro, segura no overflow do `millis()`.
- `formatos.h/.cpp`: uptime, contagem `M:SS`, bytes (`229.1 kB`), percentual sem overflow, largura da barra, barras de RSSI.
- `debounce.h/.cpp`: debounce dos três botões.

---

## 🧪 Testes e CI

A lógica roda no PC, sem placa, com o framework **Unity** vendorizado em `tests/vendor/`:

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

| Arquivo | Testes | O que cobre |
|---|:---:|---|
| `tests/test_menu.cpp` | 22 | Itens com e sem URL, *wrap* nos dois sentidos, Info, Modo OTA abre/fecha, confirmação começando em Não, Sim/Não alternando, timeout em Info e na confirmação, tela OTA sem timeout, cursor voltando ao topo, despertar da tela, overflow do `millis()` |
| `tests/test_formatos.cpp` | 16 | Uptime com e sem dias (inclusive além de 49,7 dias), contagem arredondando para cima, bytes em B/kB/MB, percentual sem overflow, barra saturando, RSSI em barras, limitador de quadros |
| `tests/test_janela_ota.cpp` | 12 | Duração de 5 min, contagem, expiração no milissegundo exato (avisa uma vez), upload não expira, sucesso fecha, erro recomeça, reabrir, overflow do `millis()` |
| `tests/test_debounce.cpp` | 5 | Ruído curto ignorado, borda única por aperto, soltar |

O **GitHub Actions** (`.github/workflows/ci.yml`) roda a suíte e compila o firmware com `arduino-cli compile --profile ci` (core ESP32 3.1.1 e bibliotecas com versão fixa em `sketch_ota_oled_menu/sketch.yaml`) em todo push e pull request.

---

## 🔒 Segurança e Limitações

- **Senha OTA** em `secrets.h` (nunca versionado). Sem ela qualquer pessoa na rede poderia gravar um firmware.
- **Janela limitada:** fora do Modo OTA a porta 3232 fica fechada.
- **Firewall do Windows:** se a porta de rede não aparecer na IDE, libere o Arduino IDE (mDNS 5353/UDP e a porta de retorno do `espota`) nas redes privadas.
- **Atualizar URL** usa `setInsecure()` em HTTPS (não valida o certificado) e não confere assinatura do `.bin`. Use só URLs suas, em rede confiável; para algo sério, fixe o certificado raiz e assine as imagens.
- Ainda **não testado na placa real**: conferir tempo de upload, desenho da barra e o comportamento com o Wi-Fi caindo no meio da janela.

---

## 🗂️ Estrutura dos Arquivos

```
ota_oled_menu/
├── README.md                          # Esta documentação
├── post_linkedin.txt                  # Rascunho de post
├── .gitignore                         # Ignora secrets.h e artefatos de teste
├── .github/
│   ├── workflows/ci.yml               # Testes + compilação do firmware
│   └── PULL_REQUEST_TEMPLATE.md
├── circuit_images/                    # Fotos da montagem (vazia por enquanto)
├── Esquemático/
│   ├── ota_oled_menu.asc              # Esquema (LTspice)
│   ├── ESP32_OTA.asy, OLED_I2C.asy    # Símbolos do ESP32 e da OLED
│   ├── BTN.asy                        # Símbolo do botão
│   └── modelos_simulacao.lib          # Modelos simplificados p/ simulação
├── sketch_ota_oled_menu/
│   ├── sketch_ota_oled_menu.ino       # Firmware (hardware, rede, OTA e desenho)
│   ├── menu.h / .cpp                  # Máquina do menu (C++ puro)
│   ├── janela_ota.h / .cpp            # Janela OTA (C++ puro)
│   ├── formatos.h / .cpp              # Textos e cálculos da tela (C++ puro)
│   ├── debounce.h / .cpp              # Debounce dos botões (C++ puro)
│   ├── versao.h                       # FW_VERSAO
│   ├── sketch.yaml                    # Core, partição e bibliotecas fixados (CI)
│   ├── secrets_example.h              # Modelo das credenciais (versionado)
│   └── secrets.h                      # Suas credenciais (NÃO versionado)
└── tests/
    ├── Makefile
    ├── test_menu.cpp, test_janela_ota.cpp, test_formatos.cpp, test_debounce.cpp
    └── vendor/unity/
```

---

## ✅ Status

- [x] Firmware, testes automatizados, esquemático e documentação
- [x] CI: testes no host + compilação do firmware para ESP32
- [ ] Montagem do circuito com base no esquemático LTspice
- [ ] Teste manual na placa (primeira gravação por cabo, upload OTA, Atualizar URL)

---

## 👤 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Projeto de estudos com ESP32 · parte da série [ESP32 Projects](https://github.com/Grolla05?tab=repositories&q=ESP32)

</div>
