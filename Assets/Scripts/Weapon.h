//
// Created by vanya on 1/24/26.
//

#ifndef ROGUELIKE_WEAPON_H
#define ROGUELIKE_WEAPON_H

#include "Entity.h"
#include <vector>

enum class MODE
{
    HandPistol,
    Laser,
    FireExtinguisher
};

class Weapon : public Asset
{
    protected:
    MODE mode;
    float damage;
    float attackSpeed;
    float damagemult;
    float size;
    Entity &owner;
    bool ghost;
    bool ricochet;

    public:
    Weapon(MODE mode, Entity &owner);

    MODE GetMode() {return mode;}
    float GetDamage() {return damage;}
    float GetAttackSpeed() {return attackSpeed;}
    float GetDamageMult() {return damagemult;}
    float GetSize() {return size;}
    Entity& GetOwner() {return owner;}

    bool IsGhost() {return ghost;}
    bool IsRicochet() {return ricochet;}
    void SetGhost(bool value) {ghost = value;}
    void SetRicochet(bool value) {ricochet = value;}

    void ChangeDamageMult(float value) {damagemult += value;}
    void SetDamageMult(float value) {damagemult = value;}

    void SetSize(float value) {size = value;}
    void ChangeSize(float value) {size += value;}

    void SetAttackSpeed(float value) {attackSpeed = value;}
    void ChangeAttackSpeed(float value) {attackSpeed += value;}

    virtual void Shoot(Vector2 &start, Vector2 &dir, bool fire) = 0;
};

class HandPistol : public Weapon
{
    private:
    struct Bullet
    {
        Vector2 position;
        Vector2 velocity;
        float radius;
        float timer;
        int bounces;
        bool active;
        Asset* lastEntity;
    };

    std::vector<Bullet> bullets;
    float cooldown = 0.0f;

    Vector2 lastOwnerPos = {0,0};
    Vector2 lastMoveDir = {1,0};
    bool first = true;

    public:
    HandPistol(Entity &owner);
    void Update() override;
    void Draw() override;
    void Shoot(Vector2 &start, Vector2 &dir, bool fire) override;
};

class Laser : public Weapon
{
    private:
    float cooldown = 0.0f;
    float lazerTimer = 0.0f;
    std::vector<Vector2> points;

    Vector2 lastOwnerPos = {0,0};
    Vector2 lastMoveDir = {1,0};
    bool first = true;

    public:
    Laser(Entity &owner);
    void Update() override;
    void Draw() override;
    void Shoot(Vector2 &start, Vector2 &dir, bool fire) override;
};

class FireExtinguisher : public Weapon
{
    private:
    bool spraying = false;
    std::vector<Vector2> dots;

    Vector2 lastOwnerPos = {0,0};
    Vector2 lastMoveDir = {1,0};
    bool first = true;

    public:
    FireExtinguisher(Entity &owner);
    void Update() override;
    void Draw() override;
    void Shoot(Vector2 &start, Vector2 &dir, bool fire) override;
};

#endif //ROGUELIKE_WEAPON_H
