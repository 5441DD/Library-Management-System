/**
* @file Proje1.c
* @description Fonksiyonların kaynak kodlarını ve algoritmalarını içerir.
* @assignment 1. Odev
* @date 16.12.2025
* @author Ahmet Emin Uğurlu-ahmetemin.ugurlu@stu.fsm.edu.tr
*/

#include "Proje1.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Kategori olusturmak icin gerekli parametreler alinip bellekte yer aciliyor.
Kategori KategoriOlustur(char *ad, unsigned short kod){
    Kategori sonuc;
    sonuc.kategoriAdi=(char*)malloc(strlen(ad)+1*sizeof(char));

    if (sonuc.kategoriAdi == NULL) {exit(1);}
     
    
    strcpy(sonuc.kategoriAdi,ad);

    sonuc.kategoriKodu=kod;
    sonuc.kapasite=50;
    sonuc.kitapSayisi=0;

    sonuc.kategoriKitaplar=(Kitap*)malloc(sonuc.kapasite*sizeof(Kitap));

    if (sonuc.kategoriKitaplar == NULL){exit(1);}

    return sonuc;
    
}
//Kitap olusturmak icin gerekli parametreler alinip bellekte yer aciliyor.
Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil){
    Kitap sonuc;
    sonuc.kitapAdi=(char*)malloc(strlen(ad)+1*sizeof(char));//string formatında sıkıntı olmaması için bellek boyutu, ad boyutunun 1 fazlası oluyor.

    if (sonuc.kitapAdi == NULL){exit(1);}

    strcpy(sonuc.kitapAdi,ad);
    sonuc.yazar=(char*)malloc(strlen(yazar)+1*sizeof(char));
    if (sonuc.yazar == NULL){exit(1);}
    strcpy(sonuc.yazar,yazar);
    sonuc.kategoriKodu=kod;
    sonuc.fiyat=fiyat;
    sonuc.basimYili=yil;

    return sonuc;
}

void KitapEkle(Kategori *kategoriDizi, int *kategoriSayisi, Kitap yeniKitap){
    for (size_t i = 0; i < *kategoriSayisi; i++)
    {
        if ((*(kategoriDizi+i)).kategoriKodu==yeniKitap.kategoriKodu)
        {
            if ((*(kategoriDizi+i)).kapasite<=(*(kategoriDizi+i)).kitapSayisi)
            {
                int yeniKapasite=(*(kategoriDizi+i)).kapasite*2*sizeof(Kitap);
                Kitap *gecicip=(Kitap*) realloc((*(kategoriDizi+i)).kategoriKitaplar,yeniKapasite);
                if (gecicip != NULL) {//Bellek oluşturuldu mu kontrolü.
                    kategoriDizi[i].kategoriKitaplar = gecicip; // Yeni adresi kaydet.
                    kategoriDizi[i].kapasite *=2 ;      // Kapasite bilgisini güncelle.
                } else {
                    printf("Bellek hatasi!\n");
                    return; // Bellek yoksa işlemi durdur.
                }
            }
                
            (*((kategoriDizi+i))).kategoriKitaplar[(*((kategoriDizi+i))).kitapSayisi]=yeniKitap;
            kategoriDizi[i].kitapSayisi++;
            
            return;
            
        }
        
    }
    
}
//Pointer erişimleri ile bilgiler yazdırılıyor.
void KitapBilgileriniYazdir(Kitap *kitap){
    printf("Kitabin adi: %s\n",kitap->kitapAdi);
    printf("Kitabin basim yili: %d\n",kitap->basimYili);
    printf("Kitabin fiyati: %f\n",kitap->fiyat);
    printf("Kitabin yazari: %s\n",kitap->yazar);
    printf("Kitabin kategori kodu: %d\n",kitap->kategoriKodu);
    printf("--------------------------------\n");
}
//Pointer erişimleri ile bilgiler yazdırılıyor.
void KategoriBilgileriniYazdir(Kategori *kategori){
    printf("Kategori Adi: %s\n", kategori->kategoriAdi);
    printf("Kategori Kodu: %d\n", kategori->kategoriKodu);
    printf("Mevcut Kitap Sayisi: %d\n", kategori->kitapSayisi);
    printf("Mevcut Kapasite: %d\n", kategori->kapasite);
    printf("--------------------------------\n");
}
//Kitap bilgilerini yazdır ve Kategori bilgilerini yazdır fonksiyonları kullanılarak tüm bilgiler ard arda yazılıyor. 
void TumKategorileriYazdir(Kategori *kategoriDizi, int kategoriSayisi){
    for (size_t i = 0; i < kategoriSayisi; i++)
    {

        printf("---------Kategori: %s-----------\n",kategoriDizi[i].kategoriAdi);
        KategoriBilgileriniYazdir(&kategoriDizi[i]);
        if (kategoriDizi[i].kitapSayisi==0)
        {
            printf("---Bu kategoride kitap bulunmamaktadir.---\n\n");
            break;
        }
        
        printf("   --- Kitaplar Listesi ---\n");

            for (size_t j = 0; j < (*(kategoriDizi+i)).kitapSayisi; j++)
            {
                KitapBilgileriniYazdir(&kategoriDizi[i].kategoriKitaplar[j]);
            }
        printf("--------------------------------\n");
            
    }
    
}
//Pointer erişimleriyle belli kategorideki kitapların aritmetik ortalaması hesaplanıyor.
float FiyatOrtalamasiHesapla(Kategori *kategori){
    if (kategori->kitapSayisi == 0) {
        return 0.0;
    }
    float toplam=0;
    for (size_t i = 0; i < kategori->kitapSayisi; i++)
    {
        toplam += kategori->kategoriKitaplar[i].fiyat;
    }
    return toplam/kategori->kitapSayisi;
    
}
//Ortalama hesaplama fonksiyonu ile ortalama bulunduktan sonra kategoriKitaplar dizisinde tek tek dolanarak küçük büyük olma durumu kontrol ediliyor.  
void OrtalamaUstuKitaplariListele(Kategori *kategori){
    float ortalama=FiyatOrtalamasiHesapla(kategori);
    int sayac=0;
    for (size_t i = 0; i < kategori->kitapSayisi; i++)
    {
        if (ortalama < kategori->kategoriKitaplar[i].fiyat)
        {
            KitapBilgileriniYazdir(&kategori->kategoriKitaplar[i]);
            printf("--------------------------------\n");
            sayac++;
        }
        
        
    }
    if(sayac==0){
            printf("Ortalama ustu kitap bulunmamaktadir.\n");
            printf("--------------------------------\n");
            
    }
    
}
//En büyük bulma algoritması her bir kategori için kullanılıyor.
void EnPahaliKitaplariYazdir(Kategori *kategoriDizi, int kategoriSayisi){
    for (size_t i = 0; i < kategoriSayisi; i++)
    {
        if (kategoriDizi[i].kitapSayisi == 0) {//Kategoride hiç kitap olmama durumu.

            printf("'%s' kategorisinde hic kitap yok.\n", kategoriDizi[i].kategoriAdi);
            continue;
        }
        
        Kitap* enPahaliKitap=&kategoriDizi[i].kategoriKitaplar[0];
        float fiyat=enPahaliKitap->fiyat;//Başlangıç değeri en baştaki kitap.
        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++)
        {
            if (fiyat < kategoriDizi[i].kategoriKitaplar[j].fiyat)
            {
                fiyat=kategoriDizi[i].kategoriKitaplar[j].fiyat;
                enPahaliKitap=&kategoriDizi[i].kategoriKitaplar[j];
            }
            
            
        }
        KitapBilgileriniYazdir(enPahaliKitap);
        
    }
    
}
//Değiştirilmek istenen kitap bulunup pointer erişimi ile gincelleme yapılıyor.
void EskiKitapFiyatGuncelle(Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat){
    for (size_t i = 0; i < kategoriSayisi; i++)
    {
        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++)
        {
            if (yil>kategoriDizi[i].kategoriKitaplar[j].basimYili)
            {
                kategoriDizi[i].kategoriKitaplar[j].fiyat=yeniFiyat;
            }
            
        }
        
    }
    printf("Fiyat guncellendi\n");
    return;
    
}

void DiziyiDosyayaYaz(Kategori *kategoriDizi, int kategoriSayisi){
    FILE *fp = fopen("kategoriler.txt","w");
    if (fp == NULL) {//Dosya açılabildi mi kontrolü.

        printf("kategoriler.txt dosyasi acilamadi!\n");
        return;
    }
    for (size_t i = 0; i < kategoriSayisi; i++)//Her bir kategorinin özellikleri belli formatta dosayaya yazılıyor.
    {
        fprintf(fp,"%s\t%d\n",kategoriDizi[i].kategoriAdi,kategoriDizi[i].kategoriKodu);

    }
    fclose(fp);
    printf("Kategoriler kaydedildi.\n");

    FILE *fp1 = fopen("kitaplar.txt","w");
    if (fp1 == NULL) {
        printf("kitaplar.txt dosyasi acilamadi!\n");
        return;
    }
    for (size_t i = 0; i < kategoriSayisi; i++)
    {
        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++)//Her bir kategordeki kitapların özellikleri belli formatta dosayaya yazılıyor.
        {
        Kitap *k = &kategoriDizi[i].kategoriKitaplar[j];
        fprintf(fp1,"%s\t%s\t%hu\t%f\t%d\n", k->kitapAdi,k->yazar,k->kategoriKodu,k->fiyat,k->basimYili);
        }
    
        

    }
    fclose(fp1);
    printf("Kitaplar kaydedildi.\n");

}

void DosyadanDiziyeAktar(Kategori **kategoriDiziPtr, int *kategoriSayisiPtr){
    FILE *fp = fopen("kategoriler.txt", "r");
    if (fp==NULL)//Dosya açılamadıysa 2 Kategorilik yer açılıp boş bırakılıyor ayrıca kategori sayısı sıfıra eşitleniyor.
    {
        printf("kategoriler.txt dosyasi acilamadi!\n");
        *kategoriSayisiPtr = 0;
        *kategoriDiziPtr = (Kategori*)malloc(sizeof(Kategori) * 2);
        if (*kategoriDiziPtr == NULL){exit(1);}
        return;
    }
    char tempAd[50];
    int tempKod;

    int kapasite=20;

    *kategoriDiziPtr =(Kategori*)malloc(sizeof(Kategori)*kapasite);
    if (*kategoriDiziPtr == NULL){exit(1);}
    *kategoriSayisiPtr=0;
    
    while (fscanf(fp,"%s %d",tempAd,&tempKod)!=EOF)//Dosyanın sonuna gelene kadar okuma yapılıyor.
    {
        if(*kategoriSayisiPtr>=kapasite){//Kapasite doluysa iki katına çıkarılır. 
            kapasite=kapasite*2;
            Kategori *gecicip=(Kategori*)realloc(*kategoriDiziPtr,sizeof(Kategori)*kapasite);
            if (gecicip != NULL){*kategoriDiziPtr = gecicip;}
            else{exit(1);}
        }
        (*kategoriDiziPtr)[*kategoriSayisiPtr]=KategoriOlustur(tempAd,tempKod);//Daha önce yaptığım kategori oluştur fonksiyonu ile kategori oluşturulur.
        (*kategoriSayisiPtr)++;


    }
    fclose(fp);





    FILE *fp1=fopen("kitaplar.txt","r");
    if (fp1==NULL)//Dosya açılabildi mi kontolü.
    {
        printf("kitaplar.txt acilamadi\n");
        return;
    }
    char tempKitapAd[50];
    char tempYazar[50];
    float tempFiyat;
    int tempYil;
    unsigned short tempKitapKod;

    while (fscanf(fp1,"%s %s %hu %f %d",tempKitapAd, tempYazar, &tempKitapKod, &tempFiyat, &tempYil)!=EOF)//Dosyanın sonuna gelene kadar okuma yapılıyor.
    {//Daha önce yaptığım kitap oluştur fonksiyonu ile kitap oluşturulur ve ardından kitap ekle fonksiyonu ile diziye eklenir.
        Kitap kitap = KitapOlustur(tempKitapAd,tempYazar,tempKitapKod,tempFiyat,tempYil);
        KitapEkle(*kategoriDiziPtr,kategoriSayisiPtr,kitap);
    }
    fclose(fp1);


    
    

}
//En içten dışa doğru sıra sıra kullanılan tüm bellekler serbest bırakılır.
void BellekleriSerbestBirak(Kategori *kategoriDizi, int kategoriSayisi){
    for (size_t i = 0; i < kategoriSayisi; i++)
    {

        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++)
        {
            free(kategoriDizi[i].kategoriKitaplar[j].kitapAdi);
            free(kategoriDizi[i].kategoriKitaplar[j].yazar);
        }
        free(kategoriDizi[i].kategoriKitaplar);
        free(kategoriDizi[i].kategoriAdi);
        
    }
    free(kategoriDizi);
    printf("Bellek temizlendi.\n");
}

