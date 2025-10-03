#include <iostream>
#include <initializer_list>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value, Node* p = nullptr, Node* n = nullptr)
            : data(value), prev(p), next(n) {}
    };
    Node* head;
    Node* tail;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        clear();
    }

    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr) {
        for (Node* tmp = other.head; tmp; tmp = tmp->next) push_back(tmp->data);
    }

    DoublyLinkedList(DoublyLinkedList&& other) noexcept : head(other.head), tail(other.tail) {
        other.head = nullptr;
        other.tail = nullptr;
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            clear();
            for (Node* tmp = other.head; tmp; tmp = tmp->next) push_back(tmp->data);
        }
        return *this;
    }

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            other.head = nullptr;
            other.tail = nullptr;
        }
        return *this;
    }

    DoublyLinkedList(std::initializer_list<T> lst) : head(nullptr), tail(nullptr) {
        for (const T& item : lst) push_back(item);
    }

    void push_front(const T& value) {
        Node* nd = new Node(value);
        if (!head) {
            head = tail = nd;
        } else {
            nd->next = head;
            head->prev = nd;
            head = nd;
        }
    }

    void push_back(const T& value) {
        Node* nd = new Node(value);
        if (!tail) {
            head = tail = nd;
        } else {
            tail->next = nd;
            nd->prev = tail;
            tail = nd;
        }
    }

    void pop_front() {
        if (!head) return;
        Node* tmp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete tmp;
    }

    void pop_back() {
        if (!tail) return;
        Node* tmp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp;
    }

    void erase(Node* node) {
        if (!node) return;
        if (node == head) { pop_front(); return; }
        if (node == tail) { pop_back(); return; }
        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        delete node;
    }

    void insert(Node* pos, const T& val) {
        if (!pos) { push_back(val); return; }
        if (pos == head) { push_front(val); return; }
        Node* nd = new Node(val, pos->prev, pos);
        pos->prev->next = nd;
        pos->prev = nd;
    }

    void clear() {
        Node* tmp = head;
        while (tmp) {
            Node* nxt = tmp->next;
            delete tmp;
            tmp = nxt;
        }
        head = tail = nullptr;
    }

    Node* find(const T& value) const {
        for (Node* tmp = head; tmp; tmp = tmp->next) {
            if (tmp->data == value) return tmp;
        }
        return nullptr;
    }
};
