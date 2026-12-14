#include "CustomerMenu.h"      // Menyertakan deklarasi CustomerMenu
#include "../utils/ConsoleUI.h" // Menyertakan utilitas tampilan CLI
#include "../utils/InputHelper.h" // Menyertakan utilitas pembacaan input tervalidasi
#include <iostream>             // Menyertakan pustaka iostream untuk output terminal
#include <string>               // Menyertakan pustaka string

namespace CustomerMenu {

// Menampilkan detail lengkap sebuah film ke layar terminal
static void printMovieDetail(const Movie& movie) {
    ConsoleUI::printHeader("DETAIL FILM"); // Mencetak judul bagian detail film
    std::cout << "ID Film   : " << movie.movieId << "\n";
    std::cout << "Judul     : " << movie.title << "\n";
    std::cout << "Genre     : " << movie.genre << "\n";
    std::cout << "Durasi    : " << movie.duration << " menit\n";
    std::cout << "Rating    : " << movie.rating << "\n";
    std::cout << "Sinopsis  : " << movie.synopsis << "\n";
    ConsoleUI::printSeparator(); // Mencetak garis pemisah penutup
}

// Fitur 1: Explore Movies - menampilkan seluruh film dari Single Linked List MovieList
static void handleExploreMovies(const MovieList& movieList) {
    ConsoleUI::printHeader("EXPLORE MOVIES"); // Judul fitur
    movieList.displayMovies();                // Menampilkan seluruh katalog film
}

// Fitur 2: Search Movie - mencari film berdasarkan ID (via MovieBST) atau judul (via MovieList)
static void handleSearchMovie(const MovieList& movieList, const MovieBST& movieBST) {
    ConsoleUI::printHeader("SEARCH MOVIE"); // Judul fitur

    if (movieList.isEmpty()) { // Memeriksa apakah katalog film kosong
        ConsoleUI::printInfo("Katalog film masih kosong."); // Menampilkan informasi kosong
        return; // Keluar dari fungsi
    }

    // Menampilkan pilihan metode pencarian
    std::cout << "1. Cari berdasarkan ID Film (Binary Search Tree)\n";
    std::cout << "2. Cari berdasarkan Judul Film\n";
    std::cout << "0. Kembali\n";
    int choice = InputHelper::readInt("Pilih metode pencarian: ", 0, 2); // Membaca pilihan

    if (choice == 1) { // Pencarian cepat berdasarkan ID menggunakan MovieBST
        int movieId = InputHelper::readInt("Masukkan ID Film: ", 1, 999999); // Membaca ID film
        Movie* found = movieBST.search(movieId); // Mencari film di struktur Binary Search Tree

        if (found != nullptr) { // Jika film ditemukan
            ConsoleUI::printSuccess("Film ditemukan melalui Binary Search Tree!");
            printMovieDetail(*found); // Menampilkan informasi lengkap film
        } else { // Jika tidak ditemukan
            ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
        }
    } else if (choice == 2) { // Pencarian berdasarkan kata kunci judul di MovieList
        std::string keyword = InputHelper::readNonEmptyLine("Masukkan kata kunci judul: ");
        int totalFound = movieList.searchMoviesByTitle(keyword); // Mencari judul yang cocok

        if (totalFound > 0) { // Jika ditemukan minimal 1 film
            ConsoleUI::printSuccess("Ditemukan " + std::to_string(totalFound) + " film yang cocok.");
        } else { // Jika tidak ada yang cocok
            ConsoleUI::printError("Tidak ada film dengan judul yang mengandung \"" + keyword + "\".");
        }
    }
}

// Fitur 3: View Movie Details - menampilkan detail lengkap dan sinopsis film berdasarkan ID
static void handleViewMovieDetails(const MovieList& movieList, const MovieBST& movieBST) {
    ConsoleUI::printHeader("VIEW MOVIE DETAILS"); // Judul fitur

    if (movieList.isEmpty()) { // Memeriksa apakah katalog film kosong
        ConsoleUI::printInfo("Katalog film masih kosong.");
        return;
    }

    movieList.displayMovies(); // Menampilkan daftar film agar Customer mudah melihat ID
    int movieId = InputHelper::readInt("Masukkan ID Film untuk melihat detail (0 untuk batal): ", 0, 999999);
    if (movieId == 0) { // Jika Customer membatalkan
        return;
    }

    Movie* found = movieBST.search(movieId); // Mencari film menggunakan MovieBST
    if (found == nullptr) {                  // Jika ID film tidak ditemukan
        ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
        return;
    }

    printMovieDetail(*found); // Menampilkan sinopsis, genre, durasi, rating, dan info film lainnya
}

// Fitur 4: View Showtimes - menampilkan jadwal tayang suatu film dari Multiple Linked List
static void handleViewShowtimes(const MovieList& movieList,
                                const MovieShowtimeList& showtimeList,
                                const MovieBST& movieBST) {
    ConsoleUI::printHeader("VIEW SHOWTIMES"); // Judul fitur

    if (movieList.isEmpty()) { // Memeriksa katalog kosong
        ConsoleUI::printInfo("Katalog film masih kosong.");
        return;
    }

    movieList.displayMovies(); // Menampilkan daftar film
    int movieId = InputHelper::readInt("Masukkan ID Film untuk melihat jadwal (0 untuk batal): ", 0, 999999);
    if (movieId == 0) { // Jika batal
        return;
    }

    Movie* movie = movieBST.search(movieId); // Memastikan film ada menggunakan MovieBST
    if (movie == nullptr) {                  // Jika tidak ditemukan
        ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
        return;
    }

    std::cout << "\nJadwal Tayang untuk: " << movie->title << " (ID: " << movie->movieId << ")\n";
    showtimeList.displayShowtimes(movieId); // Menampilkan jadwal dari Multiple Linked List
}

// Memproses antrean transaksi BookingQueue sesuai prinsip FIFO (First In, First Out)
void processBookingQueue(BookingQueue& bookingQueue,
                         MovieShowtimeList& showtimeList,
                         BookingHistory& bookingHistory) {
    if (bookingQueue.isEmpty()) { // Jika antrean kosong
        return;                   // Tidak ada yang diproses
    }

    ConsoleUI::printHeader("MEMPROSES ANTREAN BOOKING (FIFO)"); // Judul tahap pemrosesan
    bookingQueue.displayQueue(); // Menampilkan isi antrean sebelum diproses

    Booking currentBooking; // Variabel penampung transaksi yang dikeluarkan dari antrean
    // Langkah 9: Memproses setiap transaksi secara berurutan (FIFO) menggunakan dequeue()
    while (bookingQueue.dequeue(currentBooking)) {
        std::cout << "\nMemproses transaksi milik " << currentBooking.customerName << "...\n";

        // Memeriksa apakah kapasitas array BookingHistory sudah penuh
        if (bookingHistory.isFull()) {
            currentBooking.bookingStatus = "REJECTED"; // Menandai status ditolak
            ConsoleUI::printError("Booking ditolak: Kapasitas BookingHistory telah penuh.");
            continue; // Lanjut ke antrean berikutnya tanpa mengubah status kursi
        }

        // Mencari objek jadwal tayang tujuan berdasarkan movieId dan showtimeId
        Showtime* showtime = showtimeList.findShowtimeByMovie(currentBooking.movieId,
                                                              currentBooking.showtimeId);
        if (showtime == nullptr) { // Jika jadwal tidak ditemukan
            currentBooking.bookingStatus = "REJECTED"; // Menandai status ditolak
            ConsoleUI::printError("Booking ditolak: Jadwal tayang tidak ditemukan.");
            continue; // Tidak mengubah kursi apa pun
        }

        // Langkah 10 & 11: Validasi ulang seluruh kursi secara atomik.
        // Jika seluruh kursi tersedia, tandai seluruhnya sebagai 'X' (Booked).
        // Jika satu kursi saja sudah tidak tersedia, tolak seluruh transaksi tanpa mengubah kursi mana pun.
        bool reserved = showtime->seatMap.reserveSeats(currentBooking.seatRows,
                                                       currentBooking.seatCols,
                                                       currentBooking.seatCount);
        if (!reserved) { // Jika validasi ulang kursi gagal
            currentBooking.bookingStatus = "REJECTED"; // Menandai status ditolak
            ConsoleUI::printError("Booking ditolak: Salah satu atau lebih kursi sudah tidak tersedia.");
            ConsoleUI::printInfo("Tidak ada status kursi yang diubah dan transaksi tidak disimpan.");
            continue; // Lanjut ke antrean berikutnya
        }

        // Langkah 12: Menetapkan kode booking unik, status CONFIRMED, dan menyimpan ke BookingHistory
        currentBooking.bookingCode = bookingHistory.generateNextBookingCode(); // Membuat kode unik
        currentBooking.bookingStatus = "CONFIRMED";                            // Menandai transaksi berhasil

        if (bookingHistory.addBooking(currentBooking)) { // Menyimpan ke array BookingHistory
            // Langkah 13: Menampilkan kode booking dan ringkasan transaksi berhasil
            ConsoleUI::printSuccess("Booking BERHASIL diproses! Kode Booking Anda: " + currentBooking.bookingCode);
            bookingHistory.displayBookingDetail(currentBooking.bookingCode); // Menampilkan ringkasan lengkap
        } else {
            ConsoleUI::printError("Gagal menyimpan transaksi ke BookingHistory.");
        }
    }
}

// Fitur 5: Book Movie Ticket - menjalankan seluruh 13 langkah alur pemesanan tiket
static void handleBookMovieTicket(MovieList& movieList,
                                  MovieShowtimeList& showtimeList,
                                  MovieBST& movieBST,
                                  BookingQueue& bookingQueue,
                                  BookingHistory& bookingHistory) {
    ConsoleUI::printHeader("BOOK MOVIE TICKET"); // Judul fitur

    if (movieList.isEmpty()) { // Validasi katalog tidak kosong
        ConsoleUI::printInfo("Katalog film masih kosong. Pemesanan tidak dapat dilakukan.");
        return;
    }

    if (bookingHistory.isFull()) { // Validasi kapasitas penyimpanan riwayat transaksi
        ConsoleUI::printError("Kapasitas penyimpanan transaksi sudah penuh (" +
                              std::to_string(bookingHistory.getMaxCapacity()) + " transaksi).");
        return;
    }

    // Langkah 1: Customer memilih film
    movieList.displayMovies(); // Menampilkan katalog film
    int movieId = InputHelper::readInt("Masukkan ID Film yang ingin ditonton (0 untuk batal): ", 0, 999999);
    if (movieId == 0) { // Jika Customer membatalkan
        ConsoleUI::printInfo("Pemesanan dibatalkan.");
        return;
    }

    Movie* selectedMovie = movieBST.search(movieId); // Mencari film via MovieBST
    if (selectedMovie == nullptr) {                  // Jika ID film tidak valid
        ConsoleUI::printError("Film dengan ID " + std::to_string(movieId) + " tidak ditemukan.");
        return;
    }

    // Langkah 2: Customer memilih jadwal tayang
    if (!showtimeList.hasShowtimes(movieId)) { // Memeriksa apakah film punya jadwal
        ConsoleUI::printError("Film \"" + selectedMovie->title + "\" belum memiliki jadwal tayang.");
        return;
    }

    std::cout << "\nJadwal Tayang untuk " << selectedMovie->title << ":\n";
    showtimeList.displayShowtimes(movieId); // Menampilkan seluruh jadwal tayang milik film tersebut

    int showtimeId = InputHelper::readInt("Masukkan ID Jadwal yang dipilih (0 untuk batal): ", 0, 999999);
    if (showtimeId == 0) { // Jika batal
        ConsoleUI::printInfo("Pemesanan dibatalkan.");
        return;
    }

    Showtime* selectedShowtime = showtimeList.findShowtimeByMovie(movieId, showtimeId);
    if (selectedShowtime == nullptr) { // Jika jadwal tidak ditemukan pada film ini
        ConsoleUI::printError("ID Jadwal tidak ditemukan untuk film tersebut.");
        return;
    }

    // Memeriksa apakah masih ada kursi tersedia pada jadwal yang dipilih
    int availableSeats = selectedShowtime->seatMap.countAvailableSeats();
    if (availableSeats == 0) {
        ConsoleUI::printError("Maaf, seluruh kursi pada jadwal ini sudah penuh.");
        return;
    }

    // Langkah 3: Sistem menampilkan denah kursi
    selectedShowtime->seatMap.displaySeats();

    // Membaca nama Customer untuk dicatat pada transaksi
    std::string customerName = InputHelper::readNonEmptyLine("Masukkan nama Anda: ");

    // Menentukan batas jumlah kursi yang boleh dipilih (maksimal 5 dan tidak melebihi kursi kosong)
    int maxAllowed = MAX_SEATS_PER_BOOKING; // Batas maksimum per transaksi adalah 5
    if (availableSeats < maxAllowed) {      // Jika sisa kursi kurang dari 5
        maxAllowed = availableSeats;        // Sesuaikan batas dengan sisa kursi
    }

    int seatCount = InputHelper::readInt(
        "Jumlah kursi yang ingin dipesan (1 - " + std::to_string(maxAllowed) + "): ",
        1,
        maxAllowed
    );

    // Menyiapkan objek Booking baru
    Booking newBooking;                                      // Membuat struktur Booking sementara
    newBooking.bookingCode = "PENDING";                      // Kode resmi akan dibuat saat diproses FIFO
    newBooking.customerName = customerName;                  // Menyimpan nama pemesan
    newBooking.movieId = selectedMovie->movieId;             // Menyimpan ID film
    newBooking.movieTitle = selectedMovie->title;            // Menyimpan judul film
    newBooking.showtimeId = selectedShowtime->showtimeId;    // Menyimpan ID jadwal
    newBooking.studioId = selectedShowtime->studioId;        // Menyimpan nama studio
    newBooking.showDate = selectedShowtime->date;            // Menyimpan tanggal tayang
    newBooking.showTime = selectedShowtime->time;            // Menyimpan jam tayang
    newBooking.seatCount = seatCount;                        // Menyimpan jumlah kursi
    newBooking.bookingStatus = "PENDING";                    // Status awal menunggu antrean

    // Langkah 4 & 5: Customer memilih kursi dan sistem memvalidasi ketersediaan setiap kursi
    for (int i = 0; i < seatCount; i++) {
        while (true) { // Terus meminta hingga kursi ke-(i+1) valid dan tersedia
            std::string seatInput = InputHelper::readNonEmptyLine(
                "Pilih kode kursi ke-" + std::to_string(i + 1) + " (contoh A1): "
            );

            int rowIdx = -1; // Menampung hasil parsing baris
            int colIdx = -1; // Menampung hasil parsing kolom

            // Memvalidasi format dan jangkauan label kursi
            if (!selectedShowtime->seatMap.parseSeatLabel(seatInput, rowIdx, colIdx)) {
                ConsoleUI::printError("Format kursi tidak valid atau di luar denah. Contoh yang benar: A1, B2.");
                continue; // Ulangi input kursi ke-(i+1)
            }

            // Memvalidasi apakah kursi sudah dipesan ('X') pada SeatMap
            if (!selectedShowtime->seatMap.isSeatAvailable(rowIdx, colIdx)) {
                ConsoleUI::printError("Kursi " + selectedShowtime->seatMap.formatSeatLabel(rowIdx, colIdx) +
                                      " sudah dipesan (X). Silakan pilih kursi lain.");
                continue; // Ulangi input kursi ke-(i+1)
            }

            // Memvalidasi agar Customer tidak memilih kursi yang sama dua kali dalam satu transaksi
            bool isDuplicate = false; // Penanda duplikasi pilihan
            for (int j = 0; j < i; j++) {
                if (newBooking.seatRows[j] == rowIdx && newBooking.seatCols[j] == colIdx) {
                    isDuplicate = true; // Kursi sudah dipilih sebelumnya
                    break;
                }
            }
            if (isDuplicate) {
                ConsoleUI::printError("Kursi tersebut sudah Anda pilih sebelumnya. Pilih kursi yang berbeda.");
                continue; // Ulangi input kursi ke-(i+1)
            }

            // Menyimpan kursi yang valid ke dalam objek newBooking
            newBooking.seatRows[i] = rowIdx; // Simpan indeks baris
            newBooking.seatCols[i] = colIdx; // Simpan indeks kolom
            newBooking.seats[i] = selectedShowtime->seatMap.formatSeatLabel(rowIdx, colIdx); // Simpan label
            break; // Keluar dari loop validasi untuk kursi ke-(i+1)
        }
    }

    // Langkah 6: Sistem menghitung total harga
    newBooking.totalPrice = seatCount * selectedShowtime->ticketPrice;

    // Menampilkan ringkasan sebelum konfirmasi
    ConsoleUI::printHeader("RINGKASAN PEMESANAN");
    std::cout << "Nama Customer : " << newBooking.customerName << "\n";
    std::cout << "Film          : " << newBooking.movieTitle << "\n";
    std::cout << "Studio        : " << newBooking.studioId << "\n";
    std::cout << "Tanggal & Jam : " << newBooking.showDate << " | " << newBooking.showTime << "\n";
    std::cout << "Kursi Dipilih : ";
    for (int i = 0; i < newBooking.seatCount; i++) {
        std::cout << newBooking.seats[i];
        if (i < newBooking.seatCount - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
    std::cout << "Harga/Kursi   : Rp " << selectedShowtime->ticketPrice << "\n";
    std::cout << "Total Harga   : Rp " << newBooking.totalPrice << "\n";
    ConsoleUI::printSeparator();

    // Langkah 7: Customer mengonfirmasi booking
    if (!InputHelper::readYesNo("Konfirmasi pemesanan tiket ini? (y/n): ")) {
        ConsoleUI::printInfo("Pemesanan dibatalkan oleh Customer.");
        return; // Keluar tanpa memasukkan ke antrean
    }

    // Langkah 8: Booking masuk ke BookingQueue (Enqueue)
    bookingQueue.enqueue(newBooking);
    ConsoleUI::printInfo("Pemesanan telah dimasukkan ke BookingQueue.");

    // Langkah 9 s.d. 13: Memproses antrean menggunakan prinsip FIFO
    processBookingQueue(bookingQueue, showtimeList, bookingHistory);
}

// Fitur 6: My Bookings - menampilkan riwayat pemesanan Customer selama sesi berjalan
static void handleMyBookings(const BookingHistory& bookingHistory) {
    ConsoleUI::printHeader("MY BOOKINGS"); // Judul fitur

    if (bookingHistory.getCount() == 0) { // Jika belum ada transaksi sama sekali di sesi ini
        ConsoleUI::printInfo("Anda belum memiliki riwayat pemesanan pada sesi ini.");
        return;
    }

    std::string customerName = InputHelper::readNonEmptyLine("Masukkan nama Customer Anda: ");
    int matched = bookingHistory.displayCustomerBookings(customerName); // Menampilkan booking milik nama tsb

    if (matched == 0) { // Jika tidak ditemukan transaksi atas nama tersebut
        ConsoleUI::printInfo("Tidak ditemukan riwayat pemesanan atas nama \"" + customerName + "\".");
        return;
    }

    // Memberikan opsi untuk melihat detail transaksi tertentu milik Customer
    if (InputHelper::readYesNo("Ingin melihat detail salah satu booking Anda? (y/n): ")) {
        std::string code = InputHelper::readNonEmptyLine("Masukkan Kode Booking (contoh STX-0001): ");
        const Booking* found = bookingHistory.findBookingByCode(code); // Mencari kode booking

        if (found == nullptr) { // Jika kode tidak ditemukan
            ConsoleUI::printError("Kode booking \"" + code + "\" tidak ditemukan.");
            return;
        }

        // Memastikan Customer hanya melihat detail miliknya sendiri sesuai matriks hak akses design.md
        std::string foundNameLower = found->customerName;
        std::string inputNameLower = customerName;
        for (size_t i = 0; i < foundNameLower.length(); i++) {
            foundNameLower[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(foundNameLower[i])));
        }
        for (size_t i = 0; i < inputNameLower.length(); i++) {
            inputNameLower[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(inputNameLower[i])));
        }

        if (foundNameLower != inputNameLower) { // Jika kode booking bukan milik Customer ini
            ConsoleUI::printError("Akses ditolak: Kode booking tersebut bukan milik Anda.");
            return;
        }

        bookingHistory.displayBookingDetail(code); // Menampilkan detail lengkap transaksi milik Customer
    }
}

// Loop utama untuk Menu Customer sesuai struktur PRD.md bagian 4.2
void show(MovieList& movieList,
          MovieShowtimeList& showtimeList,
          MovieBST& movieBST,
          BookingQueue& bookingQueue,
          BookingHistory& bookingHistory) {
    int choice = -1; // Variabel penyimpan pilihan menu Customer

    while (choice != 0) { // Perulangan menu hingga Customer memilih 0 (Back)
        ConsoleUI::printHeader("MENU CUSTOMER");
        std::cout << "1. Explore Movies\n";
        std::cout << "2. Search Movie\n";
        std::cout << "3. View Movie Details\n";
        std::cout << "4. View Showtimes\n";
        std::cout << "5. Book Movie Ticket\n";
        std::cout << "6. My Bookings\n";
        std::cout << "0. Back\n";

        choice = InputHelper::readInt("Pilih menu: ", 0, 6); // Membaca input pilihan menu

        switch (choice) { // Menjalankan fitur sesuai pilihan pengguna
            case 1:
                handleExploreMovies(movieList); // Memanggil Explore Movies
                ConsoleUI::pauseScreen();       // Jeda layar
                break;
            case 2:
                handleSearchMovie(movieList, movieBST); // Memanggil Search Movie
                ConsoleUI::pauseScreen();               // Jeda layar
                break;
            case 3:
                handleViewMovieDetails(movieList, movieBST); // Memanggil View Movie Details
                ConsoleUI::pauseScreen();                    // Jeda layar
                break;
            case 4:
                handleViewShowtimes(movieList, showtimeList, movieBST); // Memanggil View Showtimes
                ConsoleUI::pauseScreen();                               // Jeda layar
                break;
            case 5:
                handleBookMovieTicket(movieList, showtimeList, movieBST, bookingQueue, bookingHistory);
                ConsoleUI::pauseScreen(); // Jeda layar
                break;
            case 6:
                handleMyBookings(bookingHistory); // Memanggil My Bookings
                ConsoleUI::pauseScreen();         // Jeda layar
                break;
            case 0:
                ConsoleUI::printInfo("Kembali ke Menu Utama..."); // Pesan kembali
                break;
            default:
                ConsoleUI::printError("Pilihan tidak valid."); // Penanganan pilihan tidak dikenal
                break;
        }
    }
}

} // Akhir namespace CustomerMenu
