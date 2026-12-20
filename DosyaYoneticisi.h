#ifndef DOSYAYONETICISI_H
#define DOSYAYONETICISI_H

#include "Ogrenci.h"
#include "KomisyonUyesi.h"
#include "Staj.h"
#include <vector>
#include <string>
using namespace std;

class DosyaYoneticisi {
private:
    vector<Kullanici*> kullanicilar; // Polimorfik konteyner
    vector<StajBasvurusu> basvurular;
    vector<StajDegerlendirme> degerlendirmeler;
    vector<StajSonucu> sonuclar;
    vector<string> resmiTatiller;

    void kullanicilariTemizle();
public:
    DosyaYoneticisi() = default;
    ~DosyaYoneticisi();
    DosyaYoneticisi(const DosyaYoneticisi&) = delete;
    DosyaYoneticisi& operator=(const DosyaYoneticisi&) = delete;

    bool tumVerileriYukle();
    bool ogrencileriYukle();
    bool komisyonlariYukle();
    bool basvurulariYukle();
    bool basvurulariKaydet() const;
    bool degerlendirmeleriYukle();
    bool degerlendirmeleriKaydet() const;
    bool sonuclariYukle();
    bool sonuclariKaydet() const;
    bool tatilleriYukle();
    bool sonlandirmaOku(int basvuruNo, StajSonlandirma& s, string& hata) const;

    Kullanici* kullaniciGiris(const string& rol, const string& kAdi, const string& sifre);
    Ogrenci* ogrenciBul(const string& ogrenciNo);
    StajBasvurusu* basvuruBul(int basvuruNo);
    vector<StajBasvurusu>& getBasvurular() { return basvurular; }
    const vector<StajDegerlendirme>& getDegerlendirmeler() const { return degerlendirmeler; }
    const vector<StajSonucu>& getSonuclar() const { return sonuclar; }
    const vector<string>& getResmiTatiller() const { return resmiTatiller; }

    int yeniBasvuruNoUret() const;
    void basvuruEkle(const StajBasvurusu& b) { basvurular.push_back(b); }
    bool degerlendirmeVarMi(int basvuruNo) const;
    const StajDegerlendirme* degerlendirmeBul(int basvuruNo) const;
    void degerlendirmeEkle(const StajDegerlendirme& d) { degerlendirmeler.push_back(d); }
    void sonucEkle(const StajSonucu& s) { sonuclar.push_back(s); }
    int ogrenciToplamKabulGun(const string& ogrenciNo) const;
    int kurumToplamGun(const string& ogrenciNo, const string& kurumAdi, int haricBasvuruNo = -1) const;
};

#endif