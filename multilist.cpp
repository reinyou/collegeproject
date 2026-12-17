#include "multilist.h"

void createListDosen(ListDosen &LD) {
    LD.first = Nil;
}

void createListMhs(ListMhs &LM) {
    LM.first = Nil;
    LM.last = Nil;
}

adrDosen alokasiDosen(Dosen x) {
    adrDosen P = new elmDosen;
    P->info = x;
    P->firstRelasi = Nil;
    P->next = Nil;
    return P;
}

adrMhs alokasiMhs(Mahasiswa x) {
    adrMhs P = new elmMhs;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

adrRelasi alokasiRelasi(string nim, string nama) {
    adrRelasi R = new elmRelasi;
    R->info.nim = nim;
    R->info.nama = nama;
    R->next = Nil;
    return R;
}

void dealokasi(adrDosen &P) {
    delete P;
    P = Nil;
}

void dealokasi(adrMhs &P) {
    delete P;
    P = Nil;
}

void dealokasi(adrRelasi &P) {
    delete P;
    P = Nil;
}

adrDosen findDosen(ListDosen LD, string nidn) {
    adrDosen P = LD.first;
    while (P != Nil && P->info.nidn != nidn) {
        P = P->next;
    }
    return P;
}

adrMhs findMhs(ListMhs LM, string nim) {
    adrMhs P = LM.first;
    while (P != Nil && P->info.nim != nim) {
        P = P->next;
    }
    return P;
}

adrRelasi findRelasi(adrDosen D, string nim) {
    if (D == Nil) return Nil;
    adrRelasi R = D->firstRelasi;
    while (R != Nil && R->info.nim != nim) {
        R = R->next;
    }
    return R;
}

bool sudahRelasi(adrDosen D, string nim) {
    return findRelasi(D, nim) != Nil;
}

int hitungPembimbing(ListDosen LD, string nim) {
    int jumlah = 0;
    adrDosen D = LD.first;
    while (D != Nil) {
        if (sudahRelasi(D, nim)) {
            jumlah++;
        }
        D = D->next;
    }
    return jumlah;
}

int hitungMahasiswa(adrDosen D) {
    if (D == Nil) return 0;
    int jumlah = 0;
    adrRelasi R = D->firstRelasi;
    while (R != Nil) {
        jumlah++;
        R = R->next;
    }
    return jumlah;
}

void sisipRelasiTerurut(adrDosen D, string nim, string nama) {
    adrRelasi R = alokasiRelasi(nim, nama);
    if (D->firstRelasi == Nil || nim < D->firstRelasi->info.nim) {
        R->next = D->firstRelasi;
        D->firstRelasi = R;
    } else {
        adrRelasi Q = D->firstRelasi;
        while (Q->next != Nil && Q->next->info.nim < nim) {
            Q = Q->next;
        }
        R->next = Q->next;
        Q->next = R;
    }
}

void hapusSemuaRelasi(adrDosen D) {
    if (D == Nil) return;
    while (D->firstRelasi != Nil) {
        adrRelasi R = D->firstRelasi;
        D->firstRelasi = R->next;
        dealokasi(R);
    }
}

void lepasDosen(ListDosen &LD, adrDosen D) {
    if (LD.first == Nil || D == Nil) return;
    if (LD.first == D) {
        LD.first = D->next;
    } else {
        adrDosen Prec = LD.first;
        while (Prec->next != Nil && Prec->next != D) {
            Prec = Prec->next;
        }
        if (Prec->next != D) return;
        Prec->next = D->next;
    }
    D->next = Nil;
}

void hapusRelasiMhs(ListDosen &LD, string nim) {
    adrDosen D = LD.first;
    while (D != Nil) {
        adrRelasi R = D->firstRelasi;
        adrRelasi Prec = Nil;
        while (R != Nil && R->info.nim != nim) {
            Prec = R;
            R = R->next;
        }
        if (R != Nil) {
            if (Prec == Nil) {
                D->firstRelasi = R->next;
            } else {
                Prec->next = R->next;
            }
            dealokasi(R);
        }
        D = D->next;
    }
}

void lepasMhs(ListMhs &LM, adrMhs M) {
    if (LM.first == Nil || M == Nil) return;
    if (M->prev != Nil) {
        M->prev->next = M->next;
    } else {
        LM.first = M->next;
    }
    if (M->next != Nil) {
        M->next->prev = M->prev;
    } else {
        LM.last = M->prev;
    }
    M->next = Nil;
    M->prev = Nil;
}

void insertFirstDosen(ListDosen &LD, Dosen x) {
    if (x.nidn.empty() || x.nama.empty()) {
        cout << "NIDN dan nama tidak boleh kosong" << endl;
    } else if (findDosen(LD, x.nidn) != Nil) {
        cout << "NIDN " << x.nidn << " sudah terdaftar" << endl;
    } else {
        adrDosen P = alokasiDosen(x);
        P->next = LD.first;
        LD.first = P;
        cout << "Dosen " << x.nama << " berhasil ditambahkan" << endl;
    }
}

void insertLastMhs(ListMhs &LM, Mahasiswa x) {
    if (x.nim.empty() || x.nama.empty()) {
        cout << "NIM dan nama tidak boleh kosong" << endl;
    } else if (findMhs(LM, x.nim) != Nil) {
        cout << "NIM " << x.nim << " sudah terdaftar" << endl;
    } else {
        adrMhs P = alokasiMhs(x);
        if (LM.first == Nil) {
            LM.first = P;
            LM.last = P;
        } else {
            P->prev = LM.last;
            LM.last->next = P;
            LM.last = P;
        }
        cout << "Mahasiswa " << x.nama << " berhasil ditambahkan" << endl;
    }
}

void tambahRelasi(ListDosen &LD, ListMhs LM, string nidn, string nim) {
    adrDosen D = findDosen(LD, nidn);
    adrMhs M = findMhs(LM, nim);
    if (D == Nil) {
        cout << "Dosen dengan NIDN " << nidn << " tidak ditemukan" << endl;
    } else if (M == Nil) {
        cout << "Mahasiswa dengan NIM " << nim << " belum terdaftar" << endl;
    } else if (sudahRelasi(D, nim)) {
        cout << "Relasi " << nidn << " - " << nim << " sudah ada" << endl;
    } else if (hitungPembimbing(LD, nim) >= MAX_PEMBIMBING) {
        cout << "Mahasiswa " << M->info.nama << " sudah memiliki "
             << MAX_PEMBIMBING << " pembimbing" << endl;
    } else {
        sisipRelasiTerurut(D, M->info.nim, M->info.nama);
        cout << "Relasi " << D->info.nama << " - " << M->info.nama
             << " berhasil dibuat" << endl;
    }
}

void deleteDosen(ListDosen &LD, string nidn) {
    adrDosen D = findDosen(LD, nidn);
    if (D == Nil) {
        cout << "Dosen dengan NIDN " << nidn << " tidak ditemukan" << endl;
    } else {
        string nama = D->info.nama;
        hapusSemuaRelasi(D);
        lepasDosen(LD, D);
        dealokasi(D);
        cout << "Dosen " << nama << " beserta relasinya berhasil dihapus" << endl;
    }
}

void deleteMhs(ListDosen &LD, ListMhs &LM, string nim) {
    adrMhs M = findMhs(LM, nim);
    if (M == Nil) {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan" << endl;
    } else {
        string nama = M->info.nama;
        hapusRelasiMhs(LD, nim);
        lepasMhs(LM, M);
        dealokasi(M);
        cout << "Mahasiswa " << nama << " beserta relasinya berhasil dihapus" << endl;
    }
}

void showSemuaDosen(ListDosen LD) {
    if (LD.first == Nil) {
        cout << "Belum ada data dosen" << endl;
    } else {
        adrDosen D = LD.first;
        while (D != Nil) {
            cout << D->info.nidn << " | " << D->info.nama
                 << " | jumlah bimbingan: " << hitungMahasiswa(D) << endl;
            D = D->next;
        }
    }
}

void showSemuaMhsDenganDosen(ListDosen LD, ListMhs LM) {
    if (LM.first == Nil) {
        cout << "Belum ada data mahasiswa" << endl;
    } else {
        adrMhs M = LM.first;
        while (M != Nil) {
            cout << M->info.nim << " | " << M->info.nama << " | " << M->info.judulTA << endl;
            bool ada = false;
            adrDosen D = LD.first;
            while (D != Nil) {
                if (sudahRelasi(D, M->info.nim)) {
                    cout << "   Pembimbing: " << D->info.nama << endl;
                    ada = true;
                }
                D = D->next;
            }
            if (!ada) {
                cout << "   belum memiliki pembimbing" << endl;
            }
            M = M->next;
        }
    }
}

void showMhsByDosen(ListDosen LD, ListMhs LM, string nidn) {
    adrDosen D = findDosen(LD, nidn);
    if (D == Nil) {
        cout << "Dosen dengan NIDN " << nidn << " tidak ditemukan" << endl;
    } else if (D->firstRelasi == Nil) {
        cout << "Dosen belum membimbing mahasiswa" << endl;
    } else {
        adrRelasi R = D->firstRelasi;
        while (R != Nil) {
            adrMhs M = findMhs(LM, R->info.nim);
            if (M != Nil) {
                cout << M->info.nim << " | " << M->info.nama << " | " << M->info.judulTA << endl;
            } else {
                cout << R->info.nim << " | " << R->info.nama
                     << " | (data mahasiswa tidak ditemukan)" << endl;
            }
            R = R->next;
        }
    }
}

void showDosenByMhs(ListDosen LD, ListMhs LM, string nim) {
    adrMhs M = findMhs(LM, nim);
    if (M == Nil) {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan" << endl;
    } else {
        bool ada = false;
        adrDosen D = LD.first;
        while (D != Nil) {
            if (sudahRelasi(D, nim)) {
                cout << D->info.nidn << " | " << D->info.nama << endl;
                ada = true;
            }
            D = D->next;
        }
        if (!ada) {
            cout << "Mahasiswa belum memiliki pembimbing" << endl;
        }
    }
}

void showDosenTerbanyakTersedikit(ListDosen LD) {
    if (LD.first == Nil) {
        cout << "Belum ada data dosen" << endl;
    } else {
        int maks = hitungMahasiswa(LD.first);
        int mini = maks;
        adrDosen D = LD.first->next;
        while (D != Nil) {
            int n = hitungMahasiswa(D);
            if (n > maks) {
                maks = n;
            }
            if (n < mini) {
                mini = n;
            }
            D = D->next;
        }
        cout << "Bimbingan terbanyak (" << maks << " mahasiswa):" << endl;
        D = LD.first;
        while (D != Nil) {
            if (hitungMahasiswa(D) == maks) {
                cout << "   " << D->info.nidn << " | " << D->info.nama << endl;
            }
            D = D->next;
        }
        cout << "Bimbingan tersedikit (" << mini << " mahasiswa):" << endl;
        D = LD.first;
        while (D != Nil) {
            if (hitungMahasiswa(D) == mini) {
                cout << "   " << D->info.nidn << " | " << D->info.nama << endl;
            }
            D = D->next;
        }
    }
}
void hapusSemuaData(ListDosen &LD, ListMhs &LM) {
    while (LD.first != Nil) {
        adrDosen D = LD.first;
        hapusSemuaRelasi(D);
        LD.first = D->next;
        dealokasi(D);
    }
    while (LM.first != Nil) {
        adrMhs M = LM.first;
        LM.first = M->next;
        dealokasi(M);
    }
    LM.last = Nil;
}
