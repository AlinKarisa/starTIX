#ifndef MOVIEBST_H // Penjaga header agar MovieBST.h tidak disertakan berulang kali
#define MOVIEBST_H // Mendefinisikan makro MOVIEBST_H

#include "../models/Movie.h" // Menyertakan struktur model Movie
#include "MovieList.h"       // Menyertakan MovieList agar BST dapat dibangun ulang dari katalog utama

// Node untuk Binary Search Tree (BST) yang menyimpan data film dan dua pointer anak
struct MovieBSTNode {
    Movie data;          // Menyimpan salinan data film untuk indeks pencarian
    MovieBSTNode* left;  // Pointer ke subtree kiri (berisi film dengan movieId lebih kecil)
    MovieBSTNode* right; // Pointer ke subtree kanan (berisi film dengan movieId lebih besar)

    // Konstruktor node BST
    MovieBSTNode(const Movie& movie)
        : data(movie),   // Menyalin data film ke dalam node
          left(nullptr), // Subtree kiri awal kosong
          right(nullptr) {} // Subtree kanan awal kosong
};

// Kelas Binary Search Tree (BST) untuk pencarian film secara cepat berdasarkan movieId
class MovieBST {
private:
    MovieBSTNode* root; // Pointer yang menunjuk ke akar (root) dari Binary Search Tree

    // Fungsi rekursif untuk menyisipkan node film ke posisi yang tepat di dalam BST
    MovieBSTNode* insertNode(MovieBSTNode* node, const Movie& movie);

    // Fungsi rekursif untuk mencari node film berdasarkan movieId
    MovieBSTNode* searchNode(MovieBSTNode* node, int movieId) const;

    // Fungsi rekursif untuk menghapus node berdasarkan movieId dari BST
    MovieBSTNode* deleteNode(MovieBSTNode* node, int movieId);

    // Fungsi pembantu untuk mencari node dengan nilai movieId terkecil pada subtree kanan
    MovieBSTNode* findMinNode(MovieBSTNode* node) const;

    // Fungsi rekursif untuk menelusuri dan mencetak film secara terurut menaik (Inorder)
    void inorderHelper(MovieBSTNode* node) const;

    // Fungsi rekursif (postorder) untuk membebaskan seluruh memori node BST
    void clearHelper(MovieBSTNode* node);

public:
    // Konstruktor default untuk membuat BST kosong
    MovieBST();

    // Destruktor untuk membebaskan seluruh node BST saat objek dihancurkan
    ~MovieBST();

    // Menyisipkan data film ke dalam Binary Search Tree
    void insert(const Movie& movie);

    // Mencari film berdasarkan movieId menggunakan BST dan mengembalikan pointer Movie (atau nullptr)
    Movie* search(int movieId) const;

    // Menghapus film dari BST berdasarkan movieId
    void remove(int movieId);

    // Menampilkan seluruh film dalam BST secara terurut berdasarkan movieId (Inorder Traversal)
    void inorderTraversal() const;

    // Membebaskan seluruh node yang ada pada BST
    void clearTree();

    // Membangun ulang seluruh indeks BST dari katalog utama MovieList agar selalu sinkron
    void rebuildFromList(const MovieList& movieList);
};

#endif // Akhir dari penjaga header MOVIEBST_H
