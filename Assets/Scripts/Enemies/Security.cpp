//
// Created by vanya on 2/3/26.
//

#include "Security.h"

#include "Player.h"
#include "Weapon.h"
#include "Collider.h"
#include "Run.h"

#include <filesystem>
#include <algorithm>
#include <cmath>

using namespace std;

static float Len(Vector2 v)
{
    return sqrtf(v.x*v.x + v.y*v.y);
}

static Vector2 Norm(Vector2 v)
{
    float l = Len(v);
    if (l <= 0.0001f) return {1,0};
    return { v.x/l, v.y/l };
}

static Vector2 Rot(Vector2 v, float deg)
{
    float r = deg * DEG2RAD;
    float c = cosf(r);
    float s = sinf(r);
    return { v.x*c - v.y*s, v.x*s + v.y*c };
}

Security::Security(float x, float y, int id)
{
    tag = Tag::Enemy;
    this->id = id;

    speed = 300;
    size = 4.0f;
    hp = 50;
    damage = 5;
    position = {x,y};

    scale = size/10;

    namespace fs = filesystem;
    vector<fs::path> files;
    for (const auto &entry: fs::directory_iterator("Assets/Sprites/Player"))
    {
        if (!entry.is_regular_file()) continue;
        string ext = entry.path().extension().string();
        if (ext == ".png") files.push_back(entry.path());
    }
    sort(files.begin(), files.end());
    for (auto path: files)
    {
        Texture2D tex = LoadTexture(path.string().c_str());
        sprites.push_back(tex);
    }

    frame = 8;

    if (sprites.size() > 0)
    {
        Rectangle r = { position.x, position.y, sprites[8].width*scale, sprites[8].height*scale };
        collider = Collider(r, this);
        collider.Register();
    }

    weapon = make_unique<HandPistol>(*this);
    weapon->ChangeAttackSpeed(0.75, Oper::Mul);
    weapon->ChangeDamage(damage,Oper::Set);
}

Security::~Security()
{
    for (auto &tex : sprites)
        UnloadTexture(tex);
    collider.Unregister();
}

void Security::FindPlayer()
{
    if (player) return;
    auto& colliders = Collider::GetAllColliders();
    for (auto &c : colliders)
    {
        if (!c) continue;
        Asset* p = c->GetParent();
        if (!p) continue;
        if (p->GetTag()!=Tag::Player) continue;
        player = dynamic_cast<Player*>(p);
        if (player) break;
    }
}

bool Security::SolidHit()
{
    auto& colliders = Collider::GetAllColliders();
    for (auto &c : colliders)
    {
        if (!c) continue;
        if (c==&collider) continue;
        Asset* p = c->GetParent();
        if (!p) continue;
        if (p->GetTag()!=Tag::Solid) continue;
        if (collider.IsColliding(*c)) return true;
    }
    return false;
}

bool Security::CanMoveTo(Vector2 pos)
{
    if (sprites.size() <= 0) return false;

    Rectangle old = collider.GetRectangle();

    Rectangle r = { pos.x, pos.y, sprites[8].width*scale, sprites[8].height*scale };
    collider.SetRectangle(r);

    bool hit = SolidHit();

    collider.SetRectangle(old);

    return !hit;
}

void Security::SetDir(Vector2 d)
{
    if (fabsf(d.x) > fabsf(d.y))
    {
        if (d.x > 0) direction = RIGHT;
        else direction = LEFT;
    }
    else
    {
        if (d.y > 0) direction = DOWN;
        else direction = UP;
    }
}

void Security::Animate(float dt, bool moving)
{
    if (!moving)
    {
        frame = 8;
        Rectangle r = { position.x, position.y, sprites[8].width*scale, sprites[8].height*scale };
        collider.SetRectangle(r);
        return;
    }

    animationTimer += dt;
    if (animationTimer >= animationSpeed)
    {
        animationTimer = 0;
        if (frame == (int)direction) frame = (int)direction + 1;
        else frame = (int)direction;
    }
}

void Security::Move(float dt, bool &moving)
{
    if (sprites.size() <= 0) return;

    if (moveTimer > 0) moveTimer -= dt;

    if (moveTimer <= 0)
    {
        rnd++;

        float dx = (float)Run::GenerateinRange(-100, 100, tag, id + rnd) / 100.0f;
        float dy = (float)Run::GenerateinRange(-100, 100, tag, id + rnd + 777) / 100.0f;

        Vector2 d = {dx, dy};
        if (Len(d) < 0.05f) d = {1, 0};

        moveDir = Norm(d);

        moveTimer = (float)Run::GenerateinRange(60, 160, tag, id + rnd + 999) / 100.0f;
    }

    float step = speed*dt;

    Vector2 np = { position.x + moveDir.x*step, position.y + moveDir.y*step };

    if (!CanMoveTo(np))
    {
        Vector2 rdir = Rot(moveDir, 90);
        Vector2 ldir = Rot(moveDir, -90);

        if (CanMoveTo({ position.x + rdir.x*step, position.y + rdir.y*step })) moveDir = rdir;
        else if (CanMoveTo({ position.x + ldir.x*step, position.y + ldir.y*step })) moveDir = ldir;
        else moveTimer = 0;

        return;
    }

    Vector2 old = position;
    position = np;

    Rectangle r = { position.x, position.y, sprites[8].width*scale, sprites[8].height*scale };
    collider.SetRectangle(r);

    Vector2 mv = { position.x - old.x, position.y - old.y };
    if (fabsf(mv.x) > 0.01f || fabsf(mv.y) > 0.01f)
    {
        moving = true;
        SetDir(mv);
    }
}

void Security::Update()
{
    FindPlayer();

    float dt = GetFrameTime();

    bool moving = false;
    Move(dt, moving);
    Animate(dt, moving);

    if (weapon) weapon->Update();
}

void Security::Draw()
{
    if (sprites.size() <= 0) return;

    if (frame < 0 || frame >= (int)sprites.size()) frame = 8;
    Texture2D &tex = sprites[frame];

    DrawTextureEx(tex, position, 0.0f, scale, WHITE);

    if (weapon) weapon->Draw();
}
