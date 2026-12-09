// obr. 1 - LNG terminal (tankery, kotviste, nadrz, regasifikace)
#include "moduly.h"
#include "parametry.h"
#include "stav.h"

class Tanker : public CekajiciProces {
public:
    void Behavior() override {
        double zpozdeni = Exponential(par.zpozdeniTankeru);
        if (zpozdeni > 0)
            Wait(zpozdeni);

        // plna fronta -> odkloni se jinam
        if ((long)frontaTankeru.size() >= par.frontaMax) {
            statistiky.tankeryOdkloneno++;
            return;
        }

        zaradSeDoFronty();
        double casPrijezdu = Time;

        while (!muzeKotvit())
            cekej();
        frontaTankeru.pop_front();
        volnaKotviste--;
        statistiky.cekaniTankeru(Time - casPrijezdu);
        zmena();

        // v nadrzi musi byt misto na cely naklad
        while (volnoNadrz < par.naklad)
            cekej();
        volnoNadrz -= par.naklad;
        Wait(par.vylozeni);
        nadrzLng += par.naklad;
        volnaKotviste++;
        statistiky.tankeryVylozeno++;
        zmena();
    }

private:
    bool muzeKotvit() {
        return volnaKotviste > 0 && frontaTankeru.front() == this;
    }

    void zaradSeDoFronty() {
        frontaTankeru.push_back(this);
        if (frontaTankeru.size() > statistiky.frontaTankeruMax)
            statistiky.frontaTankeruMax = frontaTankeru.size();
        statistiky.delkaFrontyTankeru(frontaTankeru.size());
    }
};

class GeneratorTankeru : public Process {
public:
    void Behavior() override {
        double slot = par.slotTankeru / par.lngNasobek;
        Wait(Uniform(0, slot));
        while (true) {
            (new Tanker)->Activate();
            Wait(slot);
        }
    }
};

class Odparovac : public CekajiciProces {
public:
    void Behavior() override {
        Trasa &trasa1 = trasy[0];    // LNG jde pres trasu 1
        double doba = 24 / (par.regasVykon * par.lngNasobek);

        while (true) {
            while (nadrzLng <= 0 || trasa1.volnePotrubi <= 0)
                cekej();
            nadrzLng--;
            trasa1.volnePotrubi--;

            Wait(doba);

            trasa1.potrubi++;
            volnoNadrz++;
            statistiky.lngRegas++;
            statistiky.dnes.lng++;
            zmena();
        }
    }
};

void spustLng() {
    if (!par.lng)
        return;
    (new GeneratorTankeru)->Activate();
    (new Odparovac)->Activate();
}
