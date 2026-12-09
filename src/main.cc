// IMS projekt T9 - zasobovani CR zemnim plynem
// Matej Soucek (xsoucem00)
//
// pouziti: ./gasmodel [klic=hodnota ...]
//   napr. ./gasmodel seed=3 start=zima dny=182 zas_start=50 vypadek=12
#include <simlib.h>
#include <cmath>
#include <sys/stat.h>

#include "moduly.h"
#include "parametry.h"
#include "stav.h"
#include "vystupy.h"

// pocatecni znaceni site
static void pocatecniZnaceni() {
    obdobi = par.startZima ? ZIMA : LETO;

    volnaKotviste = par.kotviste;
    nadrzLng = 0;
    volnoNadrz = std::lround(par.nadrzObjem * par.lngNasobek);

    for (size_t i = 0; i < par.trasy.size(); i++) {
        Trasa t;
        t.nazev = par.trasy[i].nazev;
        t.volnePotrubi = par.potrubiObjem;
        t.dobaTranzitu = 24 / par.trasy[i].tok;      // GWh/den -> hodiny na 1 GWh
        t.dobaKomprese = 24 / par.trasy[i].kapacita;
        t.dostupnost = new TStat(("Dostupnost " + t.nazev).c_str());
        trasy.push_back(t);
    }

    uzel = 0;
    volnoUzel = par.uzelKapacita;

    zasobnik = std::lround(par.zasObjem * par.zasStart / 100);
    volnyObjem = par.zasObjem - zasobnik;
}

static void vynulujStatistiky() {
    statistiky.zasMin = zasobnik;
    if (par.startZima)
        statistiky.zasNaZacatkuZimy = par.zasStart;

    statistiky.naplneZasobniku.Clear();
    statistiky.delkaFrontyTankeru.Clear();
    statistiky.cekaniTankeru.Clear();
    statistiky.naplneZasobniku(zasobnik);
    statistiky.delkaFrontyTankeru(0);
    for (size_t i = 0; i < trasy.size(); i++)
        (*trasy[i].dostupnost)(1);
}

int main(int argc, char **argv) {
    nactiParametry(argc, argv);

    Init(0, par.dny * 24);
    RandomSeed(par.seed);

    pocatecniZnaceni();
    vynulujStatistiky();
    mkdir(par.vystup.c_str(), 0755);
    otevriDenniVystup();

    // poradi spusteni ovlivnuje poradi nahodnych cisel
    spustProstredi();
    spustPoptavku();
    spustZasobnik();
    spustTrasy();
    spustPlanovaneVypadky();
    spustLng();
    spustDenniZaznam();

    Run();

    zavriDenniVystup();
    vypisSouhrn();
    zapisSouhrnCsv();
    return 0;
}
