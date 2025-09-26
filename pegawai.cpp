#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <locale>
#include <algorithm>
using namespace std;

struct Pegawai {
    int nip;
    string nama;
    double gajiPokok;
    int jamLembur;
};

struct ribuan : numpunct<char> {
protected:
    char do_thousands_sep() const override { return '.'; }
    string do_grouping() const override { return "\3"; }
};

double hitungTotal(const Pegawai& p) {
    return p.gajiPokok + (p.jamLembur * 20000);
}

void simpanData(const vector<Pegawai>& data) {
    ofstream file("pegawai.txt");
    for (const auto& p : data) {
        file << p.nip << ";" << p.nama << ";" << p.gajiPokok << ";" << p.jamLembur << "\n";
    }
}

vector<Pegawai> bacaData() {
    vector<Pegawai> data;
    ifstream file("pegawai.txt");
    if (!file) return data;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t pos1 = line.find(';');
        size_t pos2 = line.find(';', pos1 + 1);
        size_t pos3 = line.find(';', pos2 + 1);
        try {
            Pegawai p;
            p.nip = stoi(line.substr(0, pos1));
            p.nama = line.substr(pos1 + 1, pos2 - pos1 - 1);
            p.gajiPokok = stod(line.substr(pos2 + 1, pos3 - pos2 - 1));
            p.jamLembur = stoi(line.substr(pos3 + 1));
            data.push_back(p);
        } catch (...) {
            // lewati baris rusak
        }
    }
    return data;
}

void tampilkan(const vector<Pegawai>& data) {
    locale mylocale(cout.getloc(), new ribuan);
    cout.imbue(mylocale);

    cout << "\nDaftar Pegawai\n";
    cout << "==========================================================================\n";
    cout << left << setw(5) << "No"
         << setw(10) << "NIP"
         << setw(20) << "Nama"
         << setw(15) << "Gaji Pokok"
         << setw(12) << "Lembur"
         << setw(15) << "Total" << endl;
    cout << "--------------------------------------------------------------------------\n";

    int i = 1;
    for (const auto& p : data) {
        cout << left << setw(5) << i++
             << setw(10) << p.nip
             << setw(20) << p.nama
             << "Rp " << setw(12) << fixed << setprecision(0) << p.gajiPokok
             << "Rp " << setw(9)  << fixed << setprecision(0) << p.jamLembur * 20000
             << "Rp " << setw(12) << fixed << setprecision(0) << hitungTotal(p)
             << endl;
    }
}

int cariIndexByNIP(const vector<Pegawai>& data, int nipCari) {
    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i].nip == nipCari) return (int)i;
    }
    return -1;
}

string lower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return tolower(c); });
    return s;
}

vector<int> cariIndexByNama(const vector<Pegawai>& data, const string& keyword) {
    vector<int> idx;
    string key = lower(keyword);
    for (size_t i = 0; i < data.size(); ++i) {
        if (lower(data[i].nama).find(key) != string::npos) idx.push_back((int)i);
    }
    return idx;
}

void ubahPegawai(vector<Pegawai>& data) {
    int nipCari;
    cout << "Masukkan NIP yang ingin diubah: "; cin >> nipCari;
    int idx = cariIndexByNIP(data, nipCari);
    if (idx < 0) { cout << "Pegawai tidak ditemukan.\n"; return; }

    Pegawai& p = data[idx];
    cout << "Ubah data untuk " << p.nama << " (NIP " << p.nip << ")\n";
    cin.ignore();

    cout << "Nama baru (enter untuk skip): ";
    string newNama; getline(cin, newNama);
    if (!newNama.empty()) p.nama = newNama;

    cout << "Gaji Pokok baru (0 untuk skip): ";
    double gaji; cin >> gaji;
    if (gaji > 0) p.gajiPokok = gaji;

    cout << "Jam Lembur baru (-1 untuk skip): ";
    int lembur; cin >> lembur;
    if (lembur >= 0) p.jamLembur = lembur;

    cout << "Data berhasil diubah!\n";
}

void hapusPegawai(vector<Pegawai>& data) {
    int nipCari;
    cout << "Masukkan NIP yang ingin dihapus: "; cin >> nipCari;
    int idx = cariIndexByNIP(data, nipCari);
    if (idx < 0) { cout << "Pegawai tidak ditemukan.\n"; return; }
    cout << "Pegawai " << data[idx].nama << " dihapus.\n";
    data.erase(data.begin() + idx);
}

void laporanBulanan(const vector<Pegawai>& data) {
    double totalPokok = 0, totalLembur = 0, total = 0;
    for (const auto& p : data) {
        totalPokok += p.gajiPokok;
        totalLembur += p.jamLembur * 20000;
        total += hitungTotal(p);
    }
    locale mylocale(cout.getloc(), new ribuan);
    cout.imbue(mylocale);

    cout << "\n=== LAPORAN BULANAN ===\n";
    cout << "Jumlah Pegawai : " << data.size() << endl;
    cout << "Total Gaji Pokok : Rp " << fixed << setprecision(0) << totalPokok << endl;
    cout << "Total Lembur     : Rp " << fixed << setprecision(0) << totalLembur << endl;
    cout << "Total Gaji       : Rp " << fixed << setprecision(0) << total << endl;
}

void eksporCSV(const vector<Pegawai>& data) {
    ofstream file("laporan.csv");
    file << "NIP,Nama,GajiPokok,Lembur,Total\n";
    for (const auto& p : data) {
        file << p.nip << ","
             << p.nama << ","
             << fixed << setprecision(0) << p.gajiPokok << ","
             << fixed << setprecision(0) << (p.jamLembur * 20000) << ","
             << fixed << setprecision(0) << hitungTotal(p) << "\n";
    }
    cout << "Data berhasil diekspor ke laporan.csv\n";
}

bool login() {
    string userInput, passInput, fileUser, filePass;
    ifstream lf("login.txt");
    if (!lf) {
        cout << "File login.txt tidak ditemukan. Buat file terlebih dahulu.\n";
        return false;
    }
    getline(lf, fileUser);
    getline(lf, filePass);

    cout << "=== LOGIN MANAJER ===\n";
    cout << "Username: "; cin >> userInput;
    cout << "Password: "; cin >> passInput;

    if (userInput == fileUser && passInput == filePass) {
        cout << "Login berhasil!\n";
        return true;
    }
    cout << "Login gagal!\n";
    return false;
}

int main() {
    if (!login()) return 0;

    vector<Pegawai> data = bacaData();
    int pilihan;

    do {
        cout << "\n=== MENU MANAJER ===\n";
        cout << "1. Tambah Pegawai\n";
        cout << "2. Tampilkan Semua\n";
        cout << "3. Cari Pegawai (NIP)\n";
        cout << "4. Cari Pegawai (Nama)\n";
        cout << "5. Ubah Data Pegawai\n";
        cout << "6. Hapus Pegawai\n";
        cout << "7. Laporan Bulanan\n";
        cout << "8. Ekspor ke CSV\n";
        cout << "9. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;

        if (pilihan == 1) {
            Pegawai p;
            cout << "NIP: "; cin >> p.nip; cin.ignore();
            cout << "Nama: "; getline(cin, p.nama);
            cout << "Gaji Pokok: "; cin >> p.gajiPokok;
            cout << "Jam Lembur: "; cin >> p.jamLembur;
            if (cariIndexByNIP(data, p.nip) != -1) {
                cout << "NIP sudah ada. Gunakan NIP unik.\n";
            } else {
                data.push_back(p);
                simpanData(data);
                cout << "Pegawai ditambahkan.\n";
            }
        }
        else if (pilihan == 2) {
            tampilkan(data);
        }
        else if (pilihan == 3) {
            int nipCari; cout << "Masukkan NIP: "; cin >> nipCari;
            int idx = cariIndexByNIP(data, nipCari);
            if (idx >= 0) {
                vector<Pegawai> temp = { data[idx] };
                tampilkan(temp);
            } else {
                cout << "Pegawai tidak ditemukan.\n";
            }
        }
        else if (pilihan == 4) {
            cin.ignore();
            string keyword; cout << "Masukkan nama/keyword: "; getline(cin, keyword);
            auto idxs = cariIndexByNama(data, keyword);
            if (idxs.empty()) { cout << "Tidak ada yang cocok.\n"; }
            else {
                vector<Pegawai> hasil;
                for (int i : idxs) hasil.push_back(data[i]);
                tampilkan(hasil);
            }
        }
        else if (pilihan == 5) {
            ubahPegawai(data);
            simpanData(data);
        }
        else if (pilihan == 6) {
            hapusPegawai(data);
            simpanData(data);
        }
        else if (pilihan == 7) {
            laporanBulanan(data);
        }
        else if (pilihan == 8) {
            eksporCSV(data);
        }
    } while (pilihan != 9);

    return 0;
}
