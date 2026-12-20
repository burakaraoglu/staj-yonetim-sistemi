#ifndef KULLANICI_H
#define KULLANICI_H

#include <string>
using namespace std;

class DosyaYoneticisi;

class Kullanici {
protected:
    string kullaniciAdi, sifre, ad, soyad;
public:
    Kullanici(const string& kAdi = "", const string& sfr = "", const string& a = "", const string& sy = "");
    virtual ~Kullanici() {}
    virtual bool girisYap(const string& kAdi, const string& sfr) const;
    virtual void menuGoster(DosyaYoneticisi& dy) = 0;
    virtual string rolGetir() const = 0;

    string getKullaniciAdi() const { return kullaniciAdi; }
    string getAd() const { return ad; }
    string getSoyad() const { return soyad; }
};

#endif