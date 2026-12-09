// obr. 3 - spotreba a propadnuti nedodanych pozadavku
#include "moduly.h"
#include "parametry.h"
#include "stav.h"

// [GWh/h]
static double intenzita() {
    if (obdobi == LETO)
        return par.spotrebaLeto / 24;
    if (obdobi == ZIMA)
        return par.spotrebaZima / 24;
    return par.spotrebaMraz / 24;
}

static double maxIntenzita() {
    double m = par.spotrebaLeto;
    if (par.spotrebaZima > m) m = par.spotrebaZima;
    if (par.spotrebaMraz > m) m = par.spotrebaMraz;
    return m / 24;
}

// intenzita se meni s obdobim -> metoda zredeni (thinning),
// kandidat se prijme s pravdepodobnosti lambda / lambdaMax
class Spotreba : public Process {
public:
    void Behavior() override {
        double lambdaMax = maxIntenzita();
        while (true) {
            Wait(Exponential(1 / lambdaMax));
            if (Random() >= intenzita() / lambdaMax)
                continue;

            pozadavky.push_back(Time);
            statistiky.poptavka++;
            statistiky.dnes.poptavka++;
            zmena();
        }
    }
};

// nedodany pozadavek po case propadne do deficitu
// fronta je serazena podle casu, staci hlidat prvni
class Propadnuti : public CekajiciProces {
public:
    void Behavior() override {
        while (true) {
            if (pozadavky.empty()) {
                cekej();
                continue;
            }

            double kdyPropadne = pozadavky.front() + par.propadnuti;
            if (kdyPropadne > Time + 1e-9) {
                Wait(kdyPropadne - Time);
                continue;
            }

            while (!pozadavky.empty() && jeProsly(pozadavky.front())) {
                pozadavky.pop_front();
                pridejDeficit();
            }
            zmena();
        }
    }

private:
    bool jeProsly(double vznik) {
        return vznik + par.propadnuti <= Time + 1e-9;
    }

    void pridejDeficit() {
        statistiky.deficit++;
        statistiky.dnes.deficit++;
        if (statistiky.prvniDeficit < 0)
            statistiky.prvniDeficit = Time;
    }
};

void spustPoptavku() {
    (new Spotreba)->Activate();
    (new Propadnuti)->Activate();
}
