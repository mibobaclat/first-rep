#ifndef GAME_H
#define GAME_H

#include <string>


class Unit;


class Attacker {
public:
    virtual ~Attacker() = default;
    virtual void attack(Unit& unit) = 0;
};

class Moveable {
public:
    virtual ~Moveable() = default;
    virtual void move(int x, int y) = 0;
};


class GameObject {
protected:
    int id;
    std::string name;
    int x, y;

public:
    GameObject(int id, std::string name, int x, int y);
    virtual ~GameObject() = default;

    int getId() const;
    std::string getName() const;
    int getX() const;
    int getY() const;
};


class Unit : public GameObject {
protected:
    bool alive;
    float hp;

public:
    Unit(int id, std::string name, int x, int y, float hp);

    bool isAlive() const;
    float getHp() const;
    void receiveDamage(float damage);
};


class Archer : public Unit, public Attacker, public Moveable {
public:
    Archer(int id, std::string name, int x, int y, float hp);

    void attack(Unit& unit) override;
    void move(int newX, int newY) override;
};


class Building : public GameObject {
protected:
    bool built;

public:
    Building(int id, std::string name, int x, int y, bool built);
    bool isBuilt() const;
};


class Fort : public Building, public Attacker {
public:
    Fort(int id, std::string name, int x, int y, bool built);
    void attack(Unit& unit) override;
};


class MobileHome : public Building, public Moveable {
public:
    MobileHome(int id, std::string name, int x, int y, bool built);
    void move(int newX, int newY) override;
};

#endif // GAME_H
