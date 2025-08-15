#pragma once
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

// Deklarasi class utama untuk aplikasi bioskop
class tiketbis
{
public:
	// Struktur data untuk menyimpan informasi user
	struct User {
		string username; // Nama pengguna
		string password; // Password pengguna
	};

	// Struktur data untuk menyimpan informasi film
	struct tiket {
		string terminalberangkat;      // Judul film
		string terminaltujuan;     // Nama studio
		string tanggalberangkat;
		string jamberangkat;  // Jam tayang film
		int stok;
		double harga;      // Harga tiket film
	};

	vector<User> users;   // Daftar semua user yang terdaftar
	vector<tiket> tikets;   // Daftar semua film yang tersedia

	// Status kursi untuk setiap film dan studio
	// Format: kursiStatus[film][baris][kolom], bernilai true jika kursi sudah dipilih
	vector<vector<vector<bool>>> kursiStatus;

	// Fungsi untuk registrasi user baru
	void registerUser(); //denyar
	// Fungsi untuk login user/admin
	bool login(string& loggedInUser, bool& isAdmin, bool& isUser); //denyar
	// Fungsi untuk menambah film baru
	void tambahTiket(); //dewa
	// Fungsi untuk menampilkan daftar film
	void tampilkanFilm(); //denyar
	// Fungsi untuk menampilkan status kursi pada studio
	void tampilkanKursi(const vector<vector<bool>>& kursi); //dewa
	// Fungsi untuk mengedit data film
	void editFilm(); //santi
	// Fungsi untuk menghapus film dari daftar
	void hapusFilm(); //santi
	// Fungsi untuk menampilkan nota pembelian tiket
	// Fungsi untuk mencetak nota pembelian ke file txt
	// Fungsi untuk proses pemilihan film dan pembelian tiket
	void pilihFilm(); //gawok
};