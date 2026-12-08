#include "unity.h"
#include "menu.h"

void setUp() {}
void tearDown() {}

static const uint32_t TO = 30000;

static void test_itens_padrao_sem_url() {
  Menu m(false, TO);
  TEST_ASSERT_EQUAL_UINT8(3, m.numItens());
  TEST_ASSERT_EQUAL(ItemMenu::INFO, m.item(0));
  TEST_ASSERT_EQUAL(ItemMenu::MODO_OTA, m.item(1));
  TEST_ASSERT_EQUAL(ItemMenu::REINICIAR, m.item(2));
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
  TEST_ASSERT_EQUAL_UINT8(0, m.cursor());
}

static void test_itens_com_url() {
  Menu m(true, TO);
  TEST_ASSERT_EQUAL_UINT8(4, m.numItens());
  TEST_ASSERT_EQUAL(ItemMenu::ATUALIZAR_URL, m.item(2));
  TEST_ASSERT_EQUAL(ItemMenu::REINICIAR, m.item(3));
}

static void test_rotulos() {
  TEST_ASSERT_EQUAL_STRING("Info", Menu::rotulo(ItemMenu::INFO));
  TEST_ASSERT_EQUAL_STRING("Modo OTA", Menu::rotulo(ItemMenu::MODO_OTA));
  TEST_ASSERT_EQUAL_STRING("Atualizar URL", Menu::rotulo(ItemMenu::ATUALIZAR_URL));
  TEST_ASSERT_EQUAL_STRING("Reiniciar", Menu::rotulo(ItemMenu::REINICIAR));
}

static void test_baixo_avanca_e_da_a_volta() {
  Menu m(false, TO);
  m.evento(Botao::BAIXO, 10);
  TEST_ASSERT_EQUAL_UINT8(1, m.cursor());
  m.evento(Botao::BAIXO, 20);
  TEST_ASSERT_EQUAL_UINT8(2, m.cursor());
  m.evento(Botao::BAIXO, 30);  // wrap
  TEST_ASSERT_EQUAL_UINT8(0, m.cursor());
}

static void test_cima_no_topo_vai_para_o_ultimo() {
  Menu m(true, TO);
  m.evento(Botao::CIMA, 10);
  TEST_ASSERT_EQUAL_UINT8(3, m.cursor());
  TEST_ASSERT_EQUAL(ItemMenu::REINICIAR, m.itemAtual());
  m.evento(Botao::CIMA, 20);
  TEST_ASSERT_EQUAL_UINT8(2, m.cursor());
}

static void test_ok_em_info_abre_e_ok_volta() {
  Menu m(false, TO);
  TEST_ASSERT_EQUAL(Acao::NENHUMA, m.evento(Botao::OK, 10));
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
  m.evento(Botao::CIMA, 20);  // cima/baixo não fazem nada na Info
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
  m.evento(Botao::OK, 30);
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
  TEST_ASSERT_EQUAL_UINT8(0, m.cursor());
}

static void test_modo_ota_abre_janela_e_ok_fecha() {
  Menu m(false, TO);
  m.evento(Botao::BAIXO, 10);
  TEST_ASSERT_EQUAL(Acao::ABRIR_OTA, m.evento(Botao::OK, 20));
  TEST_ASSERT_EQUAL(Tela::OTA, m.tela());
  TEST_ASSERT_EQUAL(Acao::NENHUMA, m.evento(Botao::BAIXO, 30));
  TEST_ASSERT_EQUAL(Tela::OTA, m.tela());
  TEST_ASSERT_EQUAL(Acao::FECHAR_OTA, m.evento(Botao::OK, 40));
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
  TEST_ASSERT_EQUAL_UINT8(1, m.cursor());  // cursor continua no Modo OTA
}

static void test_tela_ota_nao_expira_por_inatividade() {
  Menu m(false, TO);
  m.evento(Botao::BAIXO, 0);
  m.evento(Botao::OK, 0);
  m.evento(Botao::NENHUM, 10UL * 60UL * 1000UL);
  TEST_ASSERT_EQUAL(Tela::OTA, m.tela());
}

static void test_ota_encerrada_volta_ao_principal() {
  Menu m(false, TO);
  m.evento(Botao::BAIXO, 0);
  m.evento(Botao::OK, 0);
  m.otaEncerrada(300000);
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
}

static void test_ota_encerrada_fora_da_tela_ota_nao_muda_nada() {
  Menu m(false, TO);
  m.evento(Botao::OK, 0);  // Info
  m.otaEncerrada(10);
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
}

static void test_reiniciar_pede_confirmacao_com_nao_padrao() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);  // Reiniciar (wrap)
  TEST_ASSERT_EQUAL(Acao::NENHUMA, m.evento(Botao::OK, 10));
  TEST_ASSERT_EQUAL(Tela::CONFIRMA, m.tela());
  TEST_ASSERT_EQUAL(ItemMenu::REINICIAR, m.alvoConfirmacao());
  TEST_ASSERT_FALSE(m.confirmaSim());
}

static void test_confirmar_nao_cancela() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);
  m.evento(Botao::OK, 10);
  TEST_ASSERT_EQUAL(Acao::NENHUMA, m.evento(Botao::OK, 20));
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
  TEST_ASSERT_EQUAL_UINT8(2, m.cursor());
}

static void test_confirmar_sim_reinicia() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);
  m.evento(Botao::OK, 10);
  m.evento(Botao::BAIXO, 20);
  TEST_ASSERT_TRUE(m.confirmaSim());
  TEST_ASSERT_EQUAL(Acao::REINICIAR, m.evento(Botao::OK, 30));
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
}

static void test_cima_e_baixo_alternam_sim_nao() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);
  m.evento(Botao::OK, 10);
  m.evento(Botao::CIMA, 20);
  TEST_ASSERT_TRUE(m.confirmaSim());
  m.evento(Botao::CIMA, 30);
  TEST_ASSERT_FALSE(m.confirmaSim());
}

static void test_atualizar_url_com_confirmacao() {
  Menu m(true, TO);
  m.evento(Botao::BAIXO, 0);
  m.evento(Botao::BAIXO, 0);  // Atualizar URL
  m.evento(Botao::OK, 10);
  TEST_ASSERT_EQUAL(Tela::CONFIRMA, m.tela());
  TEST_ASSERT_EQUAL(ItemMenu::ATUALIZAR_URL, m.alvoConfirmacao());
  m.evento(Botao::BAIXO, 20);
  TEST_ASSERT_EQUAL(Acao::ATUALIZAR_URL, m.evento(Botao::OK, 30));
}

static void test_confirmacao_reabre_sempre_em_nao() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);
  m.evento(Botao::OK, 10);
  m.evento(Botao::BAIXO, 20);  // Sim
  m.evento(Botao::NENHUM, 20 + TO);  // timeout cancela
  m.evento(Botao::OK, 20 + TO + 10);
  TEST_ASSERT_EQUAL(Tela::CONFIRMA, m.tela());
  TEST_ASSERT_FALSE(m.confirmaSim());
}

static void test_timeout_na_info_volta_ao_principal() {
  Menu m(false, TO);
  m.evento(Botao::OK, 1000);
  m.evento(Botao::NENHUM, 1000 + TO - 1);
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
  m.evento(Botao::NENHUM, 1000 + TO);
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
}

static void test_timeout_na_confirmacao_cancela_sem_acao() {
  Menu m(false, TO);
  m.evento(Botao::CIMA, 0);
  m.evento(Botao::OK, 0);
  m.evento(Botao::BAIXO, 0);  // Sim selecionado
  TEST_ASSERT_EQUAL(Acao::NENHUMA, m.evento(Botao::NENHUM, TO));
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
  TEST_ASSERT_FALSE(m.confirmaSim());
}

static void test_botao_reinicia_contagem_de_inatividade() {
  Menu m(false, TO);
  m.evento(Botao::OK, 0);              // Info
  m.evento(Botao::CIMA, TO - 100);     // atividade
  m.evento(Botao::NENHUM, TO + 100);
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
}

static void test_timeout_no_principal_volta_cursor_ao_topo_e_fica_ocioso() {
  Menu m(false, TO);
  m.evento(Botao::BAIXO, 0);
  TEST_ASSERT_FALSE(m.ocioso(TO - 1));
  m.evento(Botao::NENHUM, TO);
  TEST_ASSERT_EQUAL_UINT8(0, m.cursor());
  TEST_ASSERT_TRUE(m.ocioso(TO));
  m.evento(Botao::BAIXO, TO + 5);
  TEST_ASSERT_FALSE(m.ocioso(TO + 5));
}

static void test_timeout_sobrevive_overflow_do_millis() {
  uint32_t inicio = 0xFFFFFF00UL;
  Menu m(false, TO, inicio);
  m.evento(Botao::OK, inicio);  // Info
  m.evento(Botao::NENHUM, inicio + 1000);  // passou de 0xFFFFFFFF, só 1 s depois
  TEST_ASSERT_EQUAL(Tela::INFO, m.tela());
  m.evento(Botao::NENHUM, inicio + TO);
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
}

static void test_despertar_tira_do_ocioso_sem_mover_cursor() {
  Menu m(false, TO);
  m.evento(Botao::NENHUM, TO);
  TEST_ASSERT_TRUE(m.ocioso(TO));
  m.despertar(TO + 10);
  TEST_ASSERT_FALSE(m.ocioso(TO + 10));
  TEST_ASSERT_EQUAL_UINT8(0, m.cursor());
  TEST_ASSERT_EQUAL(Tela::PRINCIPAL, m.tela());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_itens_padrao_sem_url);
  RUN_TEST(test_itens_com_url);
  RUN_TEST(test_rotulos);
  RUN_TEST(test_baixo_avanca_e_da_a_volta);
  RUN_TEST(test_cima_no_topo_vai_para_o_ultimo);
  RUN_TEST(test_ok_em_info_abre_e_ok_volta);
  RUN_TEST(test_modo_ota_abre_janela_e_ok_fecha);
  RUN_TEST(test_tela_ota_nao_expira_por_inatividade);
  RUN_TEST(test_ota_encerrada_volta_ao_principal);
  RUN_TEST(test_ota_encerrada_fora_da_tela_ota_nao_muda_nada);
  RUN_TEST(test_reiniciar_pede_confirmacao_com_nao_padrao);
  RUN_TEST(test_confirmar_nao_cancela);
  RUN_TEST(test_confirmar_sim_reinicia);
  RUN_TEST(test_cima_e_baixo_alternam_sim_nao);
  RUN_TEST(test_atualizar_url_com_confirmacao);
  RUN_TEST(test_confirmacao_reabre_sempre_em_nao);
  RUN_TEST(test_timeout_na_info_volta_ao_principal);
  RUN_TEST(test_timeout_na_confirmacao_cancela_sem_acao);
  RUN_TEST(test_botao_reinicia_contagem_de_inatividade);
  RUN_TEST(test_timeout_no_principal_volta_cursor_ao_topo_e_fica_ocioso);
  RUN_TEST(test_timeout_sobrevive_overflow_do_millis);
  RUN_TEST(test_despertar_tira_do_ocioso_sem_mover_cursor);
  return UNITY_END();
}
