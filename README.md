# Natural Gas Supply Simulation (Czech Republic)

A discrete simulation model of natural gas supply in the Czech Republic: transit routes, underground storage, LNG imports and seasonal demand. It is built from a Petri net and implemented in C++ with the SIMLIB library. Experiments cover route outages, storage levels and LNG capacity, and Python scripts plot the results. Project for the Modelling and Simulation course (IMS) at FIT BUT. The full study is in [studie.pdf](studie.pdf).

**Tech stack:** C++, SIMLIB, Python (matplotlib), Make

---

*The rest of this README is in Czech.*

IMS projekt T9 - Preprava, uprava a skladovani ropy a zemniho plynu
==================================================================

Model zasobovani CR zemnim plynem v SIMLIB podle Petriho site ve studii.

Preklad a spusteni
------------------

    make              # preklad (potrebuje SIMLIB)
    make run          # zakladni scenar
    make experimenty  # vsechny experimenty, 10 behu kazdy (cca 15 min)
    make grafy        # grafy do results/ (python3 + matplotlib)

Parametry se zadavaji jako klic=hodnota, napr.

    ./gasmodel seed=3
    ./gasmodel start=zima dny=182 zas_start=50
    ./gasmodel vypadek=12 vyp_start=0 vyp_delka=60   # trasy 1 a 2 mimo provoz

Parametry: scenar, seed, dny, start (leto/zima), zas_start [%], vypadek
(cisla tras), vyp_start a vyp_delka [dny], brany, lng (0/1), lng_nasobek,
brandov_tok [GWh/den], trasa_mtbf a trasa_obnova [h], denni (0/1), vystup.

Struktura kodu (kazdy soubor = jedna cast Petriho site)
-------------------------------------------------------

    src/main.cc        pocatecni znaceni, spusteni simulace
    src/parametry.*    parametry a jejich nacteni z prikazove radky
    src/stav.*         znaceni site (mista), prechod "dodani", cekani procesu
    src/prostredi.cc   obr. 5 - rocni obdobi a mraz
    src/lng.cc         obr. 1 - LNG terminal
    src/trasa.cc       obr. 2 - trasa, kompresor, poruchy
    src/poptavka.cc    obr. 3 - spotreba a propadnuti pozadavku
    src/zasobnik.cc    obr. 4 - vtlacovani a vytlacovani
    src/vystupy.*      denni prubeh a souhrn do CSV

Jednotky: cas 1 hodina, 1 znacka plynu = 1 GWh.

Vystupy: souhrn na stdout, out/souhrn_<scenar>.csv (radek za beh)
a out/denni_<scenar>_s<seed>.csv (denni prubeh).

Zdroje parametru
----------------
* NET4GAS, Desetilety plan rozvoje prepravni soustavy 2026-2035
  (vstupni kapacity, zasobniky, tezebni vykon, "Lesser of Rule")
* ERU, ctvrtletni zpravy o provozu plynarenske soustavy (IV/2023 - III/2024)
* CEZ / CTK, kapacita CR v LNG terminalu Eemshaven
* TU Delft, doba vykladky LNG tankeru u FSRU

Hodnoty oznacene v kodu jako "predpoklad" jsou odhady.
