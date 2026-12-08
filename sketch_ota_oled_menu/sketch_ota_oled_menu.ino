/*
 * OTA OLED Menu — atualizador de firmware por Wi-Fi com menu na OLED (ESP32)
 * Autor: Felipe Grolla
 *
 *   GPIO21 -> SDA da OLED          GPIO22 -> SCL da OLED
 *   GPIO25 -> botão CIMA           (outro lado no GND, INPUT_PULLUP)
 *   GPIO26 -> botão BAIXO          (outro lado no GND, INPUT_PULLUP)
 *   GPIO27 -> botão OK             (outro lado no GND, INPUT_PULLUP)
 *   3V3    -> VCC da OLED          GND    -> GND comum
 *
 * Menu: Info (IP, RSSI, versão, heap, uptime, partição) · Modo OTA (janela de
 * 5 min para o ArduinoOTA) · Atualizar URL (opcional, HTTPUpdate) · Reiniciar.
 *
 * Partição: use um esquema com DOIS slots OTA (app0/app1), por exemplo o padrão
 * "Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)". "Huge APP" NÃO tem OTA.
 *
 * A lógica (menu, janela OTA, formatação) fica em .h/.cpp sem Arduino.h e é
 * testada no PC (pasta tests/). Este .ino só cuida de hardware, rede e desenho.
 * Credenciais: copie secrets_example.h para secrets.h e preencha.
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoOTA.h>
#include <HTTPUpdate.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <esp_ota_ops.h>
#include <esp_timer.h>
#include "secrets.h"
#include "versao.h"
#include "debounce.h"
#include "menu.h"
#include "janela_ota.h"
#include "formatos.h"

#define OLED_LARGURA   128
#define OLED_ALTURA     64
#define OLED_ENDERECO 0x3C

const uint8_t PIN_SDA   = 21;
const uint8_t PIN_SCL   = 22;
const uint8_t PIN_CIMA  = 25;
const uint8_t PIN_BAIXO = 26;
const uint8_t PIN_OK    = 27;

#define WIFI_RETRY_MS     10000UL
#define FRAME_MS            100UL
#define INATIVIDADE_MS    30000UL
#define MENSAGEM_MS        3000UL

Adafruit_SSD1306 display(OLED_LARGURA, OLED_ALTURA, &Wire, -1);

Debounce btnCima(40, true), btnBaixo(40, true), btnOk(40, true);
Menu menu(sizeof(OTA_URL_BIN) > 1, INATIVIDADE_MS);
JanelaOta janela;
LimitadorProgresso limitador;

uint32_t ultimaTentativaWiFi = 0;
uint32_t ultimoFrame         = 0;
bool     otaEscutando        = false;  // ArduinoOTA.begin() já foi chamado
bool     telaEscura          = false;
bool     temSlotOta          = true;   // a tabela de partição tem app0/app1?

// Mensagem temporária (erro de OTA, falta de Wi-Fi...) sobre qualquer tela.
char     mensagem[48]  = "";
uint32_t mensagemDesde = 0;

void mostrarMensagem(const char* txt) {
  strncpy(mensagem, txt, sizeof(mensagem) - 1);
  mensagem[sizeof(mensagem) - 1] = '\0';
  mensagemDesde = millis();
}

// ---------------------------------------------------------------- Wi-Fi ----
// Não bloqueante: tenta de novo a cada WIFI_RETRY_MS, nunca trava o loop.
void garantirWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  if (ultimaTentativaWiFi != 0 && millis() - ultimaTentativaWiFi < WIFI_RETRY_MS) return;
  ultimaTentativaWiFi = millis();
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
}

// ------------------------------------------------------------- Desenho -----
void cabecalho(const char* titulo) {
  display.fillRect(0, 0, OLED_LARGURA, 11, WHITE);
  display.setTextColor(BLACK);
  display.setCursor(2, 2);
  display.print(titulo);
  // Ícone de sinal Wi-Fi (4 barras) no canto direito
  uint8_t barras = WiFi.status() == WL_CONNECTED ? barrasRssi(WiFi.RSSI()) : 0;
  for (uint8_t i = 0; i < 4; i++) {
    int16_t h = 2 + i * 2, x = 112 + i * 4;
    if (i < barras) display.fillRect(x, 9 - h, 3, h, BLACK);
    else            display.drawPixel(x + 1, 8, BLACK);
  }
  display.setTextColor(WHITE);
}

void barraProgresso(int16_t y, uint8_t pct) {
  display.drawRect(0, y, OLED_LARGURA, 10, WHITE);
  display.fillRect(2, y + 2, larguraBarra(pct, OLED_LARGURA - 4), 6, WHITE);
}

const char* nomeParticao() {
  const esp_partition_t* p = esp_ota_get_running_partition();
  return p ? p->label : "?";
}

void desenharPrincipal() {
  cabecalho("MENU  v" FW_VERSAO);
  for (uint8_t i = 0; i < menu.numItens(); i++) {
    int16_t y = 14 + i * 12;
    if (i == menu.cursor()) {
      display.fillRect(0, y - 2, OLED_LARGURA, 11, WHITE);
      display.setTextColor(BLACK);
    }
    display.setCursor(4, y);
    display.print(i == menu.cursor() ? "> " : "  ");
    display.print(Menu::rotulo(menu.item(i)));
    if (menu.item(i) == ItemMenu::MODO_OTA && janela.aberta()) display.print(" *");
    display.setTextColor(WHITE);
  }
}

void desenharInfo() {
  char tmp[24];
  cabecalho("INFO");
  display.setCursor(0, 14);
  if (WiFi.status() == WL_CONNECTED) {
    display.printf("IP: %s\n", WiFi.localIP().toString().c_str());
    display.printf("RSSI: %d dBm\n", WiFi.RSSI());
  } else {
    display.println("IP: sem Wi-Fi");
    display.println("RSSI: --");
  }
  display.printf("Versao: %s\n", FW_VERSAO);
  formataBytes(ESP.getFreeHeap(), tmp, sizeof tmp);
  display.printf("Heap: %s\n", tmp);
  formataUptime((uint64_t)(esp_timer_get_time() / 1000LL), tmp, sizeof tmp);
  display.printf("Up: %s\n", tmp);
  display.printf("Part: %s%s", nomeParticao(), temSlotOta ? "" : " SEM OTA!");
}

void desenharOta() {
  char tmp[12];
  cabecalho("MODO OTA");
  display.setCursor(0, 14);
  display.printf("%s\n", OTA_HOSTNAME);
  if (WiFi.status() == WL_CONNECTED) display.printf("%s\n", WiFi.localIP().toString().c_str());
  else                               display.println("aguardando Wi-Fi...");

  uint32_t resta = janela.restanteMs(millis());
  formataContagem(resta, tmp, sizeof tmp);
  display.setTextSize(2);
  display.setCursor(34, 34);
  display.print(tmp);
  display.setTextSize(1);
  barraProgresso(53, percentual(resta, janela.duracaoMs()));
  display.setCursor(86, 38);
  display.print("OK=sai");
}

void desenharConfirma() {
  cabecalho("CONFIRMAR");
  display.setCursor(0, 18);
  display.println(menu.alvoConfirmacao() == ItemMenu::REINICIAR ? "Reiniciar o ESP32?"
                                                                : "Atualizar pela URL?");
  const char* opcoes[2] = {"Nao", "Sim"};
  for (uint8_t i = 0; i < 2; i++) {
    bool sel = (i == 1) == menu.confirmaSim();
    int16_t x = 14 + i * 60;
    if (sel) display.fillRoundRect(x - 4, 38, 40, 16, 3, WHITE);
    else     display.drawRoundRect(x - 4, 38, 40, 16, 3, WHITE);
    display.setTextColor(sel ? BLACK : WHITE);
    display.setCursor(x + 7, 42);
    display.print(opcoes[i]);
    display.setTextColor(WHITE);
  }
}

void desenharMensagem() {
  display.fillRect(4, 18, 120, 30, BLACK);
  display.drawRect(4, 18, 120, 30, WHITE);
  display.setCursor(8, 24);
  display.print(mensagem);  // quebra de linha automática do GFX
}

void desenhar() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  switch (menu.tela()) {
    case Tela::PRINCIPAL: desenharPrincipal(); break;
    case Tela::INFO:      desenharInfo();      break;
    case Tela::OTA:       desenharOta();       break;
    case Tela::CONFIRMA:  desenharConfirma();  break;
  }
  if (mensagem[0] && millis() - mensagemDesde < MENSAGEM_MS) desenharMensagem();
  else mensagem[0] = '\0';
  display.display();
}

// Tela de progresso, chamada de dentro dos callbacks do OTA (o loop fica parado
// enquanto o firmware chega, então desenhamos direto daqui).
void desenharProgresso(const char* titulo, uint32_t feito, uint32_t total) {
  uint8_t pct = percentual(feito, total);
  if (!limitador.mudou(pct)) return;
  char a[16], b[16];
  display.clearDisplay();
  display.setTextSize(1);
  cabecalho(titulo);
  display.setTextSize(2);
  display.setCursor(pct < 10 ? 52 : (pct < 100 ? 46 : 40), 16);
  display.printf("%u%%", pct);
  display.setTextSize(1);
  barraProgresso(36, pct);
  formataBytes(feito, a, sizeof a);
  formataBytes(total, b, sizeof b);
  display.setCursor(0, 52);
  display.printf("%s/%s", a, b);
  display.display();
}

void telaCheia(const char* l1, const char* l2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 20);
  display.println(l1);
  display.println(l2);
  display.display();
}

// ----------------------------------------------------------------- OTA -----
void configurarArduinoOta() {
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_SENHA);

  ArduinoOTA.onStart([]() {
    janela.inicioUpload();
    limitador.reiniciar();
    Serial.printf("[OTA] inicio (%s)\n",
                  ArduinoOTA.getCommand() == U_FLASH ? "firmware" : "sistema de arquivos");
  });
  ArduinoOTA.onProgress([](unsigned int feito, unsigned int total) {
    desenharProgresso("RECEBENDO OTA", feito, total);
  });
  ArduinoOTA.onEnd([]() {
    janela.fimUpload(true, millis());
    telaCheia("Firmware recebido!", "Reiniciando...");
    Serial.println("[OTA] fim, reiniciando");
  });
  ArduinoOTA.onError([](ota_error_t erro) {
    janela.fimUpload(false, millis());
    const char* txt = erro == OTA_AUTH_ERROR    ? "OTA: senha errada"
                    : erro == OTA_BEGIN_ERROR   ? "OTA: sem espaco/slot"
                    : erro == OTA_CONNECT_ERROR ? "OTA: falha conexao"
                    : erro == OTA_RECEIVE_ERROR ? "OTA: falha recepcao"
                    : erro == OTA_END_ERROR     ? "OTA: falha ao gravar"
                                                : "OTA: erro";
    Serial.printf("[OTA] erro %u: %s\n", (unsigned)erro, txt);
    mostrarMensagem(txt);
  });
}

void abrirOta() {
  if (!temSlotOta) mostrarMensagem("Particao sem slot OTA (ver README)");
  janela.abrir(millis());
  // ArduinoOTA.begin() precisa do Wi-Fi: se ainda não conectou, o loop inicia depois.
}

void fecharOta() {
  janela.fechar();
  if (otaEscutando) {
    ArduinoOTA.end();
    otaEscutando = false;
  }
}

void atualizarPorUrl() {
  if (WiFi.status() != WL_CONNECTED) {
    mostrarMensagem("Sem Wi-Fi");
    return;
  }
  fecharOta();
  telaCheia("Baixando firmware...", OTA_URL_BIN);
  limitador.reiniciar();
  httpUpdate.onProgress([](int feito, int total) {
    desenharProgresso("BAIXANDO URL", (uint32_t)feito, (uint32_t)total);
  });
  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);  // GitHub Releases redireciona
  httpUpdate.rebootOnUpdate(true);

  t_httpUpdate_return r;
  if (strncmp(OTA_URL_BIN, "https", 5) == 0) {
    WiFiClientSecure cliente;
    cliente.setInsecure();  // sem validar certificado: ver "Segurança" no README
    r = httpUpdate.update(cliente, OTA_URL_BIN);
  } else {
    WiFiClient cliente;
    r = httpUpdate.update(cliente, OTA_URL_BIN);
  }
  if (r == HTTP_UPDATE_NO_UPDATES) mostrarMensagem("URL: sem atualizacao");
  else if (r == HTTP_UPDATE_FAILED) {
    Serial.printf("[HTTPUpdate] %s\n", httpUpdate.getLastErrorString().c_str());
    mostrarMensagem("URL: falhou (ver Serial)");
  }
}

void reiniciar() {
  fecharOta();
  telaCheia("Reiniciando...", "");
  delay(300);  // só para a OLED mostrar a mensagem; nada de rede depois disso
  ESP.restart();
}

// --------------------------------------------------------------- Setup -----
void setup() {
  Serial.begin(115200);
  pinMode(PIN_CIMA, INPUT_PULLUP);
  pinMode(PIN_BAIXO, INPUT_PULLUP);
  pinMode(PIN_OK, INPUT_PULLUP);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ENDERECO)) {
    Serial.println(F("OLED nao encontrada (confira fios e endereco)."));
    for (;;) delay(1000);
  }
  display.clearDisplay();
  display.display();

  temSlotOta = esp_ota_get_next_update_partition(NULL) != NULL;
  Serial.printf("OTA OLED Menu v%s | particao %s | slot OTA %s\n", FW_VERSAO,
                nomeParticao(), temSlotOta ? "ok" : "AUSENTE");

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(OTA_HOSTNAME);
  configurarArduinoOta();
}

// ---------------------------------------------------------------- Loop -----
Botao lerBotoes(uint32_t agora) {
  btnCima.atualiza(digitalRead(PIN_CIMA), agora);
  btnBaixo.atualiza(digitalRead(PIN_BAIXO), agora);
  btnOk.atualiza(digitalRead(PIN_OK), agora);
  if (btnOk.pressionou())    return Botao::OK;
  if (btnCima.pressionou())  return Botao::CIMA;
  if (btnBaixo.pressionou()) return Botao::BAIXO;
  return Botao::NENHUM;
}

void loop() {
  uint32_t agora = millis();
  garantirWiFi();

  // ArduinoOTA só escuta enquanto a janela estiver aberta (e com Wi-Fi).
  if (janela.aberta() && !otaEscutando && WiFi.status() == WL_CONNECTED) {
    ArduinoOTA.begin();
    otaEscutando = true;
    Serial.printf("[OTA] escutando em %s.local (%s)\n", OTA_HOSTNAME,
                  WiFi.localIP().toString().c_str());
  }
  if (otaEscutando) ArduinoOTA.handle();
  if (janela.atualizar(millis())) {
    fecharOta();
    menu.otaEncerrada(millis());
    mostrarMensagem("Janela OTA encerrada");
  }

  Botao b = lerBotoes(agora);
  if (telaEscura && b != Botao::NENHUM) {
    menu.despertar(agora);  // primeiro toque só acende a tela
    b = Botao::NENHUM;
  }
  switch (menu.evento(b, agora)) {
    case Acao::ABRIR_OTA:     abrirOta();        break;
    case Acao::FECHAR_OTA:    fecharOta();       break;
    case Acao::ATUALIZAR_URL: atualizarPorUrl(); break;
    case Acao::REINICIAR:     reiniciar();       break;
    case Acao::NENHUMA:                          break;
  }

  bool escura = menu.ocioso(agora) && !janela.aberta();
  if (escura != telaEscura) {
    telaEscura = escura;
    display.dim(escura);
  }

  if (agora - ultimoFrame >= FRAME_MS) {
    ultimoFrame = agora;
    desenhar();
  }
}
