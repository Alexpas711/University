#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

const int MAX = 1000;

struct Node {
    int count;      
    Node* left;      
    Node* right;     
    string code;     
};


Node* takeMin(Node* nodes[], int& n) {
    int m = 0;
    for (int i = 1; i < n; i++) {
        if (nodes[i]->count < nodes[m]->count) m = i;
    }
    Node* result = nodes[m];
    for (int i = m; i < n - 1; i++) nodes[i] = nodes[i + 1];
    n--;
    return result;
}


void makeCodes(Node* node, string code) {
    if (node->left == nullptr) {
        node->code = code;
        return;
    }
    makeCodes(node->left, code + "0");
    makeCodes(node->right, code + "1");
}

int main() {
    SetConsoleCP(1251);         
    SetConsoleOutputCP(1251);

    string text;
    cout << "Введите текст: ";
    getline(cin, text);
    int total = text.size();
    if (total == 0 || total >= MAX) {
        cout << "Нужен текст длиной от 1 до " << MAX - 1 << " символов\n";
        return 0;
    }

    
    char symbols[MAX];
    int counts[MAX];
    int k = 0;                              
    for (int i = 0; i < total; i++) {
        int j = 0;
        while (j < k && symbols[j] != text[i]) j++;
        if (j == k) {                       
            symbols[k] = text[i];
            counts[k] = 0;
            k++;
        }
        counts[j]++;
    }

    
    Node* leaves[MAX];                      
    Node* nodes[MAX];                       
    int n = k;
    for (int i = 0; i < k; i++) {
        leaves[i] = new Node{ counts[i], nullptr, nullptr, "" };
        nodes[i] = leaves[i];
    }
    while (n > 1) {
        Node* a = takeMin(nodes, n);
        Node* b = takeMin(nodes, n);
        nodes[n] = new Node{ a->count + b->count, a, b, "" };
        n++;
    }
    makeCodes(nodes[0], "");
    if (k == 1) leaves[0]->code = "0";      

   
    cout << "\nА) Таблица встречаемости\nСимвол\tКол-во\t%\n";
    for (int i = 0; i < k; i++) {
        string s = (symbols[i] == ' ') ? "пробел" : string(1, symbols[i]);
        double percent = int(counts[i] * 10000.0 / total + 0.5) / 100.0;
        cout << s << "\t" << counts[i] << "\t" << percent << "\n";
    }

    cout << "\nБ) Таблица кодов\nСимвол\tКод\n";
    for (int i = 0; i < k; i++) {
        string s = (symbols[i] == ' ') ? "пробел" : string(1, symbols[i]);
        cout << s << "\t" << leaves[i]->code << "\n";
    }

    
    string result = "";
    for (int i = 0; i < total; i++) {
        int j = 0;
        while (symbols[j] != text[i]) j++;
        result += leaves[j]->code;
    }
    cout << "\nВ) Выходная последовательность\n" << result << "\n";
    return 0;
}