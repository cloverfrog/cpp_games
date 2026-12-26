#ifndef _CHARACTER_H_
#define _CHARACTER_H_

#include <string>
#include <memory>
#include <unordered_map>

#include "graphics.h"

#include "vector2.h"
#include "animation.h"
#include "collision_box.h"
#include "state_machine/state_machine.h"


namespace HollowKatana {
class Character {
public:
    static constexpr float kFLOOR_Y = 620.f;   // 地板的竖直方向坐标
    static constexpr float kGRAVITY = 980 * 2.f;   // 重力加速度，单位为像素/秒^2
public:
    Character();
    ~Character();

    void decreaseHp();

    int getHp() const { return hp_; }
    void setPosition(const Vector2& position) { position_ = position; }
    const Vector2& getPosition() const { return position_; }
    void setVelocity(const Vector2& velocity) { velocity_ = velocity; }
    const Vector2& getVelocity() const { return velocity_; }
    Vector2 getLogicCenter() const { return Vector2(position_.x, position_.y - logic_height_ / 2); }
    void setGravityEnabled(bool enabled) { enable_gravity_ = enabled; }
    const CollisionBox* getHitBox() const { return hit_box_.get(); }
    const CollisionBox* getHurtBox() const { return hurt_box_.get(); }
    bool isOnFloor() const { return position_.y >= kFLOOR_Y; };
    float GetFloorY() const { return kFLOOR_Y; }
    void makeInvulnerable() {
        is_invulnerable_ = true;
        timer_invulnerable_status_.restart();
    }

    virtual void onInput(const ExMessage& /*msg*/) {}
    virtual void onUpdate(float delta);
    virtual void onRender() const;

    virtual void onHurt() {}
    void switchState(const std::string& id);
    void setAnimation(const std::string& id);
protected:
    struct AnimationGroup {
        Animation left;
        Animation right;
    };
protected:
    int hp_ = 10;   // 角色生命值
    Vector2 position_;  // 角色脚底位置
    Vector2 velocity_;  // 角色速度
    float logic_height_ = 0.f;   // 角色逻辑高度
    bool is_facing_left_ = true;   // 角色朝向
    StateMachine state_machine_;   // 角色状态机
    bool enable_gravity_ = true;   // 是否启用重力
    bool is_invulnerable_ = false;   // 是否处于无敌状态
    Timer timer_invulnerable_blink_;   // 无敌闪烁状态计时器
    Timer timer_invulnerable_status_;   // 无敌状态计时器
    bool is_blink_invisible_ = false;   // 是否处于闪烁不可见状态
    // CollisionBox
    std::shared_ptr<CollisionBox> hit_box_ = nullptr;   // 攻击碰撞盒
    std::shared_ptr<CollisionBox> hurt_box_ = nullptr;   // 受击碰撞盒
    AnimationGroup* current_animation_ = nullptr;   // 当前角色动画
    std::unordered_map<std::string, std::unique_ptr<AnimationGroup>> animation_pool_;   // 角色动画池
private:
};
} // namespace HollowKatana

#endif // _CHARACTER_H_
