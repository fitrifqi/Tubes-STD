#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <string>

using namespace std;

typedef struct elemenMHS *AdrMHS;
typedef struct elemenMATKUL *AdrMATKUL;

struct Mahasiswa {
    string nama, nim, semesterAktif;
    double idx;
};

struct MataKuliah {
    string kodeMK, namaMK;
    bool lulus;
    int nilai, sks;
};

struct elemenMHS {
    Mahasiswa info;
    AdrMHS next, prev;
    AdrMATKUL firstMK;
};

struct elemenMATKUL {
    MataKuliah info;
    AdrMATKUL next;
};

struct ListMahasiswa {
    AdrMHS first, last;
};

void createListMHS(ListMahasiswa &L);
bool isEmptyMahasiswa(ListMahasiswa L);
bool isEmptyMK(AdrMHS p);
AdrMHS alokasiMHS(string nama, string nim, string semester);
AdrMATKUL alokasiMATKUL(string kodeMK, string namaMK);
void tambahMahasiswa(ListMahasiswa &L, AdrMHS P);
void tambahMataKuliah(AdrMHS &p, AdrMATKUL Q);
AdrMHS searchMahasiswa(ListMahasiswa L, string nim);
AdrMATKUL searchMK(AdrMHS p, string kodeMK);
void setDetailMatkul(AdrMATKUL &q, int sks, int nilai);
void updateNamaMahasiswa(AdrMHS p, string namaBaru);
void updateNamaMatkul(AdrMATKUL q, string namaMKBaru);
void deleteAllMatkul(AdrMHS &p);
void deleteMahasiswa(ListMahasiswa &L, string nim, bool &berhasil);
void deleteMataKuliah(AdrMHS &p, string kodeMK, bool &berhasil);
double konversiNilaiKeBobot(int nilai);
void hitungDanTampilkanIP(AdrMHS p);
void cariMatkulByKodeAtauNama(ListMahasiswa L, int mode, string keyword);
void cariMahasiswaByNimAtauNama(ListMahasiswa L, int mode, string keyword);
void tampilkanDetailMahasiswa(AdrMHS p);
void tampilkanSemuaData(ListMahasiswa L);
#endif