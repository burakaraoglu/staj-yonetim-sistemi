#include "Ogrenci.h"
#include "DosyaYoneticisi.h"
#include "Yardimci.h"
#include <iostream>

Ogrenci::Ogrenci(const string& no, const string& a, const string& sy, const string& b, int yariyil)
    : Kullanici(no, "", a, sy), bolum(b), tamamlananYariyil(yariyil) {}

bool Ogrenci::girisYap(const string& kAdi, const string&) const {
    return kullaniciAdi == kAdi;
}

void Ogrenci::menuGoster(DosyaYoneticisi& dy) {
    int secim = -1;
    while (secim != 0) {
        cout << "\nOGRENCI PANELI (" << ad << " " << soyad << " - " << kullaniciAdi << ")\n"
             << "Tamamlanan Staj: " << dy.ogrenciToplamKabulGun(kullaniciAdi) << " / 60 is gunu\n"
             << "1. Yeni Staj Basvurusu\n"
             << "2. Basvurularimi Goruntule\n"
             << "3. Iade Edilen Basvuruyu Duzenle\n"
             << "4. Staj Sonlandirma Islemi\n"
             << "5. Staj Sonucumu Goruntule\n"
             << "0. Cikis\n";
        secim = sayiOku("Seciminiz: ");
        if (secim == 1) yeniBasvuru(dy);
        else if (secim == 2) basvurulariGoruntule(dy);
        else if (secim == 3) basvuruDuzenle(dy);
        else if (secim == 4) stajSonlandirma(dy);
        else if (secim == 5) sonuclariGoruntule(dy);
        else if (secim != 0) cout << "Gecersiz secim!\n";
    }
}

static string alanOku(const string& mesaj, const string& mevcut, bool duzenleme) {
    if (duzenleme) return satirOkuVarsayilan(mesaj, mevcut);
    return satirOku(mesaj);
}

bool Ogrenci::basvuruBilgisiAlVeDogrula(DosyaYoneticisi& dy, StajBasvurusu& b, bool duzenleme) {
    if (tamamlananYariyil < 4) {
        cout << "Hata: Staj basvurusu icin en az 4 yariyil tamamlamis olmalisiniz.\n";
        return false;
    }
    if (duzenleme) cout << "(Degistirmek istemediginiz alanlarda Enter'a basiniz)\n";

    b.setKurumAdi(alanOku("Kurum/Kurulus Adi: ", b.getKurumAdi(), duzenleme));
    b.setKurumAdresi(alanOku("Kurum Adresi: ", b.getKurumAdresi(), duzenleme));
    b.setUretimHizmetAlani(alanOku("Uretim/Hizmet Alani: ", b.getUretimHizmetAlani(), duzenleme));
    b.setTelefon(alanOku("Telefon Numarasi: ", b.getTelefon(), duzenleme));
    b.setEposta(alanOku("Kurum E-posta: ", b.getEposta(), duzenleme));
    b.setWeb(alanOku("Web Adresi (varsa): ", b.getWeb(), duzenleme));
    b.setYetkiliAdSoyad(alanOku("Yetkili Kisi Ad Soyad: ", b.getYetkiliAdSoyad(), duzenleme));
    b.setYetkiliGorevUnvan(alanOku("Yetkili Kisi Gorev/Unvan: ", b.getYetkiliGorevUnvan(), duzenleme));
    b.setYetkiliEposta(alanOku("Yetkili Kisi E-posta: ", b.getYetkiliEposta(), duzenleme));
    b.setMuhendisUnvani(alanOku("Yetkili Muhendis Unvani: ", b.getMuhendisUnvani(), duzenleme));

    string argeStr = kucukharfCevir(alanOku("AR-GE Faaliyeti Var Mi? (E/H): ", b.isArge() ? "E" : "H", duzenleme));
    string cmtStr = kucukharfCevir(alanOku("Cumartesi Calisma Var Mi? (E/H): ", b.isCumartesiCalisma() ? "E" : "H", duzenleme));
    b.setArge(argeStr == "e" || argeStr == "evet" || argeStr == "1");
    b.setCumartesiCalisma(cmtStr == "e" || cmtStr == "evet" || cmtStr == "1");

    b.setBasvuruTarihi(alanOku("Basvuru Tarihi (GG.AA.YYYY): ", b.getBasvuruTarihi(), duzenleme));
    b.setBaslangicTarihi(alanOku("Staj Baslangic Tarihi (GG.AA.YYYY): ", b.getBaslangicTarihi(), duzenleme));
    b.setBitisTarihi(alanOku("Staj Bitis Tarihi (GG.AA.YYYY): ", b.getBitisTarihi(), duzenleme));

    string gunStr = alanOku("Talep Edilen Is Gunu: ", duzenleme ? to_string(b.getTalepEdilenGun()) : "", duzenleme);
    bool ok = false;
    int talepGun = guvenliInt(gunStr, ok);

    if (b.getKurumAdi().empty() || b.getKurumAdresi().empty() || b.getUretimHizmetAlani().empty() ||
        b.getTelefon().empty() || b.getEposta().empty() || b.getYetkiliAdSoyad().empty() ||
        b.getYetkiliGorevUnvan().empty() || b.getYetkiliEposta().empty() || b.getMuhendisUnvani().empty()) {
        cout << "Hata: Zorunlu kurum/yetkili bilgileri bos birakilamaz!\n";
        return false;
    }
    if (!uygunUnvan(b.getMuhendisUnvani())) {
        cout << "Hata: Yetkili muhendis unvani uygun degil! (Bilgisayar, Yazilim, Elektronik, "
                "Elektrik-Elektronik veya Elektronik-Haberlesme Muhendisi olmalidir.)\n";
        return false;
    }
    if (!tarihGecerliMi(b.getBasvuruTarihi()) || !tarihGecerliMi(b.getBaslangicTarihi()) || !tarihGecerliMi(b.getBitisTarihi())) {
        cout << "Hata: Gecersiz tarih formati veya tarihi! (GG.AA.YYYY kullaniniz)\n";
        return false;
    }
    if (tarihFarkiGun(b.getBaslangicTarihi(), b.getBitisTarihi()) < 0) {
        cout << "Hata: Bitis tarihi baslangic tarihinden once olamaz!\n";
        return false;
    }
    if (tarihFarkiGun(b.getBasvuruTarihi(), b.getBaslangicTarihi()) < 20) {
        cout << "Hata: Basvuru, staj baslangic tarihinden en az 20 gun once yapilmalidir!\n";
        return false;
    }
    if (!tatilDonemiMi(b.getBaslangicTarihi(), b.getBitisTarihi())) {
        cout << "Uyari: Secilen tarihler yaz/yariyil tatili disinda gorunuyor.\n";
        if (!evetHayirOku("Derslerinizi tamamladiniz mi veya devam zorunlulugunuz yok mu? (E/H): ")) {
            cout << "Hata: Donem ici staj istisnasi olmadan bu tarihlerde basvuru yapilamaz!\n";
            return false;
        }
    }
    if (!ok || talepGun < 10) {
        cout << "Hata: Tek bir staj basvurusu en az 10 is gunu olmalidir!\n";
        return false;
    }
    int hesaplanan = isGunuHesapla(b.getBaslangicTarihi(), b.getBitisTarihi(), b.isCumartesiCalisma(), dy.getResmiTatiller());
    if (hesaplanan < 10) {
        cout << "Hata: Secilen tarih araligindaki hesaplanan is gunu (" << hesaplanan << ") 10 gunden az!\n";
        return false;
    }
    if (talepGun != hesaplanan) {
        cout << "Bilgi: Talep edilen gun (" << talepGun << ") ile hesaplanan is gunu (" << hesaplanan << ") uyusmuyor.\n";
        if (!evetHayirOku("Hesaplanan is gunu (" + to_string(hesaplanan) + ") ile devam edilsin mi? (E/H): "))
            return false;
        talepGun = hesaplanan;
    }
    int haricNo = duzenleme ? b.getBasvuruNo() : -1;
    int kurumOnceki = dy.kurumToplamGun(kullaniciAdi, b.getKurumAdi(), haricNo);
    int sinir = b.isArge() ? 60 : 40;
    if (kurumOnceki + talepGun > sinir) {
        cout << "Hata: Ayni kurumda izin verilen toplam staj suresi (" << sinir << " gun) asiliyor! "
             << "(Mevcut: " << kurumOnceki << " gun)\n";
        return false;
    }
    if (dy.ogrenciToplamKabulGun(kullaniciAdi) >= 60) {
        cout << "Bilgi: 60 is gunluk zorunlu staj suresini zaten tamamladiniz.\n";
    }
    b.setTalepEdilenGun(talepGun);
    b.setHesaplananIsGunu(hesaplanan);
    return true;
}

void Ogrenci::yeniBasvuru(DosyaYoneticisi& dy) {
    StajBasvurusu b;
    b.setBasvuruNo(dy.yeniBasvuruNoUret());
    b.setOgrenciNo(kullaniciAdi);
    if (!basvuruBilgisiAlVeDogrula(dy, b, false)) return;
    b.setDurum("BASVURU_BEKLIYOR");
    b.setIadeGerekcesi("");
    dy.basvuruEkle(b);
    if (dy.basvurulariKaydet())
        cout << "Basvuru olusturuldu! Basvuru No: " << b.getBasvuruNo() << "\n";
}

void Ogrenci::basvurulariGoruntule(DosyaYoneticisi& dy) {
    bool var = false;
    cout << "\nToplam Kabul Edilen Staj Gunu: " << dy.ogrenciToplamKabulGun(kullaniciAdi) << " / 60\n";
    for (const auto& b : dy.getBasvurular()) {
        if (b.getOgrenciNo() == kullaniciAdi) {
            cout << "----------------------------------------\n";
            b.detayYazdir();
            var = true;
        }
    }
    if (!var) cout << "Kayitli basvurunuz bulunmamaktadir.\n";
}

void Ogrenci::basvuruDuzenle(DosyaYoneticisi& dy) {
    int no = sayiOku("Duzenlenecek Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b || b->getOgrenciNo() != kullaniciAdi) {
        cout << "Hata: Size ait boyle bir basvuru bulunamadi!\n";
        return;
    }
    if (b->getDurum() != "BASVURU_IADE") {
        cout << "Hata: Sadece BASVURU_IADE durumundaki basvurular duzenlenebilir! (Mevcut: " << b->getDurum() << ")\n";
        return;
    }
    cout << "Iade Gerekcesi: " << b->getIadeGerekcesi() << "\n";
    StajBasvurusu guncel = *b;
    if (!basvuruBilgisiAlVeDogrula(dy, guncel, true)) return;
    guncel.setDurum("BASVURU_BEKLIYOR");
    guncel.setIadeGerekcesi("");
    *b = guncel;
    if (dy.basvurulariKaydet())
        cout << "Basvuru guncellendi ve komisyon incelemesine gonderildi.\n";
}

void Ogrenci::stajSonlandirma(DosyaYoneticisi& dy) {
    int no = sayiOku("Sonlandirilacak Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b || b->getOgrenciNo() != kullaniciAdi) {
        cout << "Hata: Size ait boyle bir basvuru bulunamadi!\n";
        return;
    }
    if (b->getDurum() != "BASVURU_ONAYLANDI" && b->getDurum() != "SONLANDIRMA_IADE") {
        cout << "Hata: Sonlandirma sadece onaylanmis veya iade edilmis sonlandirma basvurulari icin yapilabilir! (Mevcut: "
             << b->getDurum() << ")\n";
        return;
    }
    StajSonlandirma s;
    string hata;
    if (!dy.sonlandirmaOku(no, s, hata)) {
        cout << "Hata: " << hata << "\n";
        return;
    }
    if (s.getBasvuruNo() != no || s.getOgrenciNo() != kullaniciAdi) {
        cout << "Hata: Sonlandirma dosyasindaki basvuru veya ogrenci numarasi uyusmuyor!\n";
        return;
    }
    string eksik;
    if (!s.belgelerTamMi(eksik)) {
        cout << "Hata: Eksik belge veya kosul nedeniyle sonlandirma tamamlanamadi:\n" << eksik;
        return;
    }
    if (s.getFiiliStajGunu() <= 0 || s.getIsYeriPuani() < 0 || s.getIsYeriPuani() > 100) {
        cout << "Hata: Fiili staj gunu veya is yeri puani gecersiz!\n";
        return;
    }
    if (s.getFiiliStajGunu() != b->getTalepEdilenGun() || s.getFiiliStajGunu() != b->getHesaplananIsGunu()) {
        cout << "Bilgi: Fiili staj gunu (" << s.getFiiliStajGunu()
             << ") basvurudaki gun (" << b->getTalepEdilenGun() << ") ile farkli.\n";
    }
    b->setDurum("SONLANDIRMA_BEKLIYOR");
    b->setIadeGerekcesi("");
    if (dy.basvurulariKaydet())
        cout << "Sonlandirma talebi komisyona gonderildi (SONLANDIRMA_BEKLIYOR).\n";
}

void Ogrenci::sonuclariGoruntule(DosyaYoneticisi& dy) {
    bool var = false;
    for (const auto& s : dy.getSonuclar()) {
        if (s.getOgrenciNo() == kullaniciAdi) {
            cout << "----------------------------------------\n";
            s.ogrenciSonucYazdir();
            var = true;
        }
    }
    if (!var) cout << "Henuz degerlendirilmis staj sonucunuz bulunmamaktadir.\n";
    else cout << "----------------------------------------\nToplam Kabul Edilen Gun: "
              << dy.ogrenciToplamKabulGun(kullaniciAdi) << " / 60\n";
}
