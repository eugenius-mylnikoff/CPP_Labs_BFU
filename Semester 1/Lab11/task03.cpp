#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

bool isVowel(char ch) {
    const char vowels[] = {'a', 'e', 'i', 'o', 'u', 'y'};
    char lowerCh = std::tolower((unsigned char)ch);

    for (int i = 0; i < 6; i++) {
        if (lowerCh == vowels[i]) {
            return true;
        }
    }
    return false;
}


std::string findDoubleVowel(const std::string& word) {
    std::string result = "";

    for (size_t i = 0; i + 1 < word.size(); i++) {
        char currentChar = std::tolower((unsigned char)word[i]);
        char nextChar = std::tolower((unsigned char)word[i + 1]);

        if (isVowel(currentChar) && currentChar == nextChar) {
            if (!result.empty()) {
                result += ",";
            }

            result += currentChar;
            result += nextChar;

            i++;
        }
    }
    return result;
}


std::string toUpperCase(const std::string& word) {
    std::string result = word;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = std::toupper((unsigned char)result[i]);
    }
    return result;
}

bool canAddToWord(const std::string& text, int i, const std::string& word) {
    if (std::isalpha((unsigned char)text[i])) {
        return true;
    }
    
    if ((text[i] == '\'' || text[i] == '-') && !word.empty()) {
        if (i + 1 < (int)text.size() && std::isalpha((unsigned char)text[i + 1])) {
            return true;
        }
    }
    
    return false;
}

int main() {
    std::ifstream fin("tests/test01.txt");
    if (!fin.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл" << std::endl;
        return 1;
    }

    std::string text = "";
    char ch;
    while (fin.get(ch)) {
        text += ch;
    }
    fin.close();

    std::string result = "";
    int i = 0;

    while (i < (int)text.size()) {
        if (std::isalpha((unsigned char)text[i])) {
            std::string word = "";

            while (i < (int)text.size() && canAddToWord(text, i, word)) {
                word += text[i];
                i++;
            }

            std::string doubleVowel = findDoubleVowel(word);
            if (!doubleVowel.empty()) {
                result += toUpperCase(word);
                result += "(";
                result += doubleVowel;
                result += ")";
            }
            else {
                result += word;
            }
        }
        else {
            result += text[i];
            i++;
        }
    }

 std::ofstream fout("output03.txt");
    if (!fout.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл" << std::endl;
        return 1;
    }
    fout << result;
    fout.close();

    return 0;
}