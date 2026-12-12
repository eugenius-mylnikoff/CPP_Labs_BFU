#include <iostream>
#include <vector>

int prodDigits(int x) {
    int product = 1;
    while (x > 0) {
        product *= (x % 10);
        x /= 10;
    }
    return product;
}

bool isPrime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return true;
}

int main() {
    int n = 0;
    std::cout << "n = ";
    std::cin >> n;

    std::vector<int> arr;
    for (int i = 0; i < n; ++i) {
        int value = 0;
        std::cout << "Число №" << i + 1 << ": ";
        std::cin >> value;
        arr.push_back(value);
    }
    
    int i = 0;
    while (i < arr.size()) {
        if (prodDigits(arr[i]) % 70 == 0) {
            arr.erase(arr.begin() + i);
        } else {
            i++;
        }
    }
    
    for (int i = 0; i < arr.size(); ++i) {
        if (isPrime(arr[i])) {
            arr.insert(arr.begin() + i + 1, arr[i]);
            i++;
        }
    }

    std::cout << "\nРезультат: ";
    for (int i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    
    return 0;
}