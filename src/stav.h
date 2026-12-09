// stav modelu - promenne = mista v Petriho siti (pocet znacek)
// cisla obrazku odpovidaji studii
#ifndef STAV_H
#define STAV_H

#include <simlib.h>
#include <deque>
#include <string>
#include <vector>

// obr. 5
enum Obdobi { LETO, ZIMA, MRAZ };
extern Obdobi obdobi;

// obr. 1
extern int volnaKotviste;
extern long nadrzLng;
extern long volnoNadrz;
extern std::deque<Process *> frontaTankeru;

// obr. 2 - jedna trasa
struct Trasa {
    std::string nazev;
    long potrubi = 0;
    long volnePotrubi = 0;
    bool trasaOK = true;
    bool staniceOK = true;
    int planovanyVypadek = 0;
    double dobaTranzitu = 0;      // [h] na 1 GWh
    double dobaKomprese = 0;

    long dodano = 0;
    long dodanoDnes = 0;
    double dobaPrace = 0;         // jak dlouho bezel kompresor
    TStat *dostupnost = NULL;

    bool funguje() const {
        return trasaOK && staniceOK && planovanyVypadek == 0;
    }
};
extern std::vector<Trasa> trasy;

// obr. 3
extern long uzel;
extern long volnoUzel;
extern std::deque<double> pozadavky;         // casy vzniku

// obr. 4
extern long zasobnik;
extern long volnyObjem;

// pocitadla za den
struct DenniHodnoty {
    long poptavka = 0;
    long dodano = 0;
    long zUzlu = 0;
    long zeZasobniku = 0;
    long doZasobniku = 0;
    long deficit = 0;
    long lng = 0;
};

struct Statistiky {
    long poptavka = 0;
    long dodano = 0;
    long deficit = 0;
    long zeZasobniku = 0;
    long doZasobniku = 0;
    long lngRegas = 0;
    long tankeryVylozeno = 0;
    long tankeryOdkloneno = 0;
    double prvniDeficit = -1;          // -1 = nenastal
    double zasNaZacatkuZimy = -1;
    long zasMin = 0;
    size_t frontaTankeruMax = 0;
    int dnySNedostatkem = 0;
    int nejdelsiRada = 0;

    TStat naplneZasobniku{"Naplne zasobniku [GWh]"};
    TStat delkaFrontyTankeru{"Fronta tankeru"};
    Stat cekaniTankeru{"Cekani tankeru na kotviste [h]"};

    DenniHodnoty dnes;
};
extern Statistiky statistiky;

// volat po kazde zmene znaceni (provede dodani a probudi cekajici)
void zmena();

void zaznamenejStav();

// proces, ktery umi cekat, nez pujde jeho prechod provest
class CekajiciProces : public Process {
protected:
    void cekej();
};

#endif
