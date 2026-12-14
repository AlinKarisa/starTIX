#include "MovieBST.h" // Menyertakan deklarasi kelas MovieBST
#include <iomanip>    // Menyertakan std::setw dan std::left untuk tampilan inorder
#include <iostream>   // Menyertakan iostream untuk mencetak hasil traversal

// Konstruktor default: menginisialisasi akar BST menjadi nullptr
MovieBST::MovieBST()
    : root(nullptr) {} // Awalnya pohon BST kosong

// Destruktor: memastikan seluruh node BST dibebaskan dari memori heap
MovieBST::~MovieBST() {
    clearTree(); // Memanggil clearTree() untuk menghapus semua node
}

// Fungsi rekursif untuk menyisipkan film ke BST berdasarkan aturan nilai movieId
MovieBSTNode* MovieBST::insertNode(MovieBSTNode* node, const Movie& movie) {
    if (node == nullptr) {               // Basis rekursi: posisi kosong ditemukan
        return new MovieBSTNode(movie);  // Buat node baru dan kembalikan alamatnya
    }

    if (movie.movieId < node->data.movieId) {               // Jika ID lebih kecil dari node saat ini
        node->left = insertNode(node->left, movie);         // Sisipkan ke subtree kiri
    } else if (movie.movieId > node->data.movieId) {        // Jika ID lebih besar dari node saat ini
        node->right = insertNode(node->right, movie);       // Sisipkan ke subtree kanan
    } else {                                                // Jika ID sama
        node->data = movie;                                 // Perbarui data film pada node tersebut
    }

    return node; // Kembalikan pointer node saat ini
}

// Fungsi rekursif untuk mencari node dengan movieId tertentu secara efisien
MovieBSTNode* MovieBST::searchNode(MovieBSTNode* node, int movieId) const {
    if (node == nullptr || node->data.movieId == movieId) { // Basis: tidak ketemu atau langsung ketemu
        return node;                                        // Kembalikan node (atau nullptr)
    }

    if (movieId < node->data.movieId) {          // Jika ID yang dicari lebih kecil
        return searchNode(node->left, movieId);  // Lanjutkan pencarian ke subtree kiri
    }
    return searchNode(node->right, movieId);     // Jika lebih besar, cari ke subtree kanan
}

// Mencari node paling kiri (nilai movieId terkecil) di dalam sebuah subtree
MovieBSTNode* MovieBST::findMinNode(MovieBSTNode* node) const {
    MovieBSTNode* current = node;         // Mulai dari akar subtree
    while (current != nullptr && current->left != nullptr) { // Terus bergerak ke kiri
        current = current->left;          // Berpindah ke anak kiri
    }
    return current; // Mengembalikan node dengan ID terkecil
}

// Fungsi rekursif untuk menghapus node berdasarkan movieId dari BST
MovieBSTNode* MovieBST::deleteNode(MovieBSTNode* node, int movieId) {
    if (node == nullptr) { // Basis rekursi: node tidak ditemukan
        return nullptr;    // Kembalikan nullptr
    }

    if (movieId < node->data.movieId) {               // Jika ID target lebih kecil
        node->left = deleteNode(node->left, movieId); // Hapus pada subtree kiri
    } else if (movieId > node->data.movieId) {        // Jika ID target lebih besar
        node->right = deleteNode(node->right, movieId); // Hapus pada subtree kanan
    } else {
        // Node yang akan dihapus ditemukan
        if (node->left == nullptr) {           // Kasus 1 & 2: tidak punya anak kiri (0 atau 1 anak kanan)
            MovieBSTNode* temp = node->right;  // Simpan anak kanan
            delete node;                       // Bebaskan node saat ini
            return temp;                       // Gantikan posisi dengan anak kanan
        } else if (node->right == nullptr) {   // Kasus 2: hanya punya anak kiri
            MovieBSTNode* temp = node->left;   // Simpan anak kiri
            delete node;                       // Bebaskan node saat ini
            return temp;                       // Gantikan posisi dengan anak kiri
        }

        // Kasus 3: node memiliki dua anak (kiri dan kanan)
        MovieBSTNode* successor = findMinNode(node->right); // Cari pengganti terkecil di subtree kanan
        node->data = successor->data;                       // Salin data successor ke node saat ini
        node->right = deleteNode(node->right, successor->data.movieId); // Hapus node successor asli
    }

    return node; // Kembalikan pointer node yang telah diperbarui
}

// Fungsi rekursif Inorder Traversal (Kiri -> Akar -> Kanan) menghasilkan urutan ID menaik
void MovieBST::inorderHelper(MovieBSTNode* node) const {
    if (node == nullptr) { // Basis rekursi: subtree kosong
        return;            // Tidak ada yang dicetak
    }

    inorderHelper(node->left); // Kunjungi seluruh subtree kiri terlebih dahulu

    // Cetak informasi film pada node saat ini
    std::cout << std::left
              << std::setw(6) << node->data.movieId
              << std::setw(26) << node->data.title
              << std::setw(20) << node->data.genre
              << std::setw(12) << (std::to_string(node->data.duration) + " mnt")
              << std::setw(12) << node->data.rating << "\n";

    inorderHelper(node->right); // Kunjungi seluruh subtree kanan berikutnya
}

// Fungsi rekursif Postorder untuk membebaskan memori seluruh node BST dari bawah ke atas
void MovieBST::clearHelper(MovieBSTNode* node) {
    if (node == nullptr) { // Basis rekursi: subtree kosong
        return;            // Berhenti
    }

    clearHelper(node->left);  // Bebaskan seluruh subtree kiri terlebih dahulu
    clearHelper(node->right); // Bebaskan seluruh subtree kanan berikutnya
    delete node;              // Bebaskan memori node saat ini
}

// Antarmuka publik untuk menyisipkan film ke BST
void MovieBST::insert(const Movie& movie) {
    root = insertNode(root, movie); // Memanggil fungsi rekursif mulai dari root
}

// Antarmuka publik untuk mencari film berdasarkan movieId di BST
Movie* MovieBST::search(int movieId) const {
    MovieBSTNode* found = searchNode(root, movieId); // Mencari node mulai dari root
    if (found != nullptr) {                          // Jika node ditemukan
        return &(found->data);                       // Kembalikan alamat data Movie
    }
    return nullptr; // Kembalikan nullptr jika tidak ditemukan
}

// Antarmuka publik untuk menghapus film berdasarkan movieId dari BST
void MovieBST::remove(int movieId) {
    root = deleteNode(root, movieId); // Memanggil fungsi hapus rekursif mulai dari root
}

// Menampilkan seluruh isi BST secara terurut menaik berdasarkan movieId
void MovieBST::inorderTraversal() const {
    if (root == nullptr) { // Memeriksa apakah pohon BST kosong
        std::cout << "Indeks BST film masih kosong.\n"; // Pesan jika kosong
        return; // Keluar dari fungsi
    }

    std::cout << "-------------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(26) << "Judul"
              << std::setw(20) << "Genre"
              << std::setw(12) << "Durasi"
              << std::setw(12) << "Rating" << "\n";
    std::cout << "-------------------------------------------------------------------------------\n";

    inorderHelper(root); // Menjalankan traversal inorder mulai dari root

    std::cout << "-------------------------------------------------------------------------------\n";
}

// Menghapus seluruh node BST dan mengatur root kembali menjadi nullptr
void MovieBST::clearTree() {
    clearHelper(root); // Membebaskan seluruh node secara rekursif
    root = nullptr;    // Mereset pointer root ke nullptr
}

// Membangun ulang seluruh BST dari katalog utama MovieList agar data selalu sinkron
void MovieBST::rebuildFromList(const MovieList& movieList) {
    clearTree(); // Hapus seluruh node BST lama terlebih dahulu

    MovieNode* current = movieList.getHead(); // Mulai menelusuri katalog utama MovieList dari head
    while (current != nullptr) {              // Selama masih ada film di MovieList
        insert(current->data);                // Sisipkan setiap film ke dalam BST
        current = current->next;              // Pindah ke node film berikutnya
    }
}
