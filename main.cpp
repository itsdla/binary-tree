#include <iostream>
#include <limits>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Node {
    int value;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int v) : value(v) {}
};

bool insert(Node*& root, int v) {
    if (!root) { root = new Node(v); return true; }
    if (v == root->value) return false;
    return insert(v < root->value ? root->left : root->right, v);
}

bool contains(const Node* root, int v) {
    if (!root) return false;
    if (v == root->value) return true;
    return contains(v < root->value ? root->left : root->right, v);
}

bool removeNode(Node*& root, int v) {
    if (!root) return false;
    if (v < root->value) return removeNode(root->left, v);
    if (v > root->value) return removeNode(root->right, v);
    if (root->left && root->right) {
        Node* m = root->right;
        while (m->left) m = m->left;
        root->value = m->value;
        return removeNode(root->right, m->value);
    }
    Node* old = root;
    root = root->left ? root->left : root->right;
    delete old;
    return true;
}

// Дерево повёрнуто набок: корень слева, правая ветка сверху
void print(const Node* root, const string& indent = "", char side = '-') {
    if (!root) return;
    print(root->right, indent + (side == 'L' ? "|   " : "    "), 'R');
    cout << indent << (side == 'R' ? "/-- " : side == 'L' ? "\\-- " : "--- ") << root->value << '\n';
    print(root->left, indent + (side == 'R' ? "|   " : "    "), 'L');
}

void inorder(const Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->value << ' ';
    inorder(root->right);
}

int height(const Node* root) {
    if (!root) return 0;
    int l = height(root->left), r = height(root->right);
    return 1 + (l > r ? l : r);
}

void clear(Node*& root) {
    if (!root) return;
    clear(root->left);
    clear(root->right);
    delete root;
    root = nullptr;
}

bool readInt(const string& prompt, int& x) {
    while (true) {
        cout << prompt;
        if (cin >> x) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Нужно целое число.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Node* root = nullptr;
    int cmd, v;
    while (readInt("\n1-добавить 2-удалить 3-найти 4-обход по возрастанию 5-высота 0-выход: ", cmd) && cmd != 0) {
        if (cmd >= 1 && cmd <= 3) {
            if (!readInt("Число: ", v)) break;
            if (cmd == 1 && !insert(root, v)) cout << "Уже есть.\n";
            if (cmd == 2 && !removeNode(root, v)) cout << "Не найдено.\n";
            if (cmd == 3) cout << (contains(root, v) ? "Найдено.\n" : "Не найдено.\n");
            if (cmd != 3) print(root);
        } else if (cmd == 4) {
            inorder(root);
            cout << '\n';
        } else if (cmd == 5) {
            cout << "Высота: " << height(root) << '\n';
        } else {
            cout << "Нет такой команды.\n";
        }
    }
    clear(root);
}
