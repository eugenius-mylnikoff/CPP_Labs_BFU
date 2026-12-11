/*

void Insert(Node* head, size_t offset, int value) {
    Node* p = head;
    size_t index = 0;
    while (p != nullptr && index != offset) {
        p = p->next;
        ++index;
    }

    if (p == nullptr) {
        std::cerr << "Out of index" << std::endl;
        return;
    }

    Add(p, value);
}

void Erase(Node* head, size_t offset) {
    Node* p = head;
    size_t index = 0;
    while (p != nullptr && index != offset) {
        p = p->next;
        ++index;
    }

    if (p == nullptr || p->next == nullptr) {
        std::cerr << "Out of index" << std::endl;
        return;
    }

    Node* toDelete = p->next;
    p->next = p->next->next;
    delete toDelete;
}

*/