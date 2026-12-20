#include <Arduino.h>
#include <Wire.h>

#include "giroskopas.h"
#include "konfiguracija.h"
#include "nustatymai.h"

namespace {
float giroskopoNejudesioPoslinkis = 0.0f;
}

void paleistiGiroskopa() {
  Wire.beginTransmission(Konfig::GIROSKOPO_I2C_ADRESAS);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  Wire.beginTransmission(Konfig::GIROSKOPO_I2C_ADRESAS);
  Wire.write(0x1A);
  Wire.write(0x03);
  Wire.endTransmission(true);

  Wire.beginTransmission(Konfig::GIROSKOPO_I2C_ADRESAS);
  Wire.write(0x1B);
  Wire.write(0x08);
  Wire.endTransmission(true);

  Wire.beginTransmission(Konfig::GIROSKOPO_I2C_ADRESAS);
  Wire.write(0x1C);
  Wire.write(0x08);
  Wire.endTransmission(true);
}

float nuskaitytiZaliavaKampa(float &giroGreitis,
                             float dabartinisKampas,
                             float nulioPoslinkis) {
  Wire.beginTransmission(Konfig::GIROSKOPO_I2C_ADRESAS);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  Wire.requestFrom(static_cast<uint8_t>(Konfig::GIROSKOPO_I2C_ADRESAS),
                   static_cast<uint8_t>(10),
                   static_cast<uint8_t>(true));
  if (Wire.available() >= 10) {
    const int16_t ax = static_cast<int16_t>(
        (static_cast<uint16_t>(Wire.read()) << 8) |
        static_cast<uint16_t>(Wire.read()));
    const int16_t ay = static_cast<int16_t>(
        (static_cast<uint16_t>(Wire.read()) << 8) |
        static_cast<uint16_t>(Wire.read()));
    const int16_t az = static_cast<int16_t>(
        (static_cast<uint16_t>(Wire.read()) << 8) |
        static_cast<uint16_t>(Wire.read()));
    Wire.read();
    Wire.read();
    const int16_t gx = static_cast<int16_t>(
        (static_cast<uint16_t>(Wire.read()) << 8) |
        static_cast<uint16_t>(Wire.read()));

    const float fx = ax / Konfig::AKSELEROMETRO_JAUTRIS;
    const float fy = ay / Konfig::AKSELEROMETRO_JAUTRIS;
    const float fz = az / Konfig::AKSELEROMETRO_JAUTRIS;
    giroGreitis = gx / Konfig::GIROSKOPO_JAUTRIS;

    return atan2(fy, sqrt(fx * fx + fz * fz)) * 180.0f / PI;
  }

  giroGreitis = 0.0f;
  return dabartinisKampas + nulioPoslinkis;
}

float atnaujintiKampa(float laikoSkirtumas,
                      float dabartinisKampas,
                      float nulioPoslinkis) {
  float giroGreitis = 0.0f;
  const float akcelerometroKampas =
      nuskaitytiZaliavaKampa(giroGreitis, dabartinisKampas, nulioPoslinkis);
  giroGreitis -= giroskopoNejudesioPoslinkis;
  const float pagalGiroskopa =
      (dabartinisKampas + nulioPoslinkis) + giroGreitis * laikoSkirtumas;
  const float gyroSvoris =
      constrain(nustatymai.kampoReakcija, 20, 100) / 100.0f;
  const float filtruotasKampas =
      gyroSvoris * pagalGiroskopa +
      (1.0f - gyroSvoris) * akcelerometroKampas;

  return filtruotasKampas - nulioPoslinkis;
}

void nustatytiNuli(float &dabartinisKampas, float &nulioPoslinkis) {
  float suma = 0.0f;
  float giroSuma = 0.0f;
  for (uint8_t i = 0; i < Konfig::GIROSKOPO_NULIO_MATAVIMU_KIEKIS; ++i) {
    float giroGreitis = 0.0f;
    suma += nuskaitytiZaliavaKampa(
        giroGreitis, dabartinisKampas, nulioPoslinkis);
    giroSuma += giroGreitis;
    delay(Konfig::GIROSKOPO_NULIO_MATAVIMO_TARPAS_MS);
  }

  nulioPoslinkis = suma / Konfig::GIROSKOPO_NULIO_MATAVIMU_KIEKIS;
  giroskopoNejudesioPoslinkis =
      giroSuma / Konfig::GIROSKOPO_NULIO_MATAVIMU_KIEKIS;
  dabartinisKampas = 0.0f;
}
