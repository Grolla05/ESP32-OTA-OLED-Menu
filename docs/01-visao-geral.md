# 01 — Visão geral

## Objetivo

Gravar firmware num ESP32 pelo cabo USB toda vez cansa, e às vezes a placa está dentro de uma caixa ou presa na parede. O **OTA OLED Menu** resolve isso: depois da primeira gravação, todo firmware novo chega **pelo Wi-Fi** (OTA, *Over-The-Air*).

Deixar a placa aceitando upload o tempo todo seria arriscado, então quem decide é o usuário, pelo menu na OLED:

- o `ArduinoOTA` **só escuta durante uma janela de 5 minutos**, aberta no item *Modo OTA*;
- o upload exige a **senha** de `secrets.h`;
- reiniciar ou baixar firmware de URL pedem **confirmação**.

## O que o menu faz

**Tabela 1 — Itens do menu**

| Item | O que faz |
| --- | --- |
| **Info** | IP, RSSI, versão do firmware, heap livre, uptime (64 bits, não zera em 49 dias) e partição em execução (`app0`/`app1`) |
| **Modo OTA** | Liga o `ArduinoOTA` por 5 min com contagem regressiva e barra de tempo. OK fecha antes. Sem Wi-Fi, a janela espera a conexão |
| **Atualizar URL** | *(só aparece com `OTA_URL_BIN` preenchida)* Baixa e grava o `.bin` da URL, com confirmação |
| **Reiniciar** | Pede confirmação (Não/Sim, começa em **Não**) e reinicia |

Navegação: **cima/baixo** movem o cursor com volta (*wrap*), **OK** seleciona. Depois de 30 s sem botão, Info e confirmação voltam ao menu e a tela escurece; o primeiro toque só acende a tela.

## Fluxo de uma atualização

```mermaid
flowchart LR
    A[Menu: Modo OTA] --> B[Janela de 5 min aberta]
    B -->|Wi-Fi conectado| C[ArduinoOTA.begin]
    C --> D{IDE envia firmware<br>com a senha?}
    D -->|não, em 5 min| E[Janela expira<br>ArduinoOTA.end]
    D -->|sim| F[Barra de progresso<br>na OLED]
    F -->|ok| G[Grava no slot livre<br>e reinicia]
    F -->|erro| H[Mostra o motivo<br>contagem recomeça]
    H --> D
```

O firmware novo é gravado **no slot de aplicação que não está rodando** (`app0` ↔ `app1`) e só vira o ativo depois de validado. Detalhes em [05 — Build e ambiente](05-build-e-ambiente.md#partições-por-que-dois-slots-ota).
