# 09 — Como contribuir

## Fluxo

1. Crie um branch a partir da `main`: `git switch -c feat/<assunto>` (ou `fix/`, `docs/`, `hardware/`).
2. Lógica nova vai num `.h/.cpp` puro com teste em `tests/`; o `.ino` só liga hardware e lógica.
3. Rode `make -C tests` (ou `mingw32-make -C tests`) até ficar verde.
4. Suba `FW_VERSAO` em `versao.h` se mudar o firmware.
5. Abra um pull request: o template (`.github/PULL_REQUEST_TEMPLATE.md`) já traz as seções.
6. Espere o CI ficar verde (testes + compilação para ESP32).

## Checklist do PR

- [ ] `make -C tests` passa
- [ ] Sketch compila (CI verde)
- [ ] Testado na placa real (descrever no PR)
- [ ] Esquemático `.asc` atualizado se mudou hardware (e `docs/prints/esquematico.png` regenerado com `python tools/asc_render.py "Esquemático/ota_oled_menu.asc" -o docs/prints/esquematico.png`)
- [ ] Telas ilustrativas regeneradas se mudou layout (`python tools/oled_preview.py`)
- [ ] README e `docs/` atualizados
- [ ] `secrets.h` **não** versionado
- [ ] Fotos em `circuit_images/` se aplicável
