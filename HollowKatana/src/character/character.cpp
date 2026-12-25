#include "character.h"

#include "manager/collision_manager.h"

namespace HollowKatana {
namespace {
    constexpr float kFLOOR_Y = 620.f;   // 地板的竖直方向坐标
    constexpr float kGRAVITY = 980 * 2.f;   // 重力加速度，单位为像素/秒^2
}

Character::Character() {
    // 初始化碰撞盒
    hit_box_ = CollisionManager::getInstance().createCollisionBox();
    hurt_box_ = CollisionManager::getInstance().createCollisionBox();

    timer_invulnerable_status_.setWaitTime(1.0f);
    timer_invulnerable_status_.setOneShot(true);
    timer_invulnerable_status_.setOnTimeout([&](){
        is_invulnerable_ = false;
    });

    timer_invulnerable_blink_.setWaitTime(0.075f);
    timer_invulnerable_blink_.setOneShot(false);
    timer_invulnerable_blink_.setOnTimeout([&](){
        is_blink_invisible_ = !is_blink_invisible_;
    });
}

Character::~Character() {
    CollisionManager::getInstance().destroyCollisionBox(hit_box_);
    CollisionManager::getInstance().destroyCollisionBox(hurt_box_);
}
} // namespace HollowKatana
