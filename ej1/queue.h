// Autores: Adriano Fabris, Gonzalo Padilla
// Para compilar, en el directorio de este tp ejecutar:
// g++ -std=c++17 *.cpp -pthread -o tp3-ej1

#include <mutex>
#include <condition_variable>

template <typename T, size_t N>
class ThreadSafeQueue
{
public:
    void enqueue(const T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv_producers.wait(lock, [this]{ return size < N || closed; });

        if (closed) return;

        arr[(head + size) % N] = item;
        ++size;

        cv_consumers.notify_one();
    }

    bool dequeue(T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);

        cv_consumers.wait(lock, [this]{ return size > 0 || closed; });

        if (size == 0)
            return false;

        item = arr[head];
        head = (head + 1) % N;
        --size;

        cv_producers.notify_one();
        return true;
    }

    void close()
    {
        std::lock_guard<std::mutex> lock(mtx);
        closed = true;
        cv_consumers.notify_all();
        cv_producers.notify_all();
    }

private:
    T arr[N];

    std::mutex mtx;
    std::condition_variable cv_consumers;
    std::condition_variable cv_producers;

    size_t head = 0;
    size_t size = 0;
    bool closed = false;
};