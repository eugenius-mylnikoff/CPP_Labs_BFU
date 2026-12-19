#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

bool containsForbidden(const std::string& word, const char forbidden[], int count) {
    for (size_t i = 0; i < word.size(); ++i) {
         char currentChar = std::tolower((unsigned char)word[i]);

        for (int j = 0; j < count; ++j) {
            if (currentChar == forbidden[j]) {
                return true;
            }
        }
    }
    return false;
}

std::string toLowerCase(const std::string& word) {
    std::string result = word;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = std::tolower((unsigned char)result[i]);
    }
    return result;
}

bool alreadyExists(const std::vector<std::string>& words, const std::string& word) {
    std::string lowerWord = toLowerCase(word);
    for (size_t i = 0; i < words.size(); ++i) {
        if (toLowerCase(words[i]) == lowerWord) {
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

    int x = 3;
    char forbidden[x];
    std::cout << "Запрещённые буквы: ";
    std::cin >> forbidden[0] >> forbidden[1] >> forbidden[2];

    for (int i = 0; i < x; ++i) {
        forbidden[i] = std::tolower(forbidden[i]);
    }


    int N;
    std::cout << "N = ";
    std::cin >> N;

    std::vector<std::string> goodWords;
    std::string word;

    while (fin >> word) {
        while (word.size() > 0 && !std::isalpha((unsigned char)word.back())) {
            word.pop_back();
        }

        while (word.size() > 0 && !std::isalpha((unsigned char)word.front())) {
            word.erase(word.begin());
        }

        if (word.empty()) {
            continue;
        }

        if (!containsForbidden(word, forbidden, x)) {
            if (!alreadyExists(goodWords, word)) {
                goodWords.push_back(word);
            }
        }
    }
    fin.close();

    if (goodWords.size() > 1) {
        for (size_t i = 0; i < goodWords.size() - 1; ++i) {
            bool swapped = false;
            for (size_t j = 0; j < goodWords.size() - 1 - i; ++j) {
                if (goodWords[j].size() < goodWords[j + 1].size()) {
                    std::swap(goodWords[j], goodWords[j + 1]);
                    swapped = true;
                }
            }

            if (!swapped) {
                break;
            }
        }
    }

    int count = std::min(N, (int)goodWords.size());

    std::ofstream fout("output01.txt");
    if (!fout.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл" << std::endl;
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        fout << goodWords[i] << std::endl;
    }
    fout.close();

    return 0;
}