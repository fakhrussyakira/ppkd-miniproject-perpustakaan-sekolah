#include <iostream>
#include <string>
#include <cctype>
using namespace std;

struct Buku {
    string noID;
    string judul;
    string pengarang;
    string penerbit;
    int tersedia;
};

const int max_pinjam = 2;
string noSiswa = "007";
string pinjaman[max_pinjam] = {"02", "04"};
int jumlahPinjam = 2;

Buku buku[4] = {
    {"01", "Jujutsu Kaisen", "Gege Akutami", "Shueisha", 1},
    {"02", "Laut Bercerita", "Leila S. Chudori", "Gramedia", 0},
    {"03", "Attack On Titan", "Hajime Isayama", "Kodansha", 0},
    {"04", "Peter Pan", "J.M. Barrie", "Hodder & Stoughton", 0}
};

void menu() {
    cout << "Pilihan menu:" << endl;
    cout << "1. Lihat tabel (T)" << endl;
    cout << "2. Lihat pinjaman saya (S)" << endl;
    cout << "3. Pinjam buku (P)" << endl;
    cout << "4. Kembalikan buku (K)" << endl;
    cout << "5. Keluar (L)" << endl;
    cout << "Your input: ";
}

void tabel() {
    cout << "ID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA" << endl;
    cout << "-----------------------------------------------" << endl;
    for (int i = 0; i < 4; i++) {
        cout << buku[i].noID << " | "
             << buku[i].judul << " | "
             << buku[i].pengarang << " | "
             << buku[i].penerbit << " | "
             << buku[i].tersedia << endl;
    }
    cout << endl;
}

void sedangDipinjam() {
    if (jumlahPinjam == 0) {
        cout << "Nomor siswa " << noSiswa << " tidak sedang meminjam buku";
    } else {
        cout << "Nomor siswa " << noSiswa << " sedang meminjam buku ";
        for (int i = 0; i < jumlahPinjam; i++) {
            cout << pinjaman[i];
            if (i < jumlahPinjam - 1) {
                cout << ", ";
            }
        }
    }
    cout << endl << endl;
}

void meminjamBuku() {
    if (jumlahPinjam >= max_pinjam) {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi" << endl << endl;
        return;
    }

    string id;
    cout << "Tulis ID buku yang akan dipinjam: " << endl;
    cout << "Your input: ";
    cin >> id;

    int idx = -1;
    for (int i = 0; i < 4; i++) {
        if (buku[i].noID == id) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar" << endl << endl;
    } else if (buku[idx].tersedia == 0) {
        cout << "Mohon maaf buku sedang dipinjam." << endl << endl;
    } else {
        buku[idx].tersedia = 0;
        pinjaman[jumlahPinjam] = id;
        jumlahPinjam++;
        cout << "Siswa " << noSiswa << " telah berhasil meminjam buku " << id << endl << endl;
    }
}

void mengembalikan() {
    string id;
    cout << "Tulis ID buku yang akan dikembalikan: " << endl;
    cout << "Your input: ";
    cin >> id;

    int posisi = -1;
    for (int i = 0; i < jumlahPinjam; i++) {
        if (pinjaman[i] == id) {
            posisi = i;
            break;
        }
    }

    if (posisi == -1) {
        cout << "Buku " << id << " tidak ada di daftar pinjaman Anda" << endl << endl;
        return;
    }

    for (int i = posisi; i < jumlahPinjam - 1; i++) {
        pinjaman[i] = pinjaman[i + 1];
    }
    jumlahPinjam--;

    for (int i = 0; i < 4; i++) {
        if (buku[i].noID == id) {
            buku[i].tersedia = 1;
            break;
        }
    }

    cout << "Siswa " << noSiswa << " telah berhasil mengembalikan buku " << id << endl << endl;
}

int main () {
    bool lanjut = true;
    string input;

    cout << "Selamat datang di perpustakaan sekolah!" << endl;
    while (lanjut){
        menu();
        cin >> input;
        cout << endl;

        char pilihan = ' ';
        if (input.length() == 1) {
            pilihan = toupper(input[0]);
        }

        switch (pilihan) {
            case 'T':
                tabel();
                break;
            case 'S':
                sedangDipinjam();
                break;
            case 'P':
                meminjamBuku();
                break;
            case 'K':
                mengembalikan();
                break;
            case 'L':
                cout << "Program ditutup, Terima kasih" << endl;
                lanjut = false;
                break;
            default:
                cout << "Pilihan tidak valid" << endl << endl;
        }
    }
}