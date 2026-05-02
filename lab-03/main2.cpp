#include <iostream>
#include <algorithm>
#include <iterator>
#include <stdexcept>

template <typename T> class LinkedList;

template <typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
};

#include <type_traits> //std::conditional

template <typename T, bool IsConst>
//template <typename T>
class Iterator {
private:
    Node<T>* current;
    // Указываем на список, чтобы уметь делать -- от end()
    using ListPtr = std::conditional_t<IsConst, const LinkedList<T>*, LinkedList<T>*>;
    ListPtr owner;

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer   = std::conditional_t<IsConst, const T*, T*>;

    //берем укзатель типа Node создаем итератор
    //Iterator(Node<T>* node = nullptr) : current(node) {}

    Iterator(Node<T>* node = nullptr, ListPtr list = nullptr) 
        : current(node), owner(list) {}

    // ?
    // позволяет конвертировать iterator в const_iterator
    template<bool OtherConst>
    Iterator(const Iterator<T, OtherConst>& other, 
             std::enable_if_t<IsConst && !OtherConst>* = nullptr)
        : current(other.get_node()), owner(other.get_owner()) {}

    Node<T>* get_node() const { return current; }
    ListPtr get_owner() const { return owner; }

    //в чем разница ?
    
    //возращает ссылку T& ? но при этом в результате будет просто значение типа T? (data)
    //короче почему не просто T а T& в сигнатуре
    reference operator*() const {
        if (!current) 
            throw std::runtime_error("Dereferencing end iterator");
        return current->data;
    }

    //тут pointer тип T* а возвращается &data
    //&data должно давать адрес обьекта вроде
    pointer operator->() const { return &(current->data); }


    // Перемещение (ПРЕфиксный инкремент)
    Iterator& operator++() {
        // не нужно так как при конце просто будет переход на начало?
        // if (current->next == nullptr) {
        //     std::cout << "The end of list\n"; 
        
        if (current != nullptr)
            current = current->next;
        return *this;
    }

    /* Iterator& возвращает ссылку на текущий объект.
    Проблема: Постфиксный инкремент (it++) должен вернуть «снимок» итератора
        до того, как он сдвинулся. Если ты вернешь ссылку на this, то вызывающий
        код получит уже измененный итератор.
        Как правильно: Нужно возвращать просто Iterator (по значению) */
    Iterator operator++(int) {
        //просто this что вернет?
        Iterator copy = *this;
        if (current != nullptr)
            current = current->next;
        return copy;
    }

    // Префиксный -- (Критически важен для std::reverse)
    Iterator& operator--() {
        if (current) {
            current = current->prev;
        } else if (owner) {
            // Если мы в конце (nullptr), прыгаем на хвост списка
            current = owner->get_tail();
        }
        return *this;
    }

    // Постфиксный --
    Iterator operator--(int) {
        Iterator copy = *this;
        --(*this);
        return copy;
    }

    // Iterator operator--(int) {
    //     Iterator copy = *this;
    //     if (current != nullptr)
    //         current = current->prev;
    //     return copy;
    // }

    bool operator==(const Iterator& other) const { return current == other.current; }
    bool operator!=(const Iterator& other) const { return !(*this == other); }
};


template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t sz;

public:
    // компилятор смотрит на возращаемый тип (сгнатуру) и подставляет нужное?
    using iterator       = Iterator<T, false>;
    using const_iterator = Iterator<T, true>;
    using reverse_iterator       = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    LinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    // Правило пяти (RO5) 
    // 1. Деструктор (должен вызывать clear)
    // 2. Конструктор копирования
    // 3. Оператор копирующего присваивания
    // 4. Конструктор перемещения
    // 5. Оператор перемещающего присваивания

    ~LinkedList() { clear(); }

    void clear() {
        Node<T>* current_node = head;
        while (current_node != nullptr) {
            Node<T>* next_to_delete = current_node->next; // запоминаем адрес следующего
            delete current_node;                         
            current_node = next_to_delete;               // переходим к запомненному адресу
        }
        
        head = nullptr;
        tail = nullptr;
        sz = 0;
    }

    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), sz(0) {
        for (const auto& item : other) 
            this.push_back(item);
            //в push_back потом вызывается Node(const T& d) : data(d), ...
    }

    LinkedList& operator=(const LinkedList& other) {
        //if (this.begin() != another.begin()) - неправильно, итераторы begin() у разных списков всегда не равны.
        if (this != &other) {
            clear();
            for (const auto& item : other) 
                this.push_back(item);
        }
        return *this;
    }

    LinkedList(LinkedList&& another) noexcept
                : head(another.head), tail(another.tail), sz(another.sz) {
                    //этого достаточно чтобы другой список потерял владение над всеми элементами?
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

    // Конструктор от диапазона
    template <typename It>
    LinkedList(It first, It last) : head(nullptr), tail(nullptr), sz(0) {
        while (first != last) {
            push_back(*first);
            ++first;
        }
    }

    Node<T>* get_tail() const { return tail; }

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


    T& front() { if (!head) throw std::out_of_range("Empty"); return head->data; }
    const T& front() const { if (!head) throw std::out_of_range("Empty"); return head->data; }
    T& back() { if (!tail) throw std::out_of_range("Empty"); return tail->data; }
    const T& back() const { if (!tail) throw std::out_of_range("Empty"); return tail->data; }

    bool empty() const { return sz == 0; }
    size_t size() const { return sz; }

    iterator begin() { return iterator(head, this); }
    iterator end()   { return iterator(nullptr, this); }
    const_iterator begin() const { return const_iterator(head, this); }
    const_iterator end()   const { return const_iterator(nullptr, this); }
    const_iterator cbegin() const { return const_iterator(head, this); }
    const_iterator cend()   const { return const_iterator(nullptr, this); }

    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend()   { return reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend()   const { return const_reverse_iterator(cbegin()); }
};

int main() {
    LinkedList<int> myList;
    myList.push_back(30);
    myList.push_back(10);
    myList.push_back(20);

    std::cout << "Direct order: ";
    for (int x : myList) std::cout << x << " ";
    std::cout << "\n";

    // ТЕСТ: std::reverse
    std::reverse(myList.begin(), myList.end());

    std::cout << "After std::reverse: ";
    for (int x : myList) std::cout << x << " ";
    std::cout << "\n";

    // ТЕСТ: std::find
    auto it = std::find(myList.begin(), myList.end(), 10);
    if (it != myList.end()) {
        std::cout << "Found: " << *it << "\n";
    }

    // ТЕСТ: обратные итераторы
    std::cout << "Reverse order (via rbegin): ";
    for (auto rit = myList.rbegin(); rit != myList.rend(); ++rit) {
        std::cout << *rit << " ";
    }
    std::cout << "\n";

    return 0;
}