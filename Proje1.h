/**
* @file Proje1.h
* @description Struct yapıları ve fonksiyon prototiplerini tanımlar.
* @assignment 1. Odev
* @date 16.12.2025
* @author Ahmet Emin Uğurlu-ahmetemin.ugurlu@stu.fsm.edu.tr
*/

#ifndef PROJE1_H
#define PROJE1_H


typedef struct Kitap
{
    char *kitapAdi;
    char *yazar;
    unsigned short int kategoriKodu;
    float fiyat;
    int basimYili;

}Kitap;
typedef struct Kategori
{
    char *kategoriAdi;
    unsigned short int kategoriKodu;
    struct Kitap *kategoriKitaplar;
    int kitapSayisi;
    int kapasite;
}Kategori;


struct Kategori KategoriOlustur(char *ad, unsigned short kod);
struct Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil);

void KitapEkle(struct Kategori *kategoriDizi, int *kategoriSayisi, struct Kitap yeniKitap);

void KitapBilgileriniYazdir(struct Kitap *kitap);
void KategoriBilgileriniYazdir(struct Kategori *kategori);
void TumKategorileriYazdir(struct Kategori *kategoriDizi, int kategoriSayisi);

float FiyatOrtalamasiHesapla(struct Kategori *kategori);
void OrtalamaUstuKitaplariListele(struct Kategori *kategori);
void EnPahaliKitaplariYazdir(struct Kategori *kategoriDizi, int kategoriSayisi);
void EskiKitapFiyatGuncelle(struct Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat);

void DiziyiDosyayaYaz(struct Kategori *kategoriDizi, int kategoriSayisi);
void DosyadanDiziyeAktar(struct Kategori **kategoriDiziPtr, int *kategoriSayisiPtr);

void BellekleriSerbestBirak(struct Kategori *kategoriDizi, int kategoriSayisi);

#endif