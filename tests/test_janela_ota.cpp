#include "unity.h"
#include "janela_ota.h"

void setUp() {}
void tearDown() {}

static const uint32_t D = JanelaOta::DURACAO_PADRAO_MS;

static void test_duracao_padrao_5_minutos() {
  TEST_ASSERT_EQUAL_UINT32(300000UL, D);
  JanelaOta j;
  TEST_ASSERT_EQUAL_UINT32(300000UL, j.duracaoMs());
}

static void test_comeca_fechada() {
  JanelaOta j;
  TEST_ASSERT_FALSE(j.aberta());
  TEST_ASSERT_EQUAL_UINT32(0, j.restanteMs(1234));
  TEST_ASSERT_FALSE(j.atualizar(1234));
}

static void test_abrir_e_contagem_regressiva() {
  JanelaOta j;
  j.abrir(1000);
  TEST_ASSERT_TRUE(j.aberta());
  TEST_ASSERT_EQUAL_UINT32(D, j.restanteMs(1000));
  TEST_ASSERT_EQUAL_UINT32(D - 60000, j.restanteMs(61000));
}

static void test_expira_exatamente_no_fim_e_avisa_uma_vez() {
  JanelaOta j;
  j.abrir(0);
  TEST_ASSERT_FALSE(j.atualizar(D - 1));
  TEST_ASSERT_TRUE(j.aberta());
  TEST_ASSERT_TRUE(j.atualizar(D));
  TEST_ASSERT_FALSE(j.aberta());
  TEST_ASSERT_FALSE(j.atualizar(D + 1));
  TEST_ASSERT_EQUAL_UINT32(0, j.restanteMs(D + 1));
}

static void test_fechar_manual() {
  JanelaOta j;
  j.abrir(0);
  j.fechar();
  TEST_ASSERT_FALSE(j.aberta());
  TEST_ASSERT_FALSE(j.atualizar(D));
}

static void test_upload_em_andamento_nao_expira() {
  JanelaOta j;
  j.abrir(0);
  j.inicioUpload();
  TEST_ASSERT_TRUE(j.emUpload());
  TEST_ASSERT_FALSE(j.atualizar(D + 60000));
  TEST_ASSERT_TRUE(j.aberta());
}

static void test_upload_ok_fecha_janela() {
  JanelaOta j;
  j.abrir(0);
  j.inicioUpload();
  j.fimUpload(true, 1000);
  TEST_ASSERT_FALSE(j.aberta());
  TEST_ASSERT_FALSE(j.emUpload());
}

static void test_upload_com_erro_recomeca_contagem() {
  JanelaOta j;
  j.abrir(0);
  j.inicioUpload();
  j.fimUpload(false, 200000);
  TEST_ASSERT_TRUE(j.aberta());
  TEST_ASSERT_FALSE(j.emUpload());
  TEST_ASSERT_EQUAL_UINT32(D, j.restanteMs(200000));
  TEST_ASSERT_FALSE(j.atualizar(200000 + D - 1));
  TEST_ASSERT_TRUE(j.atualizar(200000 + D));
}

static void test_upload_ignorado_com_janela_fechada() {
  JanelaOta j;
  j.inicioUpload();
  TEST_ASSERT_FALSE(j.emUpload());
  j.fimUpload(false, 10);
  TEST_ASSERT_FALSE(j.aberta());
}

static void test_reabrir_reinicia_contagem() {
  JanelaOta j;
  j.abrir(0);
  j.abrir(100000);
  TEST_ASSERT_EQUAL_UINT32(D, j.restanteMs(100000));
}

static void test_overflow_do_millis() {
  JanelaOta j;
  uint32_t inicio = 0xFFFFF000UL;
  j.abrir(inicio);
  TEST_ASSERT_EQUAL_UINT32(D - 0x2000UL, j.restanteMs(inicio + 0x2000UL));  // já deu a volta
  TEST_ASSERT_FALSE(j.atualizar(inicio + 0x2000UL));
  TEST_ASSERT_TRUE(j.atualizar(inicio + D));
}

static void test_duracao_customizada() {
  JanelaOta j(10000);
  j.abrir(0);
  TEST_ASSERT_TRUE(j.atualizar(10000));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_duracao_padrao_5_minutos);
  RUN_TEST(test_comeca_fechada);
  RUN_TEST(test_abrir_e_contagem_regressiva);
  RUN_TEST(test_expira_exatamente_no_fim_e_avisa_uma_vez);
  RUN_TEST(test_fechar_manual);
  RUN_TEST(test_upload_em_andamento_nao_expira);
  RUN_TEST(test_upload_ok_fecha_janela);
  RUN_TEST(test_upload_com_erro_recomeca_contagem);
  RUN_TEST(test_upload_ignorado_com_janela_fechada);
  RUN_TEST(test_reabrir_reinicia_contagem);
  RUN_TEST(test_overflow_do_millis);
  RUN_TEST(test_duracao_customizada);
  return UNITY_END();
}
