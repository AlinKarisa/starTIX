#include "BookingQueue.h" // Menyertakan file header BookingQueue
#include <iostream>       // Menyertakan iostream untuk menampilkan isi antrean

// Konstruktor default: menginisialisasi antrean dalam keadaan kosong
BookingQueue::BookingQueue()
    : front(nullptr), // Pointer depan awal adalah nullptr
      rear(nullptr),  // Pointer belakang awal adalah nullptr
      size(0) {}      // Ukuran antrean awal adalah 0

// Destruktor: memastikan semua memori node antrean dibebaskan
BookingQueue::~BookingQueue() {
    clear(); // Memanggil fungsi clear() untuk membebaskan seluruh node
}

// Menambahkan booking baru ke ujung belakang antrean (prinsip FIFO)
void BookingQueue::enqueue(const Booking& booking) {
    BookingQueueNode* newNode = new BookingQueueNode(booking); // Mengalokasikan node antrean baru

    if (rear == nullptr) { // Jika antrean masih kosong
        front = newNode;   // Node baru menjadi elemen terdepan sekaligus terbelakang
        rear = newNode;    // Pointer rear menunjuk ke node baru
    } else {               // Jika antrean sudah berisi elemen
        rear->next = newNode; // Menyambungkan node belakang lama ke node baru
        rear = newNode;       // Memindahkan pointer rear ke node baru
    }

    size++; // Menambah jumlah transaksi di dalam antrean
}

// Mengambil dan menghapus elemen paling depan dari antrean (First In, First Out)
bool BookingQueue::dequeue(Booking& outBooking) {
    if (isEmpty()) {  // Jika antrean kosong, tidak ada elemen yang bisa dikeluarkan
        return false; // Mengembalikan false
    }

    BookingQueueNode* temp = front; // Menyimpan alamat node terdepan sementara
    outBooking = temp->data;        // Menyalin data transaksi terdepan ke parameter keluaran
    front = front->next;            // Memajukan pointer front ke node berikutnya

    if (front == nullptr) { // Jika setelah dequeue antrean menjadi kosong
        rear = nullptr;     // Pointer rear juga harus diatur menjadi nullptr
    }

    delete temp; // Membebaskan memori node yang baru dikeluarkan
    size--;      // Mengurangi jumlah transaksi dalam antrean
    return true; // Mengembalikan true menandakan dequeue berhasil
}

// Memeriksa apakah antrean tidak memiliki elemen
bool BookingQueue::isEmpty() const {
    return front == nullptr; // Antrean kosong apabila pointer front bernilai nullptr
}

// Menampilkan seluruh isi antrean booking dari depan (front) hingga belakang (rear)
void BookingQueue::displayQueue() const {
    if (isEmpty()) { // Memeriksa apakah antrean kosong
        std::cout << "Antrean booking sedang kosong.\n"; // Menampilkan keterangan kosong
        return;                                          // Keluar dari fungsi
    }

    std::cout << "=== ANTREAN BOOKING (FIFO) ===\n"; // Mencetak judul tampilan antrean
    BookingQueueNode* current = front;               // Memulai penelusuran dari elemen terdepan
    int posisi = 1;                                  // Nomor urut posisi dalam antrean

    while (current != nullptr) { // Menelusuri hingga akhir antrean
        std::cout << posisi << ". [" << current->data.bookingCode << "] "
                  << current->data.customerName << " - "
                  << current->data.movieTitle << " ("
                  << current->data.seatCount << " kursi)\n";
        current = current->next; // Berpindah ke node berikutnya dalam antrean
        posisi++;                // Menambah nomor urut
    }
}

// Mengembalikan jumlah transaksi yang sedang mengantre
int BookingQueue::getSize() const {
    return size; // Mengembalikan nilai atribut size
}

// Membebaskan seluruh node yang masih ada dalam antrean
void BookingQueue::clear() {
    BookingQueueNode* current = front; // Memulai dari node terdepan
    while (current != nullptr) {
        BookingQueueNode* nextNode = current->next; // Menyimpan alamat node berikutnya
        delete current;                             // Membebaskan memori node saat ini
        current = nextNode;                         // Pindah ke node berikutnya
    }
    front = nullptr; // Mereset pointer front
    rear = nullptr;  // Mereset pointer rear
    size = 0;        // Mereset ukuran antrean menjadi 0
}
