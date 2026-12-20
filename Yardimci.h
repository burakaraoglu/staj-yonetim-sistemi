#ifndef YARDIMCI_H
#define YARDIMCI_H

#include <string>
#include <vector>
using namespace std;

string boslukAtla(const string& s);
string kucukharfCevir(const string& s);
int guvenliInt(const string& s, bool& ok);
double guvenliDouble(const string& s, bool& ok);
int sayiOku(const string& mesaj);
double ondalikOku(const string& mesaj);
string satirOku(const string& mesaj);
string satirOkuVarsayilan(const string& mesaj, const string& mevcut);//iade icin.
bool tarihAyir(const string& t, int& gun, int& ay, int& yil);
bool tarihGecerliMi(const string& t);
long tarihFarkiGun(const string& t1, const string& t2);
int isGunuHesapla(const string& baslangic, const string& bitis, bool cumartesi, const vector<string>& tatiller);
bool tatilDonemiMi(const string& baslangic, const string& bitis);
bool uygunUnvan(const string& unvan);
bool evetHayirOku(const string& mesaj);

#endif
