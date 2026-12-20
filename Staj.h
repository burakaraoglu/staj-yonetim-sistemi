#ifndef STAJ_H
#define STAJ_H

#include <string>
using namespace std;
//-------basvuru
class StajBasvurusu {
private:
    int basvuruNo;
    string ogrenciNo, kurumAdi, kurumAdresi, uretimHizmetAlani;
    string telefon, eposta, web;
    string yetkiliAdSoyad, yetkiliGorevUnvan, yetkiliEposta, muhendisUnvani;
    bool arge, cumartesiCalisma;
    string basvuruTarihi, baslangicTarihi, bitisTarihi;
    int talepEdilenGun, hesaplananIsGunu;
    string durum, iadeGerekcesi;
public:
    StajBasvurusu();
    int getBasvuruNo() const { return basvuruNo; }
    string getOgrenciNo() const { return ogrenciNo; }
    string getKurumAdi() const { return kurumAdi; }
    string getKurumAdresi() const { return kurumAdresi; }
    string getUretimHizmetAlani() const { return uretimHizmetAlani; }
    string getTelefon() const { return telefon; }
    string getEposta() const { return eposta; }
    string getWeb() const { return web; }
    string getYetkiliAdSoyad() const { return yetkiliAdSoyad; }
    string getYetkiliGorevUnvan() const { return yetkiliGorevUnvan; }
    string getYetkiliEposta() const { return yetkiliEposta; }
    string getMuhendisUnvani() const { return muhendisUnvani; }
    bool isArge() const { return arge; }
    bool isCumartesiCalisma() const { return cumartesiCalisma; }
    string getBasvuruTarihi() const { return basvuruTarihi; }
    string getBaslangicTarihi() const { return baslangicTarihi; }
    string getBitisTarihi() const { return bitisTarihi; }
    int getTalepEdilenGun() const { return talepEdilenGun; }
    int getHesaplananIsGunu() const { return hesaplananIsGunu; }
    string getDurum() const { return durum; }
    string getIadeGerekcesi() const { return iadeGerekcesi; }

    void setBasvuruNo(int v) { basvuruNo = v; }
    void setOgrenciNo(const string& v) { ogrenciNo = v; }
    void setKurumAdi(const string& v) { kurumAdi = v; }
    void setKurumAdresi(const string& v) { kurumAdresi = v; }
    void setUretimHizmetAlani(const string& v) { uretimHizmetAlani = v; }
    void setTelefon(const string& v) { telefon = v; }
    void setEposta(const string& v) { eposta = v; }
    void setWeb(const string& v) { web = v; }
    void setYetkiliAdSoyad(const string& v) { yetkiliAdSoyad = v; }
    void setYetkiliGorevUnvan(const string& v) { yetkiliGorevUnvan = v; }
    void setYetkiliEposta(const string& v) { yetkiliEposta = v; }
    void setMuhendisUnvani(const string& v) { muhendisUnvani = v; }
    void setArge(bool v) { arge = v; }
    void setCumartesiCalisma(bool v) { cumartesiCalisma = v; }
    void setBasvuruTarihi(const string& v) { basvuruTarihi = v; }
    void setBaslangicTarihi(const string& v) { baslangicTarihi = v; }
    void setBitisTarihi(const string& v) { bitisTarihi = v; }
    void setTalepEdilenGun(int v) { talepEdilenGun = v; }
    void setHesaplananIsGunu(int v) { hesaplananIsGunu = v; }
    void setDurum(const string& v) { durum = v; }
    void setIadeGerekcesi(const string& v) { iadeGerekcesi = v; }

    void detayYazdir() const;
};
//-------sonlandirma

class StajSonlandirma {
private:
    int basvuruNo;
    string ogrenciNo;
    int stajDefteriTeslim, muhendisBelgesiTeslim, imzalarTam, sigortaUygun;
    int fiiliStajGunu;
    string projeAdi, projeAciklamasi, raporAciklamasi;
    double isYeriPuani;
public:
    StajSonlandirma();
    int getBasvuruNo() const { return basvuruNo; }
    string getOgrenciNo() const { return ogrenciNo; }
    int getStajDefteriTeslim() const { return stajDefteriTeslim; }
    int getMuhendisBelgesiTeslim() const { return muhendisBelgesiTeslim; }
    int getImzalarTam() const { return imzalarTam; }
    int getSigortaUygun() const { return sigortaUygun; }
    int getFiiliStajGunu() const { return fiiliStajGunu; }
    string getProjeAdi() const { return projeAdi; }
    string getProjeAciklamasi() const { return projeAciklamasi; }
    string getRaporAciklamasi() const { return raporAciklamasi; }
    double getIsYeriPuani() const { return isYeriPuani; }

    void setBasvuruNo(int v) { basvuruNo = v; }
    void setOgrenciNo(const string& v) { ogrenciNo = v; }
    void setStajDefteriTeslim(int v) { stajDefteriTeslim = v; }
    void setMuhendisBelgesiTeslim(int v) { muhendisBelgesiTeslim = v; }
    void setImzalarTam(int v) { imzalarTam = v; }
    void setSigortaUygun(int v) { sigortaUygun = v; }
    void setFiiliStajGunu(int v) { fiiliStajGunu = v; }
    void setProjeAdi(const string& v) { projeAdi = v; }
    void setProjeAciklamasi(const string& v) { projeAciklamasi = v; }
    void setRaporAciklamasi(const string& v) { raporAciklamasi = v; }
    void setIsYeriPuani(double v) { isYeriPuani = v; }

    bool belgelerTamMi(string& eksikMesaj) const;
    void yazdir() const;
};
//-------degerlendirme

class StajDegerlendirme {
private:
    int basvuruNo;
    string ogrenciNo;
    double projePuani, duzenPuani, sunumPuani, icerikPuani, mulakatPuani, isYeriPuani;
    double toplamPuan;
    int kabulEdilenGun;
public:
    StajDegerlendirme();
    StajDegerlendirme(int bNo, const string& ogrNo, double proje, double duzen, double sunum,
                      double icerik, double mulakat, double isYeri);
    void hesapla(int degerlendirilenGun);

    int getBasvuruNo() const { return basvuruNo; }
    string getOgrenciNo() const { return ogrenciNo; }
    double getProjePuani() const { return projePuani; }
    double getDuzenPuani() const { return duzenPuani; }
    double getSunumPuani() const { return sunumPuani; }
    double getIcerikPuani() const { return icerikPuani; }
    double getMulakatPuani() const { return mulakatPuani; }
    double getIsYeriPuani() const { return isYeriPuani; }
    double getToplamPuan() const { return toplamPuan; }
    int getKabulEdilenGun() const { return kabulEdilenGun; }

    void setBasvuruNo(int v) { basvuruNo = v; }
    void setOgrenciNo(const string& v) { ogrenciNo = v; }
    void setProjePuani(double v) { projePuani = v; }
    void setDuzenPuani(double v) { duzenPuani = v; }
    void setSunumPuani(double v) { sunumPuani = v; }
    void setIcerikPuani(double v) { icerikPuani = v; }
    void setMulakatPuani(double v) { mulakatPuani = v; }
    void setIsYeriPuani(double v) { isYeriPuani = v; }
    void setToplamPuan(double v) { toplamPuan = v; }
    void setKabulEdilenGun(int v) { kabulEdilenGun = v; }
};
//-------sonuc

class StajSonucu {
private:
    int basvuruNo;
    string ogrenciNo, ad, soyad, kurumAdi;
    int basvurulanGun, hesaplananIsGunu, fiiliStajGunu, kabulEdilenGun;
public:
    StajSonucu();
    StajSonucu(int bNo, const string& oNo, const string& a, const string& sy, const string& kurum,
               int bGun, int hGun, int fGun, int kGun);

    int getBasvuruNo() const { return basvuruNo; }
    string getOgrenciNo() const { return ogrenciNo; }
    string getAd() const { return ad; }
    string getSoyad() const { return soyad; }
    string getKurumAdi() const { return kurumAdi; }
    int getBasvurulanGun() const { return basvurulanGun; }
    int getHesaplananIsGunu() const { return hesaplananIsGunu; }
    int getFiiliStajGunu() const { return fiiliStajGunu; }
    int getKabulEdilenGun() const { return kabulEdilenGun; }

    void setBasvuruNo(int v) { basvuruNo = v; }
    void setOgrenciNo(const string& v) { ogrenciNo = v; }
    void setAd(const string& v) { ad = v; }
    void setSoyad(const string& v) { soyad = v; }
    void setKurumAdi(const string& v) { kurumAdi = v; }
    void setBasvurulanGun(int v) { basvurulanGun = v; }
    void setHesaplananIsGunu(int v) { hesaplananIsGunu = v; }
    void setFiiliStajGunu(int v) { fiiliStajGunu = v; }
    void setKabulEdilenGun(int v) { kabulEdilenGun = v; }

    void ogrenciSonucYazdir() const;
};

#endif