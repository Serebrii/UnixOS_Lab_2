#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

struct Fork {
    std::mutex mtx;
};

std::mutex print_mutex;

void print_status(int id, const std::string& action) {
    std::lock_guard<std::mutex> lock(print_mutex);
    std::cout << "Філософ " << id << " " << action << std::endl;
}

void philosopher(int id, Fork& left_fork, Fork& right_fork) {
    for (int i = 0; i < 3; ++i) {
        
        print_status(id, "думає.");
        std::this_thread::sleep_for(std::chrono::milliseconds(150));

        print_status(id, "зголоднів і намагається взяти виделки.");

        std::scoped_lock lock(left_fork.mtx, right_fork.mtx);

        print_status(id, "взяв обидві виделки і їсть.");
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        print_status(id, "закінчив їсти і кладе виделки.");
    }
}

int main() {
    const int num_philosophers = 5;

    std::vector<Fork> forks(num_philosophers);

    std::vector<std::thread> threads;

    std::cout << "Починаємо вечерю філософів!" << std::endl << "------------------------" << std::endl;

    for (int i = 0; i < num_philosophers; ++i) {
        int left_index = i;
        int right_index = (i + 1) % num_philosophers;

        threads.emplace_back(philosopher, i + 1, std::ref(forks[left_index]), std::ref(forks[right_index]));
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "------------------------" << std::endl << "Всі філософи успішно поїли!" << std::endl;

    return 0;
}
