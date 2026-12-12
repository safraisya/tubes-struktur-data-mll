
#include "penjualan.h"
#include <cstdlib>
#include <climits>

string bacaBaris(string prompt) {
    string s;

    cout << prompt;

    if (!getline(cin, s)) {
        cout << endl
             << "Input berakhir. Program selesai."
             << endl;
        exit(0);
    }

    size_t a = s.find_first_not_of(" \t\r\n");

    if (a == string::npos) {
        return "";
    }

    size_t b = s.find_last_not_of(" \t\r\n");

    return s.substr(a, b - a + 1);
}

bool idValid(string s, string &pesan, char prefix) {
    if (s.empty()) {
        pesan = "ID tidak boleh kosong.";
        return false;
    }

    if (s[0] != prefix) {
        pesan = string("ID harus diawali huruf ") + prefix + ".";
        return false;
    }

    if (s.size() < 2 || s.size() > 9) {
        pesan = "ID harus terdiri dari 2 sampai 9 karakter.";
        return false;
    }

    for (size_t i = 1; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            pesan = "Setelah huruf awalan, ID hanya boleh berisi angka.";
            return false;
        }
    }

    return true;
}

string bacaID(string prompt, char prefix) {
    string id;
    string pesan;

    while (true) {
        id = bacaBaris(prompt);

        if (idValid(id, pesan, prefix)) {
            return id;
        }

        cout << pesan << endl;
    }
}

int cekHarga(string s, int &nilai) {
    if (s.empty()) {
        return 1;
    }

    for (size_t i = 0; i < s.size(); i++) {
        if (!((s[i] >= '0' && s[i] <= '9') || s[i] == '.')) {
            return 2;
        }
    }

    size_t i = 0;

    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
        i++;
    }

    if (i < 1 || i > 3 || s[0] == '0') {
        return 1;
    }

    // Harga harus menggunakan pemisah titik.
    if (i == s.size()) {
        return 1;
    }

    // Memeriksa kelompok ribuan.
    while (i < s.size()) {
        if (s[i] != '.') {
            return 1;
        }

        i++;

        if (i + 3 > s.size()) {
            return 1;
        }

        for (int k = 0; k < 3; k++) {
            if (s[i + k] < '0' || s[i + k] > '9') {
                return 1;
            }
        }

        i += 3;
    }

    // Mengubah string menjadi angka dengan pengaman overflow.
    long long total = 0;

    for (size_t j = 0; j < s.size(); j++) {
        if (s[j] != '.') {
            int digit = s[j] - '0';

            if (total > (INT_MAX - digit) / 10) {
                return 3;
            }

            total = total * 10 + digit;
        }
    }

    nilai = (int)total;

    return 0;
}

//membaca harga sampai format benar.
int bacaHarga(string prompt) {
    string s;
    int nilai = 0;

    while (true) {
        s = bacaBaris(prompt);

        int kode = cekHarga(s, nilai);

        if (kode == 0) {
            return nilai;
        }

        if (kode == 2) {
            cout << "Harga hanya boleh berisi angka dan titik pemisah ribuan."
                 << " Contoh: 2.000" << endl;
        }
        else if (kode == 3) {
            cout << "Harga terlalu besar. Maksimal 2.147.483.647."
                 << endl;
        }
        else {
            cout << "Format harga harus menggunakan titik sebagai pemisah ribuan!"
                 << " Contoh: 2.000" << endl;
        }
    }
}

void tampilMenu() {
    cout << endl;
    cout << "========== DATA PENJUALAN ==========" << endl;

    cout << "1. Tambah toko" << endl;
    cout << "2. Tambah barang" << endl;
    cout << "3. Hubungkan toko dan barang" << endl;
    cout << "4. Hapus toko" << endl;
    cout << "5. Hapus barang" << endl;
    cout << "6. Tampilkan semua toko beserta barangnya" << endl;
    cout << "7. Tampilkan barang milik toko tertentu" << endl;
    cout << "8. Tampilkan toko yang menjual barang tertentu" << endl;
    cout << "9. Tampilkan toko terlengkap dan tersedikit" << endl;
    cout << "0. Keluar" << endl;

    cout << "====================================" << endl;
}

int main() {
    listToko LT;
    listBarang LB;

    createListToko(LT);
    createListBarang(LB);

    string pilih;

    do {
        tampilMenu();

        pilih = bacaBaris("Pilihan: ");

        cout << endl;

        // 1. Tambah toko.
        if (pilih == "1") {
            infoToko x;

            x.idToko = generateIDToko(LT);
            cout << "ID toko     : " << x.idToko << endl;

            do {
                x.namaToko = bacaBaris("Nama toko   : ");

                if (x.namaToko.empty()) {
                    cout << "Nama toko tidak boleh kosong." << endl;
                }
            } while (x.namaToko.empty());

            do {
                x.kota = bacaBaris("Kota        : ");

                if (x.kota.empty()) {
                    cout << "Kota tidak boleh kosong." << endl;
                }
            } while (x.kota.empty());

            adrToko P = createElmToko(x);

            if (insertLastToko(LT, P)) {
                cout << "Toko " << x.idToko
                     << " berhasil ditambahkan." << endl;
            }
            else {
                delete P;
                cout << "ID toko sudah terdaftar." << endl;
            }
        }

        // 2. Tambah barang.
        else if (pilih == "2") {
            infoBarang x;

            x.idBarang = generateIDBarang(LB);
            cout << "ID barang   : " << x.idBarang << endl;

            do {
                x.namaBarang = bacaBaris("Nama barang : ");

                if (x.namaBarang.empty()) {
                    cout << "Nama barang tidak boleh kosong." << endl;
                }
            } while (x.namaBarang.empty());

            x.harga = bacaHarga("Harga (Rp)  : ");

            adrBarang P = createElmBarang(x);

            if (insertFirstBarang(LB, P)) {
                cout << "Barang " << x.idBarang
                     << " berhasil ditambahkan." << endl;
            }
            else {
                delete P;
                cout << "ID barang sudah terdaftar." << endl;
            }
        }

        // 3. Hubungkan toko dan barang.
        else if (pilih == "3") {
            cout << "Hubungkan berdasarkan:" << endl;
            cout << "1. Satu toko ke banyak barang" << endl;
            cout << "2. Satu barang ke banyak toko" << endl;

            string jalur = bacaBaris("Pilihan: ");

            if (jalur == "1") {
                string idT = bacaID("ID toko: ", 'T');

                if (findToko(LT, idT) == NULL) {
                    cout << "Toko " << idT << " tidak ditemukan." << endl;
                }
                else {
                    cout << endl;
                    cout << "Masukkan ID barang satu per satu." << endl;
                    cout << "Ketik 0 jika sudah selesai." << endl;

                    while (true) {
                        string idB = bacaBaris(
                            "ID barang (0 untuk selesai): "
                        );

                        if (idB == "0") {
                            break;
                        }

                        string pesan;

                        if (!idValid(idB, pesan, 'B')) {
                            cout << pesan << endl;
                            continue;
                        }

                        connect(LT, LB, idT, idB);
                    }

                    cout << "Proses menghubungkan barang selesai." << endl;
                }
            }
            else if (jalur == "2") {
                string idB = bacaID("ID barang: ", 'B');

                if (findBarang(LB, idB) == NULL) {
                    cout << "Barang " << idB << " tidak ditemukan." << endl;
                }
                else {
                    cout << endl;
                    cout << "Masukkan ID toko satu per satu." << endl;
                    cout << "Ketik 0 jika sudah selesai." << endl;

                    while (true) {
                        string idT = bacaBaris(
                            "ID toko (0 untuk selesai): "
                        );

                        if (idT == "0") {
                            break;
                        }

                        string pesan;

                        if (!idValid(idT, pesan, 'T')) {
                            cout << pesan << endl;
                            continue;
                        }

                        connect(LT, LB, idT, idB);
                    }

                    cout << "Proses menghubungkan toko selesai." << endl;
                }
            }
            else {
                cout << "Pilihan tidak dikenal." << endl;
            }
        }

        // 4. Hapus toko.
        else if (pilih == "4") {
            string idT = bacaID("ID toko yang dihapus: ", 'T');

            deleteToko(LT, idT);
        }

        // 5. Hapus barang.
        else if (pilih == "5") {
            string idB = bacaID("ID barang yang dihapus: ", 'B');

            deleteBarang(LT, LB, idB);
        }

        // 6. Tampilkan semua toko beserta barangnya.
        else if (pilih == "6") {
            showAll(LT);
        }

        // 7. Tampilkan barang milik toko tertentu.
        else if (pilih == "7") {
            string idT = bacaID("ID toko: ", 'T');

            showBarangToko(LT, idT);
        }

        // 8. Tampilkan toko yang menjual barang tertentu.
        else if (pilih == "8") {
            string idB = bacaID("ID barang: ", 'B');

            showTokoBarang(LT, LB, idB);
        }

        // 9. Tampilkan toko terlengkap dan tersedikit.
        else if (pilih == "9") {
            tokoTerlengkapTersedikit(LT);
        }

        // 0. Keluar.
        else if (pilih == "0") {
            cout << "Program selesai." << endl;
        }

        else {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilih != "0");

    return 0;
}
