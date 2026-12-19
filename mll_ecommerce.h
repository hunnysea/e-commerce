#ifndef MLL_ECOMMERCE_H
#define MLL_ECOMMERCE_H

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

struct Pesanan {
    string idPesanan;
    string idPelanggan;
    string tanggal;       // Format: YYYY-MM-DD
    string jam;           // Format: HH:MM
    string namaBarang;
    int jumlahBarang;
    long long totalHarga;
    string status;        // Menunggu, Diproses, Dikirim, Selesai, Dibatalkan
};

typedef struct ElmChild *adrChild;

struct ElmChild {
    Pesanan info;
    adrChild next;
    adrChild prev;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

struct Pelanggan {
    string idPelanggan;
    string nama;
    string email;
    string kota;
};

typedef struct ElmParent *adrParent;

struct ElmParent {
    Pelanggan info;
    ListChild pesanan;
    adrParent next;
    adrParent prev;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

// Primitif MLL (1-N: insertFirst pada Parent, insertLast pada Child)
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
adrParent alokasiParent(Pelanggan x);
adrChild alokasiChild(Pesanan x);
void dealokasiParent(adrParent &P);
void dealokasiChild(adrChild &C);

void insertFirstParent(ListParent &LP, adrParent P);
void insertLastChild(ListChild &LC, adrChild C);

adrParent findParent(ListParent LP, string idPelanggan);
adrChild findChild(ListParent LP, string idPesanan, adrParent &owner);
bool isRelasiExist(ListParent LP, string idPelanggan, string idPesanan);

void deleteChildById(ListParent &LP, string idPesanan, bool &berhasil);
void deleteParentCascade(ListParent &LP, string idPelanggan, bool &berhasil);

int countChildOfParent(adrParent P);
void printAllParentChild(ListParent LP);
void printAllChildWithParent(ListParent LP);

// ID unik & validasi data
string normalizeUpper(string teks);
string trimSpasi(string teks);
bool isIdPelangganUnique(ListParent LP, string id);
bool isIdPesananUnique(ListParent LP, string id);
string generateUniqueId(ListParent LP, string prefix, int &counter);
bool isValidEmail(string email);
bool isValidTanggal(string tanggal);
bool isValidJam(string jam);
bool isValidStatus(string status);
bool updateStatusPesanan(ListParent &LP, string idPesanan, string statusBaru);

// Fitur khusus & analitik (hasil peleburan)
void tampilBarangPelanggan(ListParent LP, string idPelanggan);
void tampilTotalBelanjaSemua(ListParent LP);
void tampilFrekuensiDanDiskon(ListParent LP);
void bandingkanRataRataDemografi(ListParent LP);
void deteksiChurnDanPesananTerakhir(ListParent LP, string tanggalAcuan);
void analisisWaktuTerbanyak(ListParent LP);
void filterPesananByStatus(ListParent LP, string statusTarget);

#endif
