#include "janela_ota.h"

void JanelaOta::abrir(uint32_t agora) {
  aberta_   = true;
  emUpload_ = false;
  abertaEm_ = agora;
}

void JanelaOta::fechar() {
  aberta_   = false;
  emUpload_ = false;
}

void JanelaOta::inicioUpload() {
  if (aberta_) emUpload_ = true;
}

void JanelaOta::fimUpload(bool ok, uint32_t agora) {
  emUpload_ = false;
  if (ok) {
    aberta_ = false;  // o ESP32 vai reiniciar com o firmware novo
  } else if (aberta_) {
    abertaEm_ = agora;  // recomeça a contagem para nova tentativa
  }
}

uint32_t JanelaOta::restanteMs(uint32_t agora) const {
  if (!aberta_) return 0;
  uint32_t passou = agora - abertaEm_;  // aritmética sem sinal: segura no overflow do millis()
  return passou >= duracao_ ? 0 : duracao_ - passou;
}

bool JanelaOta::atualizar(uint32_t agora) {
  if (!aberta_ || emUpload_) return false;
  if ((uint32_t)(agora - abertaEm_) >= duracao_) {
    aberta_ = false;
    return true;
  }
  return false;
}
