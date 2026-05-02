#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <random>
#include <chrono>
#include <ctime>

template <typename T>
class CircularBuffer {
private:
    size_t capacity_;
    size_t size_ = 0;

    size_t head_ = 0;
    size_t tail_ = 0;
    std::vector<T> buffer_;

    //прятать мьютекс внутри класса вместе с данными, которые он защищает
    mutable std::mutex mutex_; // mutable для работы в size() const
    std::condition_variable cv_not_full_;
    std::condition_variable cv_not_empty_;
public:
    explicit CircularBuffer(size_t capacity) : capacity_(capacity), buffer_(capacity) {}

    void push(T item) {
        std::unique_lock<std::mutex> lock(mutex_);
        //std::condition_variable может захватить и lock_guard ? - нет, он ограничен

        cv_not_full_.wait(lock, [this]() {
            return size_ < capacity_;
        }); 

        buffer_[tail_] = std::move(item);
        tail_ = (tail_ + 1) % capacity_;
        size_++;

        cv_not_empty_.notify_one();
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return size_;
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        //  пока в буфере появится хотя бы один элемент
        cv_not_empty_.wait(lock, [this](){
            return size_ > 0;
        });

        T item = std::move(buffer_[head_]);

        head_ = (head_ + 1) % capacity_;
        size_--;

        cv_not_full_.notify_one();
        return item; 
    }



};

static std::mutex output_mutex;

void publisher(CircularBuffer<int>& cb, double mean, double stddev) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> d(mean, stddev);

    while (true) {
        int n = static_cast<int>(d(gen));
        if (n < 0) n = 0; // время сна не может быть отриц

        auto start = std::chrono::high_resolution_clock::now();
        cb.push(n);
        auto end = std::chrono::high_resolution_clock::now();
        
        std::chrono::duration<double, std::milli> wait_time = end - start;

        {
            std::lock_guard<std::mutex> lock(output_mutex);
            std::cout << "[Publisher] Pushed " << n << " - waited " << wait_time.count() << " ms" << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(n));
    }
}

void subscriber(CircularBuffer<int>& cb, double mean, double stddev) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> d(mean, stddev);

    while (true) {
        int s = static_cast<int>(d(gen));
        if (s < 0) s = 0;

        int n = cb.pop();
        
        {
            std::lock_guard<std::mutex> lock(output_mutex); 
            std::cout << "[Subscriber] Popped: " << n << " - Buffer size: " << cb.size() << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(s));
    }

}

int main(int argc, char* argv[]) {
    if (argc < 6) {
        std::cerr << "Usage: cb_demo <cap> <p_mean> <p_std> <s_mean> <s_std>" << std::endl;
        return 1;
    }

    int cap = std::stoi(argv[1]);
    int pub_mean =std::stoi(argv[2]);
    int pub_stddev = std::stoi(argv[3]);
    int sub_mean =std::stoi(argv[4]);
    int sub_stddev = std::stoi(argv[5]);

    CircularBuffer<int> cb(cap);

    //поток копирует аргументы по умолчанию
    std::thread t1(publisher, std::ref(cb), pub_mean, pub_stddev);
    std::thread t2(subscriber, std::ref(cb), sub_mean, sub_stddev);

    t1.join();
    t2.join();

    return 0;
}