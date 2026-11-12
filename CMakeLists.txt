#include "game.h"
#include <iostream>

int main() {
    std::cout << "=== Старт пошаговой стратегии ===\n\n";

    Archer archer(1, "Лучник", 5, 5, 100.0f);
    Fort fort(2, "Форт", 10, 10, true);
    MobileHome home(3, "Фургон", 2, 2, true);
    Unit enemy(4, "Гоблин", 8, 8, 50.0f);

    archer.move(6, 6);
    home.move(4, 4);

    std::cout << "\n--- Сценарий боя ---\n";
    fort.attack(enemy);
    archer.attack(enemy);

    return 0;
}
