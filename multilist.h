#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL
#define MAX_PEMBIMBING 2

struct Dosen {
    string nidn;
    string nama;
};

struct Mahasiswa {
    string nim;
    string nama;
    string judulTA;
};

struct Relasi {
    string nim;
    string nama;
};

typedef struct elmDosen *adrDosen;
typedef struct elmRelasi *adrRelasi;
typedef struct elmMhs *adrMhs;

struct elmRelasi {
    Relasi info;
    adrRelasi next;
};

struct elmDosen {
    Dosen info;
    adrRelasi firstRelasi;
    adrDosen next;
};

struct elmMhs {
    Mahasiswa info;
    adrMhs next;
    adrMhs prev;
};

struct ListDosen {
    adrDosen first;
};

struct ListMhs {
    adrMhs first;
    adrMhs last;
};

void createListDosen(ListDosen &LD);
void createListMhs(ListMhs &LM);

adrDosen alokasiDosen(Dosen x);
adrMhs alokasiMhs(Mahasiswa x);
adrRelasi alokasiRelasi(string nim, string nama);

void dealokasi(adrDosen &P);
void dealokasi(adrMhs &P);
void dealokasi(adrRelasi &P);

adrDosen findDosen(ListDosen LD, string nidn);
adrMhs findMhs(ListMhs LM, string nim);
adrRelasi findRelasi(adrDosen D, string nim);
bool sudahRelasi(adrDosen D, string nim);
int hitungPembimbing(ListDosen LD, string nim);
int hitungMahasiswa(adrDosen D);

void sisipRelasiTerurut(adrDosen D, string nim, string nama);
void hapusSemuaRelasi(adrDosen D);
void lepasDosen(ListDosen &LD, adrDosen D);
void hapusRelasiMhs(ListDosen &LD, string nim);
void lepasMhs(ListMhs &LM, adrMhs M);

void insertFirstDosen(ListDosen &LD, Dosen x);
void insertLastMhs(ListMhs &LM, Mahasiswa x);
void tambahRelasi(ListDosen &LD, ListMhs LM, string nidn, string nim);
void deleteDosen(ListDosen &LD, string nidn);
void deleteMhs(ListDosen &LD, ListMhs &LM, string nim);

void showSemuaDosen(ListDosen LD);
void showSemuaMhsDenganDosen(ListDosen LD, ListMhs LM);
void showMhsByDosen(ListDosen LD, ListMhs LM, string nidn);
void showDosenByMhs(ListDosen LD, ListMhs LM, string nim);
void showDosenTerbanyakTersedikit(ListDosen LD);

void hapusSemuaData(ListDosen &LD, ListMhs &LM);

#endif
