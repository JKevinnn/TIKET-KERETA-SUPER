#include "tiketbis.h"

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <map>
#include <conio.h> 
#include <fstream>
#include <ctime>

using namespace std;

// Fungsi utama program
int main() {
    string loggedInUser; // Menyimpan username yang sedang login
    bool isAdmin = false;
    bool isUser = false;
    int menu; // Variabel untuk pilihan menu utama
    tiketbis ob; // Membuat objek dari class tiketbis

    // Loop utama program, berjalan terus sampai user memilih keluar
    while (true) {
    logulang:
        system("cls"); 

        cout << "\n=====================================================\n";
        cout << "|                   ATMI XXPRESS                    |" << endl;
        cout << "|                SECEPAT KILAT !!!!                 |" << endl;
        cout << "=====================================================" << endl;
        cout << "| 1. Login                                          |\n";
        cout << "| 2. Keluar                                         |\n";
        cout << "=====================================================" << endl;
        cout << "Pilih menu: ";
        cin >> menu;


        if (menu == 1) {
            if (ob.login(loggedInUser, isAdmin, isUser))
            {

                if (isAdmin)
                {
                    int adminMenu;
                    do {
                        cout << "\n=== Menu Admin ===\n";
                        ob.tampilkanFilm(); 
                        cout << "1. Input Tiket\n";
                        cout << "2. Edit Tiket\n";
                        cout << "3. Hapus Film\n";
                        cout << "4. Logout\n";
                        cout << "Pilih menu: ";
                        cin >> adminMenu;
                        // Pilihan menu admin
                        if (adminMenu == 1) ob.tambahTiket();
                        else if (adminMenu == 2) ob.editFilm();
                        else if (adminMenu == 3) ob.hapusFilm();
                    } while (adminMenu != 4); 
                    goto logulang;
                    // Keluar jika pilih logout
                }
                if (isUser) {
                    // Jika login sebagai user biasa
                    int userMenu;
                    do {
                        cout << "\n=== Menu User ===\n";
                        ob.tampilkanFilm(); // Menampilkan daftar film
                        cout << "1. Beli Tiket\n";
                        cout << "2. Logout\n";
                        cout << "Pilih menu: ";
                        cin >> userMenu;
                        // Pilihan menu user
                        if (userMenu == 1) ob.pilihFilm();
                    } while (userMenu != 2); // Keluar jika pilih logout
                    goto logulang;
                }
            }
        }
        else if (menu == 2)
        {
            // Keluar dari program
            cout << "Terima kasih!\n";
            break;
        }
        else
        {
            // Jika input menu tidak valid
            cout << "Menu tidak valid.\n";
        }
    }
}