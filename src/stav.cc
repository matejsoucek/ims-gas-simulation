// znaceni site, cekani procesu a prechod "dodani"
#include "stav.h"

Obdobi obdobi = LETO;

int volnaKotviste = 0;
long nadrzLng = 0;
long volnoNadrz = 0;
std::deque<Process *> frontaTankeru;

std::vector<Trasa> trasy;

long uzel = 0;
long volnoUzel = 0;
std::deque<double> pozadavky;

long zasobnik = 0;
long volnyObjem = 0;

Statistiky statistiky;

static std::vector<Process *> cekajici;

void CekajiciProces::cekej() {
    cekajici.push_back(this);
    Passivate();
}

// okamzity prechod "dodani" (p = 2), musi probehnout pred zasobnikem (p = 1)
static void dodani() {
    while (pozadavky.size() > 0 && uzel > 0) {
        pozadavky.pop_front();
        uzel--;
        volnoUzel++;

        statistiky.dodano++;
        statistiky.dnes.dodano++;
        statistiky.dnes.zUzlu++;
    }
}

void zaznamenejStav() {
    statistiky.naplneZasobniku(zasobnik);
    statistiky.delkaFrontyTankeru(frontaTankeru.size());
    if (zasobnik < statistiky.zasMin)
        statistiky.zasMin = zasobnik;
}

void zmena() {
    dodani();
    zaznamenejStav();

    // kopie, protoze se probuzeny proces muze hned zase zaradit
    std::vector<Process *> probudit = cekajici;
    cekajici.clear();
    for (size_t i = 0; i < probudit.size(); i++)
        probudit[i]->Activate();
}
