#include "tiketbis.h"

// Fungsi untuk registrasi user baru

// Fungsi untuk login user/admin
bool tiketbis::login(string& loggedInUser, bool& isAdmin, bool& isUser)
{
    system("cls");
    string username, password;
    cout << "\n----------------------------------------------------------\n";
    cout << "                           LOGIN\n";
    cout << "\n----------------------------------------------------------\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";

    // Input password dengan karakter tersembunyi
    char ch;
    password = "";
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else if (ch >= 32 && ch <= 126) {
            password += ch;
            cout << '*';
        }
    }
    cout << endl;

    // Login sebagai admin jika username dan password sesuai
    if (username == "ADMIN" && password == "123456") {
        isAdmin = true;
        loggedInUser = username;
        return true;
    }

    // Login sebagai user biasa
    if (username == "USER" && password == "678910") {
        isUser = true;
        loggedInUser = username;
        return true;
    }

    // Jika login gagal
    cout << "Login gagal. Username atau password salah.\n";
    system("pause");
    return false;
}

// Fungsi untuk menambah film baru ke daftar
void tiketbis::tambahTiket()
{
    string terminalberangkat, terminaltujuan, jamberangkat, tanggalberangkat;
    double harga;
    int stok;
    cout << "\nTerminal Keberangkatan: ";
    cin.ignore();
    getline(cin, terminalberangkat);
    cout << "Terminal Tujuan: ";
    getline(cin, terminaltujuan);
    cout << "Tanggal Keberangkatan (cth: 10-12-2025): ";
    getline(cin, tanggalberangkat); 
    cout << "Jam Keberangkatan : ";
    getline(cin, jamberangkat);
    cout << "Stok : ";
    cin >> stok;
    cout << "Harga tiket: ";
    cin >> harga;
    // Menyimpan data film dan status kursi
    tikets.push_back({ terminalberangkat, terminaltujuan,tanggalberangkat, jamberangkat,stok, harga });
    cout << "Tiket berhasil ditambahkan!\n";
}

// Fungsi untuk menampilkan daftar film yang tersedia
void tiketbis::tampilkanFilm()
{
    system("cls");
    cout << "\n======================================================================\n";
    cout << "                            Daftar Film Tayang\n";
    cout << "\n======================================================================\n";
    if (tikets.empty()) {
        cout << "Belum ada film.\n";
        return;
    }
    // Menampilkan tabel film
    cout << left << setw(5) << "No" 
        << setw(20) << "Terminal Berangkat" 
        << setw(20) << "Terminal Tujuan" 
        << setw(20) << "Tanggal "
        << setw(10) << "Jam "
        << setw(10) << "Stok"
        << setw(10) << "Harga"
        << endl;
    cout << string(70, '-') << endl;
    for (size_t i = 0; i < tikets.size(); ++i) {
        cout << left << setw(5) << i + 1
            << setw(20) << tikets[i].terminalberangkat
            << setw(20) << tikets[i].terminaltujuan
            << setw(20) << tikets[i].tanggalberangkat
            << setw(10) << tikets[i].jamberangkat
            << setw(10) << tikets[i].stok
            << setw(10) << fixed << setprecision(0) << tikets[i].harga << endl;
    }
    cout << string(70, '-') << endl;
}

// Fungsi untuk mengedit data film
void tiketbis::editFilm()
{
    tampilkanFilm();
    if (tikets.empty()) return;
    int idx;
    cout << "Masukkan nomor tiket yang ingin diedit: ";
    cin >> idx;
    if (idx < 1 || idx >(int)tikets.size()) {
        cout << "Nomor Tiket tidak valid.\n";
        return;
    }
    cin.ignore();
    cout << "Terminal Keberangkatan baru: ";
    getline(cin, tikets[idx - 1].terminalberangkat);
    cout << "Terminal Tujuan baru: ";
    getline(cin, tikets[idx - 1].terminaltujuan);
    cout << "Tanggal Keberangkatan baru: ";
    getline(cin, tikets[idx - 1].tanggalberangkat);
    cout << "Jam Keberangkatan baru: ";
    getline(cin, tikets[idx - 1].jamberangkat);
    cout << "Stok baru: ";
    cin >> tikets[idx - 1].stok; 
    cout << "Harga tiket baru: ";
    cin >> tikets[idx - 1].harga;

    cout << "Film berhasil diedit!\n";
}

// Fungsi untuk menghapus film dari daftar
void tiketbis::hapusFilm()
{
    tampilkanFilm();
    if (tikets.empty()) return;
    int idx;
    cout << "Masukkan nomor tiket yang ingin dihapus: ";
    cin >> idx;
    if (idx < 1 || idx >(int)tikets.size()) {
        cout << "Nomor tiket tidak valid.\n";
        return;
    }
    tikets.erase(tikets.begin() + (idx - 1));
    cout << "Tiket berhasil dihapus!\n";
}

// Fungsi untuk menampilkan nota pembelian tiket
/*void tiketbis::tampilkanNota(const tiket& film)
{
    system("cls");
    cout << "\n==================== NOTA PEMBELIAN ====================\n";
    cout << "                        ATMI XXI" << endl;
    cout << "==================== NOTA PEMBELIAN ====================\n";
    cout << "Tiket Yang Dipesan     : \n";
    cout << "Terminal Keberangkatan : " << film.terminalberangkat << endl;
    cout << "Terminal Tujuan        : " << film.terminaltujuan << endl;
    cout << "Tanggal Keberangkatan  : " << film.tanggalberangkat << endl;
    cout << "Jam Keberangkatan      : " << film.jamberangkat << endl;
    cout << "Jumlah Tiket           : " << film.stok << endl;
    cout << "Harga Tiket            : " << fixed << setprecision(0) << film.harga << endl;
    cout << endl;
    cout << "--------------------------------------------------------\n";
    cout << "Total Bayar  : " << fixed << setprecision(0) << film.harga * film.stok << endl;
    cout << "========================================================\n";
    cout << "1. Bayar\n2. Cancel\nPilih opsi: ";
}*/

// Fungsi untuk mencetak nota pembelian ke file txt
/*void tiketbis::printNotaTxt(const tiket& film)
{
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    char filename[64];
    strftime(filename, sizeof(filename), "nota_%Y%m%d_%H%M%S.txt", &ltm);
    ofstream nota(filename);
    nota << "==================== NOTA PEMBELIAN ====================\n";
    char waktuStr[32];
    strftime(waktuStr, sizeof(waktuStr), "%Y-%m-%d %H:%M:%S", &ltm);
    nota << "Tiket Yang Dipesan     : \n"; 
    nota << "Terminal Keberangkatan : " << film.terminalberangkat << endl; 
    nota << "Terminal Tujuan        : " << film.terminaltujuan << endl; 
    nota << "Tanggal Keberangkatan  : " << film.tanggalberangkat << endl; 
    nota << "Jam Keberangkatan      : " << film.jamberangkat << endl; 
    nota << "Jumlah Tiket           : " << film.stok << endl; 
    nota << "Harga Tiket            : " << fixed << setprecision(0) << film.harga << endl; 
    nota << "--------------------------------------------------------\n";
    nota << "Total Bayar  : " << fixed << setprecision(0) << film.harga * film.stok << endl;
    nota << "========================================================\n";
    nota.close();
    cout << "Nota berhasil dicetak ke file: " << filename << endl;
}*/

// Fungsi untuk proses pemilihan film dan pembelian tiket
void tiketbis::pilihFilm()
{
    tampilkanFilm();
    if (tikets.empty()) return;
    int pilihan;
    cout << "Pilih nomor tiket: ";
    cin >> pilihan;
    if (pilihan < 1 || pilihan >(int)tikets.size()) {
        cout << "Pilihan tidak valid.\n";
        return;
    }
    int idxFilm = pilihan - 1;
    cout << "Tiket Yang Dipesan : \n";
    cout << "Terminal Keberangkatan : " << tikets[idxFilm].terminalberangkat << endl;
    cout << "Terminal Tujuan : " << tikets[idxFilm].terminaltujuan << endl;
    cout << "Tanggal Keberangkatan : " << tikets[idxFilm].tanggalberangkat << endl;
    cout << "Jam Keberangkatan : " << tikets[idxFilm].jamberangkat << endl;
    cout << "Jumlah Tiket : " << tikets[idxFilm].stok << endl;
    cout << "Harga Tiket: " << tikets[idxFilm].harga << endl;
    cout << "Tiket berhasil dipesan!\n";
    int opsi;

    do {
    ulang:
        system("cls");
        //tampilkanNota(tikets[idxFilm]); 
        cin >> opsi;
        if (opsi == 1) {
            double bayar;
            cout << "Masukkan Nominal pembayaran: ";
            cin >> bayar;
            if (bayar < tikets[idxFilm].harga * tikets[idxFilm].stok || bayar > tikets[idxFilm].harga * tikets[idxFilm].stok) {
                cout << "Pembayaran tidak valid.\n";
                system("pause");
                goto ulang;
            }
            else {
                cout << "Pembayaran berhasil.\n";
               // printNotaTxt(tikets[idxFilm]);
                system("pause");
            }
        }
        else if (opsi == 2) {
            cout << "Transaksi dibatalkan.\n";
            system("pause");
        }
        else {
            cout << "Opsi tidak valid.\n";
        }
    } while (opsi != 1 && opsi != 2);
}