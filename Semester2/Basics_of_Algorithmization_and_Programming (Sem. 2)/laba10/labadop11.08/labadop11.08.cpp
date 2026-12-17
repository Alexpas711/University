#include <iostream>
#include <deque>
#include <string>
using namespace std;

struct Client {
    string name;
    string car;
    bool vip;
};

int main() {
    deque<string> cars;
    deque<Client> active;

    cars.push_back("A100");
    cars.push_back("B200");
    cars.push_back("C300");
    cars.push_back("D400");

    int cmd;
    while (cin >> cmd) {
        if (cmd == 1) {
            string name;
            cin >> name;
            if (!cars.empty()) {
                string car = cars.front();
                cars.pop_front();
                active.push_back({ name, car, true });
            }
        }
        if (cmd == 2) {
            string name;
            cin >> name;
            if (!cars.empty()) {
                string car = cars.back();
                cars.pop_back();
                active.push_back({ name, car, false });
            }
        }
        if (cmd == 3) {
            string name;
            cin >> name;
            for (auto it = active.begin(); it != active.end(); ++it) {
                if (it->name == name) {
                    if (it->vip) cars.push_front(it->car);
                    else cars.push_back(it->car);
                    active.erase(it);
                    break;
                }
            }
        }
        if (cmd == 4) {
            cout << "Cars: ";
            for (auto& c : cars) cout << c << " ";
            cout << "\nClients:\n";
            for (auto& c : active)
                cout << c.name << " " << c.car << (c.vip ? " VIP" : " REG") << "\n";
        }
    }
}
