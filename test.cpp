#include <iostream>
#include <string>
#include <io.h>
#include <fcntl.h>

using namespace std;

static string lower(string value) {
    const string upperRussian = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const string lowerRussian = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    for (size_t i = 0; i < value.size(); i++) {
        if (value[i] >= 'A' && value[i] <= 'Z') {
            value[i] = value[i] - 'A' + 'a';
        } else if (i + 1 < value.size()) {
            // Русские буквы в UTF-8 занимают два байта.
            size_t position = upperRussian.find(value.substr(i, 2));
            cout << position << " | " << value.substr(i, 2) << endl;
            if (position != string::npos && position % 2 == 0) {
                value[i] = lowerRussian[position];
                value[i + 1] = lowerRussian[position + 1];
                i++;
            }
        }
    }
    return value;
}

int main() {
    string text;
    getline(cin, text);
    cout << lower(text) << '\n';
    

}

// static wstring lower(wstring value) {
//     const wstring upper = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯABCDEFGHIJKLMNOPQRSTUVWXYZ";
//     const wstring lower = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюяabcdefghijklmnopqrstuvwxyz";

//     for (wchar_t& ch : value) {
//         size_t pos = upper.find(ch);
//         if (pos != wstring::npos) {
//             ch = lower[pos];
//         }
//     }
//     return value;
    
// }

// int main() {
//     _setmode(_fileno(stdout), _O_U16TEXT);
//     _setmode(_fileno(stdin), _O_U16TEXT);
//     wstring text;
//     getline(wcin, text); 
//     wcout << lower(text) << '\n';
    

// }
