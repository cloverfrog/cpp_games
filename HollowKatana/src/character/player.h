#ifndef _PLAYER_H_
#define _PLAYER_H_

#include "character/character.h"

namespace HollowKatana {
class Player : public Character {
public:
    enum class AttackDir {
        Up, Down, Left, Right,
    };
public:
    Player();
    ~Player();

    void onInput(const ExMessage& msg) override;
    void onUpdate(float delta) override;
    void onRender() const override;

    void onHurt() override;

    void setRolling(bool rolling) { is_rolling_ = rolling; }
    bool getRolling() const { return is_rolling_; }
    bool canRoll() const { return is_roll_cd_comp_ && !is_rolling_ && is_roll_key_down_; }

    void setAttacking(bool attacking) { is_attacking_ = attacking; }
    bool getAttacking() const { return is_attacking_; }
    bool canAttack() const { return is_attack_cd_comp_ && !is_attacking_ && is_attack_key_down_; }

    bool canJump() const { return is_jump_key_down_ && isOnFloor(); }

    int getMoveAxis() const { return is_right_key_down_ - is_left_key_down_; }
    AttackDir getAttackDir() const { return attack_dir_; }

    void onJump();
    void onLand();
    void onRoll();
    void onAttack();
private:
    static constexpr float KCD_ROLL = 0.75f;   // 翻滚冷却时间，单位为秒
    static constexpr float KCD_ATTACK = 0.5f;   // 攻击冷却时间，单位为秒
    static constexpr float KSPEED_RUN = 300.f;   // 奔跑速度，单位为像素/秒
    static constexpr float KSPEED_JUMP = 700.f;   // 跳跃初速度，单位为像素/秒
    static constexpr float KSPEED_ROLL = 800.f;   // 翻滚初速度，单位为像素/秒
private:
    Timer timer_roll_cd_;   // 翻滚冷却计时器
    bool is_rolling_ = false;   // 是否正在翻滚
    bool is_roll_cd_comp_ = true;   // 翻滚冷却是否完成

    Timer timer_attack_cd_;   // 攻击冷却计时器
    bool is_attacking_ = false;   // 是否正在攻击
    bool is_attack_cd_comp_ = true;   // 攻击冷却是否完成

    bool is_left_key_down_ = false;   // 左方向键是否按下
    bool is_right_key_down_ = false;   // 右方向键是否按下
    bool is_jump_key_down_ = false;   // 跳跃键是否按下
    bool is_roll_key_down_ = false;   // 翻滚键是否按下
    bool is_attack_key_down_ = false;   // 攻击键是否按下

    Animation animation_slash_up_;
    Animation animation_slash_down_;
    Animation animation_slash_left_;
    Animation animation_slash_right_;
    AttackDir attack_dir_ = AttackDir::Right;   // 攻击方向
    Animation* current_attack_animation_ = nullptr;   // 当前攻击动画

    bool is_jump_vfx_visible_ = false;   // 跳跃特效是否可见
    Animation animation_jump_vfx_;   // 跳跃特效动画

    bool is_land_vfx_visible_ = false;   // 落地特效是否可见
    Animation animation_land_vfx_;   // 落地特效动画
private:
    void updateAttackDir(int x, int y);
};
} // namespace HollowKatana

#endif // _PLAYER_H_
