#include "Kullanici.h"

Kullanici::Kullanici(const string& kAdi, const string& sfr, const string& a, const string& sy)
    : kullaniciAdi(kAdi), sifre(sfr), ad(a), soyad(sy) {}

bool Kullanici::girisYap(const string& kAdi, const string& sfr) const {
    return kullaniciAdi == kAdi && sifre == sfr;
}
