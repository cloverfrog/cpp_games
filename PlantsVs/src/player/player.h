#ifndef PLAYER_H
#define PLAYER_H

#include <graphics.h> 

#include "core/types.h"
#include "animation.h"

namespace PlantsVs {

class Player {
public:
    enum class KeyBoard {
        Left_Down,
        Left_Up,
        Right_Down, 
        Right_Up
    };
public:
    Player() = default;
    virtual ~Player() = default;

    virtual void OnUpdate(float delta);
    virtual void OnDraw() const;
    virtual void OnEvent(const KeyBoard& key);

    void SetPosition(const Vector2& pos) { position_ = pos; }
    Vector2 GetPosition() const { return position_; }
protected:
    constexpr static float kGravity = 1.6e-3f;  //玩家重力
    constexpr static float kDefaultRunVelocity = 0.55f; //玩家默认移动速度
protected:
    Animation animation_idle_left_;
    Animation animation_idle_right_;
    Animation animation_run_left_;
    Animation animation_run_right_;

    Animation* current_animation_ = nullptr;

    Vector2 size_ = {0.f, 0.f};  //玩家大小
    Vector2 position_;  //玩家位置
    Vector2 velocity_;  //玩家速度

    int is_left_key_down_ = 0;
    int is_right_key_down_ = 0;

    bool is_facing_right_ = true;
};
}

#endif // PLAYER_H