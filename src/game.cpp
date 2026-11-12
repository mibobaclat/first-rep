#include "game.h"
#include <iostream>


GameObject::GameObject(int id, std::string name, int x, int y)
    : id(id), name(name), x(x), y(y) {}

int GameObject::getId() const { return id; }
std::string GameObject::getName() const { return name; }
int GameObject::getX() const { return x; }
int GameObject::getY() const { return y; }


Unit::Unit(int id, std::string name, int x, int y, float hp)
    : GameObject(id, name, x, y), alive(true), hp(hp) {}

bool Unit::isAlive() const { return alive && hp > 0; }
float Unit::getHp() const { return hp; }

void Unit::receiveDamage(float damage) {
    hp -= damage;
    if (hp <= 0) {
        hp = 0;
        alive = false;
        std::cout << name << " погиб.\n";
    } else {
        std::cout << name << " получил урон. Здоровье: " << hp << "\n";
    }
}


Archer::Archer(int id, std::string name, int x, int y, float hp)
    : Unit(id, name, x, y, hp) {}

void Archer::attack(Unit& unit) {
    std::cout << name << " стреляет в " << unit.getName() << "!\n";
    unit.receiveDamage(20.0f);
}

void Archer::move(int newX, int newY) {
    x = newX;
    y = newY;
    std::cout << name << " перебежал на координаты (" << x << ", " << y << ").\n";
}


Building::Building(int id, std::string name, int x, int y, bool built)
    : GameObject(id, name, x, y), built(built) {}

bool Building::isBuilt() const { return built; }


Fort::Fort(int id, std::string name, int x, int y, bool built)
    : Building(id, name, x, y, built) {}

void Fort::attack(Unit& unit) {
    if (!built) {
        std::cout << name << " еще не построен!\n";
        return;
    }
    std::cout << name << " стреляет из пушки по " << unit.getName() << "!\n";
    unit.receiveDamage(45.0f);
}


MobileHome::MobileHome(int id, std::string name, int x, int y, bool built)
    : Building(id, name, x, y, built) {}

void MobileHome::move(int newX, int newY) {
    x = newX;
    y = newY;
    std::cout << name << " переехал на координаты (" << x << ", " << y << ").\n";
}
