#include "KomisyonUyesi.h"
#include "DosyaYoneticisi.h"
#include "Yardimci.h"
#include <iostream>
#include <algorithm>

KomisyonUyesi::KomisyonUyesi(const string& kAdi, const string& sfr, const string& a, const string& sy)
    : Kullanici(kAdi, sfr, a, sy) {}

void KomisyonUyesi::menuGoster(DosyaYoneticisi& dy) {
    int secim = -1;
    while (secim != 0) {
        cout << "\n======== STAJ KOMISYONU PANELI (" << ad << " " << soyad << ") ========\n"
             << "1. Bekleyen Basvurulari Listele\n"
             << "2. Basvuru Detaylarini Goruntule\n"
             << "3. Basvuruyu Onayla\n"
             << "4. Basvuruyu Iade Et\n"
             << "5. Sonlandirma Taleplerini Listele\n"
             << "6. Sonlandirma Talebini Incele\n"
             << "7. Staj Degerlendirmesi Yap\n"
             << "8. Staj Sonuclarini Listele\n"
             << "0. Cikis\n";
        secim = sayiOku("Seciminiz: ");
        if (secim == 1) bekleyenleriListele(dy);
        else if (secim == 2) basvuruDetay(dy);
        else if (secim == 3) basvuruOnayla(dy);
        else if (secim == 4) basvuruIadeEt(dy);
        else if (secim == 5) sonlandirmalariListele(dy);
        else if (secim == 6) sonlandirmaIncele(dy);
        else if (secim == 7) degerlendirmeYap(dy);
        else if (secim == 8) sonuclariListele(dy);
        else if (secim != 0) cout << "Gecersiz secim!\n";
    }
}

void KomisyonUyesi::bekleyenleriListele(DosyaYoneticisi& dy) {
    bool var = false;
    for (const auto& b : dy.getBasvurular()) {
        if (b.getDurum() == "BASVURU_BEKLIYOR") {
            Ogrenci* o = dy.ogrenciBul(b.getOgrenciNo());
            string isim = o ? (o->getAd() + " " + o->getSoyad()) : b.getOgrenciNo();
            cout << "Basvuru No: " << b.getBasvuruNo() << " | Ogrenci: " << isim
                 << " | Kurum: " << b.getKurumAdi() << " | Gun: " << b.getTalepEdilenGun() << "\n";
            var = true;
        }
    }
    if (!var) cout << "Bekleyen basvuru bulunmamaktadir.\n";
}

void KomisyonUyesi::basvuruDetay(DosyaYoneticisi& dy) {
    int no = sayiOku("Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b) { cout << "Basvuru bulunamadi!\n"; return; }
    Ogrenci* o = dy.ogrenciBul(b->getOgrenciNo());
    cout << "----------------------------------------\n";
    if (o) cout << "Ogrenci Ad Soyad  : " << o->getAd() << " " << o->getSoyad()
                << " (" << o->getTamamlananYariyil() << ". Yariyil)\n";
    b->detayYazdir();
}

void KomisyonUyesi::basvuruOnayla(DosyaYoneticisi& dy) {
    int no = sayiOku("Onaylanacak Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b) { cout << "Basvuru bulunamadi!\n"; return; }
    if (b->getDurum() != "BASVURU_BEKLIYOR") {
        cout << "Hata: Sadece BASVURU_BEKLIYOR durumundaki basvurular onaylanabilir.\n";
        return;
    }
    b->setDurum("BASVURU_ONAYLANDI");
    b->setIadeGerekcesi("");
    if (dy.basvurulariKaydet()) cout << "Basvuru onaylandi.\n";
}

void KomisyonUyesi::basvuruIadeEt(DosyaYoneticisi& dy) {
    int no = sayiOku("Iade Edilecek Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b) { cout << "Basvuru bulunamadi!\n"; return; }
    if (b->getDurum() != "BASVURU_BEKLIYOR") {
        cout << "Hata: Sadece BASVURU_BEKLIYOR durumundaki basvurular iade edilebilir.\n";
        return;
    }
    string gerekce = satirOku("Iade Gerekcesi: ");
    if (gerekce.empty()) { cout << "Hata: Iade gerekcesi bos olamaz!\n"; return; }
    b->setDurum("BASVURU_IADE");
    b->setIadeGerekcesi(gerekce);
    if (dy.basvurulariKaydet()) cout << "Basvuru ogrenciye iade edildi.\n";
}

void KomisyonUyesi::sonlandirmalariListele(DosyaYoneticisi& dy) {
    bool var = false;
    for (const auto& b : dy.getBasvurular()) {
        if (b.getDurum() == "SONLANDIRMA_BEKLIYOR") {
            Ogrenci* o = dy.ogrenciBul(b.getOgrenciNo());
            string isim = o ? (o->getAd() + " " + o->getSoyad()) : b.getOgrenciNo();
            cout << "Basvuru No: " << b.getBasvuruNo() << " | Ogrenci: " << isim
                 << " | Kurum: " << b.getKurumAdi() << "\n";
            var = true;
        }
    }
    if (!var) cout << "Bekleyen sonlandirma talebi bulunmamaktadir.\n";
}

void KomisyonUyesi::sonlandirmaIncele(DosyaYoneticisi& dy) {
    int no = sayiOku("Incelenecek Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b || b->getDurum() != "SONLANDIRMA_BEKLIYOR") {
        cout << "Hata: SONLANDIRMA_BEKLIYOR durumunda boyle bir basvuru bulunamadi.\n";
        return;
    }
    cout << "\n--- BASVURU BILGILERI ---\n";
    b->detayYazdir();
    StajSonlandirma s;
    string hata;
    if (!dy.sonlandirmaOku(no, s, hata)) {
        cout << "Hata: " << hata << "\n";
    } else {
        cout << "\n--- SONLANDIRMA DOSYASI ---\n";
        s.yazdir();
    }
    cout << "\n1. Degerlendirmeye Uygun\n2. Sonlandirma Talebini Iade Et\n0. Geri\n";
    int sec = sayiOku("Seciminiz: ");
    if (sec == 1) {
        cout << "Sonlandirma uygun goruldu. 7. secenekten degerlendirme yapabilirsiniz.\n";
    } else if (sec == 2) {
        string gerekce = satirOku("Iade Gerekcesi: ");
        if (gerekce.empty()) { cout << "Hata: Iade gerekcesi bos olamaz!\n"; return; }
        b->setDurum("SONLANDIRMA_IADE");
        b->setIadeGerekcesi(gerekce);
        if (dy.basvurulariKaydet()) cout << "Sonlandirma talebi iade edildi.\n";
    }
}

static double puanOku(const string& mesaj) {
    while (true) {
        double p = ondalikOku(mesaj);
        if (p >= 0.0 && p <= 100.0) return p;
        cout << "Hata: Puan 0-100 araliginda olmalidir!\n";
    }
}

void KomisyonUyesi::degerlendirmeYap(DosyaYoneticisi& dy) {
    int no = sayiOku("Degerlendirilecek Basvuru No: ");
    StajBasvurusu* b = dy.basvuruBul(no);
    if (!b) { cout << "Basvuru bulunamadi!\n"; return; }
    if (b->getDurum() == "STAJ_DEGERLENDIRILDI" || dy.degerlendirmeVarMi(no)) {
        cout << "Hata: Bu basvuru zaten degerlendirilmis! Ayni sonuc tekrar eklenemez.\n";
        return;
    }
    if (b->getDurum() != "SONLANDIRMA_BEKLIYOR") {
        cout << "Hata: Sadece SONLANDIRMA_BEKLIYOR durumundaki basvurular degerlendirilebilir.\n";
        return;
    }
    StajSonlandirma s;
    string hata, eksik;
    if (!dy.sonlandirmaOku(no, s, hata)) { cout << "Hata: " << hata << "\n"; return; }
    if (!s.belgelerTamMi(eksik)) { cout << "Hata: Belgeler eksik:\n" << eksik; return; }

    double proje = puanOku("Proje Puani (0-100, %15): ");
    double duzen = puanOku("Duzen Puani (0-100, %5): ");
    double sunum = puanOku("Sunum Puani (0-100, %5): ");
    double icerik = puanOku("Icerik Puani (0-100, %15): ");
    double mulakat = puanOku("Mulakat Puani (0-100, %40): ");

    int degerlendirilenGun = min(b->getTalepEdilenGun(), min(b->getHesaplananIsGunu(), s.getFiiliStajGunu()));
    StajDegerlendirme d(no, b->getOgrenciNo(), proje, duzen, sunum, icerik, mulakat, s.getIsYeriPuani());
    d.hesapla(degerlendirilenGun);

    Ogrenci* o = dy.ogrenciBul(b->getOgrenciNo());
    string oAd = o ? o->getAd() : "";
    string oSoyad = o ? o->getSoyad() : "";
    StajSonucu sonuc(no, b->getOgrenciNo(), oAd, oSoyad, b->getKurumAdi(),
                     b->getTalepEdilenGun(), b->getHesaplananIsGunu(), s.getFiiliStajGunu(), d.getKabulEdilenGun());

    b->setDurum("STAJ_DEGERLENDIRILDI");
    dy.degerlendirmeEkle(d);
    dy.sonucEkle(sonuc);
    dy.basvurulariKaydet();
    dy.degerlendirmeleriKaydet();
    dy.sonuclariKaydet();

    cout << "\nDegerlendirme tamamlandi!\n"
         << "Ara Toplam Puan   : " << d.getToplamPuan() << "\n"
         << "Degerlendirilen   : " << degerlendirilenGun << " is gunu\n"
         << "Kabul Edilen Gun  : " << d.getKabulEdilenGun() << " is gunu\n";
}

void KomisyonUyesi::sonuclariListele(DosyaYoneticisi& dy) {
    if (dy.getSonuclar().empty()) {
        cout << "Kayitli staj sonucu bulunmamaktadir.\n";
        return;
    }
    for (const auto& s : dy.getSonuclar()) {
        cout << "----------------------------------------\n";
        s.ogrenciSonucYazdir();
        const StajDegerlendirme* d = dy.degerlendirmeBul(s.getBasvuruNo());
        if (d) {
            cout << "Puanlar -> Proje:" << d->getProjePuani() << " Duzen:" << d->getDuzenPuani()
                 << " Sunum:" << d->getSunumPuani() << " Icerik:" << d->getIcerikPuani()
                 << " Mulakat:" << d->getMulakatPuani() << " IsYeri:" << d->getIsYeriPuani()
                 << " | Toplam:" << d->getToplamPuan() << "\n";
        }
    }
}
