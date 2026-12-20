# Dviračio kampo apsaugos valdiklis

PlatformIO projektas „Arduino Nano“ plokštei su MPU-6050 ir HC-05 moduliu.
Pagrindiniai nustatymai ir jungtys aprašyti [include/konfiguracija.h](include/konfiguracija.h).

## Projekto sandara

- `src/main.cpp` – paleidimas ir pagrindinis valdymo ciklas.
- `src/giroskopas/` – MPU-6050 paleidimas, kampo skaičiavimas ir nulio kalibravimas.
- `src/nustatymai/` – nustatymų įkėlimas ir išsaugojimas EEPROM atmintyje.
- `src/rysys/` – telefono komandos ir telemetrija per „Bluetooth“.
- `include/` – bendri nustatymai ir modulių antraštės.

## Nustatymai telefonu

Komandos siunčiamos viena eilute, raidė ir skaičius, pavyzdžiui `G5`.

### Ką reiškia nustatymai

Numatytąsias reikšmes rasi `include/konfiguracija.h` (`NUMATYTAS_...`),
o jų įkėlimą iš atminties atlieka `src/nustatymai/nustatymai.cpp`.
Gamykliniai nustatymai: gazas atjungiamas ties 0°, stabdis įjungiamas ties
2°, laisvumo zona yra 3°, gazo jautrumas 100 %, gazo švelninimas išjungtas,
apsauga įjungta.

Numatytosios reikšmės pritaikomos tik kai atmintyje dar nėra galiojančių
nustatymų. Telefono komandomis pakeisti nustatymai išsaugomi EEPROM ir po
įrenginio perkrovimo pakeičia numatytąsias reikšmes.

| Komanda | Reikšmė | Ribos |
|---|---|---:|
| `Gskaičius` | Kampas, nuo kurio atjungiamas gazas, laipsniais | -20…80 |
| `Sskaičius` | Kampas, nuo kurio įjungiamas elektrinis stabdys, laipsniais | -20…85 |
| `Hskaičius` | Nulio zonos laisvumas, laipsniais; 0 – be atsileidimo zonos | 0…20 |
| `Jskaičius` | Gazo jautrumas procentais; 100 – tiesinis | 20…200 |
| `Vskaičius` | Gazo švelninimas; 0 – išjungtas, 100 – lėčiausias | 0…100 |
| `Rskaičius` | Kampo filtro reakcijos greitis; 100 – greičiausia | 20…100 |
| `Lskaičius` | Maksimali D9 išėjimo galia procentais; 0 apriboja iki laukimo PWM | 0…100 |
| `M0` / `M1` | Išjungti / įjungti kampo apsaugą | 0 arba 1 |
| `C1` | Iš naujo nustatyti esamą padėtį kaip nulį | – |

Nustatymai įrašomi į EEPROM. Telemetrijos pranešimo formatas:
kampas, `0.0`, gazo riba, stabdžio riba, laisvumas, jautrumas, švelnumas,
būsena, D9 apribojimas procentais.

## Svarbu prieš bandymą

`include/konfiguracija.h` nustatymas
`ATJUNGUS_RANKENELE_DUOTI_PILNA_GAZA` pagal pradinį aprašą yra `true`:
mažesnis nei nustatyta riba gazo įėjimo signalas laikomas pilnu gazu. Tai gali
netikėtai įjungti variklį. Bandymams ir naudojimui su prijungtu varikliu
įvertinkite šį elgesį; pakeitus į `false`, atjungtos rankenėlės signalas
laikomas nuliniu gazu. Pirmuosius bandymus atlikite saugiai, pakeltu varomuoju
ratu ir patikrinę avarinio išjungimo galimybę.

## Android programėlė

Android projektas yra kataloge `android/`. Atverkite jį Android Studio kaip
gradientinį projektą, pasirinkite modulį `app` ir įdiekite į telefoną.

Prieš naudojimą:

1. Įjunkite telefono Bluetooth ir suporuokite jį su HC-05.
2. Įdiekite programėlę ir suteikite „Connect devices“ leidimą.
3. Programėlėje pasirinkite suporuotą HC-05 įrenginį.
4. Slankikliais keiskite kampus, jautrumą, švelnumą ir D9 maksimalią galią.
5. Mygtukas „AVARINIS APRIBOJIMAS“ nustato D9 į laukimo PWM lygį.

D9 apribojimo 0 % atitikmuo yra vidinis laukimo PWM `42`; 100 % atitinka
`255`. Realią išėjimo įtampą lemia valdiklio maitinimo šaltinis ir jo įvesties
schema, todėl slankiklis reiškia procentinį apribojimą, o ne tiesiogiai voltus.
