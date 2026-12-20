#ifndef OGRENCI_H
#define OGRENCI_H

#include "Kullanici.h"
#include "Staj.h"
#include <string>
using namespace std;

class Ogrenci : public Kullanici {
private:
    string bolum;
    int tamamlananYariyil;
    bool basvuruBilgisiAlVeDogrula(DosyaYoneticisi& dy, StajBasvurusu& b, bool duzenleme);
    void yeniBasvuru(DosyaYoneticisi& dy);
    void basvurulariGoruntule(DosyaYoneticisi& dy);
    void basvuruDuzenle(DosyaYoneticisi& dy);
    void stajSonlandirma(DosyaYoneticisi& dy);
    void sonuclariGoruntule(DosyaYoneticisi& dy);
public:
    Ogrenci(const string& no = "", const string& a = "", const string& sy = "",
            const string& b = "", int yariyil = 0);
    bool girisYap(const string& kAdi, const string& sfr) const override;
    void menuGoster(DosyaYoneticisi& dy) override;
    string rolGetir() const override { return "OGRENCI"; }

    string getBolum() const { return bolum; }
    int getTamamlananYariyil() const { return tamamlananYariyil; }
};

#endif