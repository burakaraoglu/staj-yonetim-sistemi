#include "Yardimci.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>

string boslukAtla(const string& s) { //bosluk, tab, satir atalama kismi icin.
    size_t bas = s.find_first_not_of(" \t\r\n");
    if (bas == string::npos) return "";
    size_t son = s.find_last_not_of(" \t\r\n");
    return s.substr(bas, son - bas + 1);
} 

string kucukharfCevir(const string& s) { // buyuk harfleri kucuk harfe ceviriyor.
    string r = boslukAtla(s);
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

int guvenliInt(const string& s, bool& ok) { //int giirlmezse int alana kadar tekrar sorar.
    string t = boslukAtla(s);
    if (t.empty()) { ok = false; return 0; }
    try {
        size_t idx = 0;
        int val = stoi(t, &idx);
        ok = (idx == t.size());
        return val;
    } catch (...) {
        ok = false;
        return 0;
    }
}

double guvenliDouble(const string& s, bool& ok) { // usttekiyle ayni islev.
    string t = boslukAtla(s);
    if (t.empty()) { ok = false; return 0.0; }
    try {
        size_t idx = 0;
        double val = stod(t, &idx);
        ok = (idx == t.size());
        return val;
    } catch (...) {
        ok = false;
        return 0.0;
    }
}

int sayiOku(const string& mesaj) { // gecersizse almaz. 
    while (true) {
        cout << mesaj;
        string satir;
        if (!getline(cin, satir)) return 0;
        bool ok = false;
        int deger = guvenliInt(satir, ok);
        if (ok) return deger;
        cout << "Gecersiz sayi girdiniz, tekrar deneyin.\n";
    }
}

double ondalikOku(const string& mesaj) { // bu da usttekiyle ayni sekilde calisir.
    while (true) {
        cout << mesaj;
        string satir;
        if (!getline(cin, satir)) return 0.0;
        bool ok = false;
        double deger = guvenliDouble(satir, ok);
        if (ok) return deger;
        cout << "Gecersiz sayisal deger girdiniz, tekrar deneyin.\n";
    }
}

string satirOku(const string& mesaj) { //metni alir bosluklari atlar.
    cout << mesaj;
    string satir;
    getline(cin, satir);
    return boslukAtla(satir);
}

string satirOkuVarsayilan(const string& mesaj, const string& mevcut) { //iade edilen basvurular icin bu kisim var.
    cout << mesaj << " [" << mevcut << "]: ";
    string satir;
    getline(cin, satir);
    satir = boslukAtla(satir);
    return satir.empty() ? mevcut : satir;
}

static bool artikYilMi(int yil) {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

static int aydakiGunSayisi(int ay, int yil) {
    static int gunler[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (ay == 2 && artikYilMi(yil)) return 29; // artik yilda subat 29 olur.
    return gunler[ay];
}

bool tarihAyir(const string& t, int& gun, int& ay, int& yil) {
    string s = boslukAtla(t);
    if (s.size() != 10 || s[2] != '.' || s[5] != '.') return false;
    bool ok1, ok2, ok3;
    gun = guvenliInt(s.substr(0, 2), ok1);
    ay = guvenliInt(s.substr(3, 2), ok2);
    yil = guvenliInt(s.substr(6, 4), ok3);
    if (!ok1 || !ok2 || !ok3) return false;
    if (yil < 2000 || yil > 2100 || ay < 1 || ay > 12) return false;
    if (gun < 1 || gun > aydakiGunSayisi(ay, yil)) return false;
    return true;
}

bool tarihGecerliMi(const string& t) {
    int g, a, y;
    return tarihAyir(t, g, a, y);
}

static long julianGunu(int g, int a, int y) { //tarih farkini tek satirda elde etmek icin kullanmamiz gereken fonksiyon.8
    int x = (14 - a) / 12;
    int yy = y + 4800 - x;
    int mm = a + 12 * x - 3;
    return g + (153 * mm + 2) / 5 + 365L * yy + yy / 4 - yy / 100 + yy / 400 - 32045;
}

long tarihFarkiGun(const string& t1, const string& t2) {
    int g1, a1, y1, g2, a2, y2;
    if (!tarihAyir(t1, g1, a1, y1) || !tarihAyir(t2, g2, a2, y2)) return -999999;
    return julianGunu(g2, a2, y2) - julianGunu(g1, a1, y1);
}

static int haftaninGunu(int gun, int ay, int yil) {
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (ay < 3) yil -= 1;
    return (yil + yil / 4 - yil / 100 + yil / 400 + t[ay - 1] + gun) % 7;
}

static string tarihFormatla(int g, int a, int y) {
    ostringstream oss;
    oss << setw(2) << setfill('0') << g << "." << setw(2) << setfill('0') << a << "." << y;
    return oss.str();
}

int isGunuHesapla(const string& baslangic, const string& bitis, bool cumartesi, const vector<string>& tatiller) {
    int g, a, y, bg, ba, by;
    if (!tarihAyir(baslangic, g, a, y) || !tarihAyir(bitis, bg, ba, by)) return 0;
    if (julianGunu(g, a, y) > julianGunu(bg, ba, by)) return 0;
    int toplam = 0;
    long sonJ = julianGunu(bg, ba, by);
    while (julianGunu(g, a, y) <= sonJ) {
        int gunNo = haftaninGunu(g, a, y);
        string tarihStr = tarihFormatla(g, a, y);
        bool tatilMi = (find(tatiller.begin(), tatiller.end(), tarihStr) != tatiller.end());
        bool uygun = (gunNo != 0) && (gunNo != 6 || cumartesi) && !tatilMi;
        if (uygun) toplam++;
        g++;
        if (g > aydakiGunSayisi(a, y)) {
            g = 1;
            a++;
            if (a > 12) { a = 1; y++; }
        }
    }
    return toplam;
}

static bool tatilAyiMi(int ay) {
    return ay == 1 || ay == 2 || (ay >= 6 && ay <= 9);
}

bool tatilDonemiMi(const string& baslangic, const string& bitis) {
    int g1, a1, y1, g2, a2, y2;
    if (!tarihAyir(baslangic, g1, a1, y1) || !tarihAyir(bitis, g2, a2, y2)) return false;
    return tatilAyiMi(a1) && tatilAyiMi(a2);
}

bool uygunUnvan(const string& unvan) {
    string u = kucukharfCevir(unvan);
    if (u.find("muhendis") == string::npos) return false;
    if (u.find("bilgisayar") != string::npos) return true;
    if (u.find("yazilim") != string::npos) return true;
    if (u.find("elektronik") != string::npos) return true;
    return false;
}
bool evetHayirOku(const string& mesaj) {
    while (true) {
        string c = kucukharfCevir(satirOku(mesaj));
        if (c == "e" || c == "evet" || c == "1") return true;
        if (c == "h" || c == "hayir" || c == "0") return false;
        cout << "Gecersiz giris! Lutfen E veya H giriniz.\n";
    }
}
