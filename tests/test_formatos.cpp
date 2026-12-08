#include "unity.h"
#include "formatos.h"

void setUp() {}
void tearDown() {}

static char buf[32];

static void test_uptime_zero() {
  formataUptime(0, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("00:00:00", buf);
}

static void test_uptime_horas_minutos_segundos() {
  formataUptime((3600ULL * 2 + 60 * 3 + 4) * 1000ULL + 999, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("02:03:04", buf);
}

static void test_uptime_quase_um_dia() {
  formataUptime(86399999ULL, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("23:59:59", buf);
}

static void test_uptime_com_dias() {
  formataUptime(86400000ULL * 3 + 5000ULL, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("3d 00:00:05", buf);
}

static void test_uptime_alem_do_overflow_de_32_bits() {
  // 60 dias: millis() de 32 bits já teria dado a volta (49,7 dias)
  formataUptime(86400000ULL * 60, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("60d 00:00:00", buf);
}

static void test_uptime_buffer_pequeno_nao_estoura() {
  char p[6];
  formataUptime(86400000ULL * 3, p, sizeof p);
  TEST_ASSERT_EQUAL_UINT8('\0', p[5]);
}

static void test_contagem_cheia() {
  formataContagem(300000, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("5:00", buf);
}

static void test_contagem_arredonda_para_cima() {
  formataContagem(299001, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("5:00", buf);
  formataContagem(299000, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("4:59", buf);
  formataContagem(1, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("0:01", buf);
}

static void test_contagem_zero() {
  formataContagem(0, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("0:00", buf);
}

static void test_contagem_mais_de_10_minutos() {
  formataContagem(754000, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("12:34", buf);
}

static void test_bytes() {
  formataBytes(512, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("512 B", buf);
  formataBytes(1023, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("1023 B", buf);
  formataBytes(1024, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("1.0 kB", buf);
  formataBytes(234567, buf, sizeof buf);  // 229,07 kB (heap livre típico)
  TEST_ASSERT_EQUAL_STRING("229.1 kB", buf);
  formataBytes(1310720, buf, sizeof buf);  // slot OTA de 1,25 MB
  TEST_ASSERT_EQUAL_STRING("1.25 MB", buf);
  formataBytes(0xFFFFFFFFUL, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("4096.00 MB", buf);
}

static void test_percentual() {
  TEST_ASSERT_EQUAL_UINT8(0, percentual(0, 1000));
  TEST_ASSERT_EQUAL_UINT8(50, percentual(500, 1000));
  TEST_ASSERT_EQUAL_UINT8(99, percentual(999, 1000));
  TEST_ASSERT_EQUAL_UINT8(100, percentual(1000, 1000));
}

static void test_percentual_casos_de_borda() {
  TEST_ASSERT_EQUAL_UINT8(0, percentual(123, 0));       // total desconhecido
  TEST_ASSERT_EQUAL_UINT8(100, percentual(2000, 1000)); // nunca passa de 100
  // sem overflow: feito*100 não cabe em 32 bits
  TEST_ASSERT_EQUAL_UINT8(50, percentual(0x7FFFFFFFUL, 0xFFFFFFFEUL));
}

static void test_largura_barra() {
  TEST_ASSERT_EQUAL_UINT16(0, larguraBarra(0, 120));
  TEST_ASSERT_EQUAL_UINT16(60, larguraBarra(50, 120));
  TEST_ASSERT_EQUAL_UINT16(120, larguraBarra(100, 120));
  TEST_ASSERT_EQUAL_UINT16(120, larguraBarra(250, 120));  // satura
  TEST_ASSERT_EQUAL_UINT16(1, larguraBarra(1, 124));
}

static void test_barras_rssi() {
  TEST_ASSERT_EQUAL_UINT8(0, barrasRssi(0));    // sem conexão
  TEST_ASSERT_EQUAL_UINT8(4, barrasRssi(-40));
  TEST_ASSERT_EQUAL_UINT8(4, barrasRssi(-55));
  TEST_ASSERT_EQUAL_UINT8(3, barrasRssi(-56));
  TEST_ASSERT_EQUAL_UINT8(3, barrasRssi(-67));
  TEST_ASSERT_EQUAL_UINT8(2, barrasRssi(-75));
  TEST_ASSERT_EQUAL_UINT8(1, barrasRssi(-85));
  TEST_ASSERT_EQUAL_UINT8(0, barrasRssi(-90));
}

static void test_limitador_progresso() {
  LimitadorProgresso l;
  TEST_ASSERT_TRUE(l.mudou(0));    // primeiro quadro sempre desenha
  TEST_ASSERT_FALSE(l.mudou(0));
  TEST_ASSERT_TRUE(l.mudou(1));
  TEST_ASSERT_FALSE(l.mudou(1));
  l.reiniciar();
  TEST_ASSERT_TRUE(l.mudou(1));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_uptime_zero);
  RUN_TEST(test_uptime_horas_minutos_segundos);
  RUN_TEST(test_uptime_quase_um_dia);
  RUN_TEST(test_uptime_com_dias);
  RUN_TEST(test_uptime_alem_do_overflow_de_32_bits);
  RUN_TEST(test_uptime_buffer_pequeno_nao_estoura);
  RUN_TEST(test_contagem_cheia);
  RUN_TEST(test_contagem_arredonda_para_cima);
  RUN_TEST(test_contagem_zero);
  RUN_TEST(test_contagem_mais_de_10_minutos);
  RUN_TEST(test_bytes);
  RUN_TEST(test_percentual);
  RUN_TEST(test_percentual_casos_de_borda);
  RUN_TEST(test_largura_barra);
  RUN_TEST(test_barras_rssi);
  RUN_TEST(test_limitador_progresso);
  return UNITY_END();
}
