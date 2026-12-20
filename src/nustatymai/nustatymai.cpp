#include <EEPROM.h>

#include "konfiguracija.h"
#include "nustatymai.h"

// Šios reikšmės naudojamos pirmą kartą paleidus įrenginį arba kai EEPROM
// įrašo atpažinimo kodas negalioja. Vėliau įkeliamos telefone išsaugotos reikšmės.
Nustatymai nustatymai = {
    Konfig::EEPROM_ATPAZINIMO_KODAS,       // Techninis EEPROM atpažinimo kodas
    Konfig::NUMATYTAS_GAZO_ATJUNGIMO_KAMPAS, // Gazo atjungimo kampas: 0°
    Konfig::NUMATYTAS_STABDZIU_KAMPAS,     // Stabdžio įjungimo kampas: 2°
    Konfig::NUMATYTAS_NULIO_LAISVUMAS,     // Atsileidimo zona: 3°
    Konfig::NUMATYTAS_GAZO_JAUTRUMAS,      // Jautrumas: 100 %
    Konfig::NUMATYTAS_GAZO_SVELNUMAS,      // Švelninimas: 0 (išjungtas)
    Konfig::NUMATYTAS_KAMPO_REAKCIJA,      // Kampo reakcija: 90 %
    Konfig::NUMATYTAS_D9_APRIBOJIMAS,      // D9 apribojimas: 100 %
    Konfig::NUMATYTOJI_APSAUGA_IJUNGTA     // Apsauga įjungta
};

void uzkrautiNustatymus() {
  Nustatymai laikini;
  EEPROM.get(0, laikini);

  if (laikini.patikra == Konfig::EEPROM_ATPAZINIMO_KODAS) {
    laikini.gazoAtjungimoKampas = constrain(
        laikini.gazoAtjungimoKampas,
        Konfig::GAZO_ATJUNGIMO_KAMPO_MIN,
        Konfig::GAZO_ATJUNGIMO_KAMPO_MAX);
    laikini.stabdzioKampas = constrain(
        laikini.stabdzioKampas,
        Konfig::STABDZIU_KAMPO_MIN,
        Konfig::STABDZIU_KAMPO_MAX);
    laikini.nulioLaisvumas = constrain(
        laikini.nulioLaisvumas,
        Konfig::NULIO_LAISVUMO_MIN,
        Konfig::NULIO_LAISVUMO_MAX);
    laikini.gazoJautrumas = constrain(
        laikini.gazoJautrumas,
        Konfig::GAZO_JAUTRUMO_MIN,
        Konfig::GAZO_JAUTRUMO_MAX);
    laikini.gazoSvelnumas = constrain(
        laikini.gazoSvelnumas,
        Konfig::GAZO_SVELNUMO_MIN,
        Konfig::GAZO_SVELNUMO_MAX);
    laikini.kampoReakcija = constrain(
        laikini.kampoReakcija,
        Konfig::KAMPO_REAKCIJOS_MIN,
        Konfig::KAMPO_REAKCIJOS_MAX);
    laikini.d9Apribojimas = constrain(
        laikini.d9Apribojimas,
        Konfig::D9_APRIBOJIMO_MIN,
        Konfig::D9_APRIBOJIMO_MAX);
    nustatymai = laikini;
  } else {
    issaugotiNustatymus();
  }
}

void issaugotiNustatymus() {
  EEPROM.put(0, nustatymai);
}
