#include "character.h"

#include "manager/collision_manager.h"

namespace HollowKatana {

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

void Character::decreaseHp() {
    if (is_invulnerable_) return;

    hp_ -= 1;
    if (hp_ > 0) makeInvulnerable();
    onHurt();
}

void Character::onUpdate(float delta) {
    // 更新状态机
    state_machine_.onUpdate(delta);

    // 更新角色速度
    if(hp_ <= 0) velocity_.x = 0.f;
    if(enable_gravity_) velocity_.y += kGRAVITY * delta;

    // 更新角色位置
    position_ += velocity_ * delta;

    // 限制角色位置在屏幕范围内
    if(position_.y >= kFLOOR_Y) {
        position_.y = kFLOOR_Y;
        velocity_.y = 0.f;
    }
    if(position_.x < 0.f) position_.x = 0.f;
    if(position_.x >= static_cast<float>(getwidth())) position_.x = static_cast<float>(getwidth());

    // 更新碰撞盒位置
    hurt_box_->setPosition(getLogicCenter());

    // 更新无敌状态计时器
    timer_invulnerable_status_.onUpdate(delta);
    if(is_invulnerable_) timer_invulnerable_blink_.onUpdate(delta);

    // 更新动画
    if(!current_animation_) return;
    Animation& animation = is_facing_left_ ? current_animation_->left : current_animation_->right;
    animation.onUpdate(delta);
    animation.setPosition(position_);
}

void Character::onRender() const {
    if(!current_animation_ || (is_invulnerable_ && is_blink_invisible_)) return;

    Animation& animation = is_facing_left_ ? current_animation_->left : current_animation_->right;
    animation.onRender();
}

void Character::switchState(const std::string& id) {
    state_machine_.switchTo(id);
}

void Character::setAnimation(const std::string& id) {
    current_animation_ = animation_pool_[id].get();

    current_animation_->left.reset();
    current_animation_->right.reset();
}
} // namespace HollowKatana
