#include "multilist.h"


string baca(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

void dataAwal(ListDosen &LD, ListMhs &LM) {
    insertFirstDosen(LD, Dosen{"D3", "Dosen 3"});
    insertFirstDosen(LD, Dosen{"D2", "Dosen 2"});
    insertFirstDosen(LD, Dosen{"D1", "Dosen 1"});

    insertLastMhs(LM, Mahasiswa{"M1", "Mahasiswa 1", "Judul TA 1"});
    insertLastMhs(LM, Mahasiswa{"M2", "Mahasiswa 2", "Judul TA 2"});
    insertLastMhs(LM, Mahasiswa{"M3", "Mahasiswa 3", "Judul TA 3"});
    insertLastMhs(LM, Mahasiswa{"M4", "Mahasiswa 4", "Judul TA 4"});

    tambahRelasi(LD, LM, "D1", "M1");
    tambahRelasi(LD, LM, "D1", "M2");
    tambahRelasi(LD, LM, "D2", "M2");
    tambahRelasi(LD, LM, "D2", "M3");
    tambahRelasi(LD, LM, "D3", "M3");
    tambahRelasi(LD, LM, "D3", "M4");
}

void tampilMenu() {
    cout << endl;
    cout << "===== DATA BIMBINGAN TUGAS AKHIR =====" << endl;
    cout << " 1. Tambah dosen" << endl;
    cout << " 2. Tambah mahasiswa" << endl;
    cout << " 3. Tentukan relasi dosen - mahasiswa" << endl;
    cout << " 4. Hapus dosen" << endl;
    cout << " 5. Hapus mahasiswa" << endl;
    cout << " 6. Tampilkan semua mahasiswa beserta dosen" << endl;
    cout << " 7. Tampilkan mahasiswa bimbingan dosen tertentu" << endl;
    cout << " 8. Tampilkan dosen pembimbing mahasiswa tertentu" << endl;
    cout << " 9. Tampilkan dosen bimbingan terbanyak dan tersedikit" << endl;
    cout << "10. Tampilkan semua dosen" << endl;
    cout << "11. Muat data awal" << endl;
    cout << " 0. Keluar" << endl;
}

int main() {
    ListDosen LD;
    ListMhs LM;
    createListDosen(LD);
    createListMhs(LM);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu();
        string input = baca("Pilihan: ");
        if (input.empty() || input.length() > 2 ||
            input.find_first_not_of("0123456789") != string::npos) {
            pilihan = -1;
        } else {
            pilihan = stoi(input);
        }
        cout << endl;

        if (pilihan == 1) {
            Dosen d;
            d.nidn = baca("NIDN : ");
            d.nama = baca("Nama : ");
            insertFirstDosen(LD, d);
        } else if (pilihan == 2) {
            Mahasiswa m;
            m.nim = baca("NIM     : ");
            m.nama = baca("Nama    : ");
            m.judulTA = baca("Judul TA: ");
            insertLastMhs(LM, m);
        } else if (pilihan == 3) {
            string nidn = baca("NIDN dosen    : ");
            string nim = baca("NIM mahasiswa : ");
            tambahRelasi(LD, LM, nidn, nim);
        } else if (pilihan == 4) {
            string nidn = baca("NIDN dosen yang dihapus : ");
            deleteDosen(LD, nidn);
        } else if (pilihan == 5) {
            string nim = baca("NIM mahasiswa yang dihapus : ");
            deleteMhs(LD, LM, nim);
        } else if (pilihan == 6) {
            showSemuaMhsDenganDosen(LD, LM);
        } else if (pilihan == 7) {
            string nidn = baca("NIDN dosen : ");
            showMhsByDosen(LD, LM, nidn);
        } else if (pilihan == 8) {
            string nim = baca("NIM mahasiswa : ");
            showDosenByMhs(LD, LM, nim);
        } else if (pilihan == 9) {
            showDosenTerbanyakTersedikit(LD);
        } else if (pilihan == 10) {
            showSemuaDosen(LD);
        } else if (pilihan == 11) {
            dataAwal(LD, LM);
        } else if (pilihan == 0) {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    }

    hapusSemuaData(LD, LM);
    return 0;
}
