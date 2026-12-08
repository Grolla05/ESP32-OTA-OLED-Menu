# 03 — Hardware e esquemático

O arquivo [`Esquemático/ota_oled_menu.asc`](../Esquemático/ota_oled_menu.asc) abre no **LTspice**. Ele segue o fluxo da esquerda para a direita: alimentação → botões → ESP32 → OLED. Blocos diferentes se ligam por **rótulos de rede**: mesmo nome (`UP`, `DOWN`, `OK`, `SDA`, `SCL`, `V33`) = mesmo fio.

![Esquemático](prints/esquematico.png)

> Mantenha `ota_oled_menu.asc`, `ESP32_OTA.asy`, `OLED_I2C.asy`, `BTN.asy` e `modelos_simulacao.lib` **na mesma pasta** `Esquemático/`.

## Blocos

**Módulo 1 — Alimentação.** O USB entrega 5 V no VIN do ESP32. `V1` (5 V) existe só na simulação.

**Módulo 2 — Botões.** SW1 (CIMA), SW2 (BAIXO) e SW3 (OK) ligam o GPIO ao GND. Não há resistor externo: o firmware usa `INPUT_PULLUP` (≈ 45 kΩ interno), então o pino fica em 3,3 V solto e 0 V apertado. O debounce é por software (40 ms, `debounce.cpp`).

**Módulo 3 — ESP32.** O símbolo `ESP32_OTA.asy` mostra só os pinos usados. O regulador da placa gera os 3,3 V (`V33`) que alimentam a OLED.

**Módulo 4 — OLED I2C.** SSD1306 128×64 no barramento I2C (SDA = GPIO21, SCL = GPIO22, `0x3C`). R1/R2 de 4,7 kΩ são pull-ups opcionais: a maioria dos módulos já traz.

## Escolha dos pinos

- **GPIO25/26/27** não são pinos de *strapping* (0, 2, 12 e 15 influenciam o boot) e têm pull-up interno. GPIO34–39 não serviriam: são só entrada e **sem** pull-up.
- **SDA/SCL** nos pinos padrão do `Wire` do ESP32.

## Cálculos

- **Corrente de um botão apertado:** 3,3 V / 45 kΩ ≈ **73 µA**. Desprezível.
- **Pull-up I2C:** com 4,7 kΩ externo em paralelo com os ~10 kΩ do módulo, ≈ 3,2 kΩ; corrente máxima com a linha em 0 V ≈ 3,3 V / 3,2 kΩ ≈ **1 mA**, dentro do limite do I2C (3 mA).

## Simular no LTspice

1. Abra `ota_oled_menu.asc` (as diretivas `.include modelos_simulacao.lib` e `.op` já estão na folha).
2. Clique em **Run**. A análise `.op` calcula o ponto de operação.
3. Confira: `V33` = 3,3 V; `UP`, `DOWN`, `OK` = 3,3 V (soltos).
4. Para ver um botão apertado, troque em `modelos_simulacao.lib` o `R1 P1 P2 1G` do `BTN` por `0.1` e rode de novo: o nó vai a ~0 V.

Os modelos de `modelos_simulacao.lib` são simplificados (resistores e fontes) e servem só para o esquema fechar e simular; o circuito real é digital.
