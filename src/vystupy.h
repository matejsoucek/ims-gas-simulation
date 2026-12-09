// vystupy - denni prubeh a souhrn do CSV
#ifndef VYSTUPY_H
#define VYSTUPY_H

#include <string>
#include <vector>

// radek CSV, sloupce se pridavaji jako nazev + hodnota, aby sedela hlavicka
class CsvRadek {
public:
    void pridej(const std::string &nazev, double hodnota, int desetinnaMista = 2);
    void pridej(const std::string &nazev, long hodnota);
    void pridej(const std::string &nazev, const std::string &hodnota);

    std::string hlavicka() const;
    std::string hodnoty() const;

private:
    std::vector<std::string> nazvy;
    std::vector<std::string> data;
};

void otevriDenniVystup();
void spustDenniZaznam();
void zavriDenniVystup();

void vypisSouhrn();
void zapisSouhrnCsv();    // pripise radek do souhrn_<scenar>.csv

#endif
