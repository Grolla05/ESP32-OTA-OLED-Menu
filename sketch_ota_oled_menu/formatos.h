#pragma once
// Formatação de textos e cálculos da tela, em C++ puro (sem Arduino.h).
#include <stddef.h>
#include <stdint.h>

// Uptime: "HH:MM:SS" ou "Nd HH:MM:SS" quando passa de 1 dia.
void formataUptime(uint64_t ms, char* buf, size_t tam);

// Contagem regressiva "M:SS", arredondando o segundo para cima
// (300000 ms -> "5:00", 1 ms -> "0:01", 0 -> "0:00").
void formataContagem(uint32_t ms, char* buf, size_t tam);

// Bytes legíveis: "512 B", "123.4 kB", "3.25 MB" (só aritmética inteira).
void formataBytes(uint32_t bytes, char* buf, size_t tam);

// Percentual 0..100 de feito/total, sem overflow (total 0 -> 0, feito > total -> 100).
uint8_t percentual(uint32_t feito, uint32_t total);

// Largura em pixels do preenchimento da barra de progresso.
uint16_t larguraBarra(uint8_t pct, uint16_t larguraTotal);

// Intensidade do sinal Wi-Fi em 0..4 barras (rssi >= 0 = inválido/sem conexão).
uint8_t barrasRssi(int rssi);

// Evita redesenhar a OLED a cada pacote do OTA (cada quadro I2C custa ~25 ms
// e deixaria o upload lento): só devolve true quando o percentual muda.
class LimitadorProgresso {
 public:
  void reiniciar() { ultimo_ = -1; }
  bool mudou(uint8_t pct);

 private:
  int ultimo_ = -1;
};
