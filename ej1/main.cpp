// Autores: Adriano Fabris, Gonzalo Padilla
// Para compilar, en el directorio de este tp ejecutar:
// g++ -std=c++17 *.cpp -pthread -o tp3-ej1

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include "queue.h"


template <size_t N>
void user_fn(int id, ThreadSafeQueue<int, N> &queue) {
    queue.enqueue(id);
    std::cout << "Usuario " << id << " agregó archivo a la cola de impresión.\n";
}

template <size_t N>
void printer_fn(ThreadSafeQueue<int, N> &queue) {
    int user_id;
    while (queue.dequeue(user_id)) {
        std::cout << "Imprimiendo archivo de usuario " << user_id << ".\n";
    }
}

int main() {
    const size_t QUEUE_SIZE = 1;
    const int NRO_IMPRESORAS = 1;
    const int NRO_USUARIOS = 10;

    ThreadSafeQueue<int, QUEUE_SIZE> queue;
    std::vector<std::thread> threads_printers;
    std::vector<std::thread> threads_users;

    // impresoras
    for (int i = 0; i < NRO_IMPRESORAS; i++)
        threads_printers.push_back(std::thread(printer_fn<QUEUE_SIZE>, std::ref(queue)));
    
    // usuarios
    for (int i = 0; i < NRO_USUARIOS; i++)
        threads_users.push_back(std::thread(user_fn<QUEUE_SIZE>, i, std::ref(queue)));

    // esperar a usuarios
    for (auto &t : threads_users)
        t.join();

    queue.close();

    // esperar a impresoras
    for (auto &t : threads_printers)
        t.join();
}