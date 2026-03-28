#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

struct grm {
    set<char> nonterms;
    set<char> terms;
    map<char, vector<string>> rules;
    char start;
};

grm inputGrm() {
    grm g;
    string s;
    cout << "Нетерминалы (строка): ";
    cin >> s;
    for (char c : s) g.nonterms.insert(c);
    cout << "Терминалы (строка): ";
    cin >> s;
    for (char c : s) g.terms.insert(c);
    cout << "Стартовый символ: ";
    cin >> g.start;
    cout << "Правила (A -> abc):\n";
    cout << "Для завершения введите 'end'\n";
    while (true) {
        string left, arr, right;
        cin >> left;
        if (left == "end") break;
        cin >> arr >> right;
        if (left.size() != 1) {
            cout << "Ошибка: Левая часть должна быть одним символом!\n";
            continue;
        }
        char nt = left[0];
        g.rules[nt].push_back(right);
    }
    return g;
}

void print(const grm& g, string title) {
    cout << "\n=== " << title << " ===\n";
    cout << "Нетерминалы: ";
    for (char nt : g.nonterms) cout << nt << " ";
    cout << "\nТерминалы: ";
    for (char t : g.terms) cout << t << " ";
    cout << "\nСтартовый: " << g.start;
    cout << "\nПравила:\n";
    for (const auto& rule : g.rules) {
        cout << rule.first << " -> ";
        for (int i = 0; i < rule.second.size(); i++) {
            cout << rule.second[i];
            if (i < rule.second.size() - 1) cout << " | ";
        }
        cout << endl;
    }
    cout << endl;
}

int type1(const grm& g) {
    bool isType3 = true;
    bool isType2 = true;
    bool isType1 = true;
    for (const auto& rule : g.rules) {
        char left = rule.first;
        for (const string& right : rule.second) {
            if (right.size() > 2) {
                isType3 = false;
            } else if (right.size() == 2) {
                if (!(islower(right[0]) && isupper(right[1]))) {
                    isType3 = false;
                }
            } else if (right.size() == 1) {
                if (!islower(right[0]) && right[0] != 'e') {
                    isType3 = false;
                }
            }
            if (left == 'e' || !isupper(left)) {
                isType2 = false;
            }
            if (right.empty() && left != g.start) {
                isType1 = false;
            }
            if (right.size() == 1 && isupper(right[0])) {
            } else if (right.find(left) != string::npos) {
            }
        }
    }
    for (const auto& rule : g.rules) {
        for (const string& right : rule.second) {
            if (right.empty() && rule.first != g.start) {
                isType1 = false;
            }
            if (right.size() > 0) {
                int nonTermCount = 0;
                int termCount = 0;
                for (char c : right) {
                    if (isupper(c)) nonTermCount++;
                    if (islower(c) || c == 'e') termCount++;
                }
                if (nonTermCount > 1) {
                    isType3 = false;
                }
                if (right.size() < 1) {
                    isType1 = false;
                }
            }
        }
    }
    if (isType3) return 3;
    if (isType2) return 2;
    if (isType1) return 1;
    return 0;
}

void recognizeGrammarType() {
    grm g = inputGrm();
    print(g, "Введенная грамматика");
    int type = type1(g);
    cout << "=== Результаты распознавания ===\n";
    cout << "Тип грамматики по Хомскому: Тип " << type << endl;
    switch (type) {
        case 3:
            cout << "Описание: Регулярная грамматика\n";
            cout << "Свойства: Правила вида A -> aB или A -> a\n";
            cout << "Язык: Регулярный язык\n";
            cout << "Автомат: Конечный автомат\n";
            break;
        case 2:
            cout << "Описание: Контекстно-свободная грамматика\n";
            cout << "Свойства: Правила вида A -> γ, где A - один нетерминал\n";
            cout << "Язык: Контекстно-свободный язык\n";
            cout << "Автомат: Магазинный автомат\n";
            break;
        case 1:
            cout << "Описание: Контекстно-зависимая грамматика\n";
            cout << "Свойства: Правила вида αAβ -> αγβ, где |γ| ≥ 1\n";
            cout << "Язык: Контекстно-зависимый язык\n";
            cout << "Автомат: Линейно-ограниченный автомат\n";
            break;
        case 0:
            cout << "Описание: Неупорядоченная грамматика\n";
            cout << "Свойства: Нет ограничений на правила\n";
            cout << "Язык: Рекурсивно-перечислимый язык\n";
            cout << "Автомат: Машина Тьюринга\n";
            break;
        default:
            cout << "Не удалось определить тип грамматики\n";
    }
    cout << endl;
}

int main() {
    int choice;
    while (true) {
        cout << "\n=== Распознавание типа грамматики по Хомскому ===\n";
        cout << "1. Ввести грамматику и распознать тип\n";
        cout << "2. Пример грамматики для L(G) = {a^n b^m c^k | n, m, k >0}\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;
        switch (choice) {
            case 1:
                recognizeGrammarType();
                break;
            case 2: {
                grm g;
                g.nonterms = {'S', 'A', 'B'};
                g.terms = {'a', 'b', 'c'};
                g.start = 'S';
                g.rules['S'] = {"aS", "aA"};
                g.rules['A'] = {"bA", "bB"};
                g.rules['B'] = {"cB", "c"};
                print(g, "Пример грамматики для L(G) = {a^n b^m c^k | n, m, k >0}");
                cout << "Тип по Хомскому: 3 (Регулярная)\n\n";
                break;
            }
            case 0:
                return 0;
            default:
                cout << "Неверный выбор!\n";
        }
        cout << "\nНажмите Enter...";
        cin.ignore();
        cin.get();
    }
    return 0;
}
