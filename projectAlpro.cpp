#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <algorithm> // untuk transformasi huruf (lowering)

using namespace std;

// Konstanta kapasitas agar mudah diubah jika data bertambah banyak
const int MAKS_FILM = 500; 

struct film {
	string judul;
	string genre;
	int tahun;
	float rating;
};

void clear() {
	system("pause");
	system("cls");
}

void batas1() {
	for(int i = 0; i < 70; i++) cout << "="; 
	cout << endl;
}

void batas2() {
	for(int i = 0; i < 70; i++) cout << "-";
	cout << endl;
}

void header(string judul) {
	int lebar = 70;
	int spasi = (lebar - judul.length()) / 2;
	for(int i = 0; i < spasi; i++) cout << " ";
	cout << judul << endl;
}

void menu() {
	batas1();
	header("SISTEM DAFTAR FILM FAVORIT");
	batas1();
	header("Kelola dan Simpan Film Favorit Anda");
	batas1();
	cout << "1. Tambah Film" << endl;
	cout << "2. Tampilkan Semua Film" << endl;
	cout << "3. Cari film" << endl;
	cout << "4. Urutkan Film" << endl;
	cout << "5. Edit Film" << endl;
	cout << "6. Hapus Film" << endl;
	cout << "7. Keluar" << endl;
	batas1();
}

// FUNGSI BARU: Mengatasi efisiensi agar tidak copypaste kode baca file
int loadData(film daftarFilm[]) {
	ifstream file("dataFilm.txt");
	int jumlah = 0;
	string tempTahun, tempRating;
	
	if(!file) return 0;
	
	while(jumlah < MAKS_FILM && getline(file, daftarFilm[jumlah].judul, '|')) {
		getline(file, daftarFilm[jumlah].genre, '|');
		getline(file, tempTahun, '|');
		daftarFilm[jumlah].tahun = stoi(tempTahun);
		getline(file, tempRating);
		daftarFilm[jumlah].rating = stof(tempRating);
		jumlah++;
	}
	file.close();
	return jumlah;
}

// FUNGSI BARU: Menulis kembali data dari array ke file teks (Modular)
void saveData(film daftarFilm[], int jumlahData) {
	ofstream file("dataFilm.txt", ios::trunc);
	for(int i = 0; i < jumlahData; i++) {
		file << daftarFilm[i].judul << "|" << daftarFilm[i].genre << "|" 
		     << daftarFilm[i].tahun << "|" << daftarFilm[i].rating << endl;
	}
	file.close();
}

// FUNGSI BARU: Mengubah string ke huruf kecil untuk pencarian anti-bug (Case Insensitive)
string keHurufKecil(string teks) {
	transform(teks.begin(), teks.end(), teks.begin(), ::tolower);
	return teks;
}

void tambahFilm() {
	batas1();
	header("TAMBAH FILM");
	batas1();
	cout << endl;
	
	int jumlah;
	cout << "Jumlah film yang ingin anda masukkan : "; cin >> jumlah;
	cin.ignore();
	cout << endl;
	
	ofstream file("dataFilm.txt", ios::app);
	film f;
	
	for(int i = 0; i < jumlah; i++) {
		cout << "Film ke-" << i + 1 << endl;
		cout << left << setw(15) << "Judul Film" << ": "; getline(cin, f.judul);
		cout << left << setw(15) << "Genre" << ": " ; getline(cin, f.genre);
		cout << left << setw(15) << "Tahun Rilis" << ": "; cin >> f.tahun; cin.ignore();
		cout << left << setw(15) << "Rating" << ": "; cin >> f.rating; cin.ignore();
		
		file << f.judul << "|" << f.genre << "|" << f.tahun << "|" << f.rating << endl;
		cout << endl;
	}	
	file.close();
	batas2();
	cout << "Film berhasil ditambahkan!" << endl;
	batas2();
	clear();
}

void daftarFilm() {
	batas1();
	header("DAFTAR FILM FAVORIT");
	batas1();
	cout << endl;
	
	ifstream file("dataFilm.txt");
	if(!file || file.peek() == ifstream::traits_type::eof()) {
		cout << "Daftar film masih kosong!" << endl;
		if (file.is_open()) file.close();
		clear();
		return; 
	}
	
	film f;
	int nomor = 1;
	string tempTahun, tempRating;
	
	batas2();
	cout << left << setw(4) << "No" << left << setw(25) << "Judul" << left << setw(15) << "Genre" << left << setw(14) << "Tahun Rilis" << "Rating" << endl;
	batas2();
	
	while(getline(file, f.judul, '|')) {
		getline(file, f.genre, '|');
		getline(file, tempTahun, '|');
		getline(file, tempRating);
		cout << left << setw(4) << nomor++ << left << setw(25) << f.judul << left << setw(15) << f.genre << left << setw(14) << tempTahun << tempRating << endl;
	}
	batas2();
	file.close();
	cout << endl;
	clear();
}

void cariFilm() {
	batas1();
	header("HALAMAN PENCARIAN");
	batas1();
	cout << endl;
	
	film daftarFilm[MAKS_FILM];
	int jumlahData = loadData(daftarFilm); // Memakai fungsi penghemat kode
	
	if(jumlahData == 0) {
		cout << "Daftar film masih kosong!" << endl;
		clear();
		return;
	}
	
	// Sorter diperbaiki agar menggunakan lowercase saat komparasi (Menghindari bug Binary Search)
	for(int i = 0; i < jumlahData - 1; i++) {
		for(int j = 0; j < jumlahData - i - 1; j++) {
			if(keHurufKecil(daftarFilm[j].judul) > keHurufKecil(daftarFilm[j + 1].judul)) {
				film temp = daftarFilm[j];
				daftarFilm[j] = daftarFilm[j + 1];
				daftarFilm[j + 1] = temp;
			}
		}
	}
	
	string cari;
	cout << "Masukkan judul film : "; 
	getline(cin, cari);
	cout << endl;
	
	int low = 0;
	int high = jumlahData - 1;
	int posisiKetemu = -1;
	string cariLower = keHurufKecil(cari);
	
	while(low <= high) {
		int mid = low + (high - low) / 2;
		string midLower = keHurufKecil(daftarFilm[mid].judul);
		
		if(midLower == cariLower) {
			posisiKetemu = mid;
			break;
		} else if(midLower < cariLower) {
			low = mid + 1;
		} else {
			high = mid - 1;
		}	
	}
	
	cout << "Hasil pencarian untuk: " << cari << endl;
	if (posisiKetemu != -1) {	
		cout << left << setw(15) << "Judul Film" << ": " << daftarFilm[posisiKetemu].judul << endl;
		cout << left << setw(15) << "Genre" << ": " << daftarFilm[posisiKetemu].genre << endl;
		cout << left << setw(15) << "Tahun Rilis" << ": " << daftarFilm[posisiKetemu].tahun << endl; 
		cout << left << setw(15) << "Rating" << ": " << daftarFilm[posisiKetemu].rating << endl; 
	} else {
		cout << "Film tidak ditemukan!" << endl;
	}
	clear();	
}

void urutkanFilm() {
	batas1();
	header("URUTKAN FILM");
	batas1();
	
	film daftarFilm[MAKS_FILM];
	int jumlahData = loadData(daftarFilm);
	
	if(jumlahData == 0) {
		cout << "Data masih kosong!" << endl;
		clear();
		return;
	}
	
	int pilih;
	cout << "1. Judul A - Z" << endl;
	cout << "2. Tahun Terbaru" << endl;
	cout << "3. Rating Tertinggi" << endl;
	cout << "Pilih : "; cin >> pilih;
	cin.ignore();
	clear();
	
	for(int i = 0; i < jumlahData - 1; i++) {
        for(int j = 0; j < jumlahData - i - 1; j++) {
            bool harusTukar = false;
            switch(pilih) {
                case 1: 
                    if(keHurufKecil(daftarFilm[j].judul) > keHurufKecil(daftarFilm[j + 1].judul)) harusTukar = true;
                    break;
                case 2: 
                    if(daftarFilm[j].tahun < daftarFilm[j + 1].tahun) harusTukar = true;
                    break;
                case 3: 
                    if(daftarFilm[j].rating < daftarFilm[j + 1].rating) harusTukar = true;
                    break;
            }
            if(harusTukar) {
				film temp = daftarFilm[j];
				daftarFilm[j] = daftarFilm[j + 1];
				daftarFilm[j + 1] = temp;
			}
		}
	}
	
	if(pilih == 1) {
			batas1();
			header("URUTAN BERDASARKAN JUDUL");
			batas1();
		} else if(pilih == 2) {
			batas1();
			header("URUTAN BERDASARKAN TAHUN");
			batas1();
		} else if(pilih == 3) {
			batas1();
			header("URUTAN BERDASARKAN RATING");
			batas1();
		} 
	
	int nomor = 1;
	for(int i = 0; i < jumlahData; i++) {
		if(pilih == 1) {
			cout << nomor++ << ". " << daftarFilm[i].judul << endl;
		} else if(pilih == 2) {
			cout << nomor++ << ". " << left << setw(25) << daftarFilm[i].judul << "(" << daftarFilm[i].tahun << ")" << endl;
		} else if(pilih == 3) {
			cout << nomor++ << ". " << left << setw(25) << daftarFilm[i].judul << "(" << daftarFilm[i].rating << ")" << endl;
		}
	}
	clear();		
}

void editFilm() {
    batas1();
    header("EDIT FILM");
    batas1();
    cout << endl;
    
    film daftarFilm[MAKS_FILM];
    int jumlahData = loadData(daftarFilm);
    
    if(jumlahData == 0) {
        cout << "Daftar film masih kosong!" << endl;
        clear();
        return;
    }
    
    string cariJudul;
    cout << "Masukkan judul film yang ingin diedit : ";
    getline(cin, cariJudul);
    cout << endl;
    
    int indeksKetemu = -1;
    for(int i = 0; i < jumlahData; i++) {
        if(keHurufKecil(daftarFilm[i].judul) == keHurufKecil(cariJudul)) {
            indeksKetemu = i;
            break;
        }
    }
    
    if(indeksKetemu != -1) {
        batas2();
        cout << "DATA LAMA" << endl;
        cout << left << setw(15) << "Judul Film" << ": " << daftarFilm[indeksKetemu].judul << endl;
        cout << left << setw(15) << "Genre" << ": " << daftarFilm[indeksKetemu].genre << endl;
        cout << left << setw(15) << "Tahun Rilis" << ": " << daftarFilm[indeksKetemu].tahun << endl;
        cout << left << setw(15) << "Rating" << ": " << daftarFilm[indeksKetemu].rating << endl;
        batas2();
        cout << "MASUKKAN DATA BARU" << endl;
        
        cout << left << setw(15) << "Judul Baru" << ": "; getline(cin, daftarFilm[indeksKetemu].judul);
        cout << left << setw(15) << "Genre Baru" << ": "; getline(cin, daftarFilm[indeksKetemu].genre);
        cout << left << setw(15) << "Tahun Baru" << ": "; cin >> daftarFilm[indeksKetemu].tahun; cin.ignore();
        cout << left << setw(15) << "Rating Baru" << ": "; cin >> daftarFilm[indeksKetemu].rating; cin.ignore();
        
        saveData(daftarFilm, jumlahData);
        
        cout << endl;
        batas2();
        cout << "Data film berhasil diperbarui!" << endl;
        batas2();
    } else {
        cout << "Film dengan judul " << '"' << cariJudul << '"' << " tidak ditemukan!" << endl;
    }
    clear();
}

void hapusFilm() {
    batas1();
    header("HAPUS FILM");
    batas1();
    cout << endl;
    
    film daftarFilm[MAKS_FILM];
    int jumlahData = loadData(daftarFilm);
    
    if(jumlahData == 0) {
        cout << "Daftar film masih kosong!" << endl;
        clear();
        return;
    }
   
    string cariJudul;
    cout << "Masukkan Judul Film yang ingin dihapus : ";
    getline(cin, cariJudul);
    cout << endl;
    
    int indeksKetemu = -1;
    for(int i = 0; i < jumlahData; i++) {
        if(keHurufKecil(daftarFilm[i].judul) == keHurufKecil(cariJudul)) {
            indeksKetemu = i;
            break;
        }
    }
    
    if(indeksKetemu != -1) {
        batas2();
        cout << "FILM YANG AKAN DIHAPUS" << endl;
        cout << left << setw(15) << "Judul Film" << ": " << daftarFilm[indeksKetemu].judul << endl;
        cout << left << setw(15) << "Genre" << ": " << daftarFilm[indeksKetemu].genre << endl;
        cout << left << setw(15) << "Tahun Rilis" << ": " << daftarFilm[indeksKetemu].tahun << endl;
        cout << left << setw(15) << "Rating" << ": " << daftarFilm[indeksKetemu].rating << endl;
        batas2();
        
        char konfirmasi;
        cout << "Apakah Anda yakin ingin menghapus film ini? (Y/T): ";
        cin >> konfirmasi;
        cin.ignore(); 
        
        if(konfirmasi == 'Y' || konfirmasi == 'y') {
            // Geser data di array untuk menimpa indeks yang dihapus (Cara efisien)
            for(int i = indeksKetemu; i < jumlahData - 1; i++) {
                daftarFilm[i] = daftarFilm[i + 1];
            }
            jumlahData--;
            
            saveData(daftarFilm, jumlahData);
            
            cout << endl;
            batas2();
            cout << "Film berhasil dihapus dari daftar!" << endl;
            batas2();
        } else {
			cout << endl;
			batas2();
            cout << "Penghapusan dibatalkan" << endl;
            batas2();
        }
    } else {
        cout << "Film dengan judul " << '"' << cariJudul << '"' << " tidak ditemukan!" << endl;
    }
    clear();
}

int main(int argc, char **argv) {
	int pilih;
	do {
		menu();
		cout << "Masukkan Pilihan (1-7) : "; cin >> pilih;
		cin.ignore();
		if(pilih >= 1 && pilih <= 6) { 
			clear();
		}	
		
		switch(pilih) {
			case 1: 
				tambahFilm(); 
				break;
			case 2: 
				daftarFilm(); 
				break;
			case 3: 
				cariFilm(); 
				break;
			case 4: 
				urutkanFilm(); 
				break;
			case 5: 
				editFilm(); 
				break;
			case 6: 
				hapusFilm(); 
				break;
			case 7: 
				cout << "Program selesai" << endl; 
				break;
			default: 
				cout << "Pilihan tidak valid! Silahkan pilih antara (1-7)." << endl;
				clear();
				break;
		}
	} while(pilih != 7);
	return 0;
}
