#include <stdio.h>
#include <cstddef>
#include <vector>
#include <iterator> // std::bidirectional_iterator_tag
#include <iostream>
#include <algorithm>

template <typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
};

#include <type_traits> // td::conditional

template <typename T, bool IsConst>
//template <typename T>
class Iterator {
private:
    Node<T>* current;

public:
    // ипы для совместимости с STL
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;  //че эт

    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer   = std::conditional_t<IsConst, const T*, T*>;

    //берем укзатель типа Node создаем итератор
    Iterator(Node<T>* node = nullptr) : current(node) {}

    //reference operator*() const { return current->data; }

    reference operator*() const { 
        if (!current) {
            throw std::runtime_error("Dereferencing end iterator");
        }
        return current->data; 
    }

    pointer operator->() const { return &(current->data); }

    // Перемещение (ПРЕфиксный инкремент)
    Iterator& operator++() {
        
        if (current != nullptr)
            current = current->next;
        return *this;
    }

    // Сравнение 
    bool operator==(const Iterator& other) const { return current == other.current; }
    bool operator!=(const Iterator& other) const { return !(*this == other); }

    Iterator operator++(int) {
        Iterator copy = *this;
        if (current != nullptr)
            current = current->next;
        return copy;
    }

    Iterator& operator--() {
        if (current != nullptr) 
            current = current->prev;
        return *this;
    }

    Iterator operator--(int) {
        Iterator copy = *this;
        if (current != nullptr)
            current = current->prev;
        return copy;
    }

    // using iterator = Iterator<false>;
    // using const_iterator = Iterator<true>;  
    // using reverse_iterator = std::reverse_iterator<iterator>;
    // using const_reverse_iterator = std::reverse_iterator<const_iterator>;
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t sz;

public:
    //using iterator = Iterator<T>;
    // компилятор смотрит на возращаемый тип (сгнатуру) и подставляет нужное?
    using iterator       = Iterator<T, false>;
    using const_iterator = Iterator<T, true>;
    //адаптер
    using reverse_iterator       = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    LinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    iterator begin() { return iterator(head); }
    iterator end()   { 
        return iterator(nullptr); 
    }

    void push_back(const T& value) {
        Node<T>* new_node = new Node<T>(value);
        if (tail == nullptr) {
            head = tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        sz++;
    }

    void push_front(const T& value) {
        Node<T>* new_node = new Node<T>(value);
        if (head == nullptr) {
            head = tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        sz++;
    }

    ~LinkedList() {
        clear();
    }

    void clear() {
        Node<T>* current_node = head;
        while (current_node != nullptr) {
            Node<T>* next_to_delete = current_node->next; // Запоминаем адрес следующего
            delete current_node;                         
            current_node = next_to_delete;               // Переход к запомненному адресу
        }
        
        head = nullptr;
        tail = nullptr;
        sz = 0;
    }

    //Конструктор от диапазона: LinkedList(It begin, It end).
    template <typename It>
    LinkedList(It begin, It end) : head(nullptr), tail(nullptr), sz(0) {
        while (begin != end) {
            push_back(*begin); // разыменование итератора -> данные T
            ++begin;
        }
    }

    // конструктор копирования 
    // : head(another.head), tail(another.tail), sz(another.sz) - не нужно, лишнее копирование 
    LinkedList(LinkedList& another) : head(nullptr), tail(nullptr), sz(0) {
            for (const auto& item : another) {
                this.push_back(item);
                //в push_back потом вызывается Node(const T& d) : data(d), ...
            }
    }
    
    LinkedList& operator=(LinkedList& another) {
        //if (this.begin() != another.begin()) - неправильно, итераторы begin() у разных списков всегда не равны.
        if (this != &another) {
            clear();

            for (const auto& item : another) {
                this.push_back(item);
            }
        }
        return *this;
    }

    LinkedList(LinkedList&& another) noexcept
                : head(another.head), tail(another.tail), sz(another.sz) {
                    // другой список потерял владение 
                    another.head = nullptr;
                    another.tail = nullptr;
                    another.sz = 0; 
                }

    LinkedList& operator=(LinkedList&& another) noexcept {
        if (this != &another) {

            clear();
            head = another.head;
            tail = another.tail;
            sz = another.sz;

            another.head = nullptr;
            another.tail = nullptr;
            another.sz = 0; 
        }
        return *this;
    }


    bool empty() const {
        bool res;
        if (sz == 0)
            res = true;
        else
            res = false;
        return res;
    }

    std::size_t size() const {
        return sz;
    }

    //front, back — возвращают ссылку на первый и последний элемент
    T& front() {
        if (!empty()) 
            return head->data; 
        else 
            throw std::out_of_range("front empty");
    }
    const T& front() const { return head->data; }

    T& back() { return tail->data; }
    const T& back() const { return tail->data; }

    const_iterator begin() const noexcept { return const_iterator(head); }
    const_iterator end()   const noexcept { return const_iterator(nullptr); }

    // явно константные итераторы 
    const_iterator cbegin() const noexcept { return const_iterator(head); }
    const_iterator cend()   const noexcept { return const_iterator(nullptr); }

    // обратные итераторы 
    reverse_iterator rbegin() noexcept { return reverse_iterator(end()); }
    reverse_iterator rend()   noexcept { return reverse_iterator(begin()); }

    const_reverse_iterator crbegin() const noexcept { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend()   const noexcept { return const_reverse_iterator(cbegin()); }
};
    
int main() {
LinkedList<int> myList;
    myList.push_back(30);
    myList.push_back(10);
    myList.push_back(20);

    auto it = std::find(myList.begin(), myList.end(), 10);
    if (it != myList.end()) {
        std::cout << "Found: " << *it << "\n";
    }

    std::reverse(myList.begin(), myList.end());
    for (const auto& item : myList) {
        std::cout << "Reversed: " << item << "\n"; 
    }

    // вызовет ошибку компиляции)
    // std::sort(myList.begin(), myList.end()); 

    return 0;
}