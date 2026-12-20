#include "header.h"

void tampilkanMenu() {
    cout << "\n============================================================\n";
    cout << "        UNIVERSITY COURSE REGISTRATION APPLICATION         \n";
    cout << "============================================================\n";
    cout << "1. Register a New Student\n";
    cout << "2. Add New Course\n";
    cout << "3. Update Student Name\n";
    cout << "4. Update Course Name\n";
    cout << "5. Delete Student\n";
    cout << "6. Delete Student's Course\n";
    cout << "7. Show GPA from Passed Courses\n";
    cout << "8. Search Course by Code/Name\n";
    cout << "9. Search Student by NIM/Name\n";
    cout << "10. Show All Data of Students & Their Respective Courses\n";
    cout << "11. Show GPA Ranking (Largest to Smallest)\n";
    cout << "0. Exit\n";
    cout << "============================================================\n";
    cout << "Choose menu (0-11): ";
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
            cout << "\n--- Register a New Student ---\n";
            cout << "Input NIM            : ";
            cin >> nim;

            if (searchMahasiswa(L, nim) != nullptr) {
                cout << "Failed: Student with NIM " << nim << " already exists!\n";
            }else{
                cout << "Input Full Name       : ";
                cin >> nama;
                cout << "Input Active Semester : ";
                cin >> semester;

                AdrMHS p = alokasiMHS(nama, nim, semester);
                tambahMahasiswa(L, p);
                cout << "Successfully registered a new student under the name " << nama << " (" << nim << ").\n";
            }
        } else if (pilihan == 2) {
            string nim;
            cout << "\n--- Add New Course ---\n";
            cout << "Input Student's NIM  : ";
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

                cout << "Input Course Code        : ";
                cin >> kodeMK;

                if (searchMK(p, kodeMK) != nullptr) {
                    cout << "Failed: course with code " << kodeMK << " is already taken by this student.\n";

                }else{
                    cout << "Input Course Name        : ";
                    cin >> namaMK;
                    cout << "Input SKS                : ";
                    cin >> sks;
                    cout << "Input Score (0-100)      : ";
                    cin >> nilai;

                    AdrMATKUL q = alokasiMATKUL(kodeMK, namaMK);
                    setDetailMatkul(q, sks, nilai);
                    tambahMataKuliah(p, q);
                    updateIPMahasiswa(p);
                    cout << "Successfully added course " << namaMK << " for " << p->info.nama << ".\n";
                }
            }

        } else if (pilihan == 3) {
            string nim, namaBaru;
            cout << "\n--- Update Student Name ---\n";
            cout << "Input Student NIM  : ";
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
                cout << "Current Name           : " << p->info.nama << "\n";
                cout << "Input New Name         : ";
                cin >> namaBaru;
                updateNamaMahasiswa(p, namaBaru);
                cout << "Student's name updated to " << p->info.nama << ".\n";
            }
        } else if (pilihan == 4) {
            string nim, kodeMK, NewName;
            cout << "\n--- Update Course Name ---\n";
            cout << "Input Student NIM  : ";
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
                    cout << "Input Course Code        : ";
                    cin >> kodeMK;
                    ngitung++;
                    q = searchMK(p, kodeMK);
                }
                if(ngitung >= 5){
                    cout << "Finally bruh!\n";
                }

                cout << "Current Course Name        : " << q->info.namaMK << "\n";
                cout << "Input New Course Name      : ";
                cin >> NewName;
                updateNamaMatkul(q, NewName);
                cout << "Course name updated to " << q->info.namaMK << ".\n";
            }
        } else if (pilihan == 5) {
            string nim;
            cout << "\n--- Delete Student ---\n";
            cout << "Input the NIM of the student that wants to be deleted: ";
            cin >> nim;

            bool berhasil = false;
            deleteMahasiswa(L, nim, berhasil);
            if (berhasil) {
                cout << "Student with the NIM " << nim << " with all of their course has been deleted.\n";
            } else {
                cout << "Student with the NIM " << nim << " has not been found.\n";
            }

        } else if (pilihan == 6) {
            string nim, kodeMK;
            cout << "\n--- Delete Student's Course ---\n";
            cout << "Input Student NIM  : ";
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

                cout << "Input Course Code that wants to be deleted: ";
                cin >> kodeMK;

                bool berhasil = false;
                deleteMataKuliah(p, kodeMK, berhasil);
                if (berhasil) {
                    cout << "Course " << kodeMK << " has successfully been deleted from " << p->info.nama << ".\n";
                } else {
                    cout << "Course " << kodeMK << " has not been found in this student.\n";
                }
            }
        } else if (pilihan == 7) {
            string nim;
            cout << "\n--- Show GPA from Passed Courses ---\n";
            cout << "Input Student NIM  : ";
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
            cout << "\n--- Search Course by Code/Name ---\n";
            cout << "1. By Code\n";
            cout << "2. By Name\n";
            cout << "Choose Search Method (1/2): ";
            cin >> mode;

            cout << "Input Keyword Search: ";
            cin >> keyword;
            cariMatkulByKodeAtauNama(L, mode, keyword);

        } else if (pilihan == 9) {
            int mode;
            string keyword;
            cout << "\n--- Search Student by NIM/Name ---\n";
            cout << "1. By NIM\n";
            cout << "2. By Name\n";
            cout << "Choose Search Method (1/2): ";
            cin >> mode;

            cout << "Input Keyword Search: ";
            cin >> keyword;
            cariMahasiswaByNimAtauNama(L, mode, keyword);

        } else if (pilihan == 10) {
            tampilkanSemuaData(L);

        } else if (pilihan == 11){
            ShowMHSScoreInOrder(L);
        } else if (pilihan == 0) {
            cout << "Exit from Application. THANK YOUUUUUU!!!!!!\n";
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