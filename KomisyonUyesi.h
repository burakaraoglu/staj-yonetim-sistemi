#ifndef KOMISYONUYESI_H
#define KOMISYONUYESI_H

#include "Kullanici.h"
#include <string>
using namespace std;

class KomisyonUyesi : public Kullanici {
private:
    void bekleyenleriListele(DosyaYoneticisi& dy);
    void basvuruDetay(DosyaYoneticisi& dy);
    void basvuruOnayla(DosyaYoneticisi& dy);
    void basvuruIadeEt(DosyaYoneticisi& dy);
    void sonlandirmalariListele(DosyaYoneticisi& dy);
    void sonlandirmaIncele(DosyaYoneticisi& dy);
    void degerlendirmeYap(DosyaYoneticisi& dy);
    void sonuclariListele(DosyaYoneticisi& dy);
public:
    KomisyonUyesi(const string& kAdi = "", const string& sfr = "", const string& a = "", const string& sy = "");
    void menuGoster(DosyaYoneticisi& dy) override;
    string rolGetir() const override { return "KOMISYON"; }
};

#endif