#include "penjualan.h"

void createListToko(listToko &L) { //membuat list toko dalam keadaan kosong
    L.first = NULL;
}

adrToko createElmToko(infoToko x) { //membuat satu node toko baru
    adrToko P = new elmToko;
    P->info = x; //memasukkan informasi toko ke dalam node
    P->firstRelasi = NULL; //sublist relasi toko masih kosong
    P->next = NULL; //node toko belum terhubung dengan toko lainnya
    return P; //mengembalikan alamat node yang baru dibuat
}

adrToko findToko(listToko L, string idT) { //mencari toko berdasarkan ID
    adrToko P = L.first;
    while (P != NULL && P->info.idToko != idT) {
        P = P->next;
    }
    return P;
}

string generateIDToko(listToko L) {
    int nomor = 0;
    adrToko P = L.first;

    while (P != NULL) {
        int n = stoi(P->info.idToko.substr(1));
        if (n > nomor) {
            nomor = n;
        }
        P = P->next;
    }

    nomor++;

    string angka = to_string(nomor);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }

    return "T" + angka;
}

bool insertLastToko(listToko &L, adrToko P) { //memasukkan toko baru ke bagian paling belakang list
    if (findToko(L, P->info.idToko) != NULL) { //program mencari apakah ID toko sudah terdaftar
        return false;
    }
    if (L.first == NULL) { //list masih kosong
        L.first = P; //karena belum ada toko, node baru langsung menjadi elemen pertama
    } else {
        //list sudah mempunyai elemen
        adrToko Q = L.first; //pointer Q dimulai dari toko pertama
        while (Q->next != NULL) { //Q bergerak sampai menemukan node terakhir
            Q = Q->next;
        }
        Q->next = P; //node terakhir dihubungkan dengan toko baru
    }
    return true; //proses penyisipan berhasil
}
//menghapus toko berdasarkan ID
void deleteToko(listToko &L, string idT) {
    //cari tokonya, kalau tidak ditemukan, tampilkan pesan dan hentikan fungsi
    adrToko p = L.first;
    //mencari toko berdasarkan id
    while (p != NULL && p->info.idToko != idT) {
        p = p->next;
    }
    if (p == NULL) {
        cout << "Toko dengan ID " << idT << " tidak ditemukan." << endl;
        return;
    }

    //menghapus semua relasi milik toko
    while (p->firstRelasi != NULL) {
        adrRelasi r = p->firstRelasi;
        p->firstRelasi = r->next;
        delete r;
    }

    //menghapus node toko
    if (p == L.first) {
        L.first = p->next;
    } else {
        adrToko prec = L.first;

        while (prec->next != p) {
            prec = prec->next;
        }

        prec->next = p->next;
    }

    delete p;

    cout << "Toko dengan ID" << idT << " berhasil dihapus." << endl;
}

void createListBarang(listBarang &B) { //membuat list barang kosong.
    B.first = NULL;
}

adrBarang createElmBarang(infoBarang x) { //membuat satu node barang baru.
    adrBarang P = new elmBarang;
    P->info = x; //memasukkan informasi barang
    P->next = NULL; //belum menunjuk barang berikutnya
    P->prev = NULL; //belum menunjuk barang sebelumnya
    return P;
}

adrBarang findBarang(listBarang B, string idB) { //mencari barang berdasarkan ID
    adrBarang P = B.first;
    while (P != NULL && P->info.idBarang != idB) {
        P = P->next;
    }
    return P;
}

string generateIDBarang(listBarang B) {
    int nomor = 0;
    adrBarang P = B.first;

    while (P != NULL) {
        int n = stoi(P->info.idBarang.substr(1));
        if (n > nomor) {
            nomor = n;
        }
        P = P->next;
    }

    nomor++;

    string angka = to_string(nomor);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }

    return "B" + angka;
}

bool insertFirstBarang(listBarang &B, adrBarang P) { //masukkan barang di posisi pertama
    if (findBarang(B, P->info.idBarang) != NULL) {
        return false;
    }
    P->prev = NULL; //barang baru akan menjadi elemen pertama, jadi tidak punya elemen sebelumnya
    P->next = B.first; //barang baru menunjuk barang pertama yang lama
    if (B.first != NULL) { //kalau list tidak kosong, barang pertama yang lama harus menunjuk balik ke barang baru
        B.first->prev = P;
    }
    B.first = P; //mengubah first agar menunjuk barang baru
    return true;
}

void deleteBarang(listToko &L, listBarang &B, string idB) { //menghapus barang berdasarkan ID
    adrBarang b = findBarang(B, idB);
    if (b == NULL) {
        cout << "Barang dengan ID " << idB << " tidak ditemukan." << endl;
        return;
    }

    adrToko t = L.first; //ex: ketika B001 dihapus, relasi B001 di toko A dan B harus ikut dihapus
    while (t != NULL) {
        deleteRelasi(t, b);
        t = t->next;
    }

    if (b->prev == NULL) {
        B.first = b->next;
    } else {
        b->prev->next = b->next;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    delete b;
    cout << "Barang " << idB << " berhasil dihapus." << endl;
}
//membuat satu node relasi baru
adrRelasi createElmRelasi(adrBarang b) {
    adrRelasi R = new elmRelasi;
    R->barang = b;
    R->next = NULL;
    return R;
}

void insertFirstRelasi(adrToko t, adrRelasi R) { //memasukkan relasi baru di awal sublist toko
    R->next = t->firstRelasi; //relasi baru menunjuk relasi pertama yang lama
    t->firstRelasi = R; //kepala sublist dipindahkan ke relasi baru
}

adrRelasi findRelasi(adrToko t, adrBarang b) { //mencari apakah suatu toko sudah mempunyai relasi dengan barang tertentu
    adrRelasi R = t->firstRelasi;
    while (R != NULL && R->barang != b) {
        R = R->next;
    }
    return R;
}

void deleteRelasi(adrToko t, adrBarang b) { //menghapus relasi yang menunjuk barang tertentu dari satu toko
    adrRelasi R = t->firstRelasi;
    adrRelasi prec = NULL;
    while (R != NULL && R->barang != b) {
        prec = R;
        R = R->next;
    }
    if (R == NULL) {
        return;
    }
    if (prec == NULL) {
        t->firstRelasi = R->next;
    } else {
        prec->next = R->next;
    }
    delete R;
}

void connect(listToko &L, listBarang &B, string idT, string idB) {
    adrToko t = findToko(L, idT);
    adrBarang b = findBarang(B, idB);

    if (t == NULL || b == NULL) {
        cout << "Data tidak ditemukan";
        if (t == NULL) cout << " (toko " << idT << ")";
        if (b == NULL) cout << " (barang " << idB << ")";
        cout << "." << endl;
    } else if (findRelasi(t, b) != NULL) {
        cout << "Relasi " << idT << " - " << idB << " sudah ada." << endl;
    } else {
        adrRelasi r = createElmRelasi(b);
        insertFirstRelasi(t, r);
        cout << "Toko " << idT << " berhasil dihubungkan dengan barang "
             << idB << "." << endl;
    }
}

string formatHarga(int harga) {
    string s = to_string(harga);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) {
            hasil = "." + hasil;
        }
    }
    return hasil;
}

int countRelasi(adrToko t) {
    int n = 0;
    adrRelasi R = t->firstRelasi;
    while (R != NULL) {
        n++;
        R = R->next;
    }
    return n;
}

void showAll(listToko L) {
    if (L.first == NULL) {
        cout << "List toko masih kosong." << endl;
        return;
    }
    adrToko t = L.first;
    while (t != NULL) {
        cout << "[" << t->info.idToko << "] " << t->info.namaToko
             << " - " << t->info.kota << endl;
        if (t->firstRelasi == NULL) {
            cout << "    belum ada barang" << endl;
        } else {
            adrRelasi R = t->firstRelasi;
            while (R != NULL) {
                cout << "    - " << R->barang->info.idBarang << " | "
                     << R->barang->info.namaBarang << " | Rp"
                     << formatHarga(R->barang->info.harga) << endl;
                R = R->next;
            }
        }
        t = t->next;
    }
}

void showBarangToko(listToko L, string idT) {
    adrToko t = findToko(L, idT);
    if (t == NULL) {
        cout << "Toko dengan ID " << idT << " tidak ditemukan." << endl;
        return;
    }
    cout << "Barang milik [" << t->info.idToko << "] " << t->info.namaToko << ":" << endl;
    if (t->firstRelasi == NULL) {
        cout << "    belum ada barang" << endl;
        return;
    }
    adrRelasi R = t->firstRelasi;
    while (R != NULL) {
        cout << "    - " << R->barang->info.idBarang << " | "
             << R->barang->info.namaBarang << " | Rp"
             << formatHarga(R->barang->info.harga) << endl;
        R = R->next;
    }
}

void showTokoBarang(listToko L, listBarang B, string idB) {
    adrBarang b = findBarang(B, idB);
    if (b == NULL) {
        cout << "Barang dengan ID " << idB << " tidak ditemukan." << endl;
        return;
    }
    cout << "Toko yang menjual [" << b->info.idBarang << "] "
         << b->info.namaBarang << ":" << endl;
    bool ada = false;
    adrToko t = L.first;
    while (t != NULL) {
        if (findRelasi(t, b) != NULL) {
            cout << "    - " << t->info.idToko << " | " << t->info.namaToko
                 << " | " << t->info.kota << endl;
            ada = true;
        }
        t = t->next;
    }
    if (!ada) {
        cout << "    Barang ini belum dijual toko mana pun." << endl;
    }
}

void tokoTerlengkapTersedikit(listToko L) {
    int maks = 0, mins = 0;
    bool ada = false;

    adrToko t = L.first;
    while (t != NULL) {
        int n = countRelasi(t);
        if (n > 0) {
            if (!ada) {
                maks = n;
                mins = n;
                ada = true;
            } else {
                if (n > maks) maks = n;
                if (n < mins) mins = n;
            }
        }
        t = t->next;
    }

    if (!ada) {
        cout << "Belum ada toko yang memiliki barang." << endl;
        return;
    }
    if (maks == mins) {
        cout << "Semua toko yang memiliki barang berjumlah sama ("
             << maks << " barang), tidak ada yang lebih lengkap atau lebih sedikit." << endl;
        return;
    }

    cout << "Toko terlengkap (" << maks << " barang):" << endl;
    t = L.first;
    while (t != NULL) {
        if (countRelasi(t) == maks) {
            cout << "    - " << t->info.idToko << " | " << t->info.namaToko << endl;
        }
        t = t->next;
    }
    cout << "Toko tersedikit (" << mins << " barang):" << endl;
    t = L.first;
    while (t != NULL) {
        if (countRelasi(t) == mins) {
            cout << "    - " << t->info.idToko << " | " << t->info.namaToko << endl;
        }
        t = t->next;
    }
}
