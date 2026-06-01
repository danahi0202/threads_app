#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <mutex>
#include <string>

using namespace std;

mutex m; //1

void cook_dish(const string& dish_name, int cook_time_sec) {
    {
        lock_guard<mutex> lock(m);
        cout << "[kichen] Start cooking: " << dish_name << "\n";
    }

    this_thread::sleep_for(chrono::seconds(cook_time_sec));

    {
        lock_guard<mutex> lock(m);
        cout << "[kichen] Complited: " << dish_name << " ( " << cook_time_sec << " s)\n";
    }
}

void kitchen_simulation() {
    cout << "\n=== Kichen restauran ===\n";

    thread t1(cook_dish, "Borsch", 3);
    thread t2(cook_dish, "Steak", 2);
    thread t3(cook_dish, "Salad", 1);

    t1.join();
    t2.join();
    t3.join();

    cout << "[kichen] Great, finish!\n";
}

void install_engine(int car_id) { //2
    {
        m.lock();
        cout << "Car" << car_id << " — Setup engine\n";
        m.unlock();
    }
    this_thread::sleep_for(chrono::seconds(2));
    {
        m.lock();
        cout << "Car" << car_id << " — Engine ready!\n";
        m.unlock();
    }
}

void mount_wheels(int car_id) {
    {
        m.lock();
        cout << "Car" << car_id << " — mount wheels\n";
        m.unlock();
    }
    this_thread::sleep_for(chrono::seconds(1));
    {
        m.lock();
        cout << "Car" << car_id << " — mount ready!\n";
        m.unlock();
    }
}

void paint_car(int car_id) {
    {
        m.lock();
        cout << "Car" << car_id << " — Painting\n";
        m.unlock();
    }
    this_thread::sleep_for(chrono::seconds(3));
    {
        m.lock();
        cout << "Car" << car_id << " — Painting ready!\n";
        m.unlock();
    }
}

void assemble_car(int car_id) {

    thread t1(install_engine, car_id);
    thread t2(mount_wheels, car_id);
    thread t3(paint_car, car_id);

    t1.join();
    t2.join();
    t3.join();

    m.lock();
    cout << "Car" << car_id << " Ready!\n";
    m.unlock();
}

void factory_simulation() {
    cout << "\n=== Automobile plant ===\n";

    thread car1(assemble_car, 1);
    thread car2(assemble_car, 2);
    thread car3(assemble_car, 3);

    car1.join();
    car2.join();
    car3.join();

    cout << "All cars are ready for shipment!\n";
}

int main() {
    //kitchen_simulation();
    factory_simulation();

    return 0;
}
