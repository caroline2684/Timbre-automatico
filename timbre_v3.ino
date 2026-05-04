#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 RTC;

const int timbre = 13;            // Pin del relé
const int buzzer = 12;            // Pin del buzzer
const int tiempo_timbre = 15000;  // ⏳ 15 segundos

// Función para obtener el nombre del día de la semana
String obtenerDiaSemana(int dia) {
  switch (dia) {
    case 0: return "Domingo";
    case 1: return "Lunes";
    case 2: return "Martes";
    case 3: return "Miercoles";
    case 4: return "Jueves";
    case 5: return "Viernes";
    case 6: return "Sabado";
    default: return "Desconocido";
  }
}

void setup() {
  pinMode(timbre, OUTPUT);
  pinMode(buzzer, OUTPUT);
  digitalWrite(timbre, HIGH);  // Asegurar que el relé está apagado al inicio
  digitalWrite(buzzer, LOW);

  Wire.begin(); // No se necesitan setSDA ni setSCL en Arduino Uno
  
  RTC.begin();
  Serial.begin(9600);

  // ⚠ SOLO ejecutar esta línea UNA VEZ para ajustar la hora del RTC
  //RTC.adjust(DateTime(__DATE__, __TIME__));

  Serial.println("Sistema de timbre iniciado...");
}

void loop() {
  DateTime now = RTC.now();
  int hora = now.hour();
  int minuto = now.minute();
  int segundo = now.second();
  int diaSemana = now.dayOfTheWeek();  // 0 = Domingo, 6 = Sábado

  String diaTexto = obtenerDiaSemana(diaSemana);

  // Mostrar la hora y el día de la semana en el Monitor Serie
  Serial.print("Hoy es ");
  Serial.print(diaTexto);
  Serial.print(" - Hora actual: ");
  Serial.print(hora);
  Serial.print(":");
  Serial.print(minuto);
  Serial.print(":");
  Serial.println(segundo);


  // Solo activar el timbre de lunes a viernes
  if (diaSemana >= 1 && diaSemana <= 5) {  // Lunes (1) a Viernes (5)
    verificar_horario(hora, minuto, segundo);
  } else {
    Serial.println("Hoy es fin de semana, el timbre no sonará.");
  }

  delay(1000);  // Reducir carga en el microcontrolador
}

void verificar_horario(int h, int m, int s) {
  // Lista de horarios para activar el timbre
  if ((h == 8 && m == 0 && s == 0) ||    // 08:00 AM
      (h == 8 && m == 40 && s == 0) ||   // 08:40 AM
      (h == 9 && m == 20 && s == 0) ||   // 09:20 AM
      (h == 10 && m == 0 && s == 0) ||   // 10:00 AM
      (h == 10 && m == 40 && s == 0) ||  // 10:40 AM
      (h == 11 && m == 10 && s == 0) ||  // 11:10 AM
      (h == 11 && m == 50 && s == 0) ||  // 11:50 AM
      (h == 12 && m == 30 && s == 0) ||  // 12:30 PM
      (h == 13 && m == 0 && s == 0) ||   // 01:00 PM
      (h == 13 && m == 30 && s == 0) ||  // 01:30 PM
      (h == 14 && m == 0 && s == 0) ||   // 02:00 PM
      (h == 11 && m == 5 && s == 0) ||   // Horario especial 11:05
      (h == 11 && m == 10 && s == 0)) {  // Horario especial 11:10

    activar_timbre();
  }
}

void activar_timbre() {
  digitalWrite(timbre, LOW);   // Activa el relé (enciende el timbre)
  digitalWrite(buzzer, HIGH);  // Activa el buzzer
  Serial.println("🔔 Timbre ACTIVADO 🔔");


  delay(tiempo_timbre);  // ⏳ Mantiene el timbre encendido por 15 segundos

  digitalWrite(timbre, HIGH);  // Apaga el relé (timbre OFF)
  digitalWrite(buzzer, LOW);   // Apaga el buzzer
  Serial.println("🔕 Timbre DESACTIVADO 🔕");
}
