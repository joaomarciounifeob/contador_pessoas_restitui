/*
 * ============================================================
 *  SISTEMA DE CONTROLE DE PRESENÇA - IGREJA
 * ============================================================
 *  Instituição : Centro Universitário UNIFEOB
 *  Aluno       : João Márcio Godoy Rodrigues
 *  RA          : 24001917
 *  Disciplina  : Projeto Integrado
 *  Data        : Novembro/2025
 *
 *  Descrição:
 *  Sistema IoT para controle de presença em cultos e eventos
 *  da Igreja Evangélica Restitui. Registra entradas e saídas
 *  via botões físicos, exibe contagem em LCD 16x2 e emite
 *  alertas visuais e sonoros ao atingir a capacidade máxima.
 *
 *  Hardware:
 *  - Arduino Uno
 *  - LCD 16x2 (modo 4 bits)
 *  - 2x Push Button (entrada / saída)
 *  - 1x LED Verde  (status normal)
 *  - 1x LED Vermelho (alerta lotação)
 *  - 1x Buzzer piezoelétrico
 *  - Resistores 220Ω (LEDs) e 10kΩ (pull-down botões)
 * ============================================================
 */

#include <LiquidCrystal.h>

// ─── Pinos ────────────────────────────────────────────────────
// LiquidCrystal(RS, EN, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int BOTAO_ENTRADA = 7;   // Botão para registrar ENTRADA
const int BOTAO_SAIDA   = 8;   // Botão para registrar SAÍDA
const int LED_VERDE     = 9;   // LED indicador de status normal
const int LED_VERMELHO  = 10;  // LED indicador de lotação máxima
const int BUZZER        = 6;   // Buzzer para alerta sonoro

// ─── Configuração ─────────────────────────────────────────────
const int CAPACIDADE_MAXIMA = 50; // Capacidade máxima do salão

// ─── Variáveis de estado ──────────────────────────────────────
int totalPresentes = 0;   // Pessoas presentes no momento
int totalEntradas  = 0;   // Total de entradas no evento
int totalSaidas    = 0;   // Total de saídas no evento
bool alertaAtivo   = false; // Flag de alerta de lotação

// Variáveis para debounce — evita leituras duplicadas por bounce
unsigned long ultimoTempoEntrada = 0;
unsigned long ultimoTempoSaida   = 0;
const unsigned long DEBOUNCE_MS  = 300; // 300ms entre leituras

// ─── Protótipos ───────────────────────────────────────────────
void atualizarDisplay();
void registrarEntrada();
void registrarSaida();
void verificarCapacidade();
void bipConfirmacao();
void bipAlerta();

// ============================================================
//  SETUP — Executado uma vez na inicialização
// ============================================================
void setup() {
  pinMode(BOTAO_ENTRADA, INPUT);
  pinMode(BOTAO_SAIDA,   INPUT);
  pinMode(LED_VERDE,     OUTPUT);
  pinMode(LED_VERMELHO,  OUTPUT);
  pinMode(BUZZER,        OUTPUT);

  Serial.begin(9600);
  Serial.println("=== Sistema de Presenca - Igreja Restitui ===");
  Serial.print("Capacidade maxima: ");
  Serial.println(CAPACIDADE_MAXIMA);

  // Inicializa o LCD e exibe tela de boas-vindas
  // LCD suporta 16 caracteres por linha — texto ajustado
  lcd.begin(16, 2);
  lcd.setCursor(1, 0);
  lcd.print("Bem-vindo(a)!"); // 13 caracteres — OK
  lcd.setCursor(1, 1);
  lcd.print("Ig. Restitui"); // 12 caracteres — OK
  delay(2000);

  lcd.clear();
  atualizarDisplay();

  // Estado inicial: verde ligado, vermelho desligado
  digitalWrite(LED_VERDE,    HIGH);
  digitalWrite(LED_VERMELHO, LOW);
}

// ============================================================
//  LOOP — Executado continuamente
// ============================================================
void loop() {
  unsigned long agora = millis();

  // Verifica botão ENTRADA com debounce
  // millis() evita uso de delay(), mantendo o loop responsivo
  if (digitalRead(BOTAO_ENTRADA) == HIGH) {
    if ((agora - ultimoTempoEntrada) >= DEBOUNCE_MS) {
      ultimoTempoEntrada = agora;
      registrarEntrada();
    }
  }

  // Verifica botão SAÍDA com debounce
  if (digitalRead(BOTAO_SAIDA) == HIGH) {
    if ((agora - ultimoTempoSaida) >= DEBOUNCE_MS) {
      ultimoTempoSaida = agora;
      registrarSaida();
    }
  }

  delay(50); // Pequeno delay para estabilidade da leitura
}

// ============================================================
//  FUNÇÕES
// ============================================================

/*
 * atualizarDisplay()
 * Atualiza o LCD com o total de presentes (linha 0)
 * e percentual de ocupação (linha 1).
 * Exibe "!! LOTADO !!" quando capacidade é atingida.
 */
void atualizarDisplay() {
  lcd.clear();

  // Linha 0: total de presentes
  lcd.setCursor(0, 0);
  lcd.print("Presentes: ");
  lcd.print(totalPresentes);

  // Linha 1: status de ocupação
  lcd.setCursor(0, 1);
  if (totalPresentes >= CAPACIDADE_MAXIMA) {
    lcd.print("!! LOTADO !!");
  } else {
    int percentual = (totalPresentes * 100) / CAPACIDADE_MAXIMA;
    lcd.print("Cap:");
    lcd.print(CAPACIDADE_MAXIMA);
    lcd.print(" | ");
    lcd.print(percentual);
    lcd.print("%");
  }

  // Log no Serial Monitor para debug
  Serial.print("Presentes: ");
  Serial.print(totalPresentes);
  Serial.print(" | Entradas: ");
  Serial.print(totalEntradas);
  Serial.print(" | Saidas: ");
  Serial.println(totalSaidas);
}

/*
 * registrarEntrada()
 * Incrementa o contador se houver capacidade disponível.
 * Bloqueia e emite bipAlerta() se o limite for atingido.
 */
void registrarEntrada() {
  if (totalPresentes < CAPACIDADE_MAXIMA) {
    totalPresentes++;
    totalEntradas++;
    Serial.println("[ENTRADA] Registrada.");
    bipConfirmacao();      // Feedback sonoro de confirmação
    atualizarDisplay();    // Atualiza o LCD
    verificarCapacidade(); // Verifica e atualiza LEDs
  } else {
    // Capacidade atingida — bloqueia entrada
    Serial.println("[BLOQUEADO] Capacidade maxima atingida!");
    bipAlerta();
  }
}

/*
 * registrarSaida()
 * Decrementa o contador garantindo que não fique negativo.
 * Exibe aviso no LCD se já estiver em zero.
 */
void registrarSaida() {
  if (totalPresentes > 0) {
    totalPresentes--;
    totalSaidas++;
    Serial.println("[SAIDA] Registrada.");
    bipConfirmacao();
    atualizarDisplay();
    verificarCapacidade();
  } else {
    // Contador já em zero — exibe aviso temporário
    Serial.println("[AVISO] Contador ja esta em zero.");
    lcd.clear();
    lcd.setCursor(1, 0);
    lcd.print("Nenhuma pessoa");
    lcd.setCursor(3, 1);
    lcd.print("registrada");
    delay(1500);
    atualizarDisplay();
  }
}

/*
 * verificarCapacidade()
 * Controla os LEDs conforme o nível de ocupação:
 * - Abaixo do limite → LED verde ON, vermelho OFF
 * - Limite atingido  → LED vermelho ON, verde OFF + bipAlerta()
 * Flag alertaAtivo evita bip repetido a cada entrada.
 */
void verificarCapacidade() {
  if (totalPresentes >= CAPACIDADE_MAXIMA) {
    if (!alertaAtivo) {
      alertaAtivo = true;
      Serial.println("[ALERTA] Capacidade maxima atingida!");
      bipAlerta();
    }
    digitalWrite(LED_VERDE,    LOW);
    digitalWrite(LED_VERMELHO, HIGH);
  } else {
    alertaAtivo = false;
    digitalWrite(LED_VERDE,    HIGH);
    digitalWrite(LED_VERMELHO, LOW);
  }
}

/*
 * bipConfirmacao()
 * Bip curto de 100ms a 1kHz.
 * Confirma registro de entrada ou saída com sucesso.
 */
void bipConfirmacao() {
  tone(BUZZER, 1000, 100);
  delay(150);
}

/*
 * bipAlerta()
 * Dois bips longos de 300ms a 500Hz.
 * Sinaliza lotação máxima ou tentativa de entrada bloqueada.
 */
void bipAlerta() {
  tone(BUZZER, 500, 300);
  delay(400);
  tone(BUZZER, 500, 300);
  delay(400);
}