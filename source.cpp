#include "header.h"

void createListMHS(ListMahasiswa &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyMahasiswa(ListMahasiswa L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyMK(AdrMHS p) {
    return p->firstMK == nullptr;
}

AdrMHS alokasiMHS(string nama, string nim, string semester) {
    AdrMHS p = new elemenMHS;
    p->info.nama = nama;
    p->info.nim = nim;
    p->info.semesterAktif = semester;
    p->info.idx = 0.0;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstMK = nullptr;
    return p;
}

AdrMATKUL alokasiMATKUL(string kodeMK, string namaMK) {
    AdrMATKUL q = new elemenMATKUL;
    q->info.kodeMK = kodeMK;
    q->info.namaMK = namaMK;
    q->info.lulus = false;
    q->info.nilai = 0;
    q->info.sks = 0;
    q->next = nullptr;
    return q;
}

void setDetailMatkul(AdrMATKUL &q, int sks, int nilai) {
    if (q != nullptr) {
        q->info.sks = sks;
        q->info.nilai = nilai;
        q->info.lulus = (nilai > 50);
    }
}

void tambahMahasiswa(ListMahasiswa &L, AdrMHS P) {
    if (isEmptyMahasiswa(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void tambahMataKuliah(AdrMHS &p, AdrMATKUL Q) {
    if(!isEmptyMK(p)){
        Q->next = p->firstMK;
    }
    p->firstMK = Q;
    // if (isEmptyMK(p)) {
    //     p->firstMK = Q;
    // } else {
    //     AdrMATKUL temp = p->firstMK;
    //     while (temp->next != nullptr) {
    //         temp = temp->next;
    //     }
    //     temp->next = Q;
    // }
}

AdrMHS searchMahasiswa(ListMahasiswa L, string nim) {
    AdrMHS p = L.first;
    AdrMHS answer = nullptr;
    while (p != nullptr && answer == nullptr) {
        if (p->info.nim == nim) {
            answer = p;
        }
        p = p->next;
    }
    return answer;
}

AdrMATKUL searchMK(AdrMHS p, string kodeMK) {
    AdrMATKUL q = p->firstMK;
    AdrMATKUL rafiifalfatihnusantara = nullptr;
    while (q != nullptr && rafiifalfatihnusantara == nullptr) {
        if (q->info.kodeMK == kodeMK) {
            rafiifalfatihnusantara = q;
        }
        q = q->next;
    }
    return rafiifalfatihnusantara;
}

void updateNamaMahasiswa(AdrMHS p, string namaBaru) {
    if (p != nullptr) {
        p->info.nama = namaBaru;
    }
}

void updateNamaMatkul(AdrMATKUL q, string namaMKBaru) {
    if (q != nullptr) {
        q->info.namaMK = namaMKBaru;
    }
}

void deleteAllMatkul(AdrMHS &p) {
    AdrMATKUL q = p->firstMK;
    while (q != nullptr) {
        AdrMATKUL temp = q;
        q = q->next;
    }
    p->firstMK = nullptr;
}

void deleteMahasiswa(ListMahasiswa &L, string nim, bool &berhasil) {
    berhasil = false;
    AdrMHS p = searchMahasiswa(L, nim);
    if (p == nullptr) {
        return;
    }

    deleteAllMatkul(p);

    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
        p->next = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
        p->prev = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
        p->next = nullptr;
        p->prev = nullptr;
    }
    berhasil = true;
}

void deleteMataKuliah(AdrMHS &p, string kodeMK, bool &berhasil) {
    berhasil = false;
    if (p == nullptr || isEmptyMK(p)) {
        return;
    }

    AdrMATKUL curr = p->firstMK;
    AdrMATKUL prev = nullptr;

    while (curr != nullptr && curr->info.kodeMK != kodeMK) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return;
    }

    if (prev == nullptr) {
        p->firstMK = curr->next;
    } else {
        prev->next = curr->next;
    }

    curr->next = nullptr;
    berhasil = true;
}

double konversiNilaiKeBobot(int nilai) {
    if (nilai > 85) return 4.0;
    if (nilai > 75) return 3.5;
    if (nilai > 65) return 3.0;
    if (nilai > 60) return 2.5;
    if (nilai > 50) return 2.0;
    if (nilai > 40) return 1.0;
    return 0.0;
}

void hitungDanTampilkanIP(AdrMHS p) {
    if (p == nullptr) return;

    cout << "\n=== DAFTAR MATA KULIAH LULUS (" << p->info.nama << " - " << p->info.nim << ") ===\n";
    if (isEmptyMK(p)) {
        cout << "Mahasiswa belum mengambil mata kuliah apapun.\n";
        p->info.idx = 0.0;
        return;
    }

    AdrMATKUL q = p->firstMK;
    int totalSKS = 0;
    double totalMutu = 0.0;
    int jumlahLulus = 0;

    while (q != nullptr) {
        if (q->info.lulus) {
            jumlahLulus++;
            double bobot = konversiNilaiKeBobot(q->info.nilai);
            totalSKS += q->info.sks;
            totalMutu += bobot * q->info.sks;

            cout << jumlahLulus << ". [" << q->info.kodeMK << "] " << q->info.namaMK
                 << " | SKS: " << q->info.sks
                 << " | Nilai: " << q->info.nilai
                 << " | Bobot: ";
            printf("%.1f\n", bobot);
        }
        q = q->next;
    }

    if (jumlahLulus == 0 || totalSKS == 0) {
        cout << "Belum ada mata kuliah dengan status LULUS.\n";
        p->info.idx = 0.0;
        cout << "Indeks Prestasi (IP): 0.00\n";
        return;
    }

    p->info.idx = totalMutu / totalSKS;

    cout << "------------------------------------------------------------\n";
    cout << "Total SKS Lulus       : " << totalSKS << " SKS\n";
    printf("Indeks Prestasi (IP)  : %.2f\n", p->info.idx);
}





void cariMatkulByKodeAtauNama(ListMahasiswa L, int mode, string keyword) {
    if (isEmptyMahasiswa(L)) {
        cout << "Data mahasiswa masih kosong.\n";
        return;
    }

    bool ditemukan = false;
    AdrMHS p = L.first;

    cout << "\n=== HASIL PENCARIAN MATA KULIAH ===\n";
    while (p != nullptr) {
        AdrMATKUL q = p->firstMK;
        while (q != nullptr) {
            bool cocok = false;
            if (mode == 1) {
                cocok = (q->info.kodeMK == keyword);
            } else if (mode == 2) {
                cocok = (q->info.namaMK.find(keyword) != string::npos);
            }

            if (cocok) {
                ditemukan = true;
                cout << "- Mahasiswa  : " << p->info.nama << " (NIM: " << p->info.nim << ")\n"
                     << "  Mata Kuliah: [" << q->info.kodeMK << "] " << q->info.namaMK
                     << " | SKS: " << q->info.sks
                     << " | Nilai: " << q->info.nilai
                     << " | Status: " << (q->info.lulus ? "lulus" : "tidak_lulus") << "\n";
            }
            q = q->next;
        }
        p = p->next;
    }

    if (!ditemukan) {
        cout << "Mata kuliah dengan kata kunci \"" << keyword << "\" tidak ditemukan.\n";
    }
}

void tampilkanDetailMahasiswa(AdrMHS p) {
    if (p == nullptr) return;
    cout << "NIM             : " << p->info.nim << "\n";
    cout << "Nama            : " << p->info.nama << "\n";
    cout << "Semester Aktif  : " << p->info.semesterAktif << "\n";
    printf("Indeks Prestasi : %.2f\n", p->info.idx);
    cout << "Daftar Mata Kuliah:\n";
    if (isEmptyMK(p)) {
        cout << "  (belum_ada_mata_kuliah)\n";
    } else {
        AdrMATKUL q = p->firstMK;
        int no = 1;
        while (q != nullptr) {
            cout << "  " << no++ << ". [" << q->info.kodeMK << "] " << q->info.namaMK
                 << " | SKS: " << q->info.sks
                 << " | Nilai: " << q->info.nilai
                 << " | Status: " << (q->info.lulus ? "lulus" : "tidak_lulus") << "\n";
            q = q->next;
        }
    }
}

void cariMahasiswaByNimAtauNama(ListMahasiswa L, int mode, string keyword) {
    if (isEmptyMahasiswa(L)) {
        cout << "Data mahasiswa masih kosong.\n";
        return;
    }

    cout << "\n=== HASIL PENCARIAN PENGGUNA ===\n";
    if (mode == 1) {
        AdrMHS p = searchMahasiswa(L, keyword);
        if (p == nullptr) {
            cout << "Mahasiswa dengan NIM \"" << keyword << "\" tidak ditemukan.\n";
        } else {
            tampilkanDetailMahasiswa(p);
        }
    } else if (mode == 2) {
        bool ditemukan = false;
        AdrMHS p = L.first;
        while (p != nullptr) {
            if (p->info.nama.find(keyword) != string::npos) {
                ditemukan = true;
                cout << "------------------------------------------------------------\n";
                tampilkanDetailMahasiswa(p);
            }
            p = p->next;
        }
        if (!ditemukan) {
            cout << "Mahasiswa dengan nama \"" << keyword << "\" tidak ditemukan.\n";
        }
    }
}

void tampilkanSemuaData(ListMahasiswa L) {
    if (isEmptyMahasiswa(L)) {
        cout << "\nBelum ada pengguna yang terdaftar.\n";
        return;
    }

    cout << "\n================ SEMUA DATA MAHASISWA & KRS ================\n";
    AdrMHS p = L.first;
    while (p != nullptr) {
        tampilkanDetailMahasiswa(p);
        cout << "============================================================\n";
        p = p->next;
    }
}