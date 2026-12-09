// obr. 2 - vstupni trasa (tranzit, kompresor, poruchy), pro kazdou trasu zvlast
#include "moduly.h"
#include "parametry.h"
#include "stav.h"

class Tranzit : public CekajiciProces {
public:
    Tranzit(Trasa &t) : trasa(t) {}

    void Behavior() override {
        while (true) {
            while (trasa.volnePotrubi <= 0)
                cekej();
            trasa.volnePotrubi--;
            Wait(trasa.dobaTranzitu);
            trasa.potrubi++;
            zmena();
        }
    }

private:
    Trasa &trasa;
};

class Kompresor : public CekajiciProces {
public:
    Kompresor(Trasa &t) : trasa(t) {}

    void Behavior() override {
        while (true) {
            while (!muzeZacit())
                cekej();
            trasa.potrubi--;
            volnoUzel--;

            Wait(trasa.dobaKomprese);

            trasa.dobaPrace += trasa.dobaKomprese;
            uzel++;
            trasa.volnePotrubi++;
            trasa.dodano++;
            trasa.dodanoDnes++;
            zmena();
        }
    }

private:
    Trasa &trasa;

    // start komprese, testuje "trasa OK" a "stanice OK"
    bool muzeZacit() {
        return trasa.potrubi > 0 && volnoUzel > 0 && trasa.funguje();
    }
};

static void zmenaProvozu(Trasa &trasa) {
    (*trasa.dostupnost)(trasa.funguje() ? 1 : 0);
    zmena();
}

// poruchy trasy i stanice (stejny cyklus OK -> porucha -> oprava)
class Poruchy : public Process {
public:
    Poruchy(Trasa &t, bool &ok, double mtbf, double oprava)
        : trasa(t), ok(ok), mtbf(mtbf), oprava(oprava) {}

    void Behavior() override {
        while (true) {
            Wait(Exponential(mtbf));
            ok = false;
            zmenaProvozu(trasa);

            Wait(Exponential(oprava));
            ok = true;
            zmenaProvozu(trasa);
        }
    }

private:
    Trasa &trasa;
    bool &ok;    // trasaOK nebo staniceOK
    double mtbf;
    double oprava;
};

// planovany vypadek pro experimenty
class PlanovanyVypadek : public Process {
public:
    PlanovanyVypadek(Trasa &t) : trasa(t) {}

    void Behavior() override {
        if (par.vypadekStart > 0)
            Wait(par.vypadekStart * 24);
        trasa.planovanyVypadek++;
        zmenaProvozu(trasa);

        Wait(par.vypadekDelka * 24);
        trasa.planovanyVypadek--;
        zmenaProvozu(trasa);
    }

private:
    Trasa &trasa;
};

void spustTrasy() {
    for (size_t i = 0; i < trasy.size(); i++) {
        Trasa &t = trasy[i];
        (new Tranzit(t))->Activate();
        (new Kompresor(t))->Activate();
        (new Poruchy(t, t.trasaOK, par.trasaMtbf, par.trasaObnova))->Activate();
        (new Poruchy(t, t.staniceOK, par.staniceMtbf, par.staniceMttr))->Activate();
    }
}

void spustPlanovaneVypadky() {
    for (size_t i = 0; i < par.vypadek.size(); i++) {
        size_t cislo = par.vypadek[i] - '1';
        if (cislo < trasy.size())
            (new PlanovanyVypadek(trasy[cislo]))->Activate();
    }
}
