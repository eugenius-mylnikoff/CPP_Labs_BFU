#include <iostream>

struct Node {
    Node* next;
    int value;
};

void Add(Node* head, int value) {
    Node* p = new Node;
    p->value = value;
    p->next = head->next;
    head->next = p;
}

void PrintReverse(Node* p) {
    if (p == nullptr) {
        return;
    }
    PrintReverse(p->next);
    std::cout << p->value << " ";
}

void Print(Node* head) {
    PrintReverse(head->next);
    std::cout << std::endl;
}

void Clear(Node* head) {
    Node* p = head->next;
    while(p != nullptr) {
        Node* prev_p = p;
        p = p->next;
        delete prev_p;
    }
}

int getFirstDigit(int number) {
    while (number >= 10) {
        number /= 10;
    }
    return number;
}

bool hasDuplicateDigits(int number) {
    bool digits[10] = {false};
    while (number > 0) {
        int d = number % 10;
        if (digits[d]) {
            return true;
        }
        digits[d] = true;
        number /= 10;
    }
    return false;
}

bool listHasDuplicateDigits(Node* head) {
    Node* p = head->next;
    while (p != nullptr) {
        if (hasDuplicateDigits(p->value)) {
            return true;
        }
        p = p->next;
    }
    return false;
}

void sortByFirstDigit(Node* head) {
    int count = 0;
    Node* p = head->next;
    while (p != nullptr) {
        count++;
        p = p->next;
    }

    if (count < 2) {
        return;
    }

    for (int i = 0; i < count - 1; ++i) {
        bool swapped = false;
        p = head->next;
        
        for (int j = 0; j < count - 1 - i; ++j) {
            if (getFirstDigit(p->value) < getFirstDigit(p->next->value)) {
                std::swap(p->value, p->next->value);
                swapped = true;
            }
            p = p->next;
        }
        
        if (!swapped) {
            break;
        }
    }
}

void updateList(Node* head) {
    Node* prev = head;
    Node* current = head->next;

    while (current != nullptr) {
        if (current->value % 2 == 0) {
            Node* toDelete = current;
            prev->next = current->next;
            current = current->next;
            delete toDelete;
        } else {
            Node* copy = new Node;
            copy->value = current->value;
            copy->next = current->next;
            current->next = copy;

            prev = copy;
            current = copy->next;
        }
    }
}

int main() {
    Node* head = new Node;
    head->next = nullptr;

    int n = 0;
    std::cout << "Количество чисел: ";
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        int value = 0;
        std::cout << "Число №" << i + 1 << ": ";
        std::cin >> value;
        Add(head, value);
    }

    std::cout << std::endl << "Исходный список: ";
    Print(head);

    if (listHasDuplicateDigits(head)) {
        sortByFirstDigit(head);
    } else {
        updateList(head);
    }

    std::cout << std::endl << "Результат: ";
    Print(head);
    std::cout << std::endl;

    Clear(head);
    delete head;
    return 0;
}