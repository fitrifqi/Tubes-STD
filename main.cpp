#include "header.h"

void tampilkanMenu() {
    cout << "\n============================================================\n";
    cout << "        APLIKASI REGISTRASI MATA KULIAH UNIVERSITAS         \n";
    cout << "    (Gunakan huruf kecil & underscore '_' tanpa spasi)      \n";
    cout << "============================================================\n";
    cout << "1. Register Pengguna Baru\n";
    cout << "2. Menambahkan Mata Kuliah Baru\n";
    cout << "3. Update Nama Pengguna\n";
    cout << "4. Update Nama Mata Kuliah\n";
    cout << "5. Menghapus Pengguna\n";
    cout << "6. Menghapus Mata Kuliah Pengguna\n";
    cout << "7. Menampilkan Indeks Prestasi dari Mata Kuliah yang Telah Lulus\n";
    cout << "8. Mencari Mata Kuliah Berdasarkan Kode ataupun Nama\n";
    cout << "9. Mencari Pengguna Berdasarkan NIM ataupun Nama\n";
    cout << "10. Tampilkan Semua Data Mahasiswa & Mata Kuliah\n";
    cout << "11. Tampilkan Peringkat IP Mahasiswa (Terbesar ke Terkecil)\n";
    cout << "0. Keluar\n";
    cout << "============================================================\n";
    cout << "Pilih menu (0-11): ";
}

int main() {
    ListMahasiswa L;
    createListMHS(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        cin >> pilihan;

        if (pilihan == 1) {
            string nama, nim, semester;
            cout << "\n--- Register Pengguna Baru ---\n";
            cout << "Masukkan NIM            : ";
            cin >> nim;

            if (searchMahasiswa(L, nim) != nullptr) {
                cout << "Gagal: Mahasiswa dengan NIM " << nim << " sudah terdaftar!\n";
            }else{
                cout << "Masukkan Nama Lengkap   : ";
                cin >> nama;
                cout << "Masukkan Semester Aktif : ";
                cin >> semester;

                AdrMHS p = alokasiMHS(nama, nim, semester);
                tambahMahasiswa(L, p);
                cout << "Berhasil mendaftarkan mahasiswa " << nama << " (" << nim << ").\n";
            }
        } else if (pilihan == 2) {
            string nim;
            cout << "\n--- Menambahkan Mata Kuliah Baru ---\n";
            cout << "Masukkan NIM Mahasiswa  : ";
            cin >> nim;

            AdrMHS p = searchMahasiswa(L, nim);
            int ngitung = 0;
            while(p == nullptr && nim != "lupa"){
                cout << "NIM NOT FOUND!!!! Search again bruh : ";
                cin >> nim;
                p = searchMahasiswa(L,nim);
                ngitung++;
            }
            if(nim == "lupa"){
                cout << "yah lupa, oke\n";
            }else{
                if(ngitung >= 5){
                    cout << "FINALLY bruh!\n";
                }
                string kodeMK, namaMK;
                int sks, nilai;

                cout << "Masukkan Kode MK        : ";
                cin >> kodeMK;

                if (searchMK(p, kodeMK) != nullptr) {
                    cout << "Gagal: Mata kuliah dengan kode " << kodeMK << " sudah diambil mahasiswa ini.\n";

                }else{
                    cout << "Masukkan Nama MK        : ";
                    cin >> namaMK;
                    cout << "Masukkan Jumlah SKS     : ";
                    cin >> sks;
                    cout << "Masukkan Nilai (0-100)  : ";
                    cin >> nilai;

                    AdrMATKUL q = alokasiMATKUL(kodeMK, namaMK);
                    setDetailMatkul(q, sks, nilai);
                    tambahMataKuliah(p, q);
                    updateIPMahasiswa(p);
                    cout << "Berhasil menambahkan mata kuliah " << namaMK << " untuk " << p->info.nama << ".\n";
                }
            }

        } else if (pilihan == 3) {
            string nim, namaBaru;
            cout << "\n--- Update Nama Pengguna ---\n";
            cout << "Masukkan NIM Mahasiswa  : ";
            cin >> nim;

            // if (p == nullptr) {
            //     cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
            //     continue;
            // }
            AdrMHS p = searchMahasiswa(L, nim);
            int ngitung = 0;
            while(p == nullptr && nim != "lupa"){
                cout << "NIM NOT FOUND!!!! Search again bruh : ";
                cin >> nim;
                p = searchMahasiswa(L,nim);
                ngitung++;
            }
            if(nim == "lupa"){
                cout << "yah lupa, oke\n";
            }else{
                if(ngitung >= 5){
                    cout << "FINALLY bruh!\n";
                }
                cout << "Nama saat ini           : " << p->info.nama << "\n";
                cout << "Masukkan Nama Baru      : ";
                cin >> namaBaru;
                updateNamaMahasiswa(p, namaBaru);
                cout << "Nama pengguna berhasil diperbarui menjadi " << p->info.nama << ".\n";
            }
        } else if (pilihan == 4) {
            string nim, kodeMK, NewName;
            cout << "\n--- Update Nama Mata Kuliah ---\n";
            cout << "Masukkan NIM Mahasiswa  : ";
            cin >> nim;

            AdrMHS p = searchMahasiswa(L, nim);
            int ngitung = 0;
            while(p == nullptr && nim != "lupa"){
                cout << "NIM NOT FOUND!!!! Search again bruh : ";
                cin >> nim;
                p = searchMahasiswa(L,nim);
                ngitung++;
            }
            if(nim == "lupa"){
                cout << "yah lupa, oke\n";
            }else{
                if(ngitung >= 5){
                    cout << "Finally bruh!\n";
                }
                cout << "Masukkan Kode MK        : ";
                cin >> kodeMK;
                AdrMATKUL q = searchMK(p, kodeMK);
                ngitung = 0;
                while (q == nullptr) {
                    cout << "lah gak ketemu jir! coba input lagi\n";
                    cout << "Masukkan Kode MK        : ";
                    cin >> kodeMK;
                    ngitung++;
                    q = searchMK(p, kodeMK);
                }
                if(ngitung >= 5){
                    cout << "Finally bruh!\n";
                }

                cout << "Nama MK saat ini        : " << q->info.namaMK << "\n";
                cout << "Masukkan Nama MK Baru   : ";
                cin >> NewName;
                updateNamaMatkul(q, NewName);
                cout << "Nama mata kuliah berhasil diperbarui menjadi " << q->info.namaMK << ".\n";
            }
        } else if (pilihan == 5) {
            string nim;
            cout << "\n--- Menghapus Pengguna ---\n";
            cout << "Masukkan NIM Mahasiswa yang akan dihapus: ";
            cin >> nim;

            bool berhasil = false;
            deleteMahasiswa(L, nim, berhasil);
            if (berhasil) {
                cout << "Pengguna dengan NIM " << nim << " beserta seluruh mata kuliahnya berhasil dihapus.\n";
            } else {
                cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
            }

        } else if (pilihan == 6) {
            string nim, kodeMK;
            cout << "\n--- Menghapus Mata Kuliah Pengguna ---\n";
            cout << "Masukkan NIM Mahasiswa  : ";
            cin >> nim;

            AdrMHS p = searchMahasiswa(L, nim);
            int ngitung = 0;
            while (p == nullptr && nim != "lupa") {
                cout << "NIM NOT FOUND!!!! search again bruh.\n";
                cout << "Masukkan NIM Mahasiswa  : ";
                cin >> nim;
                ngitung++;
                p = searchMahasiswa(L,nim);
            }
            if(nim == "lupa"){
                cout << "yah lupa, oke\n";
            }else{
                if(ngitung >= 5){
                    cout << "Finally bruh!\n";
                }

                cout << "Masukkan Kode MK yang akan dihapus: ";
                cin >> kodeMK;

                bool berhasil = false;
                deleteMataKuliah(p, kodeMK, berhasil);
                if (berhasil) {
                    cout << "Mata kuliah " << kodeMK << " berhasil dihapus dari " << p->info.nama << ".\n";
                } else {
                    cout << "Mata kuliah " << kodeMK << " tidak ditemukan pada mahasiswa ini.\n";
                }
            }
        } else if (pilihan == 7) {
            string nim;
            cout << "\n--- Indeks Prestasi (Mata Kuliah Lulus) ---\n";
            cout << "Masukkan NIM Mahasiswa  : ";
            cin >> nim;

            AdrMHS p = searchMahasiswa(L, nim);
            int ngitung = 0;
            while (p == nullptr && nim != "lupa") {
                cout << "NIM NOT FOUND!!!! search again bruh.\n";
                cout << "Masukkan NIM Mahasiswa  : ";
                cin >> nim;
                ngitung++;
                p = searchMahasiswa(L,nim);
            }
            if(nim == "lupa"){
                cout << "yah lupa, oke\n";
            }else{
                if(ngitung >= 5){
                    cout << "Finally bruh!\n";
                }
                hitungDanTampilkanIP(p);
            }
        } else if (pilihan == 8) {
            int mode;
            string keyword;
            cout << "\n--- Cari Mata Kuliah ---\n";
            cout << "1. Berdasarkan Kode MK\n";
            cout << "2. Berdasarkan Nama MK\n";
            cout << "Pilih metode pencarian (1/2): ";
            cin >> mode;

            cout << "Masukkan kata kunci pencarian: ";
            cin >> keyword;
            cariMatkulByKodeAtauNama(L, mode, keyword);

        } else if (pilihan == 9) {
            int mode;
            string keyword;
            cout << "\n--- Cari Pengguna ---\n";
            cout << "1. Berdasarkan NIM\n";
            cout << "2. Berdasarkan Nama\n";
            cout << "Pilih metode pencarian (1/2): ";
            cin >> mode;

            cout << "Masukkan kata kunci pencarian: ";
            cin >> keyword;
            cariMahasiswaByNimAtauNama(L, mode, keyword);

        } else if (pilihan == 10) {
            tampilkanSemuaData(L);

        } else if (pilihan == 11){
            ShowMHSScoreInOrder(L);
        } else if (pilihan == 0) {
            cout << "Keluar dari aplikasi. Terima kasih!\n";
        }
        if(pilihan != 0){
            cout << "\nType 0 to go back to menu : ";
            string s; cin >> s;
            while(s != "0"){
                cout << "That's not 0 gng, try again\n";
                cout << "Type 0 to exit : ";
                cin >> s;
            }
        }
    }

    return 0;
}