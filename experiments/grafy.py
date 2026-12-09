# Grafy z vysledku experimentu (results/souhrn_*.csv).
# Pro kazdy scenar prumer pres behy a 95% interval spolehlivosti.
import csv, glob, math, os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RES = os.path.join(os.path.dirname(__file__), "..", "results")


def nacti(sc):
    with open(os.path.join(RES, "souhrn_%s.csv" % sc)) as f:
        return list(csv.DictReader(f))


def prumer(sc, col):
    x = [float(r[col]) for r in nacti(sc)]
    n = len(x)
    m = sum(x) / n
    s = math.sqrt(sum((v - m) ** 2 for v in x) / (n - 1))
    t = 2.262 if n == 10 else 2.093   # t(0.975) pro 10 a 20 behu
    return m, t * s / math.sqrt(n)


def prvni_nedostatek(sc):
    # beh bez nedostatku = vydrzel celou zimu (182 dni)
    x = [float(r["prvni_nedostatek_den"]) for r in nacti(sc)]
    x = [182 if v < 0 else v for v in x]
    return sum(x) / len(x)


def sloupce(ax, popisky, hodnoty, **kw):
    ax.bar(popisky, [m for m, c in hodnoty], yerr=[c for m, c in hodnoty], capsize=4, **kw)


# tabulka do results/prehled.csv
with open(os.path.join(RES, "prehled.csv"), "w") as f:
    f.write("scenar,deficit_pct,ci95,dny_s_nedostatkem,zas_min_pct,zas_konec_pct\n")
    for fn in sorted(glob.glob(os.path.join(RES, "souhrn_*.csv"))):
        sc = os.path.basename(fn)[7:-4]
        if len(nacti(sc)) < 2:
            continue
        d = prumer(sc, "deficit_pct")
        f.write("%s,%.3f,%.3f,%.1f,%.1f,%.1f\n" % (sc, d[0], d[1], prumer(sc, "dny_s_nedostatkem")[0],
                prumer(sc, "zas_min_pct")[0], prumer(sc, "zas_konec_pct")[0]))

# 0) zakladni rok
rows = list(csv.DictReader(open(os.path.join(RES, "denni_e0_zaklad_s1.csv"))))
den = [int(r["den"]) for r in rows]
fig, ax = plt.subplots(2, 1, figsize=(9, 6), sharex=True)
ax[0].plot(den, [float(r["zasobnik_pct"]) for r in rows])
ax[0].set_ylabel("naplne zasobniku [%]")
for col in ["poptavka", "do_zasobniku", "ze_zasobniku"]:
    ax[1].plot(den, [int(r[col]) for r in rows], label=col)
ax[1].set_ylabel("GWh/den")
ax[1].set_xlabel("den (od 1. dubna)")
ax[1].legend()
fig.savefig(os.path.join(RES, "g0_zakladni_rok.png"), dpi=130)

# 1) vypadek Lanzhotu v ruznych mesicich
mesice = ["rijen", "prosinec", "unor", "duben", "cerven", "srpen"]
sc = ["e1_den%d" % d for d in [0, 60, 120, 180, 240, 300]]
fig, ax = plt.subplots(figsize=(7, 4))
sloupce(ax, mesice, [prumer(s, "zas_min_pct") for s in sc])
ax.axhline(prumer("e1_bez", "zas_min_pct")[0], ls="--", color="gray", label="bez vypadku")
ax.set_ylabel("nejnizsi naplne zasobniku [%]")
ax.set_xlabel("zacatek 90denniho vypadku Lanzhotu")
ax.set_ylim(0, 100)
ax.legend()
fig.savefig(os.path.join(RES, "g1_vypadek_obdobi.png"), dpi=130)

# 2) pocatecni naplne
p = list(range(0, 101, 10))
fig, ax = plt.subplots(figsize=(7, 4))
for v, lab in [("A", "bez Lanzhotu"), ("B", "bez Lanzhotu a Brandova")]:
    h = [prumer("e2%s_p%d" % (v, x), "deficit_pct") for x in p]
    ax.errorbar(p, [m for m, c in h], yerr=[c for m, c in h], marker="o", capsize=3, label=lab)
ax.set_xlabel("naplne zasobniku na zacatku zimy [%]")
ax.set_ylabel("nedodana poptavka [%]")
ax.legend()
ax.grid(alpha=0.3)
fig.savefig(os.path.join(RES, "g2_naplne.png"), dpi=130)

# 3) pocet bran
n = [1, 2, 3, 4, 6, 8]
h = [prumer("e3_n%d" % x, "deficit_pct") for x in n]
fig, ax = plt.subplots(figsize=(7, 4))
ax.errorbar(n, [m for m, c in h], yerr=[c for m, c in h], marker="o", capsize=3)
ax.set_xlabel("pocet nezavislych bran")
ax.set_ylabel("nedodana poptavka [%]")
ax.grid(alpha=0.3)
fig.savefig(os.path.join(RES, "g3_brany.png"), dpi=130)

# 4) potrubi vs LNG
var = ["e4_lng", "e4_potrubi", "e4_bez", "e4_lng2x"]
fig, ax = plt.subplots(figsize=(7, 4))
sloupce(ax, ["LNG", "potrubi", "bez LNG", "LNG 2x"], [prumer(v, "deficit_pct") for v in var])
ax.set_ylabel("nedodana poptavka [%]")
fig.savefig(os.path.join(RES, "g4_lng.png"), dpi=130)

# 5) vypadek dvou tras
var = ["e5_B_L", "e5_B_W", "e5_L_W", "e5_vse"]
fig, ax = plt.subplots(1, 2, figsize=(12, 4))
ax[0].bar(["Brandov+Lanzhot", "Brandov+Waidhaus", "Lanzhot+Waidhaus", "vsechny"],
          [prvni_nedostatek(v) for v in var])
ax[0].set_ylabel("dny do prvniho nedostatku (182 = cela zima)")
p = [30, 50, 70, 90]
ax[1].plot(p, [prvni_nedostatek("e2B_p%d" % x) for x in p[:3]] + [prvni_nedostatek("e5_B_L")],
           marker="o", label="Brandov+Lanzhot")
ax[1].plot(p, [prvni_nedostatek("e5_vse_p%d" % x) for x in p[:3]] + [prvni_nedostatek("e5_vse")],
           marker="o", label="vsechny tri")
ax[1].set_xlabel("naplne zasobniku na zacatku zimy [%]")
ax[1].set_ylabel("dny do prvniho nedostatku")
ax[1].legend()
fig.savefig(os.path.join(RES, "g5_dve_trasy.png"), dpi=130)

print("grafy ulozeny do results/")
