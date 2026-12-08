#pragma once
// Máquina de estados do menu da OLED, em C++ puro (sem Arduino.h): testável no host.
// O .ino só traduz botões em eventos, executa a Acao devolvida e desenha a tela atual.
#include <stdint.h>

enum class Botao : uint8_t { NENHUM, CIMA, BAIXO, OK };

enum class Tela : uint8_t {
  PRINCIPAL,   // lista de itens com cursor
  INFO,        // IP, RSSI, versão, heap, uptime
  OTA,         // janela OTA aberta, contagem regressiva
  CONFIRMA     // "Tem certeza?" com Sim/Não (Reiniciar ou Atualizar por URL)
};

enum class ItemMenu : uint8_t { INFO, MODO_OTA, ATUALIZAR_URL, REINICIAR };

// O que o firmware precisa fazer depois de um evento.
enum class Acao : uint8_t { NENHUMA, ABRIR_OTA, FECHAR_OTA, REINICIAR, ATUALIZAR_URL };

class Menu {
 public:
  static const uint8_t MAX_ITENS = 4;

  // comAtualizarUrl: mostra o item "Atualizar URL" (só quando há URL configurada).
  // timeoutMs: inatividade que faz Info/Confirmação voltarem ao menu principal.
  explicit Menu(bool comAtualizarUrl = false, uint32_t timeoutMs = 30000UL, uint32_t agora = 0);

  // Entrega um evento de botão (ou Botao::NENHUM a cada volta do loop, só para
  // checar o timeout de inatividade). Devolve a ação a executar.
  Acao evento(Botao b, uint32_t agora);

  // O firmware avisa que a janela OTA terminou sozinha (expirou ou falhou):
  // se a tela OTA estiver aberta, volta ao menu principal.
  void otaEncerrada(uint32_t agora);

  Tela tela() const { return tela_; }
  uint8_t cursor() const { return cursor_; }
  uint8_t numItens() const { return numItens_; }
  ItemMenu item(uint8_t i) const { return itens_[i < numItens_ ? i : 0]; }
  ItemMenu itemAtual() const { return itens_[cursor_]; }
  static const char* rotulo(ItemMenu it);

  // Tela CONFIRMA: qual ação está sendo confirmada e se "Sim" está selecionado.
  ItemMenu alvoConfirmacao() const { return alvo_; }
  bool confirmaSim() const { return sim_; }

  // Registra atividade sem mexer no menu (ex.: o primeiro toque só acende a tela).
  void despertar(uint32_t agora) { ultimaAtividade_ = agora; }

  // Menu principal parado há mais que o timeout (o .ino pode escurecer a tela).
  bool ocioso(uint32_t agora) const;

 private:
  Acao selecionar(uint32_t agora);
  void voltarPrincipal();

  ItemMenu itens_[MAX_ITENS];
  uint8_t  numItens_;
  uint32_t timeout_;
  uint32_t ultimaAtividade_;
  Tela     tela_   = Tela::PRINCIPAL;
  uint8_t  cursor_ = 0;
  ItemMenu alvo_   = ItemMenu::REINICIAR;
  bool     sim_    = false;
};
