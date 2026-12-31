#include "character/player.h"

#include <cmath>

#include "manager/resources_manager.h"

namespace HollowKatana {
Player::Player() {
    is_facing_left_ = false;
    position_ = { 250.f, 200.f };
    logic_height_ = 120.f;

    // 初始化碰撞箱
    hit_box_->setSize({ 150.f, 150.f });
    hurt_box_->setSize({ 40.f, 80.f });

    hit_box_->setLayerSrc(CollisionLayer::None);
    hit_box_->setLayerDst(CollisionLayer::Enemy);

    hurt_box_->setLayerSrc(CollisionLayer::Player);
    hurt_box_->setLayerDst(CollisionLayer::None);

    hit_box_->setEnabled(false);
    hurt_box_->setOnCollide([&](){
        decreaseHp();
    });

    // 初始化定时器
    timer_roll_cd_.setWaitTime(KCD_ROLL);
    timer_roll_cd_.setOneShot(true);
    timer_roll_cd_.setOnTimeout([&](){
        is_roll_cd_comp_ = true;
    });

    timer_attack_cd_.setWaitTime(KCD_ATTACK);
    timer_attack_cd_.setOneShot(true);
    timer_attack_cd_.setOnTimeout([&](){
        is_attack_cd_comp_ = true;
    });

    // 初始化动画
    AnimationGroup& animation_attack = animation_pool_["attack"];
    animation_attack.left.setInterval(0.05f);
    animation_attack.left.setLoop(false);
    animation_attack.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_attack.left.addFrame(ResourcesManager::getInstance().findImage("player_attack_left"), 5);
    animation_attack.right.setInterval(0.05f);
    animation_attack.right.setLoop(false);
    animation_attack.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_attack.right.addFrame(ResourcesManager::getInstance().findImage("player_attack_right"), 5);

    AnimationGroup& animation_dead = animation_pool_["dead"];
    animation_dead.left.setInterval(0.1f);
    animation_dead.left.setLoop(false);
    animation_dead.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_dead.left.addFrame(ResourcesManager::getInstance().findImage("player_dead_left"), 6);
    animation_dead.right.setInterval(0.1f);
    animation_dead.right.setLoop(false);
    animation_dead.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_dead.right.addFrame(ResourcesManager::getInstance().findImage("player_dead_right"), 6);

    AnimationGroup& animation_fall = animation_pool_["fall"];
    animation_fall.left.setInterval(0.15f);
    animation_fall.left.setLoop(true);
    animation_fall.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_fall.left.addFrame(ResourcesManager::getInstance().findImage("player_fall_left"), 5);
    animation_fall.right.setInterval(0.15f);
    animation_fall.right.setLoop(true);
    animation_fall.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_fall.right.addFrame(ResourcesManager::getInstance().findImage("player_fall_right"), 5);

    AnimationGroup& animation_idle = animation_pool_["idle"];
    animation_idle.left.setInterval(0.15f);
    animation_idle.left.setLoop(true);
    animation_idle.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_idle.left.addFrame(ResourcesManager::getInstance().findImage("player_idle_left"), 5);
    animation_idle.right.setInterval(0.15f);
    animation_idle.right.setLoop(true);
    animation_idle.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_idle.right.addFrame(ResourcesManager::getInstance().findImage("player_idle_right"), 5);

    AnimationGroup& animation_jump = animation_pool_["jump"];
    animation_jump.left.setInterval(0.15f);
    animation_jump.left.setLoop(false);
    animation_jump.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_jump.left.addFrame(ResourcesManager::getInstance().findImage("player_jump_left"), 5);
    animation_jump.right.setInterval(0.15f);
    animation_jump.right.setLoop(false);
    animation_jump.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_jump.right.addFrame(ResourcesManager::getInstance().findImage("player_jump_right"), 5);

    AnimationGroup& animation_roll = animation_pool_["roll"];
    animation_roll.left.setInterval(0.05f);
    animation_roll.left.setLoop(false);
    animation_roll.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_roll.left.addFrame(ResourcesManager::getInstance().findImage("player_roll_left"), 7);
    animation_roll.right.setInterval(0.05f);
    animation_roll.right.setLoop(false);
    animation_roll.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_roll.right.addFrame(ResourcesManager::getInstance().findImage("player_roll_right"), 7);

    AnimationGroup& animation_run = animation_pool_["run"];
    animation_run.left.setInterval(0.075f);
    animation_run.left.setLoop(true);
    animation_run.left.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_run.left.addFrame(ResourcesManager::getInstance().findImage("player_run_left"), 10);
    animation_run.right.setInterval(0.075f);
    animation_run.right.setLoop(true);
    animation_run.right.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_run.right.addFrame(ResourcesManager::getInstance().findImage("player_run_right"), 10);

    // 初始化特效动画
    animation_slash_up_.setInterval(0.07f);
    animation_slash_up_.setLoop(false);
    animation_slash_up_.setAnchorMode(Animation::AnchorMode::Centered);
    animation_slash_up_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_attack_up"), 5);

    animation_slash_down_.setInterval(0.07f);
    animation_slash_down_.setLoop(false);
    animation_slash_down_.setAnchorMode(Animation::AnchorMode::Centered);
    animation_slash_down_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_attack_down"), 5);

    animation_slash_left_.setInterval(0.07f);
    animation_slash_left_.setLoop(false);
    animation_slash_left_.setAnchorMode(Animation::AnchorMode::Centered);
    animation_slash_left_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_attack_left"), 5);

    animation_slash_right_.setInterval(0.07f);
    animation_slash_right_.setLoop(false);
    animation_slash_right_.setAnchorMode(Animation::AnchorMode::Centered);
    animation_slash_right_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_attack_right"), 5);

    animation_jump_vfx_.setInterval(0.05f);
    animation_jump_vfx_.setLoop(false);
    animation_jump_vfx_.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_jump_vfx_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_jump"), 5);
    animation_jump_vfx_.setOnFinished([&](){ is_jump_vfx_visible_ = false; });

    animation_land_vfx_.setInterval(0.05f);
    animation_land_vfx_.setLoop(false);
    animation_land_vfx_.setAnchorMode(Animation::AnchorMode::BottomCentered);
    animation_land_vfx_.addFrame(ResourcesManager::getInstance().findImage("player_vfx_land"), 5);
    animation_land_vfx_.setOnFinished([&](){ is_land_vfx_visible_ = false; });

    // TODO:初始化状态机
}

Player::~Player() = default;

void Player::onInput(const ExMessage& msg) {
    if(hp_ <= 0) return;
    
    switch(msg.message) {
    case WM_KEYDOWN:
        switch(msg.vkcode) {
            case 0x41:   // A
            case VK_LEFT:
                is_left_key_down_ = true;
                break;
            case 0x44:   // D
            case VK_RIGHT:
                is_right_key_down_ = true;
                break;
            case 0x57:   // W
            case VK_UP:
            case VK_SPACE:
                is_jump_key_down_ = true;
                break;
            case 0x53:   // S
            case VK_DOWN:
                is_roll_key_down_ = true;
                break;
        }
        break;
    case WM_KEYUP:
        switch(msg.vkcode) {
            case 0x41:   // A
            case VK_LEFT:
                is_left_key_down_ = false;
                break;
            case 0x44:   // D
            case VK_RIGHT:
                is_right_key_down_ = false;
                break;
            case 0x57:   // W
            case VK_UP:
            case VK_SPACE:
                is_jump_key_down_ = false;
                break;
            case 0x53:   // S
            case VK_DOWN:
                is_roll_key_down_ = false;
                break;
        }
        break;
    case WM_LBUTTONDOWN:
        is_attack_key_down_ = true;
        updateAttackDir(msg.x, msg.y);
        break;
    case WM_LBUTTONUP:
        is_attack_key_down_ = false;
        break;
    case WM_RBUTTONDOWN:
        // TODO: 进入子弹时间
        break;
    case WM_RBUTTONUP:
        // TODO: 退出子弹时间
        break;
    }
}

void Player::onUpdate(float delta) {
    if(hp_ > 0 && !is_rolling_)
        velocity_.x = static_cast<float>(getMoveAxis()) * KSPEED_RUN;

    if(getMoveAxis() != 0)
        is_facing_left_ = getMoveAxis() < 0;

    timer_roll_cd_.onUpdate(delta);
    timer_attack_cd_.onUpdate(delta);

    animation_jump_vfx_.onUpdate(delta);
    animation_land_vfx_.onUpdate(delta);

    if(is_attacking_) {
        current_slash_animation_->setPosition(getLogicCenter());
        current_slash_animation_->onUpdate(delta);
    }

    Character::onUpdate(delta);
}

void Player::onRender() const {
    if(is_jump_vfx_visible_)
        animation_jump_vfx_.onRender();

    if(is_land_vfx_visible_)
        animation_land_vfx_.onRender();

    Character::onRender();

    if(is_attacking_)
        current_slash_animation_->onRender();
}

void Player::onHurt() {
    playAudio("player_hurt", false);
}

void Player::onJump() {
    velocity_.y -= KSPEED_JUMP;
    is_jump_vfx_visible_ = true;
    animation_jump_vfx_.setPosition(position_);
    animation_jump_vfx_.reset();
}

void Player::onLand() {
    is_land_vfx_visible_ = true;
    animation_land_vfx_.setPosition(position_);
    animation_land_vfx_.reset();
}

void Player::onRoll() {
    is_roll_cd_comp_ = false;
    timer_roll_cd_.restart();
    velocity_.x = is_facing_left_ ? -KSPEED_ROLL : KSPEED_ROLL;
}

void Player::onAttack() {
    is_attack_cd_comp_ = false;
    timer_attack_cd_.restart();

    if(attack_dir_ == AttackDir::Up) {
        current_slash_animation_ = &animation_slash_up_;
    } else if(attack_dir_ == AttackDir::Down) {
        current_slash_animation_ = &animation_slash_down_;
    } else if(attack_dir_ == AttackDir::Left) {
        current_slash_animation_ = &animation_slash_left_;
    } else if(attack_dir_ == AttackDir::Right) {
        current_slash_animation_ = &animation_slash_right_;
    }

    current_slash_animation_->setPosition(getLogicCenter());
    current_slash_animation_->reset();
}

void Player::updateAttackDir(int x, int y) {
    int dx = x - static_cast<int>(position_.x);
    int dy = y - static_cast<int>(position_.y);

    if(dx > dy && dx > -dy) {
        attack_dir_ = AttackDir::Right;
    } else if(dx < dy && dx < -dy) {
        attack_dir_ = AttackDir::Left;
    } else if(dy > dx && dy > -dx) {
        attack_dir_ = AttackDir::Down;
    } else if(dy < dx && dy < -dx) {
        attack_dir_ = AttackDir::Up;
    }
}
} // namespace HollowKatana
