# Documentação do OTA OLED Menu

Bem-vindo à documentação do **OTA OLED Menu**, o atualizador de firmware por Wi-Fi com menu na OLED para ESP32. Ela foi escrita em **módulos**: cada arquivo trata de um assunto e pode ser lido sozinho, mas a ordem numérica conta o projeto do começo ao fim.

> **Fonte da verdade:** o código em `sketch_ota_oled_menu/` e os testes em `tests/`. Se algo aqui divergir do código, o código vale, e esta documentação deve ser corrigida.

---

## Por onde começar

**Tabela 1 — Trilhas de leitura**

| Quem é você | O que quer | Leia, nesta ordem |
| --- | --- | --- |
| Quem vai montar | Montar e gravar a placa | [01](01-visao-geral.md) → [02](02-guia-de-montagem.md) → [05](05-build-e-ambiente.md) |
| Curioso sobre OTA | Entender como o firmware se atualiza sozinho | [01](01-visao-geral.md) → [04](04-arquitetura.md) → [05](05-build-e-ambiente.md) |
| Quem vai simular | Abrir o esquemático no LTspice | [03](03-hardware-e-esquematico.md) |
| Desenvolvedor | Alterar o código e rodar os testes | [04](04-arquitetura.md) → [06](06-testes.md) → [09](09-contribuindo.md) |
| Algo deu errado | Resolver um problema | [07](07-solucao-de-problemas.md) |

---

## Mapa dos módulos

| # | Módulo | Do que trata |
| --- | --- | --- |
| 01 | [Visão geral](01-visao-geral.md) | Objetivo, o que o menu faz e o fluxo de uma atualização |
| 02 | [Guia de montagem](02-guia-de-montagem.md) | Peças, ligações e passo a passo na protoboard |
| 03 | [Hardware e esquemático](03-hardware-e-esquematico.md) | Cada bloco do esquemático, escolhas de pinos e como simular no LTspice |
| 04 | [Arquitetura do firmware](04-arquitetura.md) | Módulos puros × `.ino`, máquina do menu, janela OTA, callbacks |
| 05 | [Build e ambiente](05-build-e-ambiente.md) | Arduino IDE, core, bibliotecas, `secrets.h`, partições, upload por OTA |
| 06 | [Testes](06-testes.md) | O que é testado, como rodar, CI |
| 07 | [Solução de problemas](07-solucao-de-problemas.md) | Sintoma → causa → solução |
| 09 | [Como contribuir](09-contribuindo.md) | Branch, PR e checklist |

Prints e ilustrações ficam em [prints/](prints/).
