
#include <Arduino.h>
#include <Servo.h>                  // inclui a biblioteca que permite controlar o servo motor

int pinoBotao = 2;                  // guarda o número do pino onde o botão está ligado
int pinoLed = 8;                    // guarda o número do pino onde o LED está ligado
int pinoServo = 9;                  // guarda o número do pino onde o fio de sinal do servo está ligado

Servo meuServo;                     // cria um objeto "meuServo" para controlar o servo

bool sistemaLigado = false;         // guarda se o sistema está ligado (true) ou desligado (false); começa desligado
int botaoAnterior = HIGH;           // guarda como o botão estava na leitura anterior (HIGH = solto)
int contador = 0;                   // conta os ciclos do loop para medir os 10 segundos

void setup() {                      // roda uma única vez, quando o Arduino é ligado
  pinMode(pinoBotao, INPUT_PULLUP); // configura o pino do botão como entrada com resistor interno ativado (solto = HIGH, apertado = LOW)
  pinMode(pinoLed, OUTPUT);         // configura o pino do LED como saída, pois o Arduino vai mandar energia para ele
  meuServo.attach(pinoServo);       // conecta o objeto do servo ao pino 9
  meuServo.write(0);                // coloca o servo na posição 0° (fechado)
}

void loop() {                       // roda repetidamente, sem parar
  int botaoAtual = digitalRead(pinoBotao); // lê o estado do botão agora (HIGH = solto, LOW = apertado)

  // Detecta o momento em que o botão foi apertado (HIGH -> LOW)
  if (botaoAtual == LOW && botaoAnterior == HIGH) { // entra aqui só se o botão está apertado agora e estava solto antes (um clique novo)
    sistemaLigado = !sistemaLigado;  // inverte o estado: se estava ligado desliga, se estava desligado liga

    if (sistemaLigado) {             // se o sistema acabou de ser ligado...
      contador = 200;                // ...põe o contador no limite para o servo abrir na hora
    } else {                         // se o sistema acabou de ser desligado...
      contador = 0;                  // ...zera o contador
    }
  }

  botaoAnterior = botaoAtual;        // guarda a leitura atual para comparar no próximo ciclo

  if (sistemaLigado) {               // se o sistema está ligado...
    digitalWrite(pinoLed, HIGH);     // ...acende o LED

    contador++;                      // soma 1 ao contador a cada ciclo do loop
    delay(50);                       // espera 50 ms; 200 ciclos x 50 ms = 10 segundos

    if (contador >= 200) {           // se já passaram 10 segundos (ou o sistema acabou de ligar)...
      meuServo.write(130);           // ...gira o servo para 130° (abre e a ração desce)
      delay(80);                     // mantém aberto por 80 ms (tempo curto para cair pouca ração)
      meuServo.write(0);             // volta o servo para 0° (fecha)
      delay(80);                     // espera 80 ms para o servo terminar de voltar
      contador = 0;                  // zera o contador para começar a contar mais 10 segundos
    }

  } else {                           // se o sistema está desligado...
    digitalWrite(pinoLed, LOW);      // ...apaga o LED
    contador = 0;                    // mantém o contador zerado
    delay(50);                       // espera 50 ms para manter o mesmo ritmo do loop
  }
}
