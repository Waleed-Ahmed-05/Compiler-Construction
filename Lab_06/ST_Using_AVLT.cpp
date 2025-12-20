#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Symbol {
    string identifier;
    string type;
    string scope;
    int lineNo;
};

class AVLNode {
public:
    Symbol data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Symbol s) {
        data = s;
        left = right = nullptr;
        height = 1;
    }
};

class SymbolTable {
private:
    AVLNode* root;


    int height(AVLNode* node) {
        return node ? node->height : 0;
    }

    int balanceFactor(AVLNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    AVLNode* insert(AVLNode* node, Symbol s) {
        if (!node)
            return new AVLNode(s);

        if (s.identifier < node->data.identifier)
            node->left = insert(node->left, s);
        else if (s.identifier > node->data.identifier)
            node->right = insert(node->right, s);
        else
            return node;

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        if (balance > 1 && s.identifier < node->left->data.identifier)
            return rightRotate(node);

        if (balance < -1 && s.identifier > node->right->data.identifier)
            return leftRotate(node);

        if (balance > 1 && s.identifier > node->left->data.identifier) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && s.identifier < node->right->data.identifier) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* minValueNode(AVLNode* node) {
        AVLNode* current = node;
        while (current->left)
            current = current->left;
        return current;
    }

    AVLNode* deleteNode(AVLNode* node, string id) {
        if (!node)
            return node;

        if (id < node->data.identifier)
            node->left = deleteNode(node->left, id);
        else if (id > node->data.identifier)
            node->right = deleteNode(node->right, id);
        else {
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }

            AVLNode* temp = minValueNode(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.identifier);
        }

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = balanceFactor(node);

        if (balance > 1 && balanceFactor(node->left) >= 0)
            return rightRotate(node);

        if (balance > 1 && balanceFactor(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && balanceFactor(node->right) <= 0)
            return leftRotate(node);

        if (balance < -1 && balanceFactor(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* search(AVLNode* node, string id) {
        if (!node || node->data.identifier == id)
            return node;
        if (id < node->data.identifier)
            return search(node->left, id);
        return search(node->right, id);
    }

    void inorder(AVLNode* node) {
        if (node) {
            inorder(node->left);
            cout << "Identifier: " << node->data.identifier
                 << " | Type: " << node->data.type
                 << " | Scope: " << node->data.scope
                 << " | Line: " << node->data.lineNo << endl;
            inorder(node->right);
        }
    }

    void freeTree(AVLNode* node) {
        if (node) {
            freeTree(node->left);
            freeTree(node->right);
            delete node;
        }
    }

public:
    SymbolTable() {
        allocate();
    }

    void allocate() {
        root = nullptr;
        cout << "Symbol Table Allocated (Empty)\n";
    }

    void free() {
        freeTree(root);
        root = nullptr;
        cout << "Symbol Table Freed\n";
    }

    void insert(string id, string type, string scope, int line) {
        Symbol s{ id, type, scope, line };
        root = insert(root, s);
    }

    void deleteSymbol(string id) {
        root = deleteNode(root, id);
    }

    void lookup(string id) {
        AVLNode* result = search(root, id);
        if (result) {
            cout << "FOUND -> "
                 << result->data.identifier << ", "
                 << result->data.type << ", "
                 << result->data.scope << ", "
                 << result->data.lineNo << endl;
        } else {
            cout << "Identifier NOT FOUND\n";
        }
    }

    void set_attribute(string id, string type, string scope, int line) {
        AVLNode* node = search(root, id);
        if (node) {
            node->data.type = type;
            node->data.scope = scope;
            node->data.lineNo = line;
            cout << "Attributes updated for " << id << endl;
        } else {
            cout << "Identifier NOT FOUND\n";
        }
    }

    void get_attribute(string id) {
        lookup(id);
    }

    void display() {
        cout << "\n------ SYMBOL TABLE (Inorder Traversal) ------\n";
        inorder(root);
        cout << "---------------------------------------------\n";
    }
};

int main() 
{
    SymbolTable st;

    st.insert("count", "int", "global", 2);
    st.insert("if", "keyword", "local", 4);
    st.insert("sum", "float", "local", 10);

    st.display();

    st.lookup("if");
    st.set_attribute("sum", "double", "local", 12);
    st.get_attribute("sum");

    st.deleteSymbol("if");
    st.display();

    st.free();

    st.display();

    return 0;
}
