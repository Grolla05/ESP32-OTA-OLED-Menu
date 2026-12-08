# 02 — Guia de montagem

## Peças

**Tabela 1 — Lista de peças**

| Qtd | Peça | Observação |
| :---: | --- | --- |
| 1 | ESP32 DevKit (ESP32-WROOM-32, 4 MB de flash) | Qualquer DevKit de 30 ou 38 pinos |
| 1 | Display OLED SSD1306 128×64 I2C | Endereço `0x3C` |
| 3 | Push button (tátil, 4 terminais) | Cima, Baixo e OK |
| 2 | Resistor 4,7 kΩ *(opcional)* | Pull-up de SDA/SCL, se o módulo da OLED não tiver |
| — | Protoboard, jumpers, cabo USB de dados | — |

## Ligações

**Tabela 2 — ESP32 ↔ componente**

| ESP32 | Componente | Observação |
| --- | --- | --- |
| GPIO21 | SDA da OLED | I2C |
| GPIO22 | SCL da OLED | I2C |
| GPIO25 | Botão **CIMA** (outro terminal no GND) | `INPUT_PULLUP` |
| GPIO26 | Botão **BAIXO** (outro terminal no GND) | `INPUT_PULLUP` |
| GPIO27 | Botão **OK** (outro terminal no GND) | `INPUT_PULLUP` |
| 3V3 | VCC da OLED | Não use 5 V na OLED de 3,3 V |
| GND | GND da OLED e dos três botões | GND comum |
| USB | Alimentação 5 V | — |

## Passo a passo

Siga o [esquemático](../Esquemático/ota_oled_menu.asc) (print em [prints/esquematico.png](prints/esquematico.png)).

1. Encaixe o ESP32 no meio da protoboard, deixando uma fileira livre de cada lado.
2. Ligue o **GND** do ESP32 no barramento azul (−) da protoboard.
3. **OLED:** VCC no 3V3, GND no barramento −, SDA no GPIO21, SCL no GPIO22.
4. **Botões:** encaixe os três atravessando o canal central. Um terminal de cada vai no GND; o outro vai no GPIO25 (CIMA), GPIO26 (BAIXO) e GPIO27 (OK).
5. *(Opcional)* Se a OLED não tiver pull-up: 4,7 kΩ de SDA para 3V3 e 4,7 kΩ de SCL para 3V3.
6. Ligue o cabo USB no PC.

## Checklist antes de ligar

- [ ] OLED no **3V3**, não no 5 V
- [ ] Nenhum botão ligado direto entre GPIO e 3V3 (o certo é GPIO ↔ GND)
- [ ] Botões girados corretamente: os terminais do mesmo lado do canal já estão ligados entre si
- [ ] SDA e SCL não invertidos
- [ ] Cabo USB de **dados** (cabos só de carga não gravam)

Depois de montar, siga [05 — Build e ambiente](05-build-e-ambiente.md) para a primeira gravação pelo cabo.
