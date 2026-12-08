#include "menu.h"

Menu::Menu(bool comAtualizarUrl, uint32_t timeoutMs, uint32_t agora)
    : numItens_(0), timeout_(timeoutMs), ultimaAtividade_(agora) {
  itens_[numItens_++] = ItemMenu::INFO;
  itens_[numItens_++] = ItemMenu::MODO_OTA;
  if (comAtualizarUrl) itens_[numItens_++] = ItemMenu::ATUALIZAR_URL;
  itens_[numItens_++] = ItemMenu::REINICIAR;
}

const char* Menu::rotulo(ItemMenu it) {
  switch (it) {
    case ItemMenu::INFO:          return "Info";
    case ItemMenu::MODO_OTA:      return "Modo OTA";
    case ItemMenu::ATUALIZAR_URL: return "Atualizar URL";
    case ItemMenu::REINICIAR:     return "Reiniciar";
  }
  return "?";
}

void Menu::voltarPrincipal() {
  tela_ = Tela::PRINCIPAL;
  sim_  = false;
}

bool Menu::ocioso(uint32_t agora) const {
  return tela_ == Tela::PRINCIPAL && (uint32_t)(agora - ultimaAtividade_) >= timeout_;
}

void Menu::otaEncerrada(uint32_t agora) {
  if (tela_ == Tela::OTA) {
    voltarPrincipal();
    ultimaAtividade_ = agora;
  }
}

Acao Menu::selecionar(uint32_t agora) {
  (void)agora;
  switch (itens_[cursor_]) {
    case ItemMenu::INFO:
      tela_ = Tela::INFO;
      return Acao::NENHUMA;
    case ItemMenu::MODO_OTA:
      tela_ = Tela::OTA;
      return Acao::ABRIR_OTA;
    case ItemMenu::ATUALIZAR_URL:
    case ItemMenu::REINICIAR:
      alvo_ = itens_[cursor_];
      sim_  = false;  // padrão seguro: "Não"
      tela_ = Tela::CONFIRMA;
      return Acao::NENHUMA;
  }
  return Acao::NENHUMA;
}

Acao Menu::evento(Botao b, uint32_t agora) {
  if (b == Botao::NENHUM) {
    // Timeout de inatividade: Info e Confirmação voltam ao principal (confirmação
    // é cancelada). A tela OTA não expira aqui: a própria janela tem contagem.
    bool expirou = (uint32_t)(agora - ultimaAtividade_) >= timeout_;
    if (expirou && (tela_ == Tela::INFO || tela_ == Tela::CONFIRMA)) {
      voltarPrincipal();
      ultimaAtividade_ = agora;
    } else if (expirou && tela_ == Tela::PRINCIPAL && cursor_ != 0) {
      cursor_ = 0;  // ao "acordar", o cursor começa do topo
    }
    return Acao::NENHUMA;
  }

  ultimaAtividade_ = agora;

  switch (tela_) {
    case Tela::PRINCIPAL:
      if (b == Botao::CIMA)  cursor_ = (cursor_ == 0) ? numItens_ - 1 : cursor_ - 1;
      if (b == Botao::BAIXO) cursor_ = (cursor_ + 1 >= numItens_) ? 0 : cursor_ + 1;
      if (b == Botao::OK)    return selecionar(agora);
      return Acao::NENHUMA;

    case Tela::INFO:
      if (b == Botao::OK) voltarPrincipal();
      return Acao::NENHUMA;

    case Tela::OTA:
      if (b == Botao::OK) {
        voltarPrincipal();
        return Acao::FECHAR_OTA;
      }
      return Acao::NENHUMA;

    case Tela::CONFIRMA:
      if (b == Botao::CIMA || b == Botao::BAIXO) {
        sim_ = !sim_;
        return Acao::NENHUMA;
      }
      if (sim_) {
        ItemMenu alvo = alvo_;
        voltarPrincipal();
        return alvo == ItemMenu::REINICIAR ? Acao::REINICIAR : Acao::ATUALIZAR_URL;
      }
      voltarPrincipal();  // "Não": cancela, cursor continua no item
      return Acao::NENHUMA;
  }
  return Acao::NENHUMA;
}
