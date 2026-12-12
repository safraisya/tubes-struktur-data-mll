#ifndef PENJUALAN_H_INCLUDED
#define PENJUALAN_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infoBarang { //tempat menyimpan informasi barang
    string idBarang;
    string namaBarang;
    int harga;
};
typedef struct elmBarang *adrBarang;
struct elmBarang {
    infoBarang info; //menyimpan data barang
    adrBarang next, prev; //menunjuk node barang berikutnya dan sebelumnya
};
struct listBarang {
    adrBarang first; //menyimpan alamat elemen pertama barang
};

typedef struct elmRelasi *adrRelasi;
struct elmRelasi { //penghubung antara toko dengan barang
    adrBarang barang; //menyimpan alamat barang
    adrRelasi next; //menunjuk relasi berikutnya
};

struct infoToko {
    string idToko;
    string namaToko;
    string kota;
};
typedef struct elmToko *adrToko;
struct elmToko {
    infoToko info;
    adrRelasi firstRelasi; //menunjuk relasi pertama milik toko tersebut
    adrToko next; //menunjuk toko berikutnya
};
struct listToko {
    adrToko first; //menyimpan alamat toko pertama
};

void createListToko(listToko &L);
adrToko createElmToko(infoToko x);
bool insertLastToko(listToko &L, adrToko P);
adrToko findToko(listToko L, string idT);
void deleteToko(listToko &L, string idT);

void createListBarang(listBarang &B);
adrBarang createElmBarang(infoBarang x);
bool insertFirstBarang(listBarang &B, adrBarang P);
adrBarang findBarang(listBarang B, string idB);
void deleteBarang(listToko &L, listBarang &B, string idB);

adrRelasi createElmRelasi(adrBarang b);
void insertFirstRelasi(adrToko t, adrRelasi R);
adrRelasi findRelasi(adrToko t, adrBarang b);
void deleteRelasi(adrToko t, adrBarang b);

void connect(listToko &L, listBarang &B, string idT, string idB);
int countRelasi(adrToko t);
string formatHarga(int harga);
void showAll(listToko L);
void showBarangToko(listToko L, string idT);
void showTokoBarang(listToko L, listBarang B, string idB);
void tokoTerlengkapTersedikit(listToko L);

string generateIDToko(listToko L);
string generateIDBarang(listBarang B);

#endif
