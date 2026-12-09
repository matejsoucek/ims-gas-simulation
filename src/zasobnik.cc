// obr. 4 - podzemni zasobnik
// vtlaci se jen v lete, vytlaci se kdyz ceka pozadavek (uzel je uz prazdny,
// jinak by ho obslouzilo "dodani")
#include "moduly.h"
#include "parametry.h"
#include "stav.h"

class Vtlacovani : public CekajiciProces {
public:
    void Behavior() override {
        double doba = 24 / par.vtlacMax;
        while (true) {
            while (!muzeVtlacit())
                cekej();
            uzel--;
            volnyObjem--;

            Wait(doba);

            zasobnik++;
            volnoUzel++;
            statistiky.doZasobniku++;
            statistiky.dnes.doZasobniku++;
            zmena();
        }
    }

private:
    bool muzeVtlacit() {
        return obdobi == LETO && uzel > par.uzelRezerva && volnyObjem > 0;
    }
};

class Vytlacovani : public CekajiciProces {
public:
    void Behavior() override {
        while (true) {
            while (pozadavky.empty() || zasobnik <= 0)
                cekej();
            double v = vykon();
            pozadavky.pop_front();
            zasobnik--;
            zaznamenejStav();

            Wait(24 / v);

            volnyObjem++;
            statistiky.dodano++;
            statistiky.dnes.dodano++;
            statistiky.zeZasobniku++;
            statistiky.dnes.zeZasobniku++;
            zmena();
        }
    }

private:
    // pod 30 % klesa vykon
    double vykon() {
        double procenta = 100.0 * zasobnik / par.zasObjem;
        if (procenta < 30)
            return par.vytlac30;
        return par.vytlacMax;
    }
};

void spustZasobnik() {
    (new Vtlacovani)->Activate();
    (new Vytlacovani)->Activate();
}
