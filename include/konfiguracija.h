#pragma once

#include <Arduino.h>

// Pagrindiniai nustatymai. Keiskite juos tik suprasdami, kaip pakeitimas
// veikia prijungtą valdiklį.
namespace Konfig {

// Jungtys
constexpr uint8_t GAZO_IEJIMO_KOJA = A0;
constexpr uint8_t GAZO_ISEJIMO_KOJA = 9;
constexpr uint8_t STABDZIU_KOJA = 4;
constexpr uint8_t BLUETOOTH_RX_KOJA = 2;  // Jungti prie HC-05 TXD
constexpr uint8_t BLUETOOTH_TX_KOJA = 3;  // Jungti prie HC-05 RXD

// „Bluetooth“ ir jutiklis
constexpr unsigned long BLUETOOTH_GREITIS = 9600;
constexpr unsigned long TELEMETRIJOS_INTERVALAS_MS = 100;
constexpr uint8_t BLUETOOTH_DIDZIAUSIAS_PRANESIMO_ILGIS = 20;
constexpr uint8_t GIROSKOPO_I2C_ADRESAS = 0x68;
constexpr uint8_t GIROSKOPO_NULIO_MATAVIMU_KIEKIS = 80;
constexpr uint8_t GIROSKOPO_NULIO_MATAVIMO_TARPAS_MS = 5;
constexpr float GIROSKOPO_JAUTRIS = 65.5f;       // ±500 laipsnių per sekundę
constexpr float AKSELEROMETRO_JAUTRIS = 8192.0f; // ±4 g
constexpr float GIROSKOPO_FILTRO_SVARBA = 0.96f;

// Gazo signalo ribos
constexpr int PWM_TUSCIA_EIGA = 42; // Apie 0,8 V; padeda išvengti valdiklio klaidos
constexpr int PWM_MAKSIMALUS = 255;
constexpr int GAZO_SIGNALAS_MIN = 165; // Apie 0,8 V iš rankenėlės
constexpr int GAZO_SIGNALAS_MAX = 860; // Apie 4,2 V iš rankenėlės
constexpr int NEPRIJUNGTOS_RANKENELES_RIBA = 60;

// ĮJUNGTA reikšmė išlaiko aprašyme buvusį elgesį: nutrūkus rankenėlės
// signalui laikomas prašomas pilnas gazas. Tai pavojinga realiame važiavime.
constexpr bool ATJUNGUS_RANKENELE_DUOTI_PILNA_GAZA = true;

// Laiko apsauga ir EEPROM žymė
constexpr float DIDZIAUSIAS_MATAVIMO_TARPAS_S = 0.5f;
constexpr float ATSARGINIS_MATAVIMO_TARPAS_S = 0.01f;
constexpr int EEPROM_ATPAZINIMO_KODAS = 12347;

// Kampų nustatymai telefone (laipsniais):
// G – gazo atjungimo kampas: nuo -20° iki 80°; numatyta 0° (pvz. G5).
constexpr int GAZO_ATJUNGIMO_KAMPO_MIN = -20;
constexpr int GAZO_ATJUNGIMO_KAMPO_MAX = 80;
// S – stabdžio įjungimo kampas: nuo -20° iki 85°; numatyta 2° (pvz. S10).
constexpr int STABDZIU_KAMPO_MIN = -20;
constexpr int STABDZIU_KAMPO_MAX = 85;
// H – nulio zonos laisvumas: nuo 1° iki 20°; numatyta 3° (pvz. H3).
constexpr int NULIO_LAISVUMO_MIN = 0;
constexpr int NULIO_LAISVUMO_MAX = 20;

// Kiti telefono nustatymai (ne kampai)
constexpr int GAZO_JAUTRUMO_MIN = 20;
constexpr int GAZO_JAUTRUMO_MAX = 200;
constexpr int GAZO_SVELNUMO_MIN = 0;
constexpr int GAZO_SVELNUMO_MAX = 100;
constexpr int KAMPO_REAKCIJOS_MIN = 20;
constexpr int KAMPO_REAKCIJOS_MAX = 100;
constexpr int D9_APRIBOJIMO_MIN = 0;
constexpr int D9_APRIBOJIMO_MAX = 100;

// Numatytosios reikšmės naudojamos tik tada, kai EEPROM dar nėra nustatymų.
// Jei nustatymus keitei telefonu, jie išsaugoti EEPROM ir turi pirmenybę.
constexpr int NUMATYTAS_GAZO_ATJUNGIMO_KAMPAS = 0;
constexpr int NUMATYTAS_STABDZIU_KAMPAS = 2;
constexpr int NUMATYTAS_NULIO_LAISVUMAS = 3;
constexpr int NUMATYTAS_GAZO_JAUTRUMAS = 100;
constexpr int NUMATYTAS_GAZO_SVELNUMAS = 0;
constexpr int NUMATYTAS_KAMPO_REAKCIJA = 90;
constexpr int NUMATYTAS_D9_APRIBOJIMAS = 100;
constexpr bool NUMATYTOJI_APSAUGA_IJUNGTA = true;

} // namespace Konfig

// Struktūros laukų tvarka išlaikyta tokia pati, kaip pradiniame apraše,
// kad būtų galima nuskaityti ankstesnę EEPROM įrašo versiją.
struct Nustatymai {
  int patikra;                 // EEPROM įrašo atpažinimo kodas
  int gazoAtjungimoKampas;     // Kampas, nuo kurio atjungiamas gazas (°)
  int stabdzioKampas;          // Kampas, nuo kurio įjungiamas stabdis (°)
  int nulioLaisvumas;          // Kiek laipsnių žemiau ribos apsauga atsileidžia
  int gazoJautrumas;           // Gazo stiprumas procentais; 100 = įprastas
  int gazoSvelnumas;           // Gazo reakcijos švelnumas; 0 = be švelninimo
  int kampoReakcija;           // Kampo filtro reakcija; 100 = greičiausia
  int d9Apribojimas;           // Maksimali D9 išėjimo galia procentais
  bool apsaugaIjungta;         // Ar aktyvi kampo apsauga
};

extern Nustatymai nustatymai;
