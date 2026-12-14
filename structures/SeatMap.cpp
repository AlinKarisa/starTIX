#include "SeatMap.h" // Menyertakan file header SeatMap
#include <cctype>    // Menyertakan fungsi std::toupper dan std::isalpha/isdigit
#include <iostream>  // Menyertakan pustaka iostream untuk menampilkan denah kursi

// Konstruktor default: memastikan pointer awal adalah nullptr dan ukuran 0
SeatMap::SeatMap()
    : seats(nullptr), // Mengatur pointer 2D seats ke nullptr agar aman saat dicek
      rows(0),        // Mengatur jumlah baris awal ke 0
      cols(0) {}      // Mengatur jumlah kolom awal ke 0

// Copy constructor: menyalin denah kursi secara mendalam (deep copy)
SeatMap::SeatMap(const SeatMap& other)
    : seats(nullptr), // Mengatur pointer seats awal ke nullptr sebelum menyalin
      rows(0),        // Mengatur baris awal ke 0
      cols(0) {       // Mengatur kolom awal ke 0
    copyFrom(other);  // Memanggil fungsi pembantu untuk mengalokasi dan menyalin isi kursi
}

// Copy assignment operator: membebaskan memori lama lalu menyalin isi dari objek lain
SeatMap& SeatMap::operator=(const SeatMap& other) {
    if (this != &other) {    // Memastikan tidak menyalin objek ke dirinya sendiri (self-assignment)
        releaseResources();  // Membebaskan memori dynamic 2D array lama terlebih dahulu
        copyFrom(other);     // Menyalin data dan mengalokasikan memori baru dari objek sumber
    }
    return *this;            // Mengembalikan referensi objek saat ini
}

// Destruktor: memastikan semua memori yang dialokasikan dibebaskan saat objek dihancurkan
SeatMap::~SeatMap() {
    releaseResources(); // Memanggil fungsi pembebasan memori dynamic 2D array
}

// Fungsi pembantu internal untuk melakukan deep copy dari SeatMap sumber
void SeatMap::copyFrom(const SeatMap& other) {
    // Jika objek sumber tidak memiliki data kursi, biarkan objek ini kosong
    if (other.seats == nullptr || other.rows <= 0 || other.cols <= 0) {
        seats = nullptr; // Mengatur pointer seats menjadi nullptr
        rows = 0;        // Mengatur baris menjadi 0
        cols = 0;        // Mengatur kolom menjadi 0
        return;          // Keluar dari fungsi karena tidak ada yang perlu disalin
    }

    rows = other.rows;             // Menyalin jumlah baris dari objek sumber
    cols = other.cols;             // Menyalin jumlah kolom dari objek sumber
    seats = new char*[rows];       // Mengalokasikan array pointer sebanyak jumlah baris

    // Perulangan untuk mengalokasikan setiap baris dan menyalin nilai tiap kursi
    for (int r = 0; r < rows; r++) {
        seats[r] = new char[cols]; // Mengalokasikan array karakter untuk baris ke-r
        for (int c = 0; c < cols; c++) {
            seats[r][c] = other.seats[r][c]; // Menyalin status kursi ('O' atau 'X')
        }
    }
}

// Mengalokasikan dynamic 2D array (char**) dan mengisinya dengan kursi tersedia ('O')
void SeatMap::initializeSeats(int numRows, int numCols) {
    releaseResources(); // Membebaskan memori lama jika SeatMap pernah diinisialisasi sebelumnya

    // Memvalidasi agar jumlah baris dan kolom minimal 1 dan kolom maksimal 26 (A-Z)
    if (numRows <= 0 || numCols <= 0 || numCols > 26) {
        return; // Menghentikan inisialisasi jika ukuran tidak valid
    }

    rows = numRows;          // Menyimpan jumlah baris yang diminta
    cols = numCols;          // Menyimpan jumlah kolom yang diminta
    seats = new char*[rows]; // Mengalokasikan array pointer baris di memori heap

    // Perulangan untuk mengalokasikan setiap baris kolom dan mengisi status awal 'O'
    for (int r = 0; r < rows; r++) {
        seats[r] = new char[cols]; // Mengalokasikan array kolom untuk baris ke-r
        for (int c = 0; c < cols; c++) {
            seats[r][c] = 'O';     // Menandai setiap kursi awal sebagai 'O' (Available)
        }
    }
}

// Menampilkan denah kursi 2D ke layar console sesuai format pada design.md
void SeatMap::displaySeats() const {
    // Memeriksa apakah denah kursi sudah diinisialisasi
    if (seats == nullptr || rows <= 0 || cols <= 0) {
        std::cout << "Denah kursi belum tersedia.\n"; // Menampilkan pesan jika denah kosong
        return;                                       // Keluar dari fungsi
    }

    std::cout << "\n          [ LAYAR BIOSKOP ]\n"; // Menampilkan penanda posisi layar bioskop
    std::cout << "      ";                          // Memberi spasi awal agar sejajar dengan header kolom

    // Perulangan untuk mencetak huruf kolom (A, B, C, dst.)
    for (int c = 0; c < cols; c++) {
        char colLetter = static_cast<char>('A' + c); // Menghitung huruf kolom dari kode ASCII 'A'
        std::cout << colLetter << " ";               // Mencetak huruf kolom diikuti spasi
    }
    std::cout << "\n"; // Pindah ke baris baru setelah header kolom

    // Perulangan untuk mencetak setiap baris kursi beserta nomor barisnya
    for (int r = 0; r < rows; r++) {
        std::cout << (r + 1); // Mencetak nomor baris (dimulai dari 1)
        if (r + 1 < 10) {     // Jika nomor baris 1 digit, beri 5 spasi agar sejajar
            std::cout << "     ";
        } else {              // Jika nomor baris 2 digit, beri 4 spasi agar tetap rapi
            std::cout << "    ";
        }

        // Perulangan untuk mencetak status setiap kursi pada baris ke-r
        for (int c = 0; c < cols; c++) {
            std::cout << seats[r][c] << " "; // Mencetak 'O' atau 'X' diikuti spasi
        }
        std::cout << "\n"; // Pindah ke baris baru setelah selesai satu baris kursi
    }

    // Menampilkan keterangan simbol denah kursi
    std::cout << "\nKeterangan: O = Available (Tersedia), X = Booked (Terpesan)\n";
    std::cout << "Contoh kode kursi: A1 (Kolom A, Baris 1)\n";
}

// Memeriksa apakah indeks kursi berada dalam batas array dan masih berstatus 'O'
bool SeatMap::isSeatAvailable(int row, int col) const {
    if (seats == nullptr) {                       // Memeriksa apakah memori kursi ada
        return false;                             // Mengembalikan false jika denah belum dialokasikan
    }
    if (row < 0 || row >= rows || col < 0 || col >= cols) { // Memeriksa batas indeks baris & kolom
        return false;                             // Mengembalikan false jika di luar jangkauan
    }
    return seats[row][col] == 'O';                // Mengembalikan true hanya jika kursi masih 'O'
}

// Memvalidasi seluruh kursi terpilih terlebih dahulu, lalu menandainya menjadi 'X' jika semua valid
bool SeatMap::reserveSeats(const int rowsIdx[], const int colsIdx[], int count) {
    if (seats == nullptr || count <= 0) { // Memeriksa apakah denah valid dan jumlah kursi > 0
        return false;                     // Menolak jika tidak ada kursi yang dipesan
    }

    // Tahap 1: Validasi seluruh kursi sebelum mengubah status satu kursi pun
    for (int i = 0; i < count; i++) {
        if (!isSeatAvailable(rowsIdx[i], colsIdx[i])) { // Jika salah satu kursi tidak tersedia
            return false;                               // Langsung tolak seluruh transaksi
        }

        // Memeriksa agar tidak ada kursi duplikat dalam satu daftar pemesanan
        for (int j = i + 1; j < count; j++) {
            if (rowsIdx[i] == rowsIdx[j] && colsIdx[i] == colsIdx[j]) { // Jika ada kursi kembar
                return false;                                           // Tolak seluruh transaksi
            }
        }
    }

    // Tahap 2: Karena semua kursi dipastikan valid dan tersedia, tandai seluruhnya menjadi 'X'
    for (int i = 0; i < count; i++) {
        seats[rowsIdx[i]][colsIdx[i]] = 'X'; // Mengubah status kursi menjadi 'X' (Booked)
    }

    return true; // Mengembalikan true menandakan seluruh kursi berhasil dipesan
}

// Membebaskan seluruh memori dynamic 2D array agar tidak terjadi memory leak
void SeatMap::releaseResources() {
    if (seats != nullptr) {            // Hanya membebaskan jika pointer seats tidak null
        for (int r = 0; r < rows; r++) {
            delete[] seats[r];         // Membebaskan array kolom untuk setiap baris ke-r
            seats[r] = nullptr;        // Mengatur pointer baris ke nullptr
        }
        delete[] seats;                // Membebaskan array pointer baris utama
        seats = nullptr;               // Mengatur pointer utama ke nullptr
    }
    rows = 0; // Mereset jumlah baris menjadi 0
    cols = 0; // Mereset jumlah kolom menjadi 0
}

// Mengonversi label kursi dari input pengguna (misal "A1" atau "1A") ke indeks baris & kolom
bool SeatMap::parseSeatLabel(const std::string& label, int& rowOut, int& colOut) const {
    if (label.length() < 2) { // Label minimal terdiri dari 1 huruf dan 1 angka
        return false;         // Mengembalikan false jika terlalu pendek
    }

    std::string cleaned = ""; // Menampung label tanpa spasi
    for (size_t i = 0; i < label.length(); i++) {
        if (label[i] != ' ' && label[i] != '\t') { // Mengabaikan spasi/tab
            cleaned += static_cast<char>(std::toupper(static_cast<unsigned char>(label[i]))); // Ubah ke huruf besar
        }
    }

    if (cleaned.length() < 2) { // Memeriksa kembali panjang setelah spasi dihapus
        return false;           // Mengembalikan false jika tidak valid
    }

    int parsedRow = -1; // Menyimpan hasil parsing baris
    int parsedCol = -1; // Menyimpan hasil parsing kolom

    // Mendukung format Huruf-Angka seperti "A1" atau "B10"
    if (std::isalpha(static_cast<unsigned char>(cleaned[0]))) {
        parsedCol = cleaned[0] - 'A'; // Menghitung indeks kolom dari huruf pertama
        std::string numPart = cleaned.substr(1); // Mengambil bagian angka setelah huruf
        for (size_t i = 0; i < numPart.length(); i++) {
            if (!std::isdigit(static_cast<unsigned char>(numPart[i]))) { // Pastikan semua digit
                return false; // Tolak jika mengandung karakter non-angka
            }
        }
        parsedRow = std::stoi(numPart) - 1; // Mengubah nomor baris (1-based) ke indeks (0-based)
    }
    // Mendukung format Angka-Huruf seperti "1A" atau "10B"
    else if (std::isalpha(static_cast<unsigned char>(cleaned[cleaned.length() - 1]))) {
        parsedCol = cleaned[cleaned.length() - 1] - 'A'; // Mengambil huruf di karakter terakhir
        std::string numPart = cleaned.substr(0, cleaned.length() - 1); // Mengambil bagian angka
        for (size_t i = 0; i < numPart.length(); i++) {
            if (!std::isdigit(static_cast<unsigned char>(numPart[i]))) { // Pastikan semua digit
                return false; // Tolak jika bukan angka
            }
        }
        parsedRow = std::stoi(numPart) - 1; // Mengubah nomor baris ke indeks 0-based
    } else {
        return false; // Format tidak dikenali
    }

    // Memastikan indeks baris dan kolom berada dalam ukuran denah kursi
    if (parsedRow < 0 || parsedRow >= rows || parsedCol < 0 || parsedCol >= cols) {
        return false; // Mengembalikan false jika di luar batas denah
    }

    rowOut = parsedRow; // Menyimpan indeks baris ke parameter keluaran
    colOut = parsedCol; // Menyimpan indeks kolom ke parameter keluaran
    return true;        // Parsing berhasil
}

// Mengubah indeks baris dan kolom menjadi label kursi standar seperti "A1"
std::string SeatMap::formatSeatLabel(int row, int col) const {
    char colLetter = static_cast<char>('A' + col); // Mengubah indeks kolom menjadi huruf
    return std::string(1, colLetter) + std::to_string(row + 1); // Menggabungkan huruf kolom dan nomor baris
}

// Mengembalikan jumlah baris pada denah kursi
int SeatMap::getRows() const {
    return rows; // Mengembalikan nilai atribut rows
}

// Mengembalikan jumlah kolom pada denah kursi
int SeatMap::getCols() const {
    return cols; // Mengembalikan nilai atribut cols
}

// Menghitung total kursi yang masih tersedia ('O') pada denah kursi
int SeatMap::countAvailableSeats() const {
    if (seats == nullptr) { // Jika denah kosong
        return 0;           // Jumlah kursi tersedia adalah 0
    }
    int available = 0; // Penghitung kursi tersedia
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (seats[r][c] == 'O') { // Memeriksa apakah kursi masih tersedia
                available++;          // Menambah penghitung jika tersedia
            }
        }
    }
    return available; // Mengembalikan total kursi tersedia
}
