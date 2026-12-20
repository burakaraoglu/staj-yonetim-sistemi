#include "Staj.h"
#include <iostream>
#include <cmath>

//----------------- STAJ BASVURUSU --------------

StajBasvurusu::StajBasvurusu()
    : basvuruNo(0), arge(false), cumartesiCalisma(false), talepEdilenGun(0), hesaplananIsGunu(0), durum("BASVURU_BEKLIYOR") {}

void StajBasvurusu::detayYazdir() const {
    cout << "Basvuru No        : " << basvuruNo << "\n"
         << "Ogrenci No        : " << ogrenciNo << "\n"
         << "Kurum Adi         : " << kurumAdi << "\n"
         << "Kurum Adresi      : " << kurumAdresi << "\n"
         << "Faaliyet Alani    : " << uretimHizmetAlani << "\n"
         << "Telefon           : " << telefon << "\n"
         << "E-posta           : " << eposta << "\n"
         << "Web               : " << web << "\n"
         << "Yetkili Kisi      : " << yetkiliAdSoyad << " (" << yetkiliGorevUnvan << ")\n"
         << "Yetkili E-posta   : " << yetkiliEposta << "\n"
         << "Muhendis Unvani   : " << muhendisUnvani << "\n"
         << "AR-GE Durumu      : " << (arge ? "Evet" : "Hayir") << "\n"
         << "Cumartesi Calisma : " << (cumartesiCalisma ? "Evet" : "Hayir") << "\n"
         << "Basvuru Tarihi    : " << basvuruTarihi << "\n"
         << "Staj Tarihleri    : " << baslangicTarihi << " - " << bitisTarihi << "\n"
         << "Talep Edilen Gun  : " << talepEdilenGun << "\n"
         << "Hesaplanan Is Gunu: " << hesaplananIsGunu << "\n"
         << "Durum             : " << durum << "\n";
    if (!iadeGerekcesi.empty())
        cout << "Iade Gerekcesi    : " << iadeGerekcesi << "\n";
}

//----------------- STAJ SONLANDIRMA --------------

StajSonlandirma::StajSonlandirma()
    : basvuruNo(0), stajDefteriTeslim(0), muhendisBelgesiTeslim(0), imzalarTam(0),
      sigortaUygun(0), fiiliStajGunu(0), isYeriPuani(0.0) {}

bool StajSonlandirma::belgelerTamMi(string& eksikMesaj) const {
    eksikMesaj = "";
    if (stajDefteriTeslim != 1) eksikMesaj += "- Staj defteri teslim edilmemis.\n";
    if (muhendisBelgesiTeslim != 1) eksikMesaj += "- Muhendis belgesi teslim edilmemis.\n";
    if (imzalarTam != 1) eksikMesaj += "- Imzalar eksik.\n";
    if (sigortaUygun != 1) eksikMesaj += "- Sigorta bilgisi uygun degil.\n";
    return eksikMesaj.empty();
}

void StajSonlandirma::yazdir() const {
    cout << "Basvuru No        : " << basvuruNo << "\n"
         << "Ogrenci No        : " << ogrenciNo << "\n"
         << "Staj Defteri      : " << (stajDefteriTeslim ? "Tam" : "Eksik") << "\n"
         << "Muhendis Belgesi  : " << (muhendisBelgesiTeslim ? "Tam" : "Eksik") << "\n"
         << "Imzalar           : " << (imzalarTam ? "Tam" : "Eksik") << "\n"
         << "Sigorta           : " << (sigortaUygun ? "Uygun" : "Uygun Degil") << "\n"
         << "Fiili Staj Gunu   : " << fiiliStajGunu << "\n"
         << "Proje Adi         : " << projeAdi << "\n"
         << "Proje Aciklamasi  : " << projeAciklamasi << "\n"
         << "Rapor Aciklamasi  : " << raporAciklamasi << "\n"
         << "Is Yeri Puani     : " << isYeriPuani << "\n";
}

//----------------- STAJ DEGERLENDİRME --------------

StajDegerlendirme::StajDegerlendirme()
    : basvuruNo(0), projePuani(0), duzenPuani(0), sunumPuani(0), icerikPuani(0),
      mulakatPuani(0), isYeriPuani(0), toplamPuan(0), kabulEdilenGun(0) {}

StajDegerlendirme::StajDegerlendirme(int bNo, const string& ogrNo, double proje, double duzen, double sunum,
                                     double icerik, double mulakat, double isYeri)
    : basvuruNo(bNo), ogrenciNo(ogrNo), projePuani(proje), duzenPuani(duzen), sunumPuani(sunum),
      icerikPuani(icerik), mulakatPuani(mulakat), isYeriPuani(isYeri), toplamPuan(0), kabulEdilenGun(0) {}

void StajDegerlendirme::hesapla(int degerlendirilenGun) {
    toplamPuan = 0.15 * projePuani + 0.05 * duzenPuani + 0.05 * sunumPuani +
                 0.15 * icerikPuani + 0.40 * mulakatPuani + 0.20 * isYeriPuani;
    kabulEdilenGun = (int)floor((toplamPuan / 100.0) * degerlendirilenGun + 1e-9);
}

//----------------- STAJ SONUCU --------------

StajSonucu::StajSonucu()
    : basvuruNo(0), basvurulanGun(0), hesaplananIsGunu(0), fiiliStajGunu(0), kabulEdilenGun(0) {}

StajSonucu::StajSonucu(int bNo, const string& oNo, const string& a, const string& sy, const string& kurum,
                       int bGun, int hGun, int fGun, int kGun)
    : basvuruNo(bNo), ogrenciNo(oNo), ad(a), soyad(sy), kurumAdi(kurum),
      basvurulanGun(bGun), hesaplananIsGunu(hGun), fiiliStajGunu(fGun), kabulEdilenGun(kGun) {}

void StajSonucu::ogrenciSonucYazdir() const {
    cout << "STAJ DEGERLENDIRME SONUCU\n"
         << "Ogrenci No        : " << ogrenciNo << "\n"
         << "Ad Soyad          : " << ad << " " << soyad << "\n"
         << "Kurum             : " << kurumAdi << "\n"
         << "Basvurulan Gun    : " << basvurulanGun << "\n"
         << "Hesaplanan Is Gunu: " << hesaplananIsGunu << "\n"
         << "Fiili Staj Gunu   : " << fiiliStajGunu << "\n"
         << "Kabul Edilen Gun  : " << kabulEdilenGun << "\n"
         << "Durum             : STAJ_DEGERLENDIRILDI\n";
}