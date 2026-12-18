#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

bool hasRepeatingLetters(const std::string& word) {
    for (size_t i = 0; i < word.size(); ++i) {
        if (!std::isalpha((unsigned char)word[i])) continue; 

        for (size_t j = i + 1; j < word.size(); ++j) {
            if (!std::isalpha((unsigned char)word[j])) continue;
            
            char charI = std::tolower((unsigned char)word[i]);
            char charJ = std::tolower((unsigned char)word[j]);

            if (charI == charJ) {
                return true;
            }
        }
    }
    return false;
}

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

std::string removeVowels(const std::string& word) {
    std::string result = "";
    for (size_t i = 0; i < word.size(); ++i) {
        if (!isVowel(word[i])) {
            result += word[i];
        }
    }
    return result;
}

std::string toLowerCase(const std::string& word) {
    std::string result = word;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = std::tolower((unsigned char)result[i]);
    }
    return result;
}


int main() {
    std::ifstream fin("tests/test_line01.txt");
    if (!fin.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл" << std::endl;
        return 1;
    }

    std::vector<std::string> words;
    std::string word;

    while (fin >> word) {
        while (word.size() > 0 && !std::isalpha((unsigned char)word.back())) {
            word.pop_back();
        }

        while (word.size() > 0 && !std::isalpha((unsigned char)word.front())) {
            word.erase(word.begin());
        }
        
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    fin.close();

    std::vector<std::string> noRepeat;
    std::vector<std::string> withRepeat;

    for (size_t i = 0; i < words.size(); ++i) {
        if (hasRepeatingLetters(words[i]))
            withRepeat.push_back(words[i]);
        else
            noRepeat.push_back(words[i]);
        
    }

    if (noRepeat.size() > 1) {
        for (size_t i = 0; i < noRepeat.size() - 1; ++i) {
            bool swapped = false;
            for (size_t j = 0; j < noRepeat.size() - 1 - i; ++j) {
                std::string wordA = toLowerCase(noRepeat[j]);
                std::string wordB = toLowerCase(noRepeat[j + 1]);

                if (wordA < wordB) {
                    std::swap(noRepeat[j], noRepeat[j + 1]);
                    swapped = true;
                }
            }

            if (!swapped) {
                break;
            }
        }
    }

    std::ofstream fout("output02.txt");
    if (!fout.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл" << std::endl;
        return 1;
    }

    fout << "Слова без повторяющихся букв:" << std::endl;
    for (size_t i = 0; i < noRepeat.size(); ++i) {
        fout << noRepeat[i] << "\n";
    }
    fout << "\n" << std::endl;

    fout << "Остальные слова:" << std::endl;
    for (size_t i = 0; i < withRepeat.size(); ++i) {
        fout << removeVowels(withRepeat[i]) << "\n";
    }
    fout << std::endl;

    fout.close();
    return 0;
}