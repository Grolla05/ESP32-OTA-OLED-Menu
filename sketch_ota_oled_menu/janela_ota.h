#pragma once
// Janela de atualização OTA com tempo limitado, em C++ puro (sem Arduino.h).
// O ArduinoOTA só fica escutando enquanto a janela está aberta; durante um
// upload em andamento a janela nunca expira.
#include <stdint.h>

class JanelaOta {
 public:
  static const uint32_t DURACAO_PADRAO_MS = 5UL * 60UL * 1000UL;  // 5 min

  explicit JanelaOta(uint32_t duracaoMs = DURACAO_PADRAO_MS) : duracao_(duracaoMs) {}

  void abrir(uint32_t agora);
  void fechar();

  // Chamados pelos callbacks do ArduinoOTA (onStart / onEnd / onError).
  void inicioUpload();
  // ok=false: upload falhou, a janela recomeça cheia para tentar de novo.
  void fimUpload(bool ok, uint32_t agora);

  // Chamar a cada volta do loop. Devolve true só na volta em que a janela expira.
  bool atualizar(uint32_t agora);

  bool aberta() const { return aberta_; }
  bool emUpload() const { return emUpload_; }
  uint32_t restanteMs(uint32_t agora) const;
  uint32_t duracaoMs() const { return duracao_; }

 private:
  uint32_t duracao_;
  uint32_t abertaEm_ = 0;
  bool     aberta_   = false;
  bool     emUpload_ = false;
};
