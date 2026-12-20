#include <Arduino.h>
#include <Wire.h>

#include "bluetooth_valdymas.h"
#include "giroskopas.h"
#include "konfiguracija.h"
#include "nustatymai.h"

namespace {

float dabartinisKampas = 0.0f;
float nulioPoslinkis = 0.0f;
float svelnusGazas = Konfig::PWM_TUSCIA_EIGA;
bool stabdysSuveikes = false;
bool gazasAtjungtas = false;
unsigned long paskutinisLaikas = 0;
unsigned long paskutinisSiuntimas = 0;

void valdytiStabdi(bool ijungtiMinusa) {
  if (ijungtiMinusa) {
    pinMode(Konfig::STABDZIU_KOJA, OUTPUT);
    digitalWrite(Konfig::STABDZIU_KOJA, LOW);
  } else {
    pinMode(Konfig::STABDZIU_KOJA, INPUT);
  }
}

void atnaujintiApsaugas() {
  if (!nustatymai.apsaugaIjungta) {
    gazasAtjungtas = false;
    stabdysSuveikes = false;
    valdytiStabdi(false);
    return;
  }

  if (!gazasAtjungtas &&
      dabartinisKampas >= nustatymai.gazoAtjungimoKampas) {
    gazasAtjungtas = true;
  } else if (gazasAtjungtas &&
             dabartinisKampas <=
                 nustatymai.gazoAtjungimoKampas - nustatymai.nulioLaisvumas) {
    gazasAtjungtas = false;
  }

  if (!stabdysSuveikes &&
      dabartinisKampas >= nustatymai.stabdzioKampas) {
    stabdysSuveikes = true;
  } else if (stabdysSuveikes &&
             dabartinisKampas <=
                 nustatymai.stabdzioKampas - nustatymai.nulioLaisvumas) {
    stabdysSuveikes = false;
  }
}

float apskaiciuotiTiksliniPWM() {
  const int rankenelesSignalas = analogRead(Konfig::GAZO_IEJIMO_KOJA);
  float norimasGazas = 0.0f;

  if (rankenelesSignalas < Konfig::NEPRIJUNGTOS_RANKENELES_RIBA) {
    norimasGazas =
        Konfig::ATJUNGUS_RANKENELE_DUOTI_PILNA_GAZA ? 1.0f : 0.0f;
  } else {
    const int ribotas = constrain(rankenelesSignalas,
                                  Konfig::GAZO_SIGNALAS_MIN,
                                  Konfig::GAZO_SIGNALAS_MAX);
    norimasGazas = static_cast<float>(ribotas - Konfig::GAZO_SIGNALAS_MIN) /
                   static_cast<float>(Konfig::GAZO_SIGNALAS_MAX -
                                      Konfig::GAZO_SIGNALAS_MIN);
  }

  norimasGazas *= nustatymai.gazoJautrumas / 100.0f;
  norimasGazas = constrain(norimasGazas, 0.0f, 1.0f);

  return Konfig::PWM_TUSCIA_EIGA +
         norimasGazas *
             (Konfig::PWM_MAKSIMALUS - Konfig::PWM_TUSCIA_EIGA);
}

void atnaujintiGazoIrStabdzioIsvestis(float tikslinisPWM) {
  if (stabdysSuveikes) {
    tikslinisPWM = Konfig::PWM_TUSCIA_EIGA;
    svelnusGazas = Konfig::PWM_TUSCIA_EIGA;
    valdytiStabdi(true);
  } else {
    valdytiStabdi(false);
    if (gazasAtjungtas) {
      tikslinisPWM = Konfig::PWM_TUSCIA_EIGA;
    }
  }

  if (nustatymai.gazoSvelnumas <= 0 || gazasAtjungtas ||
      stabdysSuveikes) {
    svelnusGazas = tikslinisPWM;
  } else {
    const float greitis =
        map(nustatymai.gazoSvelnumas, 1, 100, 50, 5) / 100.0f;
    svelnusGazas += greitis * (tikslinisPWM - svelnusGazas);
  }

  const int pwm = constrain(static_cast<int>(round(svelnusGazas)),
                            Konfig::PWM_TUSCIA_EIGA,
                            Konfig::PWM_MAKSIMALUS);
  const int apribotasPwm =
      Konfig::PWM_TUSCIA_EIGA +
      nustatymai.d9Apribojimas *
          (Konfig::PWM_MAKSIMALUS - Konfig::PWM_TUSCIA_EIGA) / 100;
  analogWrite(Konfig::GAZO_ISEJIMO_KOJA,
              constrain(pwm, Konfig::PWM_TUSCIA_EIGA, apribotasPwm));
}

} // namespace

void setup() {
  pinMode(Konfig::GAZO_ISEJIMO_KOJA, OUTPUT);
  analogWrite(Konfig::GAZO_ISEJIMO_KOJA, Konfig::PWM_TUSCIA_EIGA);
  valdytiStabdi(false);

  // Didesnis PWM dažnis D9 kojai, kad RC filtras veiktų tolygiai.
  TCCR1B = (TCCR1B & 0b11111000) | 0x01;

  paleistiBluetooth();
  uzkrautiNustatymus();

  Wire.begin();
  delay(100);
  paleistiGiroskopa();

  delay(400);
  nustatytiNuli(dabartinisKampas, nulioPoslinkis);
  paskutinisLaikas = micros();
}

void loop() {
  const unsigned long dabar = micros();
  float laikoSkirtumas = (dabar - paskutinisLaikas) / 1000000.0f;
  if (laikoSkirtumas <= 0.0f ||
      laikoSkirtumas > Konfig::DIDZIAUSIAS_MATAVIMO_TARPAS_S) {
    laikoSkirtumas = Konfig::ATSARGINIS_MATAVIMO_TARPAS_S;
  }
  paskutinisLaikas = dabar;

  dabartinisKampas =
      atnaujintiKampa(laikoSkirtumas, dabartinisKampas, nulioPoslinkis);

  atnaujintiApsaugas();
  atnaujintiGazoIrStabdzioIsvestis(apskaiciuotiTiksliniPWM());

  tikrintiBluetooth(dabartinisKampas, nulioPoslinkis);
  if (millis() - paskutinisSiuntimas >=
      Konfig::TELEMETRIJOS_INTERVALAS_MS) {
    paskutinisSiuntimas = millis();
    siustiDuomenisITelefona(
        dabartinisKampas, gazasAtjungtas, stabdysSuveikes);
  }
}
