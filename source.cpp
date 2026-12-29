#include "header.h"

void createListMHS(ListMahasiswa &L) {
    /*{ I.S. -
        F.S. Terdefinisi sebuah ListMahasiswa L dimana L.first dan L.last bernilai nil.}*/
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyMahasiswa(ListMahasiswa L) {
    /*{ I.S. Terdefinisi ListMahasiswa L.
        F.S. Mengembalikan nilai boolean true jika list kosong atau false jika list terisi.}*/
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyMK(AdrMHS p) {
    /*{ I.S. Terdefinisi AdrMHS p.
        F.S. Mengembalikan nilai boolean true jika alamat mahasiswa kosong atau false jika alamat mahasiswa terisi.}*/
    return p->firstMK == nullptr;
}

AdrMHS alokasiMHS(string nama, string nim, string semester) {
    /*{ I.S. Terdefinisi nama, nim, dan semester dengan tipe string.
        F.S. Mengembalikan alamat mahasiswa dengan info nama, nim, dan semesteraktif terisi, 
        idx untuk menghitung indeks prestasi bernilai 0, next, prev, dan firstMK bernilai nil.}*/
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
    /*{ I.S. Terdefinisi kodeMK dan namaMK dengan tipe string.
        F.S. Mengembalikan alamat mata kuliah dengan info kodeMK dan namaMK terisi, lulus bernilai false,
        nilai dan sks bernilai 0, dan next bernilai nil.}*/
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
    /*{ I.S. Terdefinisi sebuah alamat mata kuliah q dengan sks dan nilai dengan tipe integer.
        F.S. memberikan nilai pada alamat mata kuliah q dengan info sks dan nilai terisi, dan mengisi nilai boolean lulus
        dengan kondisi true jika nilai lebih dari 50.}*/
    if (q != nullptr) {
        q->info.sks = sks;
        q->info.nilai = nilai;
        q->info.lulus = (nilai > 50);
    }
}

//this one uses insert last (doubly linked list)
void tambahMahasiswa(ListMahasiswa &L, AdrMHS P) {
    /*{ I.S. Terdefinisi sebuah struktur data list mahasiswa L serta alamat mahasiswa P.
        F.S. Menambahkan mahasiswa pada List L di urutan terakhir.}*/
    if (isEmptyMahasiswa(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

//this one uses insert first
void tambahMataKuliah(AdrMHS &p, AdrMATKUL Q) {
    /*{ I.S. Terdefinisi alamat mahasiswa p serta alamat mata kuliah Q.
        F.S. Menambahkan mata kuliah baru pada urutan pertama mahasiswa p.}*/
    if(!isEmptyMK(p)){
        Q->next = p->firstMK;
    }
    p->firstMK = Q;
}



//searching
AdrMHS searchMahasiswa(ListMahasiswa L, string nim) {
    /*{ I.S. Terdefinisi sebuah list mahasiswa L dan nim dengan tipe data string.
        F.S. Mengembalikan alamat mahasiswa answer yang berisi nullptr jika string nim tidak ditemukan pada list mahasiswa L,
        dan mengembalikan alamat mahasiswa tersebut jika ditemukan.}*/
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
    /*{ I.S. Terdefinisi alamat mahasiswa p serta kodeMK dengan tipe data string.
        F.S. Mengembalikan alamat mata kuliah yang berisi nullptr jika string kodeMK tidak ditemukan pada mata kuliah p,
        dan mengembalikan alamat mata kuliah tersebut jika ditemukan.}*/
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



//update
void updateNamaMahasiswa(AdrMHS p, string namaBaru) {
    /*{ I.S. Terdefinisi mahasiswa p dan string nama baru.
	    F.S. Mengganti nama lama mahasiswa menjadi nama yang baru pada mahasiswa p.}*/
    if (p != nullptr) {
        p->info.nama = namaBaru;
    }
}

void updateNamaMatkul(AdrMATKUL q, string namaMKBaru) {
    /*{ I.S. Terdefinisi mata kuliah q dan string nama mata kuliah baru.
    	F.S. Mengganti nama mata kuliah lama menjadi nama mata kuliah baru pada mata kuliah q.}*/

    if (q != nullptr) {
        q->info.namaMK = namaMKBaru;
    }
}



//delete
void deleteAllMatkul(AdrMHS &p) {
    /*{ I.S. Terdefinisi mahasiswa p.
    	F.S. Menghapus semua mata kuliah yang sudah terdaftar pada mahasiswa p.}*/

    AdrMATKUL q = p->firstMK;
    while (q != nullptr) {
        AdrMATKUL temp = q;
        q = q->next;
    }
    p->firstMK = nullptr;
}

void deleteMahasiswa(ListMahasiswa &L, string nim, bool &berhasil) {
    /*{ I.S. Terdefinisi list mahasiswa L, string nim serta boolean berhasil.
    	F.S. Mencari mahasiswa dengan string nim pada list L, menghapus semua mata kuliah pada mahasiswa
        serta mahasiswa tersebut dan mengganti boolean berhasil ke true bila mahasiswa ditemukan, membiarkan 
        boolean berhasil ke false bila nim mahasiswa tidak ditemukan.}*/
    berhasil = false;
    AdrMHS p = searchMahasiswa(L, nim);
    if (p == nullptr) {
        return;
    }

        (p);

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
    /*{ I.S. Terdefinisi mahasiswa p, string kode mata kuliah dan boolean berhasil.
	    F.S. Mencari kode mata kuliah pada mahasiswa p, menghapus mata kuliah serta mengubah nilai berhasil menjadi 
        true bila mata kuliah ditemukan, membiarkan boolean berhasil pada false bila mata kuliah tidak ditemukan.}*/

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




//misc but mostly for showing
double konversiNilaiKeBobot(int nilai) {
    /*{ I.S. Terdefinisi integer nilai.
    	F.S. Mengembalikan double bobot nilai.}*/

    if (nilai > 85) return 4.0;
    if (nilai > 75) return 3.5;
    if (nilai > 65) return 3.0;
    if (nilai > 60) return 2.5;
    if (nilai > 50) return 2.0;
    if (nilai > 40) return 1.0;
    return 0.0;
}

void hitungDanTampilkanIP(AdrMHS p) {
    /*{ I.S. Terdefinisi mahasiswa p.
	    F.S. Menambah semua nilai mata kuliah yang lulus dibagi dengan jumlah mata kuliah yang lulus, 
        lalu menampilkan semua mata kuliah mahasiswa yang lulus.}*/
    if (p == nullptr) return;

    cout << "\n=== List of Courses Passed (" << p->info.nama << " - " << p->info.nim << ") ===\n";
    if (isEmptyMK(p)) {
        cout << "Student does not have any courses.\n";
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
                 << " | Score: " << q->info.nilai
                 << " | Bobot: ";
            printf("%.1f\n", bobot);
        }
        q = q->next;
    }

    if (jumlahLulus == 0 || totalSKS == 0) {
        cout << "There are no passed courses passed yet.\n";
        p->info.idx = 0.0;
        cout << "GPA: 0.00\n";
        return;
    }

    p->info.idx = totalMutu / totalSKS;

    cout << "------------------------------------------------------------\n";
    cout << "Total SKS Passed       : " << totalSKS << " SKS\n";
    printf("GPA  : %.2f\n", p->info.idx);
}





void cariMatkulByKodeAtauNama(ListMahasiswa L, int mode, string keyword) {
    /*{ I.S. Terdefinisi list mahasiswa L, integer mode dan string keyword.
	    F.S. Mencari mata kuliah pada seluruh mahasiswa sesuai dengan mode dan keyword.}*/
    if (isEmptyMahasiswa(L)) {
        cout << "Student Data still empty.\n";
        return;
    }

    bool ditemukan = false;
    AdrMHS p = L.first;

    cout << "\n=== COURSE SEARCH RESULT ===\n";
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
                cout << "- Student  : " << p->info.nama << " (NIM: " << p->info.nim << ")\n"
                     << "  Course: [" << q->info.kodeMK << "] " << q->info.namaMK
                     << " | SKS: " << q->info.sks
                     << " | Score: " << q->info.nilai
                     << " | Status: " << (q->info.lulus ? "Passed" : "Not_Passed") << "\n";
            }
            q = q->next;
        }
        p = p->next;
    }

    if (!ditemukan) {
        cout << "Course with keyword \"" << keyword << "\" not found.\n";
    }
}

void tampilkanDetailMahasiswa(AdrMHS p) {
    /*{ I.S. Terdefinisi pointer mahasiswa p bisa jadi kosong.
        F.S. Jika p tidak nullptr, tampil NIM, nama, semester aktif, IP (2 desimal), 
        serta daftar mata kuliah beserta statusnya atau "No_Courses_Yet" jika kosong.}*/
    if (p == nullptr) return;
    cout << "NIM             : " << p->info.nim << "\n";
    cout << "Name            : " << p->info.nama << "\n";
    cout << "Active Semester  : " << p->info.semesterAktif << "\n";
    printf("GPA : %.2f\n", p->info.idx);
    cout << "Course List:\n";
    if (isEmptyMK(p)) {
        cout << "  (No_Courses_Yet)\n";
    } else {
        AdrMATKUL q = p->firstMK;
        while (q != nullptr) {
        int no = 1;
            cout << "  " << no++ << ". [" << q->info.kodeMK << "] " << q->info.namaMK
                 << " | SKS: " << q->info.sks
                 << " | Score: " << q->info.nilai
                 << " | Status: " << (q->info.lulus ? "Passed" : "Not_Passed") << "\n";
            q = q->next;
        }
    }
}

void cariMahasiswaByNimAtauNama(ListMahasiswa L, int mode, string keyword) {
    /*{ I.S. Terdefinisi list mahasiswa integer mode dan string keyword.
    	F.S. Mencari mahasiswa sesuai dengan mode dan keyword.}*/

    if (isEmptyMahasiswa(L)) {
        cout << "Student data still empty.\n";
        return;
    }

    cout << "\n=== STUDENT SEARCH RESULT ===\n";
    if (mode == 1) {
        AdrMHS p = searchMahasiswa(L, keyword);
        if (p == nullptr) {
            cout << "Student with NIM \"" << keyword << "\" not found.\n";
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
            cout << "Student with keyword \"" << keyword << "\" not found.\n";
        }
    }
}

void tampilkanSemuaData(ListMahasiswa L) {
    /*{ I.S. Terdefinisi list mahasiswa L.
        F.S. Jika L kosong tampil pesan belum terdaftar. 
        Jika tidak, tampilkan detail seluruh mahasiswa dan KRS-nya secara berurutan.}*/
    if (isEmptyMahasiswa(L)) {
        cout << "\nNo students have been registered.\n";
        return;
    }

    cout << "\n================ ALL STUDENT DATA & KRS ================\n";
    AdrMHS p = L.first;
    while (p != nullptr) {
        tampilkanDetailMahasiswa(p);
        cout << "============================================================\n";
        p = p->next;
    }
}

// Menghitung dan memperbarui info.idx dari mata kuliah lulus (tanpa output)
void updateIPMahasiswa(AdrMHS p) {
    /*{ I.S. Terdefinisi pointer mahasiswa p bisa jadi nullptr.
        F.S. Jika p tidak nullptr, hitung ulang total SKS dan bobot mutu 
        dari MK lulus lalu perbarui info index (0.0 jika total SKS = 0).}*/
    if (p == nullptr) {
        return;
    }

    AdrMATKUL q = p->firstMK;
    int totalSKS = 0;
    double totalMutu = 0.0;

    while (q != nullptr) {
        if (q->info.lulus) {
            double bobot = konversiNilaiKeBobot(q->info.nilai);
            totalSKS += q->info.sks;
            totalMutu += bobot * q->info.sks;
        }
        q = q->next;
    }

    if (totalSKS == 0) {
        p->info.idx = 0.0;
    } else {
        p->info.idx = totalMutu / totalSKS;
    }
}

AdrBST alokasiNodeBST(AdrMHS mhs) {
    /*{ I.S. Terdefinisi pointer mahasiswa mhs.
        F.S. Mengembalikan node BST baru berisi mhs dengan left dan right bernilai nullptr.}*/
    AdrBST node = new NodeBST;
    node->mhs = mhs;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// Insert rekursif ke BST berdasarkan idx (IP)
// Skor sama atau lebih kecil masuk ke kiri agar tidak ada mahasiswa yang hilang
AdrBST insertBST(AdrBST root, AdrMHS mhs) {
    /*{ I.S. Terdefinisi root BST bisa jadi nullptr dan pointer mahasiswa mhs.
        F.S. Mengembalikan root BST setelah mhs disisipkan rekursif, jika idx > root ke kanan, selain itu ke kiri.}*/
    if (root == nullptr) {
        return alokasiNodeBST(mhs);
    }

    if (mhs->info.idx > root->mhs->info.idx) {
        root->right = insertBST(root->right, mhs);
    } else {
        root->left = insertBST(root->left, mhs);
    }

    return root;
}

// Reverse In-Order Traversal rekursif (Right -> Root -> Left) = terbesar ke terkecil
void printBSTDescending(AdrBST root, int &nomor) {
    /*{ I.S. Terdefinisi root BST dan counter nomor.
        F.S. Mencetak data mahasiswa secara reverse in-order  dengan IP 2 desimal dan nomor bertambah.}*/
    if (root == nullptr) {
        return;
    }

    printBSTDescending(root->right, nomor);

    cout << nomor << ". " << root->mhs->info.nama
         << " (" << root->mhs->info.nim << ")"
         << " | Semester: " << root->mhs->info.semesterAktif
         << " | GPA: ";
    printf("%.2f\n", root->mhs->info.idx);
    nomor++;

    printBSTDescending(root->left, nomor);
}

// Post-Order Traversal rekursif untuk membebaskan node BST sementara
// (tidak menghapus node elemenMHS di ListMahasiswa)
void deleteBST(AdrBST root) {
    /*{ I.S. Terdefinisi root BST.
        F.S. Menghapus seluruh node BST secara rekursif post-order tanpa menghapus node di ListMahasiswa.}*/
    if (root == nullptr) {
        return;
    }

    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
}

// Fitur 11: Menampilkan skor (IP) semua mahasiswa dari terbesar ke terkecil
void ShowMHSScoreInOrder(ListMahasiswa L) {
    /*{ I.S. Terdefinisi list mahasiswa L yang mungkin kosong.
        F.S. Jika tidak, perbarui IP tiap mahasiswa, bangun BST sementara, tampilkan ranking IP menurun, lalu hapus BST.}*/
    if (isEmptyMahasiswa(L)) {
        cout << "\nNo students have been registered.\n";
        return;
    }

    AdrBST root = nullptr;
    AdrMHS p = L.first;
    while (p != nullptr) {
        updateIPMahasiswa(p);
        root = insertBST(root, p);
        p = p->next;
    }

    cout << "\n=== Show GPA Ranking (Largest to Smallest) ===\n";
    int nomor = 1;
    printBSTDescending(root, nomor);

    deleteBST(root);
}
