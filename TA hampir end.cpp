#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Node {
    int harga;
    string nama;
    Node* left;
    Node* right;
    Node(int h, string n) : harga(h), nama(n), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int harga, string nama) {
    if (!root) return new Node(harga, nama);
    if (harga < root->harga)
        root->left = insertNode(root->left, harga, nama);
    else if (harga > root->harga)
        root->right = insertNode(root->right, harga, nama);
    else
        cout << "Harga sudah ada, data diabaikan.\n";
    return root;
}

bool searchNode(Node* root, int harga) {
    if (!root) return false;
    if (root->harga == harga) return true;
    if (harga < root->harga) return searchNode(root->left, harga);
    return searchNode(root->right, harga);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->harga << " : " << root->nama << "\n";
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->harga << " : " << root->nama << "\n";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->harga << " : " << root->nama << "\n";
}

int findMin(Node* root) {
    if (!root) return -1;
    while (root->left) root = root->left;
    return root->harga;
}

int findMax(Node* root) {
    if (!root) return -1;
    while (root->right) root = root->right;
    return root->harga;
}

int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

long long sumNodes(Node* root) {
    if (!root) return 0;
    return root->harga + sumNodes(root->left) + sumNodes(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih;
    int harga;
    string nama;

    do {
        cout << "\n=== Program Data Harga Barang (BST) ===\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Cari Barang (berdasarkan harga)\n";
        cout << "3. Tampilkan Barang (Inorder)\n";
        cout << "4. Preorder\n";
        cout << "5. Postorder\n";
        cout << "6. Harga Termurah\n";
        cout << "7. Harga Termahal\n";
        cout << "8. Jumlah Barang\n";
        cout << "9. Total Harga Semua Barang\n";
        cout << "10. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan nama barang: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, nama);
            cout << "Masukkan harga: ";
            cin >> harga;
            root = insertNode(root, harga, nama);
        } 
        else if (pilih == 2) {
            cout << "Masukkan harga yang dicari: ";
            cin >> harga;
            if (searchNode(root, harga))
                cout << "Barang dengan harga " << harga << " ditemukan.\n";
            else
                cout << "Barang dengan harga " << harga << " tidak ditemukan.\n";
        } 
        else if (pilih == 3) {
            cout << "\n-- Daftar Barang (Urut Harga Naik) --\n";
            inorder(root);
        } 
        else if (pilih == 4) {
            cout << "\n-- Preorder Traversal --\n";
            preorder(root);
        } 
        else if (pilih == 5) {
            cout << "\n-- Postorder Traversal --\n";
            postorder(root);
        } 
        else if (pilih == 6) {
            int minHarga = findMin(root);
            if (minHarga == -1) cout << "Belum ada data.\n";
            else cout << "Harga termurah: " << minHarga << "\n";
        } 
        else if (pilih == 7) {
            int maxHarga = findMax(root);
            if (maxHarga == -1) cout << "Belum ada data.\n";
            else cout << "Harga termahal: " << maxHarga << "\n";
        } 
        else if (pilih == 8) {
            cout << "Jumlah barang: " << countNodes(root) << "\n";
        } 
        else if (pilih == 9) {
            cout << "Total seluruh harga: " << sumNodes(root) << "\n";
        } 
        else if (pilih == 10) {
            cout << "Keluar dari program.\n";
        } 
        else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 10);

    return 0;
}
