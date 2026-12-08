# 04 — Arquitetura do firmware

## Divisão em módulos

O `.ino` só cuida de **hardware, rede e desenho**. Tudo o que decide fica em C++ puro, **sem `Arduino.h`**, com o tempo entrando como parâmetro (`uint32_t agora`). Assim a lógica roda no PC, nos testes.

**Tabela 1 — Arquivos de `sketch_ota_oled_menu/`**

| Arquivo | Tipo | Responsabilidade |
| --- | --- | --- |
| `sketch_ota_oled_menu.ino` | hardware | Wi-Fi não bloqueante, botões, `ArduinoOTA`, `HTTPUpdate`, desenho na OLED |
| `menu.h/.cpp` | puro | Máquina de estados do menu; devolve uma `Acao` |
| `janela_ota.h/.cpp` | puro | Janela de 5 min, pausa durante upload, recomeço após erro |
| `formatos.h/.cpp` | puro | Uptime, contagem `M:SS`, bytes, percentual, largura da barra, RSSI em barras, `LimitadorProgresso` |
| `debounce.h/.cpp` | puro | Debounce dos três botões |
| `versao.h` | — | `FW_VERSAO` |

## Máquina do menu

```mermaid
stateDiagram-v2
    [*] --> PRINCIPAL
    PRINCIPAL --> INFO: OK em Info
    PRINCIPAL --> OTA: OK em Modo OTA / ABRIR_OTA
    PRINCIPAL --> CONFIRMA: OK em Reiniciar ou Atualizar URL
    INFO --> PRINCIPAL: OK ou 30 s parado
    OTA --> PRINCIPAL: OK / FECHAR_OTA
    OTA --> PRINCIPAL: janela expirou (otaEncerrada)
    CONFIRMA --> PRINCIPAL: Nao ou 30 s parado
    CONFIRMA --> PRINCIPAL: Sim / REINICIAR ou ATUALIZAR_URL
```

- `Menu::evento(Botao, agora)` recebe `CIMA`, `BAIXO`, `OK` ou `NENHUM` (a cada volta do loop, só para checar o timeout) e devolve a ação: `NENHUMA`, `ABRIR_OTA`, `FECHAR_OTA`, `REINICIAR` ou `ATUALIZAR_URL`.
- No principal, cima/baixo dão a volta no fim da lista. A confirmação **sempre abre em Não**; cima/baixo alternam Não/Sim.
- A tela OTA não expira por inatividade (a própria janela tem contagem). No principal parado, o cursor volta ao topo e `ocioso()` fica verdadeiro (o `.ino` escurece a tela com `display.dim`).
- `despertar(agora)` registra atividade sem mexer no menu: o primeiro toque com a tela escura só acende.

## Janela OTA

- `abrir(agora)` / `fechar()`; `atualizar(agora)` devolve `true` **só na volta** em que expira.
- `inicioUpload()` (no `onStart`) congela a expiração; `fimUpload(ok, agora)` fecha a janela no sucesso ou recomeça a contagem cheia no erro.
- Toda conta de tempo usa subtração sem sinal, segura no overflow do `millis()` (49,7 dias).

## Ligação com o ArduinoOTA

```cpp
ArduinoOTA.setHostname(OTA_HOSTNAME);
ArduinoOTA.setPassword(OTA_SENHA);
ArduinoOTA.onStart([]()    { janela.inicioUpload(); limitador.reiniciar(); });
ArduinoOTA.onProgress([](unsigned feito, unsigned total) {
  desenharProgresso("RECEBENDO OTA", feito, total);   // só redesenha quando o % muda
});
ArduinoOTA.onEnd([]()      { janela.fimUpload(true, millis()); });
ArduinoOTA.onError([](ota_error_t e) { janela.fimUpload(false, millis()); /* mensagem */ });
```

No `loop()`:

1. Se a janela está aberta, o Wi-Fi conectado e o OTA ainda não começou: `ArduinoOTA.begin()`.
2. Enquanto escutando: `ArduinoOTA.handle()`.
3. Se `janela.atualizar()` avisar que expirou: `ArduinoOTA.end()` e `menu.otaEncerrada()`.

Durante o upload o `handle()` fica ocupado recebendo dados, então a barra é desenhada **de dentro do `onProgress`**. Cada quadro da OLED custa ~25 ms de I2C; o `LimitadorProgresso` limita a no máximo 101 quadros para o upload não ficar lento.

## Atualizar URL (HTTPUpdate)

Com `OTA_URL_BIN` preenchida, o item aparece no menu. Depois da confirmação, o firmware chama `httpUpdate.update(cliente, OTA_URL_BIN)` com `setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS)` (o GitHub Releases redireciona) e `WiFiClientSecure::setInsecure()` para HTTPS. A barra usa o mesmo `desenharProgresso`. Essa operação é bloqueante por natureza: a placa só faz isso até reiniciar.

## Rede

Wi-Fi em modo estação com reconexão a cada 10 s (`garantirWiFi`), sem `delay()` no loop. O `ArduinoOTA` anuncia o hostname por **mDNS** e recebe na porta **3232**.
