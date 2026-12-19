#include <iostream>
#include <string>
#include "mll_ecommerce.h"
#include "bst_pelanggan.h"

using namespace std;

bool isSemuaAngka(string teks) {
    /* I.S. teks terdefinisi
       F.S. mengembalikan true jika seluruh karakter berupa digit 0-9 */
    if (teks.empty()) {
        return false;
    }
    int i = 0;
    bool valid = true;
    while (i < (int)teks.length() && valid == true) {
        if (teks[i] < '0' || teks[i] > '9') {
            valid = false;
        }
        i++;
    }
    return valid;
}

int bacaIntAman(string label, int minVal) {
    /* I.S. label dan minVal terdefinisi
       F.S. mengembalikan integer valid >= minVal */
    string raw = "";
    int nilai = 0;
    bool valid = false;

    while (valid == false) {
        cout << label;
        getline(cin, raw);
        raw = trimSpasi(raw);
        if (isSemuaAngka(raw) == true) {
            nilai = stoi(raw);
            if (nilai >= minVal) {
                valid = true;
            } else {
                cout << "[Error] Angka minimal " << minVal << ".\n";
            }
        } else {
            cout << "[Error] Input harus berupa angka!\n";
        }
    }
    return nilai;
}

long long bacaLongAman(string label, long long minVal) {
    /* I.S. label dan minVal terdefinisi
       F.S. mengembalikan angka besar valid >= minVal */
    string raw = "";
    long long nilai = 0;
    bool valid = false;

    while (valid == false) {
        cout << label;
        getline(cin, raw);
        raw = trimSpasi(raw);
        if (isSemuaAngka(raw) == true) {
            nilai = stoll(raw);
            if (nilai >= minVal) {
                valid = true;
            } else {
                cout << "[Error] Angka minimal " << minVal << ".\n";
            }
        } else {
            cout << "[Error] Input harus berupa angka!\n";
        }
    }
    return nilai;
}

string bacaStringTidakKosong(string label) {
    /* I.S. label terdefinisi
       F.S. mengembalikan string yang sudah di-trim dan tidak kosong */
    string teks = "";
    bool valid = false;
    while (valid == false) {
        cout << label;
        getline(cin, teks);
        teks = trimSpasi(teks);
        if (teks.empty() == false) {
            valid = true;
        } else {
            cout << "[Error] Field tidak boleh kosong.\n";
        }
    }
    return teks;
}

string pilihStatusValid() {
    /* I.S. sembarang
       F.S. mengembalikan salah satu status pesanan yang valid */
    string daftar[5] = {"Menunggu", "Diproses", "Dikirim", "Selesai", "Dibatalkan"};
    cout << "Pilih status:\n";
    cout << "  1. Menunggu   2. Diproses   3. Dikirim   4. Selesai   5. Dibatalkan\n";
    int idx = bacaIntAman("Nomor status: ", 1);
    while (idx > 5) {
        cout << "[Error] Pilihan status harus 1 sampai 5.\n";
        idx = bacaIntAman("Nomor status: ", 1);
    }
    return daftar[idx - 1];
}

void seedDummyData(ListParent &LP, adrNode &rootBST, int &seqPlg, int &seqOrd) {
    /* I.S. LP dan rootBST kosong
       F.S. terisi dummy data pelanggan & pesanan dengan ID unik */
    Pelanggan pData[4] = {
        {"PLG-0001", "Nadia Pratama", "nadia@mevvah.id", "Bandung"},
        {"PLG-0002", "Raka Wijaya",   "raka@mevvah.id",  "Jakarta"},
        {"PLG-0003", "Siti Rahma",    "siti@mevvah.id",  "Bandung"},
        {"PLG-0004", "Dimas Arya",    "dimas@mevvah.id", "Surabaya"}
    };

    int i = 0;
    while (i < 4) {
        adrParent P = alokasiParent(pData[i]);
        insertFirstParent(LP, P);
        insertBST(rootBST, pData[i].idPelanggan, P);
        i++;
    }
    seqPlg = 4;

    Pesanan oData[6] = {
        {"ORD-0001", "PLG-0001", "2026-12-01", "10:15", "Mechanical Keyboard", 1, 850000,  "Selesai"},
        {"ORD-0002", "PLG-0001", "2026-12-10", "20:30", "Wireless Mouse",      2, 500000,  "Dikirim"},
        {"ORD-0003", "PLG-0002", "2026-08-14", "14:05", "Monitor 24 Inch",     1, 2100000, "Selesai"},
        {"ORD-0004", "PLG-0003", "2026-12-15", "20:45", "USB-C Hub",           1, 320000,  "Diproses"},
        {"ORD-0005", "PLG-0003", "2026-12-18", "20:10", "Deskmat XL",          1, 150000,  "Menunggu"},
        {"ORD-0006", "PLG-0004", "2026-07-02", "09:20", "Webcam HD",           1, 600000,  "Dibatalkan"}
    };

    int j = 0;
    while (j < 6) {
        adrParent owner = findParent(LP, oData[j].idPelanggan);
        if (owner != nullptr) {
            insertLastChild(owner->pesanan, alokasiChild(oData[j]));
        }
        j++;
    }
    seqOrd = 6;
}

int main() {
    ListParent LP;
    adrNode rootBST;
    createListParent(LP);
    createBST(rootBST);

    int seqPlg = 0;
    int seqOrd = 0;
    seedDummyData(LP, rootBST, seqPlg, seqOrd);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n+====================================================+\n";
        cout << "|        MEVVAH COMMERCE - MLL-00 & BST SYSTEM       |\n";
        cout << "+====================================================+\n";
        cout << "| 1. Tampilkan Semua Pelanggan & Pesanan             |\n";
        cout << "| 2. Tambah Pelanggan (Auto/Manual ID Unik)          |\n";
        cout << "| 3. Tambah Pesanan (Auto/Manual ID Unik)            |\n";
        cout << "| 4. Edit Status Pesanan                             |\n";
        cout << "| 5. Cari Pelanggan di BST (Key ID)                  |\n";
        cout << "| 6. Analitik (Barang, Total, Diskon, Kota, Jam)     |\n";
        cout << "| 7. Filter Pesanan berdasarkan Status               |\n";
        cout << "| 8. Hapus Pesanan / Hapus Pelanggan (Cascade)       |\n";
        cout << "| 9. Info BST (InOrder, Min, Max, Tinggi, Jumlah)    |\n";
        cout << "| 0. Keluar                                          |\n";
        cout << "+====================================================+\n";
        pilihan = bacaIntAman("Pilih menu: ", 0);

        if (pilihan == 1) {
            printAllParentChild(LP);
        } else if (pilihan == 2) {
            Pelanggan p;
            int mode = bacaIntAman("Mode ID (1. Auto Unik / 2. Input Manual): ", 1);
            if (mode == 2) {
                bool validId = false;
                while (validId == false) {
                    p.idPelanggan = normalizeUpper(bacaStringTidakKosong("ID Pelanggan: "));
                    if (isIdPelangganUnique(LP, p.idPelanggan) == true && searchBST(rootBST, p.idPelanggan) == nullptr) {
                        validId = true;
                    } else {
                        cout << "[Error] ID sudah dipakai! Masukkan ID unik lain.\n";
                    }
                }
            } else {
                p.idPelanggan = generateUniqueId(LP, "PLG", seqPlg);
                cout << "ID Unik dibuat: " << p.idPelanggan << "\n";
            }

            p.nama = bacaStringTidakKosong("Nama: ");
            bool emailOk = false;
            while (emailOk == false) {
                p.email = bacaStringTidakKosong("Email: ");
                if (isValidEmail(p.email) == true) {
                    emailOk = true;
                } else {
                    cout << "[Error] Format email tidak valid (contoh: nama@email.com).\n";
                }
            }
            p.kota = bacaStringTidakKosong("Kota: ");

            adrParent nodeP = alokasiParent(p);
            insertFirstParent(LP, nodeP);
            insertBST(rootBST, p.idPelanggan, nodeP);
            cout << "[OK] Pelanggan berhasil ditambahkan.\n";
        } else if (pilihan == 3) {
            Pesanan o;
            o.idPelanggan = normalizeUpper(bacaStringTidakKosong("ID Pelanggan: "));
            adrParent owner = findParent(LP, o.idPelanggan);
            if (owner == nullptr) {
                cout << "[Error] Pelanggan tidak ditemukan.\n";
            } else {
                int mode = bacaIntAman("Mode ID (1. Auto Unik / 2. Input Manual): ", 1);
                if (mode == 2) {
                    bool validId = false;
                    while (validId == false) {
                        o.idPesanan = normalizeUpper(bacaStringTidakKosong("ID Pesanan: "));
                        if (isIdPesananUnique(LP, o.idPesanan) == true) {
                            validId = true;
                        } else {
                            cout << "[Error] ID pesanan sudah dipakai! Masukkan ID unik lain.\n";
                        }
                    }
                } else {
                    o.idPesanan = generateUniqueId(LP, "ORD", seqOrd);
                    cout << "ID Pesanan Unik dibuat: " << o.idPesanan << "\n";
                }

                bool tglOk = false;
                while (tglOk == false) {
                    o.tanggal = bacaStringTidakKosong("Tanggal (YYYY-MM-DD): ");
                    if (isValidTanggal(o.tanggal) == true) {
                        tglOk = true;
                    } else {
                        cout << "[Error] Format tanggal tidak valid.\n";
                    }
                }

                bool jamOk = false;
                while (jamOk == false) {
                    o.jam = bacaStringTidakKosong("Jam (HH:MM): ");
                    if (isValidJam(o.jam) == true) {
                        jamOk = true;
                    } else {
                        cout << "[Error] Format jam tidak valid.\n";
                    }
                }

                o.namaBarang = bacaStringTidakKosong("Nama Barang: ");
                o.jumlahBarang = bacaIntAman("Jumlah Barang: ", 1);
                o.totalHarga = bacaLongAman("Total Harga: ", 1);
                o.status = "Menunggu";

                insertLastChild(owner->pesanan, alokasiChild(o));
                cout << "[OK] Pesanan berhasil ditambahkan.\n";
            }
        } else if (pilihan == 4) {
            string idOrd = normalizeUpper(bacaStringTidakKosong("ID Pesanan: "));
            adrParent owner = nullptr;
            adrChild target = findChild(LP, idOrd, owner);
            if (target == nullptr) {
                cout << "[Error] Pesanan tidak ditemukan.\n";
            } else {
                cout << "Status saat ini: " << target->info.status << "\n";
                string statusBaru = pilihStatusValid();
                if (statusBaru == "Dibatalkan") {
                    string yakin = normalizeUpper(bacaStringTidakKosong("Ketik YA untuk konfirmasi batalkan: "));
                    if (yakin != "YA") {
                        cout << "[Info] Perubahan status dibatalkan.\n";
                    } else if (updateStatusPesanan(LP, idOrd, statusBaru) == true) {
                        cout << "[OK] Status berhasil diubah menjadi Dibatalkan.\n";
                    }
                } else if (updateStatusPesanan(LP, idOrd, statusBaru) == true) {
                    cout << "[OK] Status berhasil diperbarui.\n";
                }
            }
        } else if (pilihan == 5) {
            string key = normalizeUpper(bacaStringTidakKosong("Masukkan ID Pelanggan (mis. PLG-0001): "));
            adrNode res = searchBST(rootBST, key);
            if (res != nullptr) {
                cout << "Ditemukan: [" << res->keyId << "] " << res->refParent->info.nama
                     << " | " << res->refParent->info.email
                     << " | Kota: " << res->refParent->info.kota << "\n";
            } else {
                cout << "[Info] Tidak ditemukan di BST.\n";
            }
        } else if (pilihan == 6) {
            string idCek = normalizeUpper(bacaStringTidakKosong("Cek barang ID Pelanggan: "));
            tampilBarangPelanggan(LP, idCek);
            tampilTotalBelanjaSemua(LP);
            tampilFrekuensiDanDiskon(LP);
            bandingkanRataRataDemografi(LP);
            deteksiChurnDanPesananTerakhir(LP, "2026-12-19");
            analisisWaktuTerbanyak(LP);
        } else if (pilihan == 7) {
            string st = pilihStatusValid();
            filterPesananByStatus(LP, st);
        } else if (pilihan == 8) {
            int sub = bacaIntAman("1. Hapus Pesanan | 2. Hapus Pelanggan: ", 1);
            bool ok = false;
            if (sub == 1) {
                string idOrd = normalizeUpper(bacaStringTidakKosong("ID Pesanan: "));
                deleteChildById(LP, idOrd, ok);
            } else if (sub == 2) {
                string idPlg = normalizeUpper(bacaStringTidakKosong("ID Pelanggan: "));
                deleteParentCascade(LP, idPlg, ok);
                bool okBst = false;
                deleteBST(rootBST, idPlg, okBst);
            } else {
                cout << "[Error] Pilihan hapus tidak valid.\n";
            }
            if (sub == 1 || sub == 2) {
                if (ok == true) {
                    cout << "[OK] Terhapus.\n";
                } else {
                    cout << "[Error] Data tidak ditemukan.\n";
                }
            }
        } else if (pilihan == 9) {
            cout << "InOrder : "; inOrderBST(rootBST); cout << "\n";
            adrNode mn = findMinBST(rootBST);
            adrNode mx = findMaxBST(rootBST);
            cout << "Min     : ";
            if (mn != nullptr) { cout << mn->keyId; } else { cout << "-"; }
            cout << "\n";
            cout << "Max     : ";
            if (mx != nullptr) { cout << mx->keyId; } else { cout << "-"; }
            cout << "\n";
            cout << "Tinggi  : " << heightBST(rootBST) << "\n";
            cout << "Jumlah  : " << countNodeBST(rootBST) << "\n";
        } else if (pilihan != 0) {
            cout << "[Error] Menu tidak tersedia.\n";
        }
    }
    return 0;
}
