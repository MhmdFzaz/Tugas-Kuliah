#include <iostream>
#include <iomanip>
#include <cctype>
using namespace std;

struct MataKuliah
{
    string nama;
    string kode;
    int sks;
    char nilai;
};

struct Mahasiswa
{
    string nama;
    string nim;
    float ipk;
    MataKuliah matkul[5];
    int jumlahMatkul;
};

    Mahasiswa Mhs[100];
    int jumlahMahasiswa = 0;

float konversiNilai(char nilai) {
    switch (toupper(static_cast<unsigned char>(nilai))) {
    case 'A':
        return 4.0f;
    case 'B':
        return 3.0f;
    case 'C':
        return 2.0f;
    case 'D':
        return 1.0f;
    case 'E':
        return 0.0f;
    default:
        return 0.0f;
    }
}
void inputMahasiswa(Mahasiswa &m) {
    cout << "1. NIM : ";
    cin >> ws;
    getline(cin, m.nim);

    cout << "   Nama: ";
    getline(cin, m.nama);

    cout << "   Jumlah mata kuliah diambil: ";
    cin >> m.jumlahMatkul;
    while (m.jumlahMatkul < 1 || m.jumlahMatkul > 5) {
        cout << "Jumlah mata kuliah harus antara 1 dan 5. Masukkan lagi: ";
        cin >> m.jumlahMatkul;
    }
    cin.ignore();

    for (int j = 0; j < m.jumlahMatkul; ++j) {
        MataKuliah &mk = m.matkul[j];
        cout << "   " << j+1 << ".   Kode: ";
        cin >> mk.kode;
        cin.ignore(); 
        
        cout << "        Nama: ";
        getline(cin, mk.nama);
        cout << "        Bobot SKS: ";
        cin >> mk.sks;
        cin.ignore();
        while (mk.sks <= 0) {
            cout << "Bobot SKS harus > 0. Masukkan lagi: ";
            cin >> mk.sks;
            cin.ignore();
        }
        cout << "        Nilai (A-E): ";
        cin >> mk.nilai;
        cin.ignore();
        cout <<"        "<< "-----------------------------\n";
        while (toupper(static_cast<unsigned char>(mk.nilai)) < 'A' || toupper(static_cast<unsigned char>(mk.nilai)) > 'E') {
            cout << "  Nilai tidak valid. Masukkan A, B, C, D, atau E: ";
            cin >> mk.nilai;
            cin.ignore();
        }
    }
}

void TampilanKHS(const Mahasiswa &m) {
    cout << "\n+-------------------------------------------------------------+\n";
    cout << "|                    Kartu Hasil Studi                        |\n";
    cout << "+-------------------------------------------------------------+\n";
    cout << "| NIM   : "<< setw(52) << left << m.nim << "|\n";
    cout << "| Nama  : " << setw(52) << left << m.nama << "|\n";
    cout << "+-------------------------------------------------------------+\n";
    cout << "| KDMK      Mata Kuliah                   SKS   Nilai   Bobot |\n";
    cout << "+-------------------------------------------------------------+\n";

    int totalSKS = 0;
    float totalBobot = 0.0f;
    for (int j = 0; j < m.jumlahMatkul; ++j) {
        const MataKuliah &mk = m.matkul[j];
        float nilaiBobot = konversiNilai(mk.nilai) * mk.sks;
        totalSKS += mk.sks;
        totalBobot += nilaiBobot;
        cout << "| " << left << setw(10) << mk.kode
             << left << setw(31) << mk.nama
             << setw(7) << mk.sks
             << setw(10) << mk.nilai
             << setw(2) << static_cast<int>(nilaiBobot) << "|\n";
    }

    float ipk = totalSKS > 0 ? totalBobot / totalSKS : 0.0f;
    cout << "+-------------------------------------------------------------+\n";
    cout << "| Jumlah SKS Total " << setw(23) << left <<" "<< setw(20) << totalSKS <<"|\n";
    cout << "| Indeks Prestasi Kumulatif: "<< setw(28)<< " " << fixed << setprecision(2) << ipk << " |\n";
    cout << "+-------------------------------------------------------------+\n";
    cin.get();
}
int main(){

    cout << "Program KHS Mahasiswa\n";
    cout << "Masukkan jumlah mahasiswa: ";
    cin >> jumlahMahasiswa;
    while (jumlahMahasiswa <= 0 || jumlahMahasiswa > 100) {
        cout << "Jumlah mahasiswa harus > 0 dan <= 100. Masukkan lagi: ";
        cin >> jumlahMahasiswa;
    }
    cin.ignore();
    cout << "---------------------------------"<< "\n";
    for (int i = 0; i < jumlahMahasiswa; ++i) {
        inputMahasiswa(Mhs[i]);
    }

    for (int i = 0; i < jumlahMahasiswa; ++i) {
        TampilanKHS(Mhs[i]);
     }
}
