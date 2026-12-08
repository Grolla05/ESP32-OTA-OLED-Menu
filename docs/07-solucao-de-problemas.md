# 07 — Solução de problemas

**Tabela 1 — Sintoma → causa → solução**

| Sintoma | Causa provável | Solução |
| --- | --- | --- |
| OLED apagada e Serial diz `OLED nao encontrada` | Fios de SDA/SCL trocados, VCC errado ou endereço diferente | Confira GPIO21 = SDA, GPIO22 = SCL, VCC no 3V3; alguns módulos usam `0x3D` |
| Porta de rede não aparece na IDE | Modo OTA fechado, PC em outra rede ou firewall bloqueando mDNS | Abra **Modo OTA**; mesma rede 2,4 GHz; libere o Arduino IDE nas redes privadas do Firewall do Windows |
| IDE acha a placa mas o upload trava em "Waiting for device" | Firewall bloqueando a conexão de volta do `espota` | Libere o Arduino IDE (ou `python`) no firewall |
| OLED mostra `OTA: senha errada` | Senha digitada diferente de `OTA_SENHA` | Use a senha do `secrets.h` gravado na placa |
| OLED mostra `OTA: sem espaco/slot` ou Info mostra `SEM OTA!` | Partição sem dois slots (ex.: *Huge APP*) ou firmware maior que 1,25 MB | Grave pelo cabo com *Default 4MB with spiffs* |
| Info mostra a mesma partição depois do upload | Upload não terminou ou falhou a validação | Veja a mensagem de erro na OLED/Serial e tente de novo dentro da janela |
| Janela fecha antes de enviar | Passaram os 5 min | Abra Modo OTA de novo (durante um upload a janela não fecha) |
| Modo OTA mostra `aguardando Wi-Fi...` | SSID/senha errados ou rede 5 GHz | Corrija `secrets.h` (o ESP32 só usa 2,4 GHz) |
| `URL: falhou (ver Serial)` | URL errada, sem internet ou `.bin` incompatível | Veja `[HTTPUpdate]` no Serial; teste a URL no navegador |
| Botão não responde ou dispara sozinho | Botão girado (terminais errados) ou ligado no 3V3 | Botão entre GPIO e **GND**; use terminais em lados opostos do canal |
| Tela escura | Menu parado há 30 s (economia) | Aperte qualquer botão: o primeiro toque só acende |
