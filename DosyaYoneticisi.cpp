#include "DosyaYoneticisi.h"
#include "Yardimci.h"
#include <fstream>
#include <sstream>
#include <iostream>

static vector<string> bol(const string& satir, char ayrac) {
    vector<string> parcalar;
    stringstream ss(satir);
    string p;
    while (getline(ss, p, ayrac)) parcalar.push_back(boslukAtla(p));
    return parcalar;
}

static bool anahtarDegerAyir(const string& satir, string& k, string& v) {
    size_t pos = satir.find('=');
    if (pos == string::npos) return false;
    k = boslukAtla(satir.substr(0, pos));
    v = boslukAtla(satir.substr(pos + 1));
    return true;
}

DosyaYoneticisi::~DosyaYoneticisi() {
    kullanicilariTemizle();
}

void DosyaYoneticisi::kullanicilariTemizle() {
    for (Kullanici* k : kullanicilar) {
        delete k; // virtual ~Kullanici() sayesinde dogru sinifin yikicisi calisir
    }
    kullanicilar.clear();
}

bool DosyaYoneticisi::tumVerileriYukle() {
    kullanicilariTemizle();
    bool ok1 = ogrencileriYukle();
    bool ok2 = komisyonlariYukle();
    basvurulariYukle();
    degerlendirmeleriYukle();
    sonuclariYukle();
    tatilleriYukle();
    return ok1 && ok2;
}

bool DosyaYoneticisi::ogrencileriYukle() {
    ifstream f("ogrenciler.txt");
    if (!f.is_open()) { cout << "Uyari: ogrenciler.txt acilamadi!\n"; return false; }
    string satir;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) continue;
        vector<string> p = bol(satir, ';');
        if (p.size() >= 5) {
            bool ok = false;
            int y = guvenliInt(p[4], ok);
            if (ok) kullanicilar.push_back(new Ogrenci(p[0], p[1], p[2], p[3], y));
        }
    }
    return true;
}

bool DosyaYoneticisi::komisyonlariYukle() {
    ifstream f("komisyon.txt");
    if (!f.is_open()) { cout << "Uyari: komisyon.txt acilamadi!\n"; return false; }
    string satir;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) continue;
        vector<string> p = bol(satir, ';');
        if (p.size() >= 4)
            kullanicilar.push_back(new KomisyonUyesi(p[0], p[1], p[2], p[3]));
    }
    return true;
}

bool DosyaYoneticisi::tatilleriYukle() {
    resmiTatiller.clear();
    ifstream f("resmi_tatiller.txt");
    if (!f.is_open()) return false;
    string satir;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (!satir.empty()) resmiTatiller.push_back(satir);
    }
    return true;
}

bool DosyaYoneticisi::basvurulariYukle() {
    basvurular.clear();
    ifstream f("basvurular.txt");
    if (!f.is_open()) return false;
    StajBasvurusu b;
    bool blokVar = false;
    string satir, k, v;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) {
            if (blokVar) { basvurular.push_back(b); b = StajBasvurusu(); blokVar = false; }
            continue;
        }
        if (anahtarDegerAyir(satir, k, v)) {
            blokVar = true;
            bool ok = false;
            if (k == "basvuruNo") b.setBasvuruNo(guvenliInt(v, ok));
            else if (k == "ogrenciNo") b.setOgrenciNo(v);
            else if (k == "kurumAdi") b.setKurumAdi(v);
            else if (k == "kurumAdresi") b.setKurumAdresi(v);
            else if (k == "uretimHizmetAlani") b.setUretimHizmetAlani(v);
            else if (k == "telefon") b.setTelefon(v);
            else if (k == "eposta") b.setEposta(v);
            else if (k == "web") b.setWeb(v);
            else if (k == "yetkiliAdSoyad") b.setYetkiliAdSoyad(v);
            else if (k == "yetkiliGorevUnvan") b.setYetkiliGorevUnvan(v);
            else if (k == "yetkiliEposta") b.setYetkiliEposta(v);
            else if (k == "muhendisUnvani") b.setMuhendisUnvani(v);
            else if (k == "arge") b.setArge(v == "1");
            else if (k == "cumartesiCalisma") b.setCumartesiCalisma(v == "1");
            else if (k == "basvuruTarihi") b.setBasvuruTarihi(v);
            else if (k == "baslangicTarihi") b.setBaslangicTarihi(v);
            else if (k == "bitisTarihi") b.setBitisTarihi(v);
            else if (k == "talepEdilenGun") b.setTalepEdilenGun(guvenliInt(v, ok));
            else if (k == "hesaplananIsGunu") b.setHesaplananIsGunu(guvenliInt(v, ok));
            else if (k == "durum") b.setDurum(v);
            else if (k == "iadeGerekcesi") b.setIadeGerekcesi(v);
        }
    }
    if (blokVar) basvurular.push_back(b);
    return true;
}

bool DosyaYoneticisi::basvurulariKaydet() const {
    ofstream f("basvurular.txt");
    if (!f.is_open()) { cout << "Hata: basvurular.txt yazilamadi!\n"; return false; }
    for (size_t i = 0; i < basvurular.size(); i++) {
        const auto& b = basvurular[i];
        f << "basvuruNo=" << b.getBasvuruNo() << "\n"
          << "ogrenciNo=" << b.getOgrenciNo() << "\n"
          << "kurumAdi=" << b.getKurumAdi() << "\n"
          << "kurumAdresi=" << b.getKurumAdresi() << "\n"
          << "uretimHizmetAlani=" << b.getUretimHizmetAlani() << "\n"
          << "telefon=" << b.getTelefon() << "\n"
          << "eposta=" << b.getEposta() << "\n"
          << "web=" << b.getWeb() << "\n"
          << "yetkiliAdSoyad=" << b.getYetkiliAdSoyad() << "\n"
          << "yetkiliGorevUnvan=" << b.getYetkiliGorevUnvan() << "\n"
          << "yetkiliEposta=" << b.getYetkiliEposta() << "\n"
          << "muhendisUnvani=" << b.getMuhendisUnvani() << "\n"
          << "arge=" << (b.isArge() ? 1 : 0) << "\n"
          << "cumartesiCalisma=" << (b.isCumartesiCalisma() ? 1 : 0) << "\n"
          << "basvuruTarihi=" << b.getBasvuruTarihi() << "\n"
          << "baslangicTarihi=" << b.getBaslangicTarihi() << "\n"
          << "bitisTarihi=" << b.getBitisTarihi() << "\n"
          << "talepEdilenGun=" << b.getTalepEdilenGun() << "\n"
          << "hesaplananIsGunu=" << b.getHesaplananIsGunu() << "\n"
          << "durum=" << b.getDurum() << "\n"
          << "iadeGerekcesi=" << b.getIadeGerekcesi() << "\n";
        if (i + 1 < basvurular.size()) f << "\n";
    }
    return true;
}

bool DosyaYoneticisi::degerlendirmeleriYukle() {
    degerlendirmeler.clear();
    ifstream f("degerlendirmeler.txt");
    if (!f.is_open()) return false;
    StajDegerlendirme d;
    bool blokVar = false;
    string satir, k, v;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) {
            if (blokVar) { degerlendirmeler.push_back(d); d = StajDegerlendirme(); blokVar = false; }
            continue;
        }
        if (anahtarDegerAyir(satir, k, v)) {
            blokVar = true;
            bool ok = false;
            if (k == "basvuruNo") d.setBasvuruNo(guvenliInt(v, ok));
            else if (k == "ogrenciNo") d.setOgrenciNo(v);
            else if (k == "projePuani") d.setProjePuani(guvenliDouble(v, ok));
            else if (k == "duzenPuani") d.setDuzenPuani(guvenliDouble(v, ok));
            else if (k == "sunumPuani") d.setSunumPuani(guvenliDouble(v, ok));
            else if (k == "icerikPuani") d.setIcerikPuani(guvenliDouble(v, ok));
            else if (k == "mulakatPuani") d.setMulakatPuani(guvenliDouble(v, ok));
            else if (k == "isYeriPuani") d.setIsYeriPuani(guvenliDouble(v, ok));
            else if (k == "toplamPuan") d.setToplamPuan(guvenliDouble(v, ok));
            else if (k == "kabulEdilenGun") d.setKabulEdilenGun(guvenliInt(v, ok));
        }
    }
    if (blokVar) degerlendirmeler.push_back(d);
    return true;
}

bool DosyaYoneticisi::degerlendirmeleriKaydet() const {
    ofstream f("degerlendirmeler.txt");
    if (!f.is_open()) { cout << "Hata: degerlendirmeler.txt yazilamadi!\n"; return false; }
    for (size_t i = 0; i < degerlendirmeler.size(); i++) {
        const auto& d = degerlendirmeler[i];
        f << "basvuruNo=" << d.getBasvuruNo() << "\n"
          << "ogrenciNo=" << d.getOgrenciNo() << "\n"
          << "projePuani=" << d.getProjePuani() << "\n"
          << "duzenPuani=" << d.getDuzenPuani() << "\n"
          << "sunumPuani=" << d.getSunumPuani() << "\n"
          << "icerikPuani=" << d.getIcerikPuani() << "\n"
          << "mulakatPuani=" << d.getMulakatPuani() << "\n"
          << "isYeriPuani=" << d.getIsYeriPuani() << "\n"
          << "toplamPuan=" << d.getToplamPuan() << "\n"
          << "kabulEdilenGun=" << d.getKabulEdilenGun() << "\n";
        if (i + 1 < degerlendirmeler.size()) f << "\n";
    }
    return true;
}

bool DosyaYoneticisi::sonuclariYukle() {
    sonuclar.clear();
    ifstream f("staj_sonuclari.txt");
    if (!f.is_open()) return false;
    StajSonucu s;
    bool blokVar = false;
    string satir, k, v;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) {
            if (blokVar) { sonuclar.push_back(s); s = StajSonucu(); blokVar = false; }
            continue;
        }
        if (anahtarDegerAyir(satir, k, v)) {
            blokVar = true;
            bool ok = false;
            if (k == "basvuruNo") s.setBasvuruNo(guvenliInt(v, ok));
            else if (k == "ogrenciNo") s.setOgrenciNo(v);
            else if (k == "ad") s.setAd(v);
            else if (k == "soyad") s.setSoyad(v);
            else if (k == "kurumAdi") s.setKurumAdi(v);
            else if (k == "basvurulanGun") s.setBasvurulanGun(guvenliInt(v, ok));
            else if (k == "hesaplananIsGunu") s.setHesaplananIsGunu(guvenliInt(v, ok));
            else if (k == "fiiliStajGunu") s.setFiiliStajGunu(guvenliInt(v, ok));
            else if (k == "kabulEdilenGun") s.setKabulEdilenGun(guvenliInt(v, ok));
        }
    }
    if (blokVar) sonuclar.push_back(s);
    return true;
}

bool DosyaYoneticisi::sonuclariKaydet() const {
    ofstream f("staj_sonuclari.txt");
    if (!f.is_open()) { cout << "Hata: staj_sonuclari.txt yazilamadi!\n"; return false; }
    for (size_t i = 0; i < sonuclar.size(); i++) {
        const auto& s = sonuclar[i];
        f << "basvuruNo=" << s.getBasvuruNo() << "\n"
          << "ogrenciNo=" << s.getOgrenciNo() << "\n"
          << "ad=" << s.getAd() << "\n"
          << "soyad=" << s.getSoyad() << "\n"
          << "kurumAdi=" << s.getKurumAdi() << "\n"
          << "basvurulanGun=" << s.getBasvurulanGun() << "\n"
          << "hesaplananIsGunu=" << s.getHesaplananIsGunu() << "\n"
          << "fiiliStajGunu=" << s.getFiiliStajGunu() << "\n"
          << "kabulEdilenGun=" << s.getKabulEdilenGun() << "\n";
        if (i + 1 < sonuclar.size()) f << "\n";
    }
    return true;
}

bool DosyaYoneticisi::sonlandirmaOku(int basvuruNo, StajSonlandirma& s, string& hata) const {
    string dosyaAdi = "sonlandirma_" + to_string(basvuruNo) + ".txt";
    ifstream f(dosyaAdi);
    if (!f.is_open()) {
        hata = dosyaAdi + " dosyasi bulunamadi!";
        return false;
    }
    s = StajSonlandirma();
    int alanSayisi = 0;
    string satir, k, v;
    while (getline(f, satir)) {
        satir = boslukAtla(satir);
        if (satir.empty()) continue;
        if (!anahtarDegerAyir(satir, k, v)) continue;
        bool ok = false;
        if (k == "basvuruNo") { s.setBasvuruNo(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "ogrenciNo") { s.setOgrenciNo(v); if (!v.empty()) alanSayisi++; }
        else if (k == "stajDefteriTeslim") { s.setStajDefteriTeslim(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "muhendisBelgesiTeslim") { s.setMuhendisBelgesiTeslim(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "imzalarTam") { s.setImzalarTam(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "sigortaUygun") { s.setSigortaUygun(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "fiiliStajGunu") { s.setFiiliStajGunu(guvenliInt(v, ok)); if (ok) alanSayisi++; }
        else if (k == "projeAdi") { s.setProjeAdi(v); if (!v.empty()) alanSayisi++; }
        else if (k == "projeAciklamasi") { s.setProjeAciklamasi(v); if (!v.empty()) alanSayisi++; }
        else if (k == "raporAciklamasi") { s.setRaporAciklamasi(v); if (!v.empty()) alanSayisi++; }
        else if (k == "isYeriPuani") { s.setIsYeriPuani(guvenliDouble(v, ok)); if (ok) alanSayisi++; }
    }
    if (alanSayisi < 11) {
        hata = dosyaAdi + " dosyasinin icerigi eksik veya hatali!";
        return false;
    }
    return true;
}

Kullanici* DosyaYoneticisi::kullaniciGiris(const string& rol, const string& kAdi, const string& sifre) {
    for (Kullanici* k : kullanicilar) {
        if (k->rolGetir() == rol && k->girisYap(kAdi, sifre)) {
            return k;
        }
    }
    return nullptr;
}

Ogrenci* DosyaYoneticisi::ogrenciBul(const string& ogrenciNo) {
    for (Kullanici* k : kullanicilar) {
        Ogrenci* o = dynamic_cast<Ogrenci*>(k);
        if (o && o->getKullaniciAdi() == ogrenciNo) return o;
    }
    return nullptr;
}

StajBasvurusu* DosyaYoneticisi::basvuruBul(int basvuruNo) {
    for (auto& b : basvurular)
        if (b.getBasvuruNo() == basvuruNo) return &b;
    return nullptr;
}

int DosyaYoneticisi::yeniBasvuruNoUret() const {
    int maxNo = 1000;
    for (const auto& b : basvurular)
        if (b.getBasvuruNo() > maxNo) maxNo = b.getBasvuruNo();
    return maxNo + 1;
}

bool DosyaYoneticisi::degerlendirmeVarMi(int basvuruNo) const {
    return degerlendirmeBul(basvuruNo) != nullptr;
}

const StajDegerlendirme* DosyaYoneticisi::degerlendirmeBul(int basvuruNo) const {
    for (const auto& d : degerlendirmeler)
        if (d.getBasvuruNo() == basvuruNo) return &d;
    return nullptr;
}

int DosyaYoneticisi::ogrenciToplamKabulGun(const string& ogrenciNo) const {
    int toplam = 0;
    for (const auto& s : sonuclar)
        if (s.getOgrenciNo() == ogrenciNo) toplam += s.getKabulEdilenGun();
    return toplam;
}

int DosyaYoneticisi::kurumToplamGun(const string& ogrenciNo, const string& kurumAdi, int haricBasvuruNo) const {
    int toplam = 0;
    string aranan = kucukharfCevir(kurumAdi);
    for (const auto& s : sonuclar) {
        if (s.getOgrenciNo() == ogrenciNo && s.getBasvuruNo() != haricBasvuruNo &&
            kucukharfCevir(s.getKurumAdi()) == aranan)
            toplam += s.getKabulEdilenGun();
    }
    for (const auto& b : basvurular) {
        if (b.getOgrenciNo() == ogrenciNo && b.getBasvuruNo() != haricBasvuruNo &&
            kucukharfCevir(b.getKurumAdi()) == aranan &&
            (b.getDurum() == "BASVURU_ONAYLANDI" || b.getDurum() == "SONLANDIRMA_BEKLIYOR"))
            toplam += b.getTalepEdilenGun();
    }
    return toplam;
}
