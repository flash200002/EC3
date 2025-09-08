#include <bits/stdc++.h>
using namespace std;

class TextEditor {
private:
    string left;   // texto a la izquierda del cursor (top = back)
    string right;  // texto a la derecha del cursor (top = back)

    string last10() {
        int n = (int)min<size_t>(10, left.size());
        return left.substr(left.size() - n, n);
    }

public:
    TextEditor() : left(""), right("") {}

    void addText(const string& text) {
        left += text;  // agregar al final de "left"
    }

    int deleteText(int k) {
        int del = min(k, (int)left.size());
        left.erase(left.size() - del, del);
        return del;
    }

    string cursorLeft(int k) {
        int mv = min(k, (int)left.size());
        // mover mv chars de left -> right
        for (int i = 0; i < mv; ++i) {
            right.push_back(left.back());
            left.pop_back();
        }
        return last10();
    }

    string cursorRight(int k) {
        int mv = min(k, (int)right.size());
        // mover mv chars de right -> left
        for (int i = 0; i < mv; ++i) {
            left.push_back(right.back());
            right.pop_back();
        }
        return last10();
    }
};
