//
// Created by user on 10.11.2025.
//

#include "Player.h"
#include <filesystem>

#include "Block.h"
#include "Enemy.h"
#include "Door.h"
using namespace std;

Player::Player(const string &folderpath, float speed, float size, float hp, Vector2 position) {
    this->tag = Tag::Player;
    this->speed = speed;
    this->size = size;
    this->hp = hp;
    this->position = position;
    namespace fs = filesystem;
    vector<fs::path> files;
    for (const auto &entry: fs::directory_iterator(folderpath)) {
        if (entry.is_regular_file()) {
            const string extension = entry.path().extension().string();
            if (extension == ".png") {
                files.push_back(entry.path());
            }
        }
    }
    sort(files.begin(), files.end());
    for (auto path: files) {
        Texture2D texture = LoadTexture(path.string().c_str());
        sprites.push_back(texture);
    }
    frame = 0;
    Rectangle rectangle = {position.x, position.y, sprites[8].width*size/10, sprites[8].height * size/10};
    collider.Init(rectangle, files, this);
    collider.Register();
    weapons[0] = std::make_unique<HandPistol>(*this);
    weapons[1] = std::make_unique<Laser>(*this);
    weapons[2] = std::make_unique<FireExtinguisher>(*this);
    mode = MODE::HandPistol;
    currentweapon = weapons[int(mode)].get();

}
Player::~Player(){
    for (auto &tex : sprites)
        UnloadTexture(tex);
    collider.Unregister();
}
void Player::Draw() {
    Texture2D &texture = sprites[frame];
    DrawTextureEx(texture, position, 0.0f, scale, WHITE);
    currentweapon->Draw();
}
void Player::Move(float &dt, bool &moving) {
    if (IsKeyDown(KEY_UP)) {
        position.y -= dt * speed;
        direction = UP;
        moving = true;
    }
    if (IsKeyDown(KEY_DOWN)) {
        position.y += dt * speed;
        direction = DOWN;
        moving = true;
    }
    if (IsKeyDown(KEY_LEFT)) {
        position.x -= dt * speed;
        direction = LEFT;
        moving = true;
    }
    if (IsKeyDown(KEY_RIGHT)) {
        position.x += dt * speed;
        direction = RIGHT;
        moving = true;
    }
}

void Player::Animate(float &dt, bool &moving) {
    if (!moving) {
        frame = 8;
    }
    else {
        animationTimer+=dt;
        if (animationTimer >= animationSpeed) {
            animationTimer = 0;
            if (frame%2 == 0)  frame=direction+1;
            else frame = direction;
        }
    }
    if (frame < 0 || frame >= (int)sprites.size())
        frame = 0;
}
void Player::CollisionCheck(Vector2 &oldpos, bool &moving){
    auto& colliders = Collider::GetAllColliders();
    for (auto &othercollider: colliders) {
        if (othercollider == &collider)
            continue;
        Asset* parent = othercollider->GetParent();
        if (parent->GetTag()==Tag::Solid && collider.IsColliding(*othercollider)) {

                position = oldpos;
        }
        if (parent->GetTag()==Tag::Door && collider.IsColliding(*othercollider))
        {
            Door* door = static_cast<Door*>(parent);
            door->Use(&position, &camera);
        }
        if (parent->GetTag()==Tag::Enemy && collider.IsColliding(*othercollider))
        {
            Damage(dynamic_cast<Entity*>(othercollider->GetParent())->GetDamage());
        }
    }
}

void Player::Damage(float damage)
{
    if (invincible) return;
    hp -= damage;
    invincible=true;
    invincibleTimer = 2.0f;
}

void Player::Update() {
    scale =size/10;
    Vector2 oldposition = position;
    bool moving = false;
    float dt = GetFrameTime();
    Move(dt, moving);
    InvincibleTimer(dt);
    Rectangle rectangle{position.x, position.y, sprites[frame].width*scale, sprites[frame].height * scale};
    collider.SetRectangle(rectangle);
    collider.SetFrame(frame);
    collider.SetScale(scale);
    CollisionCheck(oldposition, moving);
    Animate(dt, moving);
    currentweapon->Update();

    if (IsKeyDown(KEY_ONE)) SetWeapon(MODE::HandPistol);
    if (IsKeyDown(KEY_TWO)) SetWeapon(MODE::Laser);
    if (IsKeyDown(KEY_THREE)) SetWeapon(MODE::FireExtinguisher);
    if (IsKeyDown(KEY_FOUR)) ApplyGhost(true);
    if (IsKeyDown(KEY_FIVE)) ApplyGhost(false);
    if (IsKeyDown(KEY_SIX)) ApplyRicochet(true);
    if (IsKeyDown(KEY_SEVEN)) ApplyRicochet(false);
}
void Player::InvincibleTimer(float &dt) {
    if (invincible) {
        invincibleTimer -= dt;
        if (invincibleTimer <= 0) {
            invincible = false;
        }
    }
}

void Player::ApplyGhost(bool apply)
{
    for (auto &weapon : weapons)
    {
        weapon->SetGhost(apply);
    }
}

void Player::ApplyRicochet(bool apply)
{
    for (auto &weapon : weapons)
    {
        weapon->SetRicochet(apply);
    }
}

void Player::SetWeapon(MODE m)
{
    mode = m;
    currentweapon = weapons[(int)mode].get();
}
