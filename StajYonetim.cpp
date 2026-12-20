#include "StajYonetim.h"
#include "Yardimci.h"
#include <iostream>
using namespace std;

StajYonetim::StajYonetim() {
    dy.tumVerileriYukle();
}

void StajYonetim::baslat() {
    int secim = -1;
    while (secim != 0) {
        cout << "\nSTAJ YONETIM SISTEMI\n"
             << "1. Ogrenci Girisi\n"
             << "2. Staj Komisyonu Girisi\n"
             << "0. Cikis\n";
        secim = sayiOku("Seciminiz: ");
        Kullanici* aktifKullanici = nullptr;

        if (secim == 1) {
            string no = satirOku("Ogrenci No: ");
            aktifKullanici = dy.kullaniciGiris("OGRENCI", no, "");
            if (!aktifKullanici) cout << "Hata: Ogrenci bulunamadi!\n";
        } else if (secim == 2) {
            string kAdi = satirOku("Kullanici Adi: ");
            string sifre = satirOku("Sifre: ");
            aktifKullanici = dy.kullaniciGiris("KOMISYON", kAdi, sifre);
            if (!aktifKullanici) cout << "Hata: Hatali kullanici adi veya sifre!\n";
        } else if (secim != 0) {
            cout << "Gecersiz secim!\n";
        }

        if (aktifKullanici != nullptr) {
            cout << "Giris basarili [" << aktifKullanici->rolGetir() << "]\n";
            aktifKullanici->menuGoster(dy);
        }
    }
    cout << "Programdan cikildi.\n";
}