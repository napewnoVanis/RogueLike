//
// Created by user on 17.11.2025.
//

#include "Enemy.h"

Enemy::Enemy(const std::string &folderpath, float speed, float size, float hp, Vector2 position) {
    this->tag==Tag::Enemy;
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
    frame=0;
    Rectangle rectangle = {position.x, position.y, sprites[frame].width*size/10, sprites[frame].height * size/10};
    collider = Collider(rectangle, this);
    collider.Register();
}
Enemy::~Enemy() {
    for (auto &tex : sprites)
        UnloadTexture(tex);
    collider.Unregister();
}
void Enemy::Draw() {
    Texture2D &texture = sprites[frame];
    DrawTextureEx(texture, position, 0.0f, size/10, WHITE);
}
void Enemy::Update() {

}
