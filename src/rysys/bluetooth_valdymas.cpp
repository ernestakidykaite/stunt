#include <Arduino.h>
#include <SoftwareSerial.h>

#include "bluetooth_valdymas.h"
#include "giroskopas.h"
#include "konfiguracija.h"
#include "nustatymai.h"

namespace {

SoftwareSerial bluetooth(
    Konfig::BLUETOOTH_RX_KOJA, Konfig::BLUETOOTH_TX_KOJA);
String btTekstas;

void siustiPatvirtinima(char raide, int reiksme) {
  bluetooth.print("OK,");
  bluetooth.print(raide);
  bluetooth.print(',');
  bluetooth.println(reiksme);
}

void vykdytiKomanda(String komanda,
                    float &dabartinisKampas,
                    float &nulioPoslinkis) {
  komanda.trim();
  if (komanda.length() < 2) {
    return;
  }

  const char raide = toupper(komanda.charAt(0));
  const String reiksmesTekstas = komanda.substring(1);
  bool skaitineReiksme = true;
  for (uint16_t i = 0; i < reiksmesTekstas.length(); ++i) {
    const char zenklas = reiksmesTekstas.charAt(i);
    if (!isdigit(zenklas) && !(i == 0 && (zenklas == '-' || zenklas == '+'))) {
      skaitineReiksme = false;
      break;
    }
  }
  if (!skaitineReiksme) {
    return;
  }
  const int skaicius = reiksmesTekstas.toInt();
  bool pasikeite = false;

  switch (raide) {
    case 'G':
      nustatymai.gazoAtjungimoKampas =
          constrain(skaicius,
                    Konfig::GAZO_ATJUNGIMO_KAMPO_MIN,
                    Konfig::GAZO_ATJUNGIMO_KAMPO_MAX);
      pasikeite = true;
      break;
    case 'S':
      nustatymai.stabdzioKampas =
          constrain(skaicius,
                    Konfig::STABDZIU_KAMPO_MIN,
                    Konfig::STABDZIU_KAMPO_MAX);
      pasikeite = true;
      break;
    case 'H':
      nustatymai.nulioLaisvumas =
          constrain(skaicius,
                    Konfig::NULIO_LAISVUMO_MIN,
                    Konfig::NULIO_LAISVUMO_MAX);
      pasikeite = true;
      break;
    case 'J':
      nustatymai.gazoJautrumas =
          constrain(skaicius,
                    Konfig::GAZO_JAUTRUMO_MIN,
                    Konfig::GAZO_JAUTRUMO_MAX);
      pasikeite = true;
      break;
    case 'V':
      nustatymai.gazoSvelnumas =
          constrain(skaicius,
                    Konfig::GAZO_SVELNUMO_MIN,
                    Konfig::GAZO_SVELNUMO_MAX);
      pasikeite = true;
      break;
    case 'R':
      nustatymai.kampoReakcija =
          constrain(skaicius,
                    Konfig::KAMPO_REAKCIJOS_MIN,
                    Konfig::KAMPO_REAKCIJOS_MAX);
      pasikeite = true;
      break;
    case 'L':
      nustatymai.d9Apribojimas =
          constrain(skaicius,
                    Konfig::D9_APRIBOJIMO_MIN,
                    Konfig::D9_APRIBOJIMO_MAX);
      pasikeite = true;
      break;
    case 'M':
      nustatymai.apsaugaIjungta = (skaicius == 1);
      pasikeite = true;
      break;
    case 'C':
      if (skaicius == 1) {
        nustatytiNuli(dabartinisKampas, nulioPoslinkis);
        siustiPatvirtinima('C', 1);
      }
      break;
    default:
      break;
  }

  if (pasikeite) {
    issaugotiNustatymus();
    switch (raide) {
      case 'G': siustiPatvirtinima('G', nustatymai.gazoAtjungimoKampas); break;
      case 'S': siustiPatvirtinima('S', nustatymai.stabdzioKampas); break;
      case 'H': siustiPatvirtinima('H', nustatymai.nulioLaisvumas); break;
      case 'J': siustiPatvirtinima('J', nustatymai.gazoJautrumas); break;
      case 'V': siustiPatvirtinima('V', nustatymai.gazoSvelnumas); break;
      case 'R': siustiPatvirtinima('R', nustatymai.kampoReakcija); break;
      case 'L': siustiPatvirtinima('L', nustatymai.d9Apribojimas); break;
      case 'M': siustiPatvirtinima('M', nustatymai.apsaugaIjungta ? 1 : 0); break;
      default: break;
    }
  }
}

} // namespace

void paleistiBluetooth() {
  bluetooth.begin(Konfig::BLUETOOTH_GREITIS);
}

void tikrintiBluetooth(float &dabartinisKampas, float &nulioPoslinkis) {
  while (bluetooth.available()) {
    const char raide = static_cast<char>(bluetooth.read());
    if (raide == '\n' || raide == '\r') {
      if (btTekstas.length() > 0) {
        vykdytiKomanda(btTekstas, dabartinisKampas, nulioPoslinkis);
        btTekstas = "";
      }
    } else {
      btTekstas += raide;
      if (btTekstas.length() >
          Konfig::BLUETOOTH_DIDZIAUSIAS_PRANESIMO_ILGIS) {
        btTekstas = "";
      }
    }
  }
}

void siustiDuomenisITelefona(float dabartinisKampas,
                             bool gazasAtjungtas,
                             bool stabdysSuveikes) {
  const int busena = !nustatymai.apsaugaIjungta
                         ? 0
                         : (stabdysSuveikes ? 3 : (gazasAtjungtas ? 2 : 1));

  bluetooth.print(dabartinisKampas, 1);
  bluetooth.print(",0.0,");
  bluetooth.print(nustatymai.gazoAtjungimoKampas);
  bluetooth.print(',');
  bluetooth.print(nustatymai.stabdzioKampas);
  bluetooth.print(',');
  bluetooth.print(nustatymai.nulioLaisvumas);
  bluetooth.print(',');
  bluetooth.print(nustatymai.gazoJautrumas);
  bluetooth.print(',');
  bluetooth.print(nustatymai.gazoSvelnumas);
  bluetooth.print(',');
  bluetooth.print(busena);
  bluetooth.print(',');
  bluetooth.print(nustatymai.d9Apribojimas);
  bluetooth.print(',');
  bluetooth.println(nustatymai.kampoReakcija);
}
