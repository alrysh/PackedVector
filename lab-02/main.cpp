#include <stdio.h>
#include <cstddef>
#include <iostream>
//#include <smartptr>

// UniquePtr - тип без счетчика ссылок, безраздельно владеющий указателем.
// SharedPtr - тип со счетчиком ссылок для разделяемого владения указателем.

template <typename T>
//для T* ptr;

class UniquePtr
{
private:
    T* ptr;

public:
    explicit UniquePtr(T* p = nullptr) : ptr(p) {}

    //Rule of five
    ~UniquePtr() { delete ptr; }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator= (const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    UniquePtr& operator= (UniquePtr&& other) noexcept{
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;

    }

    //остальное

    T* get() const { return ptr; }

    const T& operator* () const {
        return *ptr;
    }
    T& operator* () { return *ptr; }

    const T* operator-> () const { return ptr; }
    T* operator-> () { return ptr; }

    void reset(T* p = nullptr) {
        if (ptr != p) {
            delete ptr;
            ptr = p;
        }
    }

};

template <typename T>

class SharedPtr
{
private:
    T* ptr;
    size_t* counter;
public:
    explicit SharedPtr(T* p = nullptr) : ptr(p) {
        if (ptr) counter = new size_t(1);
        else counter = nullptr;
    }

    void free_ptr() {
        if (counter) {
            (*counter)--;
            if (*counter == 0) {
                delete ptr;
                delete counter;
            }
        }
    }

    //Rule of five

    //удаляем только если остался послед
    ~SharedPtr() { 
        free_ptr();
    }

    /* владение не уникально и есть копирование */
    SharedPtr(const SharedPtr& other) : ptr(other.ptr), counter(other.counter) {
        if (counter != nullptr) { //проверяем вдруг nullptr и есть ли смысл
            (*counter)++;
        }
    }
    SharedPtr& operator= (const SharedPtr& other) {
        if (this.get() != other.get()) {
            //~SharedPtr();
            free_ptr();
             
            ptr = other.ptr;
            counter = other.counter;
            if (counter != nullptr) { 
                (*counter)++;
            }
        }
        return *this;
    }


    SharedPtr(SharedPtr&& other) noexcept : ptr(other.ptr), counter(other.counter) {
        other.ptr = nullptr;    
        other.counter = nullptr;
    }

    SharedPtr& operator= (SharedPtr&& other) noexcept {
        if (this.get() != other.get()) {
            //
            //~SharedPtr();
            free_ptr();

            counter = other.counter;
            ptr = other.ptr;
            other.ptr = nullptr;
            other.counter = nullptr;
        }
        return *this;
    }
    
    //остальное

    T* get() const { return ptr; }

    std::size_t use_count() { return *counter; }

    const T& operator* () const {
        return *ptr;
    }
    T& operator* () { return *ptr; }

    const T* operator-> () const { return ptr; }
    T* operator-> () { return ptr; }

    void reset(T* p = nullptr) {
        if (ptr != p) {
            //delete ptr; не удалять наверное тк на эту дин память могут указыаать другин Sharedptr
            //удалять если последние
            free_ptr();
            ptr = p;
            if (ptr != nullptr) {
                counter = new size_t(1); 
                } else {
                counter = nullptr;
            }
        }
    }

};

struct Student {
    int id;
};

int main() {

    //UniquePtr uq_0(a);
    UniquePtr<int> uq_ptr0(new int(10));
    //UniquePtr<int> uq_ptr1 = uq_ptr0; не будет работать


    SharedPtr<int> sh_ptr0(new int(5));
    SharedPtr sh_ptr1 = sh_ptr0;

    //проверка копирования
    std::cout << "1 SharedPtr address: " << sh_ptr0.get() << "\n";
    std::cout << "2 SharedPtr address: " << sh_ptr1.get() << "\n";
    std::cout << "SharedPtr counter: " << sh_ptr0.use_count() << "\n";

    //проверка присваивания
    SharedPtr<int> sh_ptr2 = std::move(sh_ptr0);
    
    std::cout << "3 SharedPtr address: " << sh_ptr2.get() << "\n";
    std::cout << "1 SharedPtr address: " << sh_ptr0.get() << "\n";
    std::cout << "Count after move: " << sh_ptr2.use_count() << "\n";

    //проверка операторов конст и не конст
    // const SharedPtr<int> cp(new int(10));
    // *cp = 20; 

    SharedPtr<int> p0(new int(10));
    *p0 = 20;

    std::cout << "Edit ptr: " << *p0 << "\n";

    SharedPtr<Student> p(new Student{27});
    std::cout << p->id << "\n";

    //reset()
    sh_ptr2.reset();
    if (sh_ptr2.get() != nullptr) {
        std::cout << "Value: " << *sh_ptr2 << "\n";
    } else {
        std::cout << "Pointer empty\n";
    }
        
    return 0;
}