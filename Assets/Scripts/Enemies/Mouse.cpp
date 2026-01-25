//
// Created by vanya on 1/12/26.
//

#include "Mouse.h"
#include "Run.h"

static Texture2D mouseTex;
static bool g_obstacleTexturesLoaded = false;

static void LoadObstacleTextures()
{
    if (g_obstacleTexturesLoaded) return;
    mouseTex = LoadTexture("Assets/Sprites/enemies/mouse.png");
    g_obstacleTexturesLoaded = true;
}

Mouse::Mouse(float x, float y, int id)
{
    this->id = id;
    rect = { x, y, 114.0f, 114.0f };
    position = {x,y};
    collider = Collider(Circle({x, y},57), this);
    collider.Register();
    tag = Tag::Enemy;
    hp = 20;
    size = 1;
    speed = 200;
    damage = 1;
    player=nullptr;
    moving=false;
    rotating=false;
    LoadObstacleTextures();
    texture = &mouseTex;
    auto& colliders = Collider::GetAllColliders();
     for (auto& othercollider : colliders)
     {
         if (othercollider->GetParent()->GetTag()==Tag::Player)
         {
             player = dynamic_cast<Player*>(othercollider->GetParent());
         }
     }
}

Mouse::~Mouse()
{
    collider.Unregister();
}


void Mouse::Draw()
{
    Rectangle src = { 0.0f, 0.0f, (float)texture->width, (float)texture->height };
    Rectangle dest = {
        rect.x ,
        rect.y ,
        rect.width,
        rect.height
    };
    Vector2 origin = { rect.width / 2.0f, rect.height / 2.0f };

    DrawTexturePro(*texture, src, dest, origin, rotation, WHITE);
    collider.DebugDraw();
}

float Mouse::RandomAngle()
{
    return Run::GenerateinRange(10, 360, tag,id);
}
float Mouse::AngleToPlayer()
{
    Vector2 m = position;
    Vector2 p = player->GetPosition();
    float a = atan2f(p.y - m.y, p.x - m.x) * RAD2DEG;
    if (a < 0) a += 360.0f;
    a += 180.0f;
    if (a >= 360.0f) a -= 360.0f;
    return a;
}
void Mouse::Move(float dt)
{
    Vector2 old = position;
    float r = rotation * DEG2RAD;
    position.x -= cosf(r) * speed * dt;
    position.y -= sinf(r) * speed * dt;
    rect.x = position.x;
    rect.y = position.y;
    Circle c = Circle({position.x, position.y},57);
    collider.SetCircle(c);
    CollisionCheck(old);
}

void Mouse::CollisionCheck(Vector2 oldpos)
{
    auto& colliders = Collider::GetAllColliders();
    float dt = GetFrameTime();
    for (auto& othercollider : colliders)
    {
        if (othercollider == &collider)
            continue;
        Asset* parent = othercollider->GetParent();
        if (parent->GetTag()==Tag::Player && collider.IsColliding(*othercollider)) {
            player->Damage(damage);
            moving = false;
        }
        else if (parent->GetTag()==Tag::Solid && collider.IsColliding(*othercollider))
        {
            float r = rotation * DEG2RAD;
            float back = speed * dt + 2.0f;
            position.x += cosf(r) * back;
            position.y += sinf(r) * back;
            rect.x = position.x;
            rect.y = position.y;

            moving = false;
        }
    }
}

float deltaangle;

void Mouse::Update()
{
    float dt = GetFrameTime();
    if (!moving)
    {
        if (!rotating)
        {
            int k = Run::GenerateinRange(1,5,tag,id);
            if (k > 1) newAngle =  RandomAngle();
            else newAngle = AngleToPlayer();
            float d = newAngle - rotation;
            deltaangle = (d > 0 ? 1 : -1) * speed * dt;
            if (deltaangle!=0)rotating = true;
        }
        else
        {
            float d = newAngle - rotation;
            if (fabsf(d) <= fabsf(deltaangle))
            {
                SetRotation(newAngle);
                rotating = false;
                moving = true;
            }
            else Rotate(deltaangle);
        }
    }
    else
    {
        Move(dt);
    }
}


void Mouse::SetRotation(float angle)
{
    rotation = angle;
}

void Mouse::Rotate(float deltaAngle)
{
    rotation += deltaAngle;
}

void Mouse::Damage(float damage)
{
    hp -= damage;
}
