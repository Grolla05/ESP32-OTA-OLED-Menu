# 06 — Testes

A lógica do firmware roda no PC, sem placa, com o framework **Unity** vendorizado em `tests/vendor/unity/`. O `Makefile` compila cada `tests/test_*.cpp` junto com todos os `.cpp` do sketch (com `-Wall -Wextra -Werror`) e roda os binários.

## Como rodar

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

Sai com erro se qualquer teste falhar.

## O que é testado

**Tabela 1 — Suítes (55 testes)**

| Arquivo | Testes | O que cobre |
| --- | :---: | --- |
| `test_menu.cpp` | 22 | Itens com e sem URL, rótulos, *wrap* nos dois sentidos, Info abre/volta, Modo OTA abre/fecha, tela OTA sem timeout, `otaEncerrada`, confirmação começando em Não, Sim/Não alternando, Sim reinicia, Não cancela, Atualizar URL com confirmação, timeout em Info e na confirmação, botão renovando a inatividade, cursor voltando ao topo, `despertar`, overflow do `millis()` |
| `test_formatos.cpp` | 16 | Uptime com e sem dias (inclusive além de 49,7 dias) e buffer pequeno, contagem `M:SS` arredondando para cima, bytes em B/kB/MB, percentual sem overflow, barra saturando, RSSI → barras, `LimitadorProgresso` |
| `test_janela_ota.cpp` | 12 | Duração de 5 min, contagem, expiração no milissegundo exato (avisa uma vez), fechar manual, upload não expira, sucesso fecha, erro recomeça, upload com janela fechada ignorado, reabrir, overflow do `millis()`, duração customizada |
| `test_debounce.cpp` | 5 | Ruído curto ignorado, borda única por aperto, soltar |

Fica de fora (teste manual na placa): Wi-Fi, `ArduinoOTA`, `HTTPUpdate` e desenho na OLED.

## CI

O GitHub Actions (`.github/workflows/ci.yml`) roda em todo push e pull request:

1. **Testes unitários (host):** `make -C tests`.
2. **Compilar firmware (ESP32):** `arduino-cli compile --profile ci` com o `secrets_example.h` no lugar do `secrets.h`.

## Adicionar um teste

1. Crie `tests/test_<modulo>.cpp` com `setUp`, `tearDown`, as funções `test_*` e um `main` com `UNITY_BEGIN()`, `RUN_TEST(...)` e `return UNITY_END();`.
2. Rode `make -C tests`: o `Makefile` descobre o arquivo sozinho.
3. Lógica nova vai num `.h/.cpp` puro (sem `Arduino.h`), com o tempo como parâmetro.
