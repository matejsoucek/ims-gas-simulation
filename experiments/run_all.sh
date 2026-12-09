#!/bin/sh
# Spusti experimenty, kazdy scenar R-krat s ruznym seedem.
# Vysledky: results/souhrn_<scenar>.csv
# Pouziti: ./experiments/run_all.sh [R]     (vychozi R = 10)

cd "$(dirname "$0")/.."
R=${1:-10}
mkdir -p results
rm -f results/souhrn_*.csv

run() {
    sc=$1; n=$2; shift 2
    for s in $(seq 1 $n); do
        ./gasmodel scenar=$sc seed=$s vystup=results denni=0 "$@" > /dev/null
    done
    echo "$sc hotovo"
}

# zakladni rok (jeden beh i s dennim prubehem pro graf)
./gasmodel scenar=e0_zaklad seed=1 vystup=results > /dev/null
run e0_zaklad_rep $R

# 1) vypadek Lanzhotu na 90 dni v ruznych mesicich (start 1. 10., zasobniky 90 %)
for d in 0 60 120 180 240 300; do
    run e1_den$d $R start=zima zas_start=90 vypadek=2 vyp_start=$d vyp_delka=90
done
run e1_bez $R start=zima zas_start=90

# 2) pocatecni naplne zasobniku, A = bez Lanzhotu, B = bez Lanzhotu a Brandova
for p in 0 10 20 30 40 50 60 70 80 90 100; do
    run e2A_p$p $R start=zima dny=182 zas_start=$p vypadek=2 vyp_delka=182
    run e2B_p$p $R start=zima dny=182 zas_start=$p vypadek=12 vyp_delka=182
done

# 3) pocet bran pri stejne celkove kapacite (castejsi a delsi preruseni tras)
for n in 1 2 3 4 6 8; do
    run e3_n$n $((2 * R)) start=zima dny=182 zas_start=20 brany=$n trasa_mtbf=2190 trasa_obnova=720
done

# 4) potrubi vs. LNG (zima, bez Lanzhotu, zasobniky 20 %)
Z="start=zima dny=182 zas_start=20 vypadek=2 vyp_delka=182"
run e4_lng $R $Z
run e4_potrubi $R $Z lng=0 brandov_tok=240.3
run e4_bez $R $Z lng=0
run e4_lng2x $R $Z lng_nasobek=2

# 5) vypadek dvou tras soucasne (zasobniky 90 %), a vsech tri
Z="start=zima dny=182 vyp_delka=182"
run e5_B_L $R $Z zas_start=90 vypadek=12
run e5_B_W $R $Z zas_start=90 vypadek=13
run e5_L_W $R $Z zas_start=90 vypadek=23
run e5_vse $R $Z zas_start=90 vypadek=123
for p in 30 50 70; do
    run e5_vse_p$p $R $Z zas_start=$p vypadek=123
done
