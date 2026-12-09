// nacteni parametru z prikazove radky
#include "parametry.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

Parametry par;

static void chyba(const std::string &zprava) {
    fprintf(stderr, "%s\n", zprava.c_str());
    exit(1);
}

// exp. 3 - celkovy tok rozdelit na n stejnych bran
static void rozdelNaBrany(int n) {
    double tokCelkem = 0;
    double kapacitaCelkem = 0;
    for (size_t i = 0; i < par.trasy.size(); i++) {
        tokCelkem += par.trasy[i].tok;
        kapacitaCelkem += par.trasy[i].kapacita;
    }
    long potrubiCelkem = par.potrubiObjem * (long)par.trasy.size();

    par.trasy.clear();
    for (int i = 1; i <= n; i++) {
        TrasaParametry brana;
        brana.nazev = "Brana" + std::to_string(i);
        brana.tok = tokCelkem / n;
        brana.kapacita = kapacitaCelkem / n;
        par.trasy.push_back(brana);
    }

    par.potrubiObjem = potrubiCelkem / n;
    if (par.potrubiObjem < 1)
        par.potrubiObjem = 1;
}

void nactiParametry(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        char *rovnitko = strchr(argv[i], '=');
        if (rovnitko == NULL)
            chyba("Neplatny argument '" + std::string(argv[i]) + "', ocekavano klic=hodnota");

        std::string klic(argv[i], rovnitko - argv[i]);
        const char *h = rovnitko + 1;

        if (klic == "scenar")            par.scenar = h;
        else if (klic == "seed")         par.seed = atol(h);
        else if (klic == "dny")          par.dny = atof(h);
        else if (klic == "start")        par.startZima = (strcmp(h, "zima") == 0);
        else if (klic == "denni")        par.denniCsv = (atoi(h) != 0);
        else if (klic == "vystup")       par.vystup = h;
        else if (klic == "zas_start")    par.zasStart = atof(h);
        else if (klic == "vypadek")      par.vypadek = h;
        else if (klic == "vyp_start")    par.vypadekStart = atof(h);
        else if (klic == "vyp_delka")    par.vypadekDelka = atof(h);
        else if (klic == "brany")        par.brany = atoi(h);
        else if (klic == "lng")          par.lng = (atoi(h) != 0);
        else if (klic == "lng_nasobek")  par.lngNasobek = atof(h);
        else if (klic == "brandov_tok")  par.trasy[0].tok = atof(h);
        else if (klic == "trasa_mtbf")   par.trasaMtbf = atof(h);
        else if (klic == "trasa_obnova") par.trasaObnova = atof(h);
        else chyba("Neznamy parametr '" + klic + "'");
    }

    if (par.dny <= 0 || par.zasStart < 0 || par.zasStart > 100 || par.lngNasobek <= 0)
        chyba("Chybna hodnota parametru");

    if (par.brany > 0)
        rozdelNaBrany(par.brany);
}
