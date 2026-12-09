// obr. 5 - leto/zima po pul roce, v zime nahodne mrazy
// zima konci po pul roce i kdyz je zrovna mraz
#include "moduly.h"
#include "parametry.h"
#include "stav.h"

const double PUL_ROKU = 4380;    // hodin

static void noveObdobi(Obdobi nove) {
    if (nove == ZIMA && obdobi == LETO && statistiky.zasNaZacatkuZimy < 0)
        statistiky.zasNaZacatkuZimy = 100.0 * zasobnik / par.zasObjem;
    obdobi = nove;
    zmena();
}

class Prostredi : public Process {
public:
    void Behavior() override {
        if (!par.startZima)
            Wait(PUL_ROKU);

        while (true) {
            noveObdobi(ZIMA);
            zima();
            noveObdobi(LETO);
            Wait(PUL_ROKU);
        }
    }

private:
    void zima() {
        double konecZimy = Time + PUL_ROKU;

        while (true) {
            double doMrazu = Exponential(par.mrazOdstup);
            if (Time + doMrazu >= konecZimy)
                break;
            Wait(doMrazu);
            noveObdobi(MRAZ);

            double delkaMrazu = Exponential(par.mrazDelka);
            if (Time + delkaMrazu >= konecZimy)
                break;
            Wait(delkaMrazu);
            noveObdobi(ZIMA);
        }

        Wait(konecZimy - Time);
    }
};

void spustProstredi() {
    (new Prostredi)->Activate();
}
