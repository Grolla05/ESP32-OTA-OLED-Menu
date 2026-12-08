#!/usr/bin/env python3
"""
oled_preview.py — gera PNGs ilustrativos das telas da OLED (128x64) do
OTA OLED Menu, reproduzindo o layout desenhado no firmware. Não é captura
real da placa: serve para a documentação.

Uso: python tools/oled_preview.py [pasta_saida]   (padrão: docs/prints)
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

W, H, ESCALA = 128, 64, 5


def _fonte(tam):
    # Monoespaçada pequena, parecida com a fonte 5x7 do Adafruit GFX (6 px por caractere).
    for nome in ("consola.ttf", "C:/Windows/Fonts/consola.ttf", "DejaVuSansMono.ttf",
                 "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"):
        try:
            return ImageFont.truetype(nome, tam)
        except OSError:
            continue
    return ImageFont.load_default()


FONTE = _fonte(10)


def nova():
    img = Image.new("1", (W, H), 0)
    return img, ImageDraw.Draw(img)


def txt(d, x, y, s, cor=1):
    d.text((x, y - 2), s, fill=cor, font=FONTE)


def grande(d, x, y, s):
    tmp = Image.new("1", (W, 12), 0)
    ImageDraw.Draw(tmp).text((0, -2), s, fill=1, font=FONTE)
    tmp = tmp.resize((W * 2, 24), Image.NEAREST)
    d.bitmap((x, y), tmp, fill=1)


def cabecalho(d, titulo, barras=3):
    d.rectangle([0, 0, W - 1, 10], fill=1)
    txt(d, 2, 1, titulo, 0)
    for i in range(4):
        h, x = 2 + i * 2, 112 + i * 4
        if i < barras:
            d.rectangle([x, 9 - h, x + 2, 8], fill=0)
        else:
            d.point((x + 1, 8), fill=0)


def barra(d, y, pct):
    d.rectangle([0, y, W - 1, y + 9], outline=1)
    larg = (W - 4) * pct // 100
    if larg:
        d.rectangle([2, y + 2, 2 + larg - 1, y + 7], fill=1)


def tela_menu():
    img, d = nova()
    cabecalho(d, "MENU  v1.0.0")
    itens = ["Info", "Modo OTA", "Atualizar URL", "Reiniciar"]
    for i, it in enumerate(itens):
        y = 14 + i * 12
        sel = i == 1
        if sel:
            d.rectangle([0, y - 2, W - 1, y + 8], fill=1)
        txt(d, 4, y, ("> " if sel else "  ") + it, 0 if sel else 1)
    return img


def tela_info():
    img, d = nova()
    cabecalho(d, "INFO")
    linhas = ["IP: 192.168.0.42", "RSSI: -61 dBm", "Versao: 1.0.0",
              "Heap: 229.1 kB", "Up: 02:03:04", "Part: app1"]
    for i, l in enumerate(linhas):
        txt(d, 0, 13 + i * 8, l)
    return img


def tela_ota():
    img, d = nova()
    cabecalho(d, "MODO OTA")
    txt(d, 0, 13, "esp32-ota-menu")
    txt(d, 0, 22, "192.168.0.42")
    grande(d, 34, 32, "4:37")
    txt(d, 86, 38, "OK=sai")
    barra(d, 53, 92)
    return img


def tela_confirma():
    img, d = nova()
    cabecalho(d, "CONFIRMAR")
    txt(d, 0, 18, "Reiniciar o ESP32?")
    for i, op in enumerate(["Nao", "Sim"]):
        x, sel = 14 + i * 60, i == 0
        if sel:
            d.rounded_rectangle([x - 4, 38, x + 35, 53], 3, fill=1)
        else:
            d.rounded_rectangle([x - 4, 38, x + 35, 53], 3, outline=1)
        txt(d, x + 7, 42, op, 0 if sel else 1)
    return img


def tela_progresso():
    img, d = nova()
    cabecalho(d, "RECEBENDO OTA")
    grande(d, 46, 15, "57%")
    barra(d, 36, 57)
    txt(d, 0, 52, "534.2 kB/937.0 kB")
    return img


def exportar(img, caminho):
    # pixels acesos em azul-claro sobre fundo preto, com moldura (aparência do módulo)
    rgb = Image.new("RGB", (W, H), (8, 8, 12))
    acesos = Image.new("RGB", (W, H), (120, 200, 255))
    rgb.paste(acesos, mask=img)
    rgb = rgb.resize((W * ESCALA, H * ESCALA), Image.NEAREST)
    m = 24
    final = Image.new("RGB", (rgb.width + 2 * m, rgb.height + 2 * m), (30, 30, 36))
    final.paste(rgb, (m, m))
    final.save(caminho)
    print("PNG:", caminho)


def main():
    pasta = sys.argv[1] if len(sys.argv) > 1 else "docs/prints"
    os.makedirs(pasta, exist_ok=True)
    for nome, f in [("oled_menu", tela_menu), ("oled_info", tela_info), ("oled_modo_ota", tela_ota),
                    ("oled_confirmar", tela_confirma), ("oled_progresso", tela_progresso)]:
        exportar(f(), os.path.join(pasta, nome + ".png"))


if __name__ == "__main__":
    main()
