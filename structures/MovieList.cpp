#include "MovieList.h" // Menyertakan deklarasi kelas MovieList
#include <cctype>      // Menyertakan std::tolower untuk pencarian judul tidak peka huruf besar/kecil
#include <iomanip>     // Menyertakan std::setw dan std::left untuk merapikan tampilan tabel
#include <iostream>    // Menyertakan pustaka iostream untuk output terminal

// Fungsi pembantu lokal untuk mengubah string menjadi huruf kecil seluruhnya
static std::string toLowerText(const std::string& text) {
    std::string result = text; // Menyalin string asli ke variabel hasil
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i]))); // Ubah tiap karakter
    }
    return result; // Mengembalikan string dalam huruf kecil
}

// Konstruktor default: menginisialisasi head menjadi nullptr dan jumlah film menjadi 0
MovieList::MovieList()
    : head(nullptr), // Belum ada node di dalam list
      count(0) {}    // Jumlah film awal adalah 0

// Destruktor: membebaskan seluruh memori node film saat program selesai
MovieList::~MovieList() {
    clear(); // Memanggil fungsi clear() untuk menghapus seluruh node
}

// Menambahkan film baru ke bagian akhir Single Linked List
bool MovieList::insertMovie(const Movie& movie) {
    // Memastikan movieId bersifat unik (belum ada di dalam list)
    if (findMovie(movie.movieId) != nullptr) {
        return false; // Menolak penambahan jika ID film sudah digunakan
    }

    MovieNode* newNode = new MovieNode(movie); // Mengalokasikan node baru di memori heap

    if (head == nullptr) { // Jika list masih kosong
        head = newNode;    // Node baru langsung menjadi node pertama (head)
    } else {               // Jika list sudah memiliki elemen
        MovieNode* current = head;          // Pointer penelusur dimulai dari head
        while (current->next != nullptr) {  // Menelusuri hingga mencapai node terakhir
            current = current->next;        // Berpindah ke node berikutnya
        }
        current->next = newNode;            // Menyambungkan node terakhir ke node baru
    }

    count++;     // Menambah penghitung jumlah film
    return true; // Mengembalikan true menandakan film berhasil ditambahkan
}

// Menampilkan seluruh film yang ada pada katalog secara berurutan dari head ke akhir list
void MovieList::displayMovies() const {
    if (head == nullptr) { // Memeriksa apakah katalog film kosong
        std::cout << "Katalog film masih kosong.\n"; // Menampilkan informasi kosong
        return;                                      // Keluar dari fungsi
    }

    // Mencetak garis dan header tabel katalog film
    std::cout << "-------------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(26) << "Judul"
              << std::setw(20) << "Genre"
              << std::setw(12) << "Durasi"
              << std::setw(12) << "Rating" << "\n";
    std::cout << "-------------------------------------------------------------------------------\n";

    MovieNode* current = head; // Pointer penelusur dimulai dari head
    while (current != nullptr) { // Perulangan selama belum mencapai akhir linked list
        std::cout << std::left
                  << std::setw(6) << current->data.movieId
                  << std::setw(26) << current->data.title
                  << std::setw(20) << current->data.genre
                  << std::setw(12) << (std::to_string(current->data.duration) + " mnt")
                  << std::setw(12) << current->data.rating << "\n";
        current = current->next; // Berpindah ke node film berikutnya
    }
    std::cout << "-------------------------------------------------------------------------------\n";
}

// Memperbarui data film yang cocok dengan movieId
bool MovieList::updateMovie(int movieId, const Movie& updatedMovie) {
    Movie* target = findMovie(movieId); // Mencari pointer data film yang ingin diubah
    if (target == nullptr) {            // Jika film tidak ditemukan
        return false;                   // Mengembalikan false
    }

    // Jika ID film ikut diubah, pastikan ID baru belum dipakai film lain
    if (updatedMovie.movieId != movieId && findMovie(updatedMovie.movieId) != nullptr) {
        return false; // Menolak perubahan karena ID baru duplikat
    }

    *target = updatedMovie; // Menimpa data film lama dengan data film yang baru
    return true;            // Mengembalikan true menandakan pembaruan berhasil
}

// Menghapus satu node film berdasarkan movieId dari Single Linked List
bool MovieList::deleteMovie(int movieId) {
    if (head == nullptr) { // Jika list kosong, tidak ada yang bisa dihapus
        return false;      // Mengembalikan false
    }

    // Kasus khusus: node yang akan dihapus adalah node pertama (head)
    if (head->data.movieId == movieId) {
        MovieNode* temp = head; // Menyimpan alamat node head lama sementara
        head = head->next;      // Memindahkan head ke node kedua
        delete temp;            // Membebaskan memori node lama
        count--;                // Mengurangi penghitung jumlah film
        return true;            // Penghapusan berhasil
    }

    // Kasus umum: mencari node sebelum node yang akan dihapus
    MovieNode* prev = head;       // Pointer node sebelumnya dimulai dari head
    MovieNode* curr = head->next; // Pointer node saat ini dimulai dari node kedua

    while (curr != nullptr) {                 // Menelusuri linked list hingga akhir
        if (curr->data.movieId == movieId) {  // Jika ditemukan node dengan ID yang cocok
            prev->next = curr->next;          // Menyambungkan node sebelumnya langsung ke node setelahnya
            delete curr;                      // Membebaskan memori node yang dihapus
            count--;                          // Mengurangi penghitung jumlah film
            return true;                      // Penghapusan berhasil
        }
        prev = curr;       // Memajukan pointer prev
        curr = curr->next; // Memajukan pointer curr
    }

    return false; // Mengembalikan false jika ID film tidak ditemukan
}

// Mencari film berdasarkan movieId secara linear di dalam Single Linked List
Movie* MovieList::findMovie(int movieId) const {
    MovieNode* current = head; // Memulai pencarian dari node head
    while (current != nullptr) { // Perulangan selama node masih ada
        if (current->data.movieId == movieId) { // Memeriksa kesamaan ID film
            return &(current->data);            // Mengembalikan alamat data Movie yang ditemukan
        }
        current = current->next; // Melanjutkan ke node berikutnya
    }
    return nullptr; // Mengembalikan nullptr jika tidak ditemukan
}

// Mencari film berdasarkan potongan judul (tidak membedakan huruf besar/kecil)
int MovieList::searchMoviesByTitle(const std::string& keyword) const {
    if (head == nullptr) { // Jika katalog kosong
        return 0;          // Tidak ada hasil
    }

    std::string lowerKeyword = toLowerText(keyword); // Mengubah kata kunci ke huruf kecil
    int foundCount = 0;                              // Penghitung jumlah film yang cocok
    MovieNode* current = head;                       // Pointer penelusur dimulai dari head

    while (current != nullptr) { // Menelusuri seluruh node film
        std::string lowerTitle = toLowerText(current->data.title); // Mengubah judul ke huruf kecil
        if (lowerTitle.find(lowerKeyword) != std::string::npos) {  // Jika kata kunci ada di dalam judul
            if (foundCount == 0) { // Mencetak header tabel hanya saat hasil pertama ditemukan
                std::cout << "-------------------------------------------------------------------------------\n";
                std::cout << std::left
                          << std::setw(6) << "ID"
                          << std::setw(26) << "Judul"
                          << std::setw(20) << "Genre"
                          << std::setw(12) << "Durasi"
                          << std::setw(12) << "Rating" << "\n";
                std::cout << "-------------------------------------------------------------------------------\n";
            }
            std::cout << std::left
                      << std::setw(6) << current->data.movieId
                      << std::setw(26) << current->data.title
                      << std::setw(20) << current->data.genre
                      << std::setw(12) << (std::to_string(current->data.duration) + " mnt")
                      << std::setw(12) << current->data.rating << "\n";
            foundCount++; // Menambah penghitung hasil ditemukan
        }
        current = current->next; // Berpindah ke node berikutnya
    }

    if (foundCount > 0) { // Menutup garis tabel jika ada minimal satu hasil
        std::cout << "-------------------------------------------------------------------------------\n";
    }
    return foundCount; // Mengembalikan jumlah film yang cocok
}

// Mengembalikan pointer head dari linked list
MovieNode* MovieList::getHead() const {
    return head; // Mengembalikan alamat node pertama
}

// Mengembalikan true jika linked list kosong
bool MovieList::isEmpty() const {
    return head == nullptr; // True apabila head bernilai nullptr
}

// Mengembalikan jumlah film saat ini
int MovieList::getCount() const {
    return count; // Mengembalikan nilai atribut count
}

// Menentukan ID film berikutnya agar selalu unik (ID terbesar + 1, mulai dari 101)
int MovieList::getNextMovieId() const {
    int maxId = 100;           // Nilai dasar ID film (film pertama akan bernomor 101)
    MovieNode* current = head; // Pointer penelusur dimulai dari head
    while (current != nullptr) {
        if (current->data.movieId > maxId) { // Membandingkan dengan ID terbesar sementara
            maxId = current->data.movieId;   // Memperbarui ID terbesar
        }
        current = current->next; // Berpindah ke node berikutnya
    }
    return maxId + 1; // Mengembalikan ID unik berikutnya
}

// Membebaskan seluruh node yang dialokasikan di memori heap
void MovieList::clear() {
    MovieNode* current = head; // Pointer penelusur dimulai dari head
    while (current != nullptr) {
        MovieNode* nextNode = current->next; // Menyimpan alamat node berikutnya sebelum dihapus
        delete current;                      // Membebaskan memori node saat ini
        current = nextNode;                  // Berpindah ke node berikutnya
    }
    head = nullptr; // Mengatur head kembali ke nullptr
    count = 0;      // Mereset jumlah film menjadi 0
}
