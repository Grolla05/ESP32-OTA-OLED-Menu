#include "formatos.h"

#include <stdio.h>

void formataUptime(uint64_t ms, char* buf, size_t tam) {
  uint64_t s = ms / 1000ULL;
  unsigned long dias = (unsigned long)(s / 86400ULL);
  unsigned h = (unsigned)((s % 86400ULL) / 3600ULL);
  unsigned m = (unsigned)((s % 3600ULL) / 60ULL);
  unsigned seg = (unsigned)(s % 60ULL);
  if (dias > 0)
    snprintf(buf, tam, "%lud %02u:%02u:%02u", dias, h, m, seg);
  else
    snprintf(buf, tam, "%02u:%02u:%02u", h, m, seg);
}

void formataContagem(uint32_t ms, char* buf, size_t tam) {
  uint32_t s = ms / 1000UL + (ms % 1000UL ? 1 : 0);
  snprintf(buf, tam, "%lu:%02lu", (unsigned long)(s / 60UL), (unsigned long)(s % 60UL));
}

void formataBytes(uint32_t bytes, char* buf, size_t tam) {
  const uint64_t KB = 1024ULL, MB = 1024ULL * 1024ULL;
  uint64_t b = bytes;
  if (b < KB) {
    snprintf(buf, tam, "%lu B", (unsigned long)b);
  } else if (b < MB) {
    uint64_t dec = (b * 10ULL + KB / 2) / KB;  // décimos de kB, arredondado
    snprintf(buf, tam, "%lu.%lu kB", (unsigned long)(dec / 10), (unsigned long)(dec % 10));
  } else {
    uint64_t cent = (b * 100ULL + MB / 2) / MB;  // centésimos de MB
    snprintf(buf, tam, "%lu.%02lu MB", (unsigned long)(cent / 100), (unsigned long)(cent % 100));
  }
}

uint8_t percentual(uint32_t feito, uint32_t total) {
  if (total == 0) return 0;
  if (feito >= total) return 100;
  return (uint8_t)(((uint64_t)feito * 100ULL) / total);
}

uint16_t larguraBarra(uint8_t pct, uint16_t larguraTotal) {
  if (pct > 100) pct = 100;
  return (uint16_t)(((uint32_t)larguraTotal * pct) / 100U);
}

uint8_t barrasRssi(int rssi) {
  if (rssi >= 0) return 0;
  if (rssi >= -55) return 4;
  if (rssi >= -67) return 3;
  if (rssi >= -75) return 2;
  if (rssi >= -85) return 1;
  return 0;
}

bool LimitadorProgresso::mudou(uint8_t pct) {
  if ((int)pct == ultimo_) return false;
  ultimo_ = pct;
  return true;
}
