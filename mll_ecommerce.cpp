#include "mll_ecommerce.h"

void createListParent(ListParent &LP) {
    /* I.S. LP sembarang
       F.S. LP terinisialisasi kosong */
    LP.first = nullptr;
    LP.last = nullptr;
}

void createListChild(ListChild &LC) {
    /* I.S. LC sembarang
       F.S. LC terinisialisasi kosong */
    LC.first = nullptr;
    LC.last = nullptr;
}

adrParent alokasiParent(Pelanggan x) {
    /* I.S. x terdefinisi
       F.S. mengembalikan pointer ElmParent baru */
    adrParent P = new ElmParent;
    P->info = x;
    createListChild(P->pesanan);
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

adrChild alokasiChild(Pesanan x) {
    /* I.S. x terdefinisi
       F.S. mengembalikan pointer ElmChild baru */
    adrChild C = new ElmChild;
    C->info = x;
    C->next = nullptr;
    C->prev = nullptr;
    return C;
}

void dealokasiParent(adrParent &P) {
    /* I.S. P terdefinisi
       F.S. memori P didealokasi dan P menjadi nullptr */
    delete P;
    P = nullptr;
}

void dealokasiChild(adrChild &C) {
    /* I.S. C terdefinisi
       F.S. memori C didealokasi dan C menjadi nullptr */
    delete C;
    C = nullptr;
}

void insertFirstParent(ListParent &LP, adrParent P) {
    /* I.S. LP dan P terdefinisi
       F.S. P disisipkan di awal ListParent */
    if (P != nullptr) {
        if (LP.first == nullptr) {
            LP.first = P;
            LP.last = P;
        } else {
            P->next = LP.first;
            LP.first->prev = P;
            LP.first = P;
        }
    }
}

void insertLastChild(ListChild &LC, adrChild C) {
    /* I.S. LC dan C terdefinisi
       F.S. C disisipkan di akhir ListChild */
    if (C != nullptr) {
        if (LC.first == nullptr) {
            LC.first = C;
            LC.last = C;
        } else {
            C->prev = LC.last;
            LC.last->next = C;
            LC.last = C;
        }
    }
}

adrParent findParent(ListParent LP, string idPelanggan) {
    /* I.S. LP dan idPelanggan terdefinisi
       F.S. mengembalikan ElmParent jika ditemukan, atau nullptr */
    string target = normalizeUpper(trimSpasi(idPelanggan));
    adrParent P = LP.first;
    adrParent hasil = nullptr;
    bool ketemu = false;

    while (P != nullptr && ketemu == false) {
        if (normalizeUpper(P->info.idPelanggan) == target) {
            hasil = P;
            ketemu = true;
        }
        P = P->next;
    }
    return hasil;
}

adrChild findChild(ListParent LP, string idPesanan, adrParent &owner) {
    /* I.S. LP dan idPesanan terdefinisi
       F.S. mengembalikan ElmChild dan set owner ke parent pemiliknya */
    string target = normalizeUpper(trimSpasi(idPesanan));
    adrParent P = LP.first;
    adrChild hasil = nullptr;
    owner = nullptr;
    bool ketemu = false;

    while (P != nullptr && ketemu == false) {
        adrChild C = P->pesanan.first;
        while (C != nullptr && ketemu == false) {
            if (normalizeUpper(C->info.idPesanan) == target) {
                hasil = C;
                owner = P;
                ketemu = true;
            }
            C = C->next;
        }
        P = P->next;
    }
    return hasil;
}

bool isRelasiExist(ListParent LP, string idPelanggan, string idPesanan) {
    /* I.S. LP, idPelanggan, idPesanan terdefinisi
       F.S. mengembalikan true jika pesanan milik pelanggan tersebut */
    adrParent owner = nullptr;
    adrChild C = findChild(LP, idPesanan, owner);
    return (C != nullptr && owner != nullptr &&
            normalizeUpper(owner->info.idPelanggan) == normalizeUpper(trimSpasi(idPelanggan)));
}

void deleteChildById(ListParent &LP, string idPesanan, bool &berhasil) {
    /* I.S. LP dan idPesanan terdefinisi
       F.S. menghapus pesanan dengan idPesanan jika ada */
    berhasil = false;
    adrParent owner = nullptr;
    adrChild C = findChild(LP, idPesanan, owner);

    if (C != nullptr && owner != nullptr) {
        if (C == owner->pesanan.first && C == owner->pesanan.last) {
            owner->pesanan.first = nullptr;
            owner->pesanan.last = nullptr;
        } else if (C == owner->pesanan.first) {
            owner->pesanan.first = C->next;
            owner->pesanan.first->prev = nullptr;
        } else if (C == owner->pesanan.last) {
            owner->pesanan.last = C->prev;
            owner->pesanan.last->next = nullptr;
        } else {
            C->prev->next = C->next;
            C->next->prev = C->prev;
        }
        dealokasiChild(C);
        berhasil = true;
    }
}

void deleteParentCascade(ListParent &LP, string idPelanggan, bool &berhasil) {
    /* I.S. LP dan idPelanggan terdefinisi
       F.S. menghapus pelanggan beserta seluruh pesanannya */
    berhasil = false;
    adrParent P = findParent(LP, idPelanggan);

    if (P != nullptr) {
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            adrChild temp = C;
            C = C->next;
            dealokasiChild(temp);
        }
        P->pesanan.first = nullptr;
        P->pesanan.last = nullptr;

        if (P == LP.first && P == LP.last) {
            LP.first = nullptr;
            LP.last = nullptr;
        } else if (P == LP.first) {
            LP.first = P->next;
            LP.first->prev = nullptr;
        } else if (P == LP.last) {
            LP.last = P->prev;
            LP.last->next = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }
        dealokasiParent(P);
        berhasil = true;
    }
}

int countChildOfParent(adrParent P) {
    /* I.S. P terdefinisi
       F.S. mengembalikan jumlah pesanan pada pelanggan P */
    int jumlah = 0;
    if (P != nullptr) {
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            jumlah++;
            C = C->next;
        }
    }
    return jumlah;
}

string potongTeks(string teks, int batas) {
    /* I.S. teks dan batas terdefinisi
       F.S. mengembalikan teks yang dipotong jika melebihi batas */
    if ((int)teks.length() <= batas) {
        return teks;
    }
    if (batas <= 3) {
        return teks.substr(0, batas);
    }
    return teks.substr(0, batas - 3) + "...";
}

void printAllParentChild(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan seluruh pelanggan & pesanan dalam tabel rapi */
    adrParent P = LP.first;
    if (P == nullptr) {
        cout << "[Info] Data pelanggan kosong.\n";
    }
    while (P != nullptr) {
        cout << "\n+----------+----------------------+--------------------------+--------------+-------+\n";
        cout << "| " << left << setw(8) << P->info.idPelanggan
             << " | " << left << setw(20) << potongTeks(P->info.nama, 20)
             << " | " << left << setw(24) << potongTeks(P->info.email, 24)
             << " | " << left << setw(12) << potongTeks(P->info.kota, 12)
             << " | " << right << setw(5) << countChildOfParent(P) << " |\n";
        cout << "+----------+----------------------+--------------------------+--------------+-------+\n";

        adrChild C = P->pesanan.first;
        if (C == nullptr) {
            cout << "|   (Belum ada pesanan)                                                              |\n";
            cout << "+------------------------------------------------------------------------------------+\n";
        } else {
            cout << "| ID Order | Tanggal    | Jam   | Barang               | Qty | Total Harga | Status     |\n";
            cout << "+----------+------------+-------+----------------------+-----+-------------+------------+\n";
            while (C != nullptr) {
                cout << "| " << left << setw(8) << C->info.idPesanan
                     << " | " << left << setw(10) << C->info.tanggal
                     << " | " << left << setw(5) << C->info.jam
                     << " | " << left << setw(20) << potongTeks(C->info.namaBarang, 20)
                     << " | " << right << setw(3) << C->info.jumlahBarang
                     << " | " << right << setw(11) << C->info.totalHarga
                     << " | " << left << setw(10) << C->info.status << " |\n";
                C = C->next;
            }
            cout << "+----------+------------+-------+----------------------+-----+-------------+------------+\n";
        }
        P = P->next;
    }
}

void printAllChildWithParent(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan seluruh pesanan beserta pemiliknya dalam tabel */
    adrParent P = LP.first;
    bool adaData = false;
    cout << "\n+----------+----------+--------------------+----------------------+-------------+------------+\n";
    cout << "| ID Order | ID Plg   | Nama Pelanggan     | Barang               | Total Harga | Status     |\n";
    cout << "+----------+----------+--------------------+----------------------+-------------+------------+\n";
    while (P != nullptr) {
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            adaData = true;
            cout << "| " << left << setw(8) << C->info.idPesanan
                 << " | " << left << setw(8) << P->info.idPelanggan
                 << " | " << left << setw(18) << potongTeks(P->info.nama, 18)
                 << " | " << left << setw(20) << potongTeks(C->info.namaBarang, 20)
                 << " | " << right << setw(11) << C->info.totalHarga
                 << " | " << left << setw(10) << C->info.status << " |\n";
            C = C->next;
        }
        P = P->next;
    }
    cout << "+----------+----------+--------------------+----------------------+-------------+------------+\n";
    if (adaData == false) {
        cout << "[Info] Belum ada pesanan.\n";
    }
}

string normalizeUpper(string teks) {
    /* I.S. teks terdefinisi
       F.S. mengembalikan teks huruf kapital */
    string hasil = teks;
    int i = 0;
    while (i < (int)hasil.length()) {
        if (hasil[i] >= 'a' && hasil[i] <= 'z') {
            hasil[i] = (char)(hasil[i] - 'a' + 'A');
        }
        i++;
    }
    return hasil;
}

string trimSpasi(string teks) {
    /* I.S. teks terdefinisi
       F.S. mengembalikan teks tanpa spasi di awal/akhir */
    int awal = 0;
    while (awal < (int)teks.length() && (teks[awal] == ' ' || teks[awal] == '\t' || teks[awal] == '\r')) {
        awal++;
    }
    int akhir = (int)teks.length();
    while (akhir > awal && (teks[akhir - 1] == ' ' || teks[akhir - 1] == '\t' || teks[akhir - 1] == '\r')) {
        akhir--;
    }
    return teks.substr(awal, akhir - awal);
}

bool isIdPelangganUnique(ListParent LP, string id) {
    /* I.S. LP dan id terdefinisi
       F.S. mengembalikan true jika idPelanggan belum dipakai */
    string bersih = trimSpasi(id);
    if (bersih.empty()) {
        return false;
    }
    return (findParent(LP, bersih) == nullptr);
}

bool isIdPesananUnique(ListParent LP, string id) {
    /* I.S. LP dan id terdefinisi
       F.S. mengembalikan true jika idPesanan belum dipakai */
    string bersih = trimSpasi(id);
    if (bersih.empty()) {
        return false;
    }
    adrParent owner = nullptr;
    return (findChild(LP, bersih, owner) == nullptr);
}

string generateUniqueId(ListParent LP, string prefix, int &counter) {
    /* I.S. LP, prefix, counter terdefinisi
       F.S. mengembalikan ID unik dengan format PREFIX-XXXX */
    string kandidat = "";
    bool unik = false;
    while (unik == false) {
        counter++;
        string angka = to_string(counter);
        while (angka.length() < 4) {
            angka = "0" + angka;
        }
        kandidat = prefix + "-" + angka;
        if (prefix == "PLG") {
            unik = isIdPelangganUnique(LP, kandidat);
        } else {
            unik = isIdPesananUnique(LP, kandidat);
        }
    }
    return kandidat;
}

bool isValidEmail(string email) {
    /* I.S. email terdefinisi
       F.S. mengembalikan true jika email memiliki '@' dan '.' yang wajar */
    string e = trimSpasi(email);
    int atPos = (int)e.find('@');
    int dotPos = (int)e.rfind('.');
    return (atPos > 0 && dotPos > atPos + 1 && dotPos + 1 < (int)e.length());
}

bool isValidTanggal(string tanggal) {
    /* I.S. tanggal terdefinisi
       F.S. mengembalikan true jika format YYYY-MM-DD valid */
    if (tanggal.length() != 10) {
        return false;
    }
    if (tanggal[4] != '-' || tanggal[7] != '-') {
        return false;
    }
    int idx[8] = {0, 1, 2, 3, 5, 6, 8, 9};
    int k = 0;
    while (k < 8) {
        char ch = tanggal[idx[k]];
        if (ch < '0' || ch > '9') {
            return false;
        }
        k++;
    }
    int bulan = stoi(tanggal.substr(5, 2));
    int hari = stoi(tanggal.substr(8, 2));
    return (bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= 31);
}

bool isValidJam(string jam) {
    /* I.S. jam terdefinisi
       F.S. mengembalikan true jika format HH:MM valid */
    if (jam.length() != 5 || jam[2] != ':') {
        return false;
    }
    int idx[4] = {0, 1, 3, 4};
    int k = 0;
    while (k < 4) {
        char ch = jam[idx[k]];
        if (ch < '0' || ch > '9') {
            return false;
        }
        k++;
    }
    int hh = stoi(jam.substr(0, 2));
    int mm = stoi(jam.substr(3, 2));
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

bool isValidStatus(string status) {
    /* I.S. status terdefinisi
       F.S. mengembalikan true jika status termasuk daftar resmi */
    return (status == "Menunggu" || status == "Diproses" || status == "Dikirim" ||
            status == "Selesai"  || status == "Dibatalkan");
}

bool updateStatusPesanan(ListParent &LP, string idPesanan, string statusBaru) {
    /* I.S. LP, idPesanan, statusBaru terdefinisi
       F.S. mengubah status pesanan jika valid dan ditemukan */
    if (isValidStatus(statusBaru) == false) {
        return false;
    }
    adrParent owner = nullptr;
    adrChild C = findChild(LP, idPesanan, owner);
    if (C == nullptr) {
        return false;
    }
    C->info.status = statusBaru;
    return true;
}

void tampilBarangPelanggan(ListParent LP, string idPelanggan) {
    /* I.S. LP dan idPelanggan terdefinisi
       F.S. menampilkan daftar barang yang pernah dibeli pelanggan */
    adrParent P = findParent(LP, idPelanggan);
    if (P == nullptr) {
        cout << "[Info] Pelanggan tidak ditemukan.\n";
    } else {
        cout << "\nDaftar barang dibeli oleh " << P->info.nama << " (" << P->info.idPelanggan << "):\n";
        cout << "+----------------------+-----+------------+------------+\n";
        cout << "| Barang               | Qty | Tanggal    | Status     |\n";
        cout << "+----------------------+-----+------------+------------+\n";
        adrChild C = P->pesanan.first;
        if (C == nullptr) {
            cout << "| (Belum ada transaksi)                               |\n";
        }
        while (C != nullptr) {
            cout << "| " << left << setw(20) << potongTeks(C->info.namaBarang, 20)
                 << " | " << right << setw(3) << C->info.jumlahBarang
                 << " | " << left << setw(10) << C->info.tanggal
                 << " | " << left << setw(10) << C->info.status << " |\n";
            C = C->next;
        }
        cout << "+----------------------+-----+------------+------------+\n";
    }
}

void tampilTotalBelanjaSemua(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan total uang yang dihabiskan tiap pelanggan */
    adrParent P = LP.first;
    cout << "\n=== Total Uang Dihabiskan per Pelanggan (non-Dibatalkan) ===\n";
    cout << "+----------+----------------------+---------------+\n";
    cout << "| ID Plg   | Nama                 | Total Belanja |\n";
    cout << "+----------+----------------------+---------------+\n";
    while (P != nullptr) {
        long long total = 0;
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (C->info.status != "Dibatalkan") {
                total += C->info.totalHarga;
            }
            C = C->next;
        }
        cout << "| " << left << setw(8) << P->info.idPelanggan
             << " | " << left << setw(20) << potongTeks(P->info.nama, 20)
             << " | " << right << setw(13) << total << " |\n";
        P = P->next;
    }
    cout << "+----------+----------------------+---------------+\n";
}

void tampilFrekuensiDanDiskon(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan frekuensi belanja & tier diskon tiap pelanggan */
    adrParent P = LP.first;
    cout << "\n=== Frekuensi Belanja & Rekomendasi Diskon ===\n";
    cout << "+----------------------+------+-------------------+\n";
    cout << "| Nama                 | Freq | Tier Diskon       |\n";
    cout << "+----------------------+------+-------------------+\n";
    while (P != nullptr) {
        int freq = 0;
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (C->info.status != "Dibatalkan") {
                freq++;
            }
            C = C->next;
        }
        string tier = "Reguler (0%)";
        if (freq >= 4) {
            tier = "VIP (15%)";
        } else if (freq >= 2) {
            tier = "Member Aktif (5%)";
        }
        cout << "| " << left << setw(20) << potongTeks(P->info.nama, 20)
             << " | " << right << setw(4) << freq
             << " | " << left << setw(17) << tier << " |\n";
        P = P->next;
    }
    cout << "+----------------------+------+-------------------+\n";
}

void bandingkanRataRataDemografi(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan perbandingan total dan rata-rata belanja per kota */
    const int MAX_KOTA = 50;
    string kotaArr[MAX_KOTA];
    long long sumArr[MAX_KOTA];
    int countArr[MAX_KOTA];
    int jumlahKota = 0;

    adrParent P = LP.first;
    while (P != nullptr) {
        long long subtotal = 0;
        int trx = 0;
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (C->info.status != "Dibatalkan") {
                subtotal += C->info.totalHarga;
                trx++;
            }
            C = C->next;
        }

        int idx = -1;
        int i = 0;
        bool ketemu = false;
        while (i < jumlahKota && ketemu == false) {
            if (kotaArr[i] == P->info.kota) {
                idx = i;
                ketemu = true;
            }
            i++;
        }

        if (idx == -1 && jumlahKota < MAX_KOTA) {
            kotaArr[jumlahKota] = P->info.kota;
            sumArr[jumlahKota] = subtotal;
            countArr[jumlahKota] = trx;
            jumlahKota++;
        } else if (idx != -1) {
            sumArr[idx] += subtotal;
            countArr[idx] += trx;
        }
        P = P->next;
    }

    cout << "\n=== Rata-Rata Belanja per Kota ===\n";
    cout << "+--------------+---------------+-----+---------------+\n";
    cout << "| Kota         | Total Belanja | Trx | Rata-Rata     |\n";
    cout << "+--------------+---------------+-----+---------------+\n";
    int k = 0;
    while (k < jumlahKota) {
        long long rata = 0;
        if (countArr[k] > 0) {
            rata = sumArr[k] / countArr[k];
        }
        cout << "| " << left << setw(12) << potongTeks(kotaArr[k], 12)
             << " | " << right << setw(13) << sumArr[k]
             << " | " << right << setw(3) << countArr[k]
             << " | " << right << setw(13) << rata << " |\n";
        k++;
    }
    cout << "+--------------+---------------+-----+---------------+\n";
}

void deteksiChurnDanPesananTerakhir(ListParent LP, string tanggalAcuan) {
    /* I.S. LP dan tanggalAcuan terdefinisi
       F.S. menampilkan pesanan terakhir & status promo pengingat */
    cout << "\n=== Pesanan Terakhir & Promo Pengingat (Acuan: " << tanggalAcuan << ") ===\n";
    cout << "+----------+--------------------+------------+-----------------------+\n";
    cout << "| ID Plg   | Nama               | Terakhir   | Rekomendasi           |\n";
    cout << "+----------+--------------------+------------+-----------------------+\n";
    adrParent P = LP.first;
    while (P != nullptr) {
        string lastDate = "-";
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (lastDate == "-" || C->info.tanggal > lastDate) {
                lastDate = C->info.tanggal;
            }
            C = C->next;
        }
        string statusPromo = "MASIH AKTIF";
        if (lastDate == "-" || lastDate < "2026-10-01") {
            statusPromo = "KIRIM PROMO PENGINGAT";
        }
        cout << "| " << left << setw(8) << P->info.idPelanggan
             << " | " << left << setw(18) << potongTeks(P->info.nama, 18)
             << " | " << left << setw(10) << lastDate
             << " | " << left << setw(21) << statusPromo << " |\n";
        P = P->next;
    }
    cout << "+----------+--------------------+------------+-----------------------+\n";
}

void analisisWaktuTerbanyak(ListParent LP) {
    /* I.S. LP terdefinisi
       F.S. menampilkan jam ketika pelanggan paling sering memesan */
    int jamCount[24];
    int i = 0;
    while (i < 24) {
        jamCount[i] = 0;
        i++;
    }

    adrParent P = LP.first;
    while (P != nullptr) {
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (isValidJam(C->info.jam) == true) {
                int jam = stoi(C->info.jam.substr(0, 2));
                jamCount[jam]++;
            }
            C = C->next;
        }
        P = P->next;
    }

    int bestJam = 0;
    int bestVal = 0;
    int j = 0;
    while (j < 24) {
        if (jamCount[j] > bestVal) {
            bestVal = jamCount[j];
            bestJam = j;
        }
        j++;
    }
    cout << "\nWaktu paling sering memesan: " << setw(2) << setfill('0') << bestJam
         << ":00 (" << bestVal << " pesanan)" << setfill(' ') << "\n";
}

void filterPesananByStatus(ListParent LP, string statusTarget) {
    /* I.S. LP dan statusTarget terdefinisi
       F.S. menampilkan pesanan sesuai statusTarget */
    cout << "\n=== Daftar Pesanan Status: " << statusTarget << " ===\n";
    cout << "+----------+--------------------+----------------------+-------------+\n";
    cout << "| ID Order | Nama Pelanggan     | Barang               | Total Harga |\n";
    cout << "+----------+--------------------+----------------------+-------------+\n";
    adrParent P = LP.first;
    bool ada = false;
    while (P != nullptr) {
        adrChild C = P->pesanan.first;
        while (C != nullptr) {
            if (C->info.status == statusTarget) {
                ada = true;
                cout << "| " << left << setw(8) << C->info.idPesanan
                     << " | " << left << setw(18) << potongTeks(P->info.nama, 18)
                     << " | " << left << setw(20) << potongTeks(C->info.namaBarang, 20)
                     << " | " << right << setw(11) << C->info.totalHarga << " |\n";
            }
            C = C->next;
        }
        P = P->next;
    }
    cout << "+----------+--------------------+----------------------+-------------+\n";
    if (ada == false) {
        cout << "[Info] Tidak ada pesanan dengan status tersebut.\n";
    }
}
