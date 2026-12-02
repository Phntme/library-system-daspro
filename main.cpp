#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

struct Peminjaman {
    string nama;
    string buku;
    int jumlah; 
    int tanggal;
    int bulan;
    int tahun;
    int totalPinjam;
    bool sudahKembali;
};

// ubah string jadi huruf kecil (untuk pencarian tidak peka huruf besar/kecil)
string keHurufKecil(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return tolower(c); });
    return s;
}

int main() {
    
    vector<string> username = {"Zain", "Budi"}; 
    vector<string> password = {"zain123", "budi123"};
    vector<bool> admin = {true, false};
    
    bool statusLogin = false;
    int indexUser = -1;
    int pilihanAwal;

    while (!statusLogin) {
        cout << "=== APLIKASI PERPUSTAKAAN ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Buat Akun Baru" << endl;
        cout << "Pilihan: ";
        if (!(cin >> pilihanAwal)) return 0; // hentikan jika input rusak / EOF
        cout << endl;

        if (pilihanAwal == 1) {
            string inputUsername, inputPassword;
            cout << "=== MENU LOGIN ===" << endl;
            cout << "Masukkan Username: ";
            cin >> inputUsername;
            cout << "Masukkan Password: ";
            cin >> inputPassword;

            for (int i = 0; i < username.size(); i++) {
                if (username[i] == inputUsername && password[i] == inputPassword) {
                    statusLogin = true;
                    indexUser = i;
                    break;
                }
            }
            if (!statusLogin) {
                cout << endl;
                cout << "Login gagal! Username atau password salah." << endl;
                cout << "Periksa lagi penulisannya (huruf besar/kecil berpengaruh) atau buat akun baru." << endl;
                cout << endl;
            }
        } else if (pilihanAwal == 2) {
            string akunBaru, passwordBaru;
            int tipeAkun;
            cout << "=== BUAT AKUN BARU ===" << endl;
            cout << "Masukkan Username baru: ";
            cin >> akunBaru;

            bool sudahAda = false;
            for (int i = 0; i < username.size(); i++) {
                if (username[i] == akunBaru) {
                    sudahAda = true;
                    break;
                }
            }
            
            if (sudahAda) {
                cout << "Gagal membuat akun! Username " << akunBaru << " sudah terdaftar." << endl;
            } else {
                cout << "Masukkan Password baru: ";
                cin >> passwordBaru;

                cout << "Pilih Tipe Akun:" << endl;
                cout << "1. User Biasa" << endl;
                cout << "2. Admin" << endl;
                cout << "Pilihan tipe: ";
                cin >> tipeAkun;

                username.push_back(akunBaru);
                password.push_back(passwordBaru); 
                if (tipeAkun == 2) {
                    admin.push_back(true);
                } else {
                    admin.push_back(false);
                }
                cout << "Akun berhasil dibuat! Silakan login ulang." << endl;
            }
        } else {
            cout << "Pilihan salah!" << endl;
        }
    }

    string namaPeminjam;
    int pilihanUser; // penampung pilihan user
    int tanggal[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int totalPinjam = 0;
    int totalKemb = 0;
    int tanggalPinjam;
    int bulanPinjam;
    int tahunPinjam;
    int tanggalKemb;
    int bulanKemb;
    int tahunKemb;

    // data
    vector<Peminjaman> daftarPeminjam;
    vector<string> daftarBuku = {"Kalkulus","Fisika","Dasar Pemrograman","Sistem Operasi"}; // daftar buku
    vector<int> stockBuku = {20, 32, 61, 25};
    vector<bool> statusBuku = {false,false,false,false}; // status pinjaman buku, false = buku tersedia

    // nomor menu "Keluar" berbeda untuk admin dan user biasa
    int menuKeluar = admin[indexUser] ? 6 : 5;

    do
    {
        // daftar menu
        cout << "=== Selamat datang di sistem manajemen Perpustakaan ===" << endl;
        cout << "1. Daftar Buku" << endl;
        cout << "2. Pinjam Buku" << endl;
        cout << "3. Kembalikan Buku" << endl;
        cout << "4. Cari Buku" << endl;

        if (admin[indexUser]) {
            cout << "5. Manajemen Stok Buku (Khusus Admin)" << endl;
        }
        cout << menuKeluar << ". Keluar" << endl;
        cout << "Pilihan Anda: ";
        if (!(cin >> pilihanUser)) break; // hentikan jika input rusak / EOF

        cout << endl;

        if (pilihanUser == 1) {
            // pilihan 1
            cout << "============" << endl;
            cout << "DAFTAR BUKU" << endl;
            cout << "============" << endl;
            for (int i = 0; i < daftarBuku.size(); i++)
            {
                cout << i + 1 << ". " << daftarBuku[i] << " (Stok: " << stockBuku[i] << ") ";
                if(statusBuku[i] == false) {
                    cout << "[TERSEDIA]" << endl;
                } else {
                    cout << "[TIDAK TERSEDIA]" << endl;
                }
            }

            cout << endl;

        } else if (pilihanUser == 2) {
            // pilihan 2
            int nomorMeminjam, jumlahPinjam;
            cout << "============" << endl;
            cout << "PINJAM BUKU" << endl;
            cout << "============" << endl;
            cout << endl;
            cout << "Masukkan Nama Peminjam: ";
            cin >> namaPeminjam;
            for (int i = 0; i < daftarBuku.size(); i++)
            {
                cout << i + 1 << ". " << daftarBuku[i] << " (Stok: " << stockBuku[i] << ")" << endl;
            }
            cout << "Pilih buku yang ingin dipinjam: ";
            cin >> nomorMeminjam;

            if (nomorMeminjam < 1 || nomorMeminjam > daftarBuku.size()) {
                cout << "Pilihan buku tidak valid!" << endl;
            } else if (stockBuku[nomorMeminjam - 1] <= 0 || statusBuku[nomorMeminjam - 1] == true) {
                cout << "Maaf, stok buku habis atau tidak tersedia!" << endl;
            } else {
                cout << "Masukkan jumlah buku yang dipinjam: ";
                cin >> jumlahPinjam;

                if (jumlahPinjam <= 0) {
                    cout << "Jumlah pinjam harus lebih dari 0!" << endl;
                } else if (jumlahPinjam > stockBuku[nomorMeminjam - 1]) {
                    cout << "Peminjaman gagal! Stok " << daftarBuku[nomorMeminjam - 1]
                        << " hanya tersisa " << stockBuku[nomorMeminjam - 1]
                        << ", sedangkan kamu meminta " << jumlahPinjam << "." << endl;
                } else {
                    cout << "Masukkan tanggal peminjaman: ";
                    cin >> tanggalPinjam;
                    cout << "Masukkan bulan peminjaman: ";
                    cin >> bulanPinjam;
                    cout << "Masukkan tahun peminjaman: ";
                    cin >> tahunPinjam;

                    totalPinjam = ((tahunPinjam - 1) * 365) + tanggalPinjam;
                    for (int i = 0; i < bulanPinjam - 1; i++) {
                        totalPinjam += tanggal[i];
                    }

                    daftarPeminjam.push_back({
                        namaPeminjam,
                        daftarBuku[nomorMeminjam - 1],
                        jumlahPinjam,
                        tanggalPinjam,
                        bulanPinjam,
                        tahunPinjam,
                        totalPinjam,
                        false
                    });

                    stockBuku[nomorMeminjam - 1] -= jumlahPinjam;
                    if (stockBuku[nomorMeminjam - 1] == 0) {
                        statusBuku[nomorMeminjam - 1] = true;
                    }

                    cout << "Kamu berhasil meminjam " << jumlahPinjam << " buku ["
                        << daftarBuku[nomorMeminjam - 1] << "]!" << endl;
                    cout << "Maksimal pengembalian buku 7 hari dari hari peminjaman :)" << endl;
                }
            }
            cout << endl;

        } else if (pilihanUser == 3) {
        // kembalikan buku
        string namaCari;

        cout << "=================" << endl;
        cout << "PENGEMBALIAN BUKU" << endl;
        cout << "=================" << endl;
        cout << endl;

        cout << "Masukkan nama peminjam: ";
        cin >> namaCari;
        bool ditemukan = false;

        for (int i = 0; i < daftarPeminjam.size(); i++) {
            if (daftarPeminjam[i].nama == namaCari && daftarPeminjam[i].sudahKembali == false) {
                ditemukan = true;
                cout << i + 1 << ". " << daftarPeminjam[i].buku
                    << " (" << daftarPeminjam[i].jumlah << " buah)" << endl;
            }
        }

        if (!ditemukan) {
            cout << "Data peminjam tidak ditemukan!" << endl;
        } else {
            int pilihKembali;
            cout << "Pilih nomor buku yang ingin dikembalikan: ";
            cin >> pilihKembali;
            int i = pilihKembali - 1;

            if (i < 0 || i >= daftarPeminjam.size() || daftarPeminjam[i].nama != namaCari || daftarPeminjam[i].sudahKembali) {
                cout << "Pilihan tidak valid!" << endl;
            } else {
                cout << "Buku yang dikembalikan: " << daftarPeminjam[i].buku << endl;

                cout << "Masukkan tanggal pengembalian: ";
                cin >> tanggalKemb;
                cout << "Masukkan bulan pengembalian: ";
                cin >> bulanKemb;
                cout << "Masukkan tahun pengembalian: ";
                cin >> tahunKemb;

                totalKemb = ((tahunKemb - 1) * 365) + tanggalKemb;
                for (int j = 0; j < bulanKemb - 1; j++) {
                    totalKemb += tanggal[j];
                }
                int lamaPinjam = totalKemb - daftarPeminjam[i].totalPinjam;
                int terlambat = lamaPinjam - 7;
                if (terlambat < 0) {
                    terlambat = 0;
                }
                int denda = terlambat * 2000;
                cout << "Lama peminjaman: " << lamaPinjam << " hari" << endl;

                if (terlambat > 0) {
                    cout << "Anda terlambat selama " << terlambat << " hari" << endl;
                    cout << "Denda yang harus dibayar: Rp." << denda << endl;
                } else {
                    cout << "Terimakasih sudah mengembalikan buku tepat waktu ;)" << endl;
                }

                daftarPeminjam[i].sudahKembali = true;

                for (int j = 0; j < daftarBuku.size(); j++) {
                    if (daftarBuku[j] == daftarPeminjam[i].buku) {
                        stockBuku[j] += daftarPeminjam[i].jumlah;
                        statusBuku[j] = false;
                        break;
                    }
                }
            }
        }
        cout << " " << endl;

        } else if (pilihanUser == 4) {
            // cari buku berdasarkan judul
            string kataKunci;

            cout << "============" << endl;
            cout << "CARI BUKU" << endl;
            cout << "============" << endl;
            cout << "Masukkan judul buku (boleh sebagian): ";
            getline(cin >> ws, kataKunci); // ws membuang sisa newline/spasi di awal

            string kunciKecil = keHurufKecil(kataKunci);
            int jumlahDitemukan = 0;

            cout << endl;
            for (int i = 0; i < daftarBuku.size(); i++) {
                if (keHurufKecil(daftarBuku[i]).find(kunciKecil) != string::npos) {
                    jumlahDitemukan++;
                    cout << i + 1 << ". " << daftarBuku[i] << " (Stok: " << stockBuku[i] << ")"
                         << (statusBuku[i] ? " [TIDAK TERSEDIA]" : " [TERSEDIA]") << endl;
                }
            }

            if (jumlahDitemukan == 0) {
                cout << "Buku dengan judul \"" << kataKunci << "\" tidak ditemukan!" << endl;
            } else {
                cout << "Ditemukan " << jumlahDitemukan << " buku." << endl;
            }
            cout << endl;

        } else if (pilihanUser == 5 && admin[indexUser]) {
            int pilihanAdmin, targetBuku, tambahanStok;
            cout << "=========================" << endl;
            cout << "MANAJEMEN STOK BUKU (ADMIN)" << endl;
            cout << "=========================" << endl;
            for (int i = 0; i < daftarBuku.size(); i++) {
                cout << i + 1 << ". " << daftarBuku[i] << " Stok Saat Ini: " << stockBuku[i] << endl;
            }
            cout << "Pilih nomor buku yang ingin ditambah stoknya: ";
            cin >> targetBuku;

            if (targetBuku >= 1 && targetBuku <= daftarBuku.size()) {
                cout << "Masukkan jumlah penambahan stok: ";
                cin >> tambahanStok;

                if (tambahanStok <= 0) {
                    cout << "Jumlah penambahan harus lebih dari 0!" << endl;
                } else {
                    stockBuku[targetBuku - 1] += tambahanStok;
                    statusBuku[targetBuku - 1] = false;
                    cout << "Stok buku " << daftarBuku[targetBuku - 1]
                        << " berhasil diperbarui menjadi: " << stockBuku[targetBuku - 1] << endl;
                }
            } else {
                cout << "Pilihan buku tidak valid!" << endl;
            }
            cout << endl;
        }

    } while (pilihanUser != menuKeluar);
    

    return 0;
}