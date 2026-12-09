// parametry modelu
// cas je v hodinach, 1 znacka = 1 GWh, toky jsou v GWh/den (jako ve zdrojich)
#ifndef PARAMETRY_H
#define PARAMETRY_H

#include <string>
#include <vector>

struct TrasaParametry {
    std::string nazev;
    double tok;        // dostupny tok [GWh/den]
    double kapacita;   // technicka kapacita [GWh/den]
};

struct Parametry {
    std::string scenar = "zaklad";
    long seed = 1;
    double dny = 365;
    bool startZima = false;          // jinak start 1. dubna
    bool denniCsv = true;
    std::string vystup = "out";

    // spotreba - ERU 2023/2024
    double spotrebaLeto = 118.3;
    double spotrebaZima = 211.4;
    double spotrebaMraz = 500.7;
    double mrazOdstup = 480;         // [h] predpoklad
    double mrazDelka = 120;          // [h] predpoklad
    double propadnuti = 1;           // [h]

    // uzel (predpoklad)
    long uzelKapacita = 150;
    long uzelRezerva = 20;           // vtlaci se jen to, co je nad rezervou

    // trasy - NET4GAS, tab. 9.1 a 10.4
    std::vector<TrasaParametry> trasy = {
        {"Brandov", 148.8, 2427.6},
        {"Lanzhot", 384.8, 1640.4},
        {"Waidhaus", 120.0, 120.0},
    };
    long potrubiObjem = 50;          // predpoklad
    int brany = 0;                   // exp. 3, 0 = puvodni trasy

    // poruchy [h], predpoklad
    double staniceMtbf = 2000;
    double staniceMttr = 24;
    double trasaMtbf = 8760;
    double trasaObnova = 168;

    // planovany vypadek
    std::string vypadek = "";        // napr. "12" = trasy 1 a 2
    double vypadekStart = 0;         // ve dnech
    double vypadekDelka = 0;

    // zasobniky - NET4GAS, tab. 7.1, 10.1, 10.2
    long zasObjem = 45099;
    double zasStart = 40;            // [%]
    double vytlacMax = 718.3;
    double vytlac30 = 585.5;         // pod 30 % naplne
    double vtlacMax = 640.7;

    // LNG Eemshaven - CEZ (3,088 mld. m3/rok, cca 30 tankeru)
    bool lng = true;
    double lngNasobek = 1;           // exp. 4
    double slotTankeru = 292;        // [h]
    long naklad = 1113;
    double zpozdeniTankeru = 24;     // [h] predpoklad
    int kotviste = 1;
    long frontaMax = 2;
    double vylozeni = 25;            // [h] TU Delft
    long nadrzObjem = 1200;          // predpoklad
    double regasVykon = 91.5;
};

extern Parametry par;

// argumenty ve tvaru klic=hodnota
void nactiParametry(int argc, char **argv);

#endif
