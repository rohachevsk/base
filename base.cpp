#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

class Base {
public:
    static int people_on_base;
    static int vehicles_on_base;
    static double petrol_on_base;
    static double goods_on_base;

    static void printStatus() {
        cout << "=== Состояние базы ===\n";
        cout << "Людей: " << people_on_base << "\n";
        cout << "Транспорт: " << vehicles_on_base << "\n";
        cout << fixed << setprecision(2);
        cout << "Топлива: " << petrol_on_base << " л\n";
        cout << "Груза: " << goods_on_base << " т\n";
        cout << "=====================\n\n";
    }

    static void addPeople(int n) { people_on_base = max(0, people_on_base + n); }
    static void addVehicles(int n) { vehicles_on_base = max(0, vehicles_on_base + n); }
    static void addPetrol(double v) { petrol_on_base = max(0.0, petrol_on_base + v); }
    static void addGoods(double t) { goods_on_base = max(0.0, goods_on_base + t); }
};

int Base::people_on_base = 100;
int Base::vehicles_on_base = 10;
double Base::petrol_on_base = 5000.0;
double Base::goods_on_base = 200.0;

class Vehicle {
protected:
    double petrolAmount;
    double tankVolume;

public:
    Vehicle(double petrol_amount, double tank_volume) : petrolAmount(petrol_amount), tankVolume(tank_volume) {}
    virtual ~Vehicle() = default;

    double getTankVolume() const { return tankVolume; }
    double getPetrolAmount() const { return petrolAmount; }

    virtual void arrive() {
        Base::addPeople(1);
        Base::addVehicles(1);
        cout << "[Vehicle] Прибыл транспорт (водитель добавлен).\n";
    }

    virtual bool leave() {
        if (Base::people_on_base < 1) {
            cout << "[Vehicle] Невозможно уехать — нет людей на базе (нет водителя).\n";
            return false;
        }
        double need = tankVolume - petrolAmount;
        if (need < 1e-9) need = 0.0;
        if (Base::petrol_on_base + 1e-9 < need) {
            cout << "[Vehicle] Невозможно уехать — на базе недостаточно топлива (нужно " << need << " л).\n";
            return false;
        }
        Base::addPetrol(-need);
        petrolAmount = tankVolume;
        Base::addPeople(-1);
        Base::addVehicles(-1);
        cout << "[Vehicle] Уехал транспорт (водитель уехал).\n";
        return true;
    }
};

class Bus : public Vehicle {
private:
    int people;
    int maxPeople;

public:
    Bus(int people_count, int max_people, double petrol, double max_petrol) : Vehicle(petrol, max_petrol), people(people_count), maxPeople(max_people) {}
    int getPeopleCount() const { return people; }
    int getMaxPeople() const { return maxPeople; }

    void arrive() override {
        int add = people + 1;
        Base::addPeople(add);
        Base::addVehicles(1);
        cout << "[Bus] Прибыл автобус: высадили " << add << " человек (" << people << " пассажиров + водитель).\n";
        people = 0;
    }

    bool leave() override {
        if (Base::people_on_base < 1) {
            cout << "[Bus] Невозможно уехать — нет людей на базе (нет водителя).\n";
            return false;
        }
        double need = tankVolume - petrolAmount;
        if (need < 1e-9) need = 0.0;
        if (Base::petrol_on_base + 1e-9 < need) {
            cout << "[Bus] Невозможно уехать — на базе недостаточно топлива для заправки.\n";
            return false;
        }
        Base::addPetrol(-need);
        petrolAmount = tankVolume;
        int available_for_passengers = Base::people_on_base - 1;
        if (available_for_passengers < 0) available_for_passengers = 0;
        int take = min(maxPeople, available_for_passengers);
        people = take;
        Base::addPeople(-(take + 1));
        Base::addVehicles(-1);
        cout << "[Bus] Уехал автобус: забрал водителя + " << take << " пассажиров.\n";
        return true;
    }
};

class Truck : public Vehicle {
private:
    double load;
    double maxLoad;

public:
    Truck(double load_t, double max_load_t, double petrol, double max_petrol) : Vehicle(petrol, max_petrol), load(load_t), maxLoad(max_load_t) {}
    double getCurrentLoad() const { return load; }
    double getMaxLoad() const { return maxLoad; }

    void arrive() override {
        Base::addPeople(1);
        Base::addVehicles(1);
        Base::addGoods(load);
        cout << "[Truck] Прибыл грузовик: выгружено " << load << " т груза, водитель добавлен.\n";
        load = 0.0;
    }

    bool leave() override {
        if (Base::people_on_base < 1) {
            cout << "[Truck] Невозможно уехать — нет людей на базе (нет водителя).\n";
            return false;
        }
        double need = tankVolume - petrolAmount;
        if (need < 1e-9) need = 0.0;
        if (Base::petrol_on_base + 1e-9 < need) {
            cout << "[Truck] Невозможно уехать — на базе недостаточно топлива для заправки.\n";
            return false;
        }
        Base::addPetrol(-need);
        petrolAmount = tankVolume;
        double take = min(maxLoad, Base::goods_on_base);
        Base::addGoods(-take);
        Base::addPeople(-1);
        Base::addVehicles(-1);
        load = take;
        cout << "[Truck] Уехал грузовик: загрузил " << take << " т и уехал с водителем.\n";
        return true;
    }
};

int main() {
	setlocale(LC_ALL, "Russian");
    cout << "Начальное состояние:\n";
    Base::printStatus();

    Vehicle v1(10.0, 60.0);
    Bus b1(20, 50, 100.0, 200.0);
    Truck t1(30.0, 50.0, 20.0, 150.0);

    cout << "\n=== Прибытие транспорта ===\n";
    v1.arrive();
    b1.arrive();
    t1.arrive();

    Base::printStatus();

    cout << "\n=== Попытки уехать ===\n";
    bool r1 = v1.leave();
    bool r2 = b1.leave();
    bool r3 = t1.leave();

    cout << "Результаты: Vehicle:" << r1 << " Bus:" << r2 << " Truck:" << r3 << "\n\n";
    Base::printStatus();

    cout << "\n=== Проверка ситуации с нехваткой топлива/людей ===\n";
    Base::addPetrol(-Base::petrol_on_base + 5.0);
    Base::addPeople(-Base::people_on_base + 1);

    Base::printStatus();

    Vehicle v2(0.0, 50.0);
    v2.arrive();
    Base::printStatus();
    bool r4 = v2.leave();
    cout << "v2.leave() -> " << r4 << "\n";

    Base::printStatus();
    return 0;
}