#ifndef _STATE_MACHINE_H_
#define _STATE_MACHINE_H_

#include <string>
#include <memory>
#include <unordered_map>

#include "graphics.h"

#include "state_node/state_node.h"

namespace HollowKatana {
class StateMachine {
public:
    StateMachine() = default;
    ~StateMachine() = default;

    void onUpdate(float delta);

    void setEntry(const std::string& id);
    void switchTo(const std::string& id);
    void registerState(const std::string& id, std::unique_ptr<StateNode> state_node);
private:
    bool need_init_ = true;
    StateNode* current_state_ = nullptr;
    std::unordered_map<std::string, std::unique_ptr<StateNode>> state_pool_;
};
} // namespace HollowKatana

#endif // _STATE_MACHINE_H_
