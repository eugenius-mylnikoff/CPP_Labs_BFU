#include <iostream>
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

void trimEnd(std::string& word) {
    while (word.size() > 0 && !std::isalpha((unsigned char)word.back())) {
        word.pop_back();
    }
}

int main() {
    std::string text;
    std::cout << "Текст: ";
    std::getline(std::cin, text);

    std::vector<std::string> words;
    std::string word;

    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (std::isalpha((unsigned char)ch)) {
            word += ch;
        }
        else if ((ch == '\'' || ch == '-') && !word.empty()) {
            word += ch;
        }
        else {
            if (!word.empty()) {
                trimEnd(word);
                if (!word.empty()) {
                    words.push_back(word);
                }
                word.clear();
            }
        }
    }

    if (!word.empty()) {
        trimEnd(word);
        if (!word.empty()) {
            words.push_back(word);
        }
    }

    std::vector<std::string> noRepeat;
    std::vector<std::string> withRepeat;

    for (size_t i = 0; i < words.size(); ++i) {
        if (hasRepeatingLetters(words[i]))
            withRepeat.push_back(words[i]);
        else
            noRepeat.push_back(words[i]);
        
    }

    if (noRepeat.size() > 1) {
        for (int i = 0; i < (int)noRepeat.size() - 1; ++i) {
            bool swapped = false;
            for (int j = 0; j < (int)noRepeat.size() - 1 - i; ++j) {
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

    std::cout << "\nСлова без повторяющихся букв:" << std::endl;
    for (size_t i = 0; i < noRepeat.size(); ++i) {
        std::cout << noRepeat[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\nОстальные слова:" << std::endl;
    for (size_t i = 0; i < withRepeat.size(); ++i) {
        std::cout << removeVowels(withRepeat[i]) << " ";
    }
    std::cout << std::endl;

    return 0;
}