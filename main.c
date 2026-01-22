/**
* @file main.c
* @description Ana program akışını ve test kodlarını içerir.
* @assignment 1. Odev
* @date 16.12.2025
* @author Ahmet Emin Uğurlu-ahmetemin.ugurlu@stu.fsm.edu.tr
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Proje1.h"
int main(){

Kategori *kutuphaneDizisi = NULL;
int kategoriSayisi = 0;
DosyadanDiziyeAktar(&kutuphaneDizisi, &kategoriSayisi);

if (kategoriSayisi==0)
{
    kutuphaneDizisi=(Kategori*)malloc(sizeof(Kategori) * 4);
    Kitap k1 = KitapOlustur("Game_of_Thrones", "George_R.R._Martin", 101, 480.00, 1996);

    Kitap k2 = KitapOlustur("Dune", "Frank_Herbert", 101, 350.00, 1965);

    Kitap k3 = KitapOlustur("Tutunamayanlar", "Oguz_Atay", 102, 140.00, 1999);

    Kitap k4 = KitapOlustur("Devlet_i_Aliyye", "Halil_Inalcik", 103, 220.00, 2009);


    kutuphaneDizisi[0]=KategoriOlustur("Bilim_Kurgu",101);
    kategoriSayisi++;
    kutuphaneDizisi[1]=KategoriOlustur("Edebiyat",102);
    kategoriSayisi++;
    kutuphaneDizisi[2]=KategoriOlustur("Tarih",103);
    kategoriSayisi++;
    kutuphaneDizisi[3]=KategoriOlustur("Kodlama",104);
    kategoriSayisi++;

    KitapEkle(kutuphaneDizisi,&kategoriSayisi,k1);
    KitapEkle(kutuphaneDizisi,&kategoriSayisi,k2);
    KitapEkle(kutuphaneDizisi,&kategoriSayisi,k3);
    KitapEkle(kutuphaneDizisi,&kategoriSayisi,k4);
}
if (kutuphaneDizisi == NULL) {
            printf("Bellek olusturulamadi!\n");
            return 0;
        }



printf("\n Tum Liste Yazdiriliyor:\n");
TumKategorileriYazdir(kutuphaneDizisi, kategoriSayisi);

if (kategoriSayisi > 0) {
        
        float ort = FiyatOrtalamasiHesapla(&kutuphaneDizisi[0]);
        printf("Bilim Kurgu Fiyat Ortalamasi: %.2f TL\n", ort);

        float ort = FiyatOrtalamasiHesapla(&kutuphaneDizisi[1]);
        printf("Edebiyat Fiyat Ortalamasi: %.2f TL\n", ort);

        float ort = FiyatOrtalamasiHesapla(&kutuphaneDizisi[2]);
        printf("Tarih Fiyat Ortalamasi: %.2f TL\n", ort);
        float ort = FiyatOrtalamasiHesapla(&kutuphaneDizisi[3]);
        printf("Bilim Kurgu Fiyat Ortalamasi: %.2f TL\n", ort);

        printf("Ortalama Ustu Kitaplar (Bilim Kurgu):\n");
        OrtalamaUstuKitaplariListele(&kutuphaneDizisi[0]);

        printf("Her Kategorinin En Pahali Kitabi:\n");
        EnPahaliKitaplariYazdir(kutuphaneDizisi, kategoriSayisi);
}

    
printf("\nFiyat Guncelleme:\n");
    printf("1990 yilindan onceki kitaplar 50 TL yapiliyor...\n");
    EskiKitapFiyatGuncelle(kutuphaneDizisi, kategoriSayisi, 1990, 50.00);

printf("\nDosyaya Kaydediliyor...\n");
    DiziyiDosyayaYaz(kutuphaneDizisi, kategoriSayisi);

printf("\nBellekler serbest birakiliyor...\n");
printf("\nProgram Kapatiliyor...\n");
    BellekleriSerbestBirak(kutuphaneDizisi, kategoriSayisi);

}