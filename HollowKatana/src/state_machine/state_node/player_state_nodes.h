#ifndef _PLAYER_STATE_NODES_H_
#define _PLAYER_STATE_NODES_H_

#include "timer.h"
#include "state_machine/state_node/state_node.h"

namespace HollowKatana {
class PlayerAttackState : public StateNode {
public:
    PlayerAttackState();
    ~PlayerAttackState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
    void onExit() override;
private:
    Timer timer_;
private:
    void updateHitBoxPosition();
};

class PlayerDeadState : public StateNode {
public:
    PlayerDeadState();
    ~PlayerDeadState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
private:
    Timer timer_;
};

class PlayerFallState : public StateNode {
public:
    PlayerFallState();
    ~PlayerFallState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
};

class PlayerIdleState : public StateNode {
public:
    PlayerIdleState();
    ~PlayerIdleState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
};

class PlayerJumpState : public StateNode {
public:
    PlayerJumpState();
    ~PlayerJumpState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
};

class PlayerRollState : public StateNode {
public:
    PlayerRollState();
    ~PlayerRollState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
    void onExit() override;
private:
    Timer timer_;
};

class PlayerRunState : public StateNode {
public:
    PlayerRunState();
    ~PlayerRunState() = default;

    void onEnter() override;
    void onUpdate(float delta) override;
    void onExit() override;
};
} // namespace HollowKatana

#endif // _PLAYER_STATE_NODES_H_
