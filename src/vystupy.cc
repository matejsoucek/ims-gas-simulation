// zapis vysledku
#include "vystupy.h"
#include "parametry.h"
#include "stav.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>

void CsvRadek::pridej(const std::string &nazev, double hodnota, int desetinnaMista) {
    std::ostringstream s;
    s << std::fixed << std::setprecision(desetinnaMista) << hodnota;
    nazvy.push_back(nazev);
    data.push_back(s.str());
}

void CsvRadek::pridej(const std::string &nazev, long hodnota) {
    nazvy.push_back(nazev);
    data.push_back(std::to_string(hodnota));
}

void CsvRadek::pridej(const std::string &nazev, const std::string &hodnota) {
    nazvy.push_back(nazev);
    data.push_back(hodnota);
}

static std::string spoj(const std::vector<std::string> &polozky) {
    std::string radek;
    for (size_t i = 0; i < polozky.size(); i++) {
        if (i > 0)
            radek += ",";
        radek += polozky[i];
    }
    return radek;
}

std::string CsvRadek::hlavicka() const {
    return spoj(nazvy);
}

std::string CsvRadek::hodnoty() const {
    return spoj(data);
}

// --- denni prubeh ---

static std::ofstream denniSoubor;
static int radaDniSDeficitem = 0;

void otevriDenniVystup() {
    if (!par.denniCsv)
        return;
    std::string jmeno = par.vystup + "/denni_" + par.scenar + "_s" + std::to_string(par.seed) + ".csv";
    denniSoubor.open(jmeno);
}

void zavriDenniVystup() {
    if (denniSoubor.is_open())
        denniSoubor.close();
}

static double procentaZasobniku(long gwh) {
    return 100.0 * gwh / par.zasObjem;
}

static CsvRadek denniRadek(int den) {
    DenniHodnoty &d = statistiky.dnes;
    CsvRadek r;
    r.pridej("den", (long)den);
    r.pridej("obdobi", (long)obdobi);
    r.pridej("poptavka", d.poptavka);
    r.pridej("dodano", d.dodano);
    r.pridej("z_uzlu", d.zUzlu);
    r.pridej("ze_zasobniku", d.zeZasobniku);
    r.pridej("do_zasobniku", d.doZasobniku);
    r.pridej("deficit", d.deficit);
    r.pridej("zasobnik_pct", procentaZasobniku(zasobnik));
    r.pridej("zasobnik_GWh", zasobnik);
    r.pridej("nadrz_lng", nadrzLng);
    r.pridej("fronta_tankeru", (long)frontaTankeru.size());
    for (size_t i = 0; i < trasy.size(); i++) {
        r.pridej("tok_" + trasy[i].nazev, trasy[i].dodanoDnes);
        r.pridej("dostupna_" + trasy[i].nazev, (long)trasy[i].funguje());
    }
    r.pridej("lng_regas", d.lng);
    return r;
}

static void vyhodnotDen() {
    if (statistiky.dnes.deficit > 0) {
        statistiky.dnySNedostatkem++;
        radaDniSDeficitem++;
        if (radaDniSDeficitem > statistiky.nejdelsiRada)
            statistiky.nejdelsiRada = radaDniSDeficitem;
    } else {
        radaDniSDeficitem = 0;
    }
}

static void novyDen() {
    statistiky.dnes = DenniHodnoty();
    for (size_t i = 0; i < trasy.size(); i++)
        trasy[i].dodanoDnes = 0;
}

// kazdy den jeden radek do CSV
class DenniZaznam : public Process {
public:
    void Behavior() override {
        int den = 0;
        while (true) {
            Wait(24);
            den++;
            vyhodnotDen();

            if (denniSoubor.is_open()) {
                CsvRadek r = denniRadek(den);
                if (den == 1)
                    denniSoubor << r.hlavicka() << "\n";
                denniSoubor << r.hodnoty() << "\n";
            }
            novyDen();
        }
    }
};

void spustDenniZaznam() {
    (new DenniZaznam)->Activate();
}

// --- souhrn ---

static double deficitProcenta() {
    if (statistiky.poptavka == 0)
        return 0;
    return 100.0 * statistiky.deficit / statistiky.poptavka;
}

void vypisSouhrn() {
    Statistiky &s = statistiky;
    double delka = par.dny * 24;

    printf("Scenar %s, seed %ld, %g dni\n", par.scenar.c_str(), par.seed, par.dny);
    printf("Poptavka           %ld GWh\n", s.poptavka);
    printf("Dodano             %ld GWh (ze zasobniku %ld GWh)\n", s.dodano, s.zeZasobniku);
    printf("Deficit            %ld GWh (%.3f %%)\n", s.deficit, deficitProcenta());
    printf("Dny s nedostatkem  %d (nejdelsi rada %d)\n", s.dnySNedostatkem, s.nejdelsiRada);
    if (s.prvniDeficit >= 0)
        printf("Prvni nedostatek   den %.2f\n", s.prvniDeficit / 24);
    printf("Zasobnik           min %.1f %%, konec %.1f %%\n",
           procentaZasobniku(s.zasMin), procentaZasobniku(zasobnik));
    printf("Tankery            vylozeno %ld, odkloneno %ld\n", s.tankeryVylozeno, s.tankeryOdkloneno);

    for (size_t i = 0; i < trasy.size(); i++) {
        Trasa &t = trasy[i];
        printf("Trasa %-9s    %ld GWh, vytizeni %.1f %%, dostupnost %.1f %%\n", t.nazev.c_str(),
               t.dodano, 100 * t.dobaPrace / delka, 100 * t.dostupnost->MeanValue());
    }

    s.naplneZasobniku.Output();
    if (par.lng) {
        s.delkaFrontyTankeru.Output();
        s.cekaniTankeru.Output();
    }
}

static CsvRadek souhrnnyRadek() {
    Statistiky &s = statistiky;
    double delka = par.dny * 24;

    double prvniDen = -1;
    if (s.prvniDeficit >= 0)
        prvniDen = s.prvniDeficit / 24;

    double cekani = 0;
    if (s.cekaniTankeru.Number() > 0)
        cekani = s.cekaniTankeru.MeanValue();

    CsvRadek r;
    r.pridej("scenar", par.scenar);
    r.pridej("seed", par.seed);
    r.pridej("dny", par.dny, 0);
    r.pridej("poptavka", s.poptavka);
    r.pridej("dodano", s.dodano);
    r.pridej("deficit", s.deficit);
    r.pridej("deficit_pct", deficitProcenta(), 4);
    r.pridej("dny_s_nedostatkem", (long)s.dnySNedostatkem);
    r.pridej("nejdelsi_nedostatek", (long)s.nejdelsiRada);
    r.pridej("prvni_nedostatek_den", prvniDen, 3);
    r.pridej("ze_zasobniku", s.zeZasobniku);
    r.pridej("do_zasobniku", s.doZasobniku);
    r.pridej("zas_min_pct", procentaZasobniku(s.zasMin));
    r.pridej("zas_konec_pct", procentaZasobniku(zasobnik));
    r.pridej("zas_zacatek_zimy_pct", s.zasNaZacatkuZimy);
    r.pridej("lng_regas", s.lngRegas);
    r.pridej("tankery", s.tankeryVylozeno);
    r.pridej("tankery_odkloneno", s.tankeryOdkloneno);
    r.pridej("fronta_tankeru_prumer", s.delkaFrontyTankeru.MeanValue(), 3);
    r.pridej("fronta_tankeru_max", (long)s.frontaTankeruMax);
    r.pridej("cekani_tankeru_h", cekani);
    for (size_t i = 0; i < trasy.size(); i++) {
        Trasa &t = trasy[i];
        r.pridej("tok_" + t.nazev, t.dodano);
        r.pridej("vytizeni_" + t.nazev, t.dobaPrace / delka, 4);
        r.pridej("dostupnost_" + t.nazev, t.dostupnost->MeanValue(), 4);
    }
    return r;
}

void zapisSouhrnCsv() {
    std::string jmeno = par.vystup + "/souhrn_" + par.scenar + ".csv";
    bool novySoubor = !std::ifstream(jmeno).good();

    std::ofstream soubor(jmeno, std::ios::app);
    CsvRadek r = souhrnnyRadek();
    if (novySoubor)
        soubor << r.hlavicka() << "\n";
    soubor << r.hodnoty() << "\n";
}
