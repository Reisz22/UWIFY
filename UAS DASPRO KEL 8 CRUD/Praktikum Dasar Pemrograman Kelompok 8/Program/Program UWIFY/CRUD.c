#include <stdio.h>
#include <string.h>
#include <stdlib.h> // untuk system("cls")

enum Status { HILANG = 0, DITEMUKAN = 1 };
struct Barang { //mendefinisikan struktur data barang
    int id; // ID untuk setiap barang
    char nama[50]; //nama barang hilang
    char lokasi[50]; //lokasi barang ditemukan atau hilang
    enum Status status; //  status barang: 0 = HILANG, 1 = DITEMUKAN
};

// array untuk menyimpan data
struct Barang data[50]; 

//untuk data dihapus
int jumlah = 0; //jumlah awal barang yang tersimpan di data
int id_kosong[50]; //daftar ID yang pernah dihapus
int jumlah_id_kosong = 0; //jumlah awal ID barang kosong
int id_terakhir = 0; // ID terakhir yang digunakan

//fungsi untuk membersihkan layar
void clearLayar() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//prosedur untuk menambahkan data barang
void tambah() { 
    clearLayar(); // bersihkan layar sebelum input
    struct Barang b; //tipe data struct barang dengan variabel b
   	
  	// Tentukan ID: pakai ID kosong jika ada, kalau tidak, lanjutkan id_terakhir
    if (jumlah_id_kosong > 0) {
        b.id = id_kosong[--jumlah_id_kosong]; // ambil ID dari daftar ID kosong
    } else {
        b.id = ++id_terakhir; // menggunakan ID baru
    }
  
  	printf("Nama barang: "); 
    scanf(" %[^\n]", b.nama); //input nama barang 
    printf("Lokasi: ");
    scanf(" %[^\n]", b.lokasi); //input lokasi
  	
  	//validasi input pengguna untuk status barang
  	int valid = 0;
    do{ //input status barang
        printf("Status (0=HILANG, 1=DITEMUKAN): "); 
         if (scanf("%d", (int*)&b.status) != 1) {
            printf("Input harus berupa angka!\n");
            while (getchar() != '\n'); // bersihkan buffer
            continue;
        }
        if (b.status != HILANG && b.status != DITEMUKAN) {
            printf("Input status tidak valid! Input harus berupa 1 atau 0!\n");
        } else {
            valid = 1;
        }
    } while (!valid);
  
    data[jumlah] = b; //simpan input ke array data
    jumlah++; //Menambahkan jumlah barang
    printf("Barang ditambahkan!\n");
}

//prosedur untuk menampilkan satu data barang (menggunakan pointer)
void tampilkanData(struct Barang *b) {
    printf("ID: %d | Nama: %s | Lokasi: %s | Status: %s\n",
           b->id, b->nama, b->lokasi,
           b->status == HILANG ? "HILANG" : "DITEMUKAN");
}

//Prosedur untuk menampilkan data barang
void tampil() {
    clearLayar(); // bersihkan layar sebelum tampil
    if (jumlah == 0) { 
        printf("Belum ada data.\n");
    }
    for (int i = 0; i < jumlah; i++) {
        tampilkanData(&data[i]); //menggunakan pointer ke prosedur tampilkanData
    }
}

//prosedur untuk mengubah data yang ada
void ubah() {
    clearLayar(); // bersihkan layar sebelum ubah
    int id;
  	int ditemukan = 0;
    
    printf("ID barang yang ingin diubah: ");
    if (scanf("%d", &id) != 1) { // validasi input angka
        printf("Input harus berupa angka!\n");
        while (getchar() != '\n'); // bersihkan buffer input
        return;
    }
  
  	while (getchar() != '\n');
  
  	for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            ditemukan = 1;

            printf("Nama baru: ");
            scanf(" %[^\n]", data[i].nama);
            printf("Lokasi baru: ");
            scanf(" %[^\n]", data[i].lokasi);
			
          	int valid = 0;
            do {
                printf("Status baru (0=HILANG, 1=DITEMUKAN): ");
                if (scanf("%d", (int*)&data[i].status) != 1) {
                    printf("Input harus berupa angka!\n");
                    while (getchar() != '\n'); // bersihkan buffer
                    continue;
                }
                if (data[i].status != HILANG && data[i].status != DITEMUKAN) {
                    printf("Input status tidak valid! Input harus berupa 1 atau 0!\n");
                } else {
                  	valid = 1; //agar input harus berupa angka
                }
            } while (!valid);

            printf("Data berhasil diubah!\n");
            return;
        }
    }

    if (!ditemukan) {
        printf("ID tidak ditemukan dalam data.\n");
    }
}

//prosedur untuk menghapus/menghilangkan data
void hapus() {
    clearLayar(); // bersihkan layar sebelum hapus
    int id;
    printf("ID barang yang ingin dihapus: ");
    if (scanf("%d", &id) != 1) {
      	printf("Input harus berupa angka!\n");
      	while (getchar() != '\n'); //membersihkan buffer
    }
 	while (getchar() != '\n'); // buang newline sisa input

    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            // Simpan ID yang dihapus ke daftar ID kosong
            id_kosong[jumlah_id_kosong++] = id;

            // Geser data ke kiri untuk menutup celah
            for (int j = i; j < jumlah - 1; j++) {
                data[j] = data[j + 1];
            }

            jumlah--;
            printf("Barang dengan ID %d berhasil dihapus!\n", id);
            return;
        }
    }

    printf("ID tidak ditemukan dalam data.\n");
}

//prosedur untuk mengurutkan data berdasarkan abjad
void urutkan() {
    clearLayar(); // bersihkan layar sebelum urutkan
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = i + 1; j < jumlah; j++) {
            if (strcmp(data[i].nama, data[j].nama) > 0) {
                struct Barang temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
    printf("Data diurutkan berdasarkan nama.\n");
}

//prosedur untuk searching data barang
void cari() {
    clearLayar(); // bersihkan layar sebelum cari
    char keyword[50];
    int ketemu = 0;
    printf("Masukkan nama barang yang dicari: ");
    scanf(" %[^\n]", keyword);
  	while (getchar() != '\n'); //untuk membuang newline setelah input
   	for (int i = 0; i < jumlah; i++) {
        if (strstr(data[i].nama, keyword)) {
            tampilkanData(&data[i]); //menggunakan pointer ke prosedur tampilkanData
            ketemu = 1;
        }
    }
    if (!ketemu) {
    printf("Barang tidak ditemukan.\n");
	}
}


//prosedur untuk menyimpan data
void simpan() {
    FILE *fptr = fopen("uwify.txt", "w");
    if (!fptr) {
        printf("Gagal membuka file.\n");
        return;
    }

    fprintf(fptr, "ID | Nama Barang           | Lokasi             | Status\n");
    fprintf(fptr, "-------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        fprintf(fptr, "%-2d | %-20s | %-18s | %-9s\n",
                data[i].id,
                data[i].nama,
                data[i].lokasi,
                data[i].status == HILANG ? "HILANG" : "DITEMUKAN");
    }
	
  	// Menambahkan data ID terakhir dan ID kosong
    fprintf(fptr, "#ID_TERAKHIR %d\n", id_terakhir);
    for (int i = 0; i < jumlah_id_kosong; i++) {
        fprintf(fptr, "#ID_KOSONG %d\n", id_kosong[i]);
    }
  
    fclose(fptr);
    printf("Data disimpan dalam format tabel.\n");
}

//prosedur untuk memuat data
void memuat() {
    FILE *fptr = fopen("uwify.txt", "r");
    if (!fptr) return;

    char baris[256];
    jumlah = 0;
    jumlah_id_kosong = 0;
  
	fgets(baris, sizeof(baris), fptr); // skip header
    fgets(baris, sizeof(baris), fptr); // skip garis

    while (fgets(baris, sizeof(baris), fptr)) {
      
        // Cek data ID terakhir dan ID kosong
        if (strncmp(baris, "#ID_TERAKHIR", 12) == 0) {
            sscanf(baris, "#ID_TERAKHIR %d", &id_terakhir);
        } else if (strncmp(baris, "#ID_KOSONG", 10) == 0) {
            int kosong;
            sscanf(baris, "#ID_KOSONG %d", &kosong);
            id_kosong[jumlah_id_kosong++] = kosong;
        } else if (baris[0] >= '0' && baris[0] <= '9') {
          
            // Baris data barang
            char status_str[20];
            sscanf(baris, "%d | %[^|]| %[^|]| %s\n",
                   &data[jumlah].id,
                   data[jumlah].nama,
                   data[jumlah].lokasi,
                   status_str);

            // Bersihkan trailing newline dan spasi
            data[jumlah].nama[strcspn(data[jumlah].nama, "\n")] = '\0';
            data[jumlah].lokasi[strcspn(data[jumlah].lokasi, "\n")] = '\0';
            status_str[strcspn(status_str, "\n")] = '\0';

            while (*data[jumlah].nama == ' ') memmove(data[jumlah].nama, data[jumlah].nama + 1, strlen(data[jumlah].nama));
            while (*data[jumlah].lokasi == ' ') memmove(data[jumlah].lokasi, data[jumlah].lokasi + 1, strlen(data[jumlah].lokasi));

            data[jumlah].status = strcmp(status_str, "HILANG") == 0 ? HILANG : DITEMUKAN;
            jumlah++;
        }
    }

    fclose(fptr);
}

//fungsi utama
int main() {
    memuat();
    int pilihan;
    int valid; //validasi input (harus angka)
  
    //Menu utama program aplikasi
    do {
        do {
            clearLayar(); // bersihkan layar sebelum tampil menu
            printf("\n=== MENU PROGRAM UWIFY ===\n");
            printf("[1] Tambah Barang\n");
            printf("[2] Tampilkan Barang\n");
            printf("[3] Ubah Barang\n");
            printf("[4] Hapus Barang\n");
            printf("[5] Urutkan Barang\n");
            printf("[6] Cari Barang\n");
            printf("[7] Simpan & Keluar\n");
            printf("Pilihan (1-7): ");
          
            valid = scanf("%d", &pilihan);
                        while (getchar() != '\n'); // bersihkan buffer input

            if (valid != 1 || pilihan < 1 || pilihan > 7) {
                printf("Input tidak valid! Masukkan angka 1 sampai 7.\n");
            }
        	} while (valid != 1 || pilihan < 1 || pilihan > 7);

            switch (pilihan) {
                case 1: tambah(); 
                break;
                case 2: tampil(); 
                break;
                case 3: ubah(); 
                break;
                case 4: hapus(); 
                break;
                case 5: urutkan(); 
                break;
                case 6: cari(); 
                break;
                case 7: simpan(); 
                break;
            }

            if (pilihan != 7) {
                printf("\nTekan Enter untuk kembali ke menu...");
              	while (getchar() != '\n'); //untuk membuat sisa input
                getchar(); // untuk menunggu user tekan Enter
            }

        } while (pilihan != 7);

        printf("Terima kasih telah menggunakan UWIFY!\n");
  
      return 0;
}
