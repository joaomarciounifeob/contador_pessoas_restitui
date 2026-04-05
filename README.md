# ⛪ Sistema IoT de Controle de Presença — Igreja Evangélica Restitui

> Projeto Integrado — Centro Universitário UNIFEOB  
> Aluno: João Márcio Godoy Rodrigues | RA: 24001917

---

## 📋 Descrição

Sistema embarcado desenvolvido em **Arduino Uno (C++)** para controle e monitoramento em tempo real da presença de pessoas nos cultos e eventos da **Igreja Evangélica Restitui**.

O sistema registra entradas e saídas via botões físicos, exibe a contagem em um **display LCD 16x2**, indica o status de ocupação por **LEDs** e emite **alertas sonoros** ao atingir a capacidade máxima do salão.

---

## 🎯 Funcionalidades

- ✅ Registro de entradas com botão físico
- ✅ Registro de saídas com botão físico
- ✅ Exibição em tempo real no LCD 16x2 (presentes + % de ocupação)
- ✅ LED verde → capacidade normal
- ✅ LED vermelho → capacidade máxima atingida
- ✅ Buzzer com bip de confirmação e alerta de lotação
- ✅ Bloqueio de entradas ao atingir o limite máximo
- ✅ Tratamento de debounce por software (300 ms)
- ✅ Log serial para debug

---

## 🔧 Componentes

| Componente         | Quantidade | Função                        |
|--------------------|-----------|-------------------------------|
| Arduino Uno R3     | 1         | Microcontrolador principal    |
| LCD 16x2           | 1         | Exibição da contagem          |
| Push Button        | 2         | Registro de entrada e saída   |
| LED Verde          | 1         | Indicador de status normal    |
| LED Vermelho       | 1         | Indicador de lotação máxima   |
| Buzzer (Piezo)     | 1         | Alerta sonoro                 |
| Resistor 220 Ω     | 3         | Proteção LEDs e backlight LCD |
| Resistor 10 kΩ     | 2         | Pull-down dos botões          |
| Protoboard         | 1         | Conexões                      |
| Jumpers            | —         | Fiação                        |

---

## 🔌 Mapeamento de Pinos

| Pino Arduino | Componente   | Função                  |
|-------------|--------------|-------------------------|
| 2           | LCD D7       | Dado 7 (modo 4 bits)    |
| 3           | LCD D6       | Dado 6 (modo 4 bits)    |
| 4           | LCD D5       | Dado 5 (modo 4 bits)    |
| 5           | LCD D4       | Dado 4 (modo 4 bits)    |
| 6           | Buzzer       | Saída PWM               |
| 7           | Botão Entrada| Entrada digital         |
| 8           | Botão Saída  | Entrada digital         |
| 9           | LED Verde    | Saída digital           |
| 10          | LED Vermelho | Saída digital           |
| 11          | LCD EN       | Enable do LCD           |
| 12          | LCD RS       | Register Select do LCD  |

---

## 🗂️ Estrutura do Repositório

```
controle-presenca-igreja/
│
├── src/
│   └── controle_presenca_igreja.ino   # Código fonte principal
│
├── docs/
│   └── relatorio_tecnico.pdf          # Relatório técnico completo
│
├── assets/
│   └── fluxograma.svg                 # Fluxograma do sistema
│
└── README.md
```

---

## 🚀 Como usar no Tinkercad

1. Acesse o link da simulação: [🔗 Clique aqui para abrir no Tinkercad]https://www.tinkercad.com/things/gfZIbxg3z5J/editel?returnTo=%2Fdashboard&sharecode=BuauEJOpUbZ0E17KCLJ4QzQOzvbNdVuyidSavfrXMWo


---

## 💻 Como usar na Arduino IDE

1. Clone o repositório:
```bash
git clone https://github.com/SEU_USUARIO/controle-presenca-igreja.git
```

2. Abra o arquivo `src/controle_presenca_igreja.ino` na Arduino IDE

3. Instale a biblioteca necessária:
   - `LiquidCrystal` (já inclusa na Arduino IDE)

4. Selecione a placa: **Arduino Uno**

5. Faça o upload para o Arduino

---

## 📐 Fluxograma

![Fluxograma](assets/fluxograma.svg)

---

## 📄 Licença

Este projeto está licenciado sob a licença MIT. Veja o arquivo [LICENSE](LICENSE) para mais detalhes.

---

## 👤 Autor

**João Márcio Godoy Rodrigues**  
RA: 24001917  
Centro Universitário UNIFEOB — Escola de Negócios Online  
Projeto Integrado — 2025
