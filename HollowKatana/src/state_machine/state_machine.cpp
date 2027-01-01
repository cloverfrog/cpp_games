#include "state_machine.h"

namespace HollowKatana {
void StateMachine::onUpdate(float delta) {
    if(!current_state_) return;

    if (need_init_) {
        current_state_->onEnter();
        need_init_ = false;
    }
    current_state_->onUpdate(delta);
}

void StateMachine::setEntry(const std::string& id) {
    current_state_ = state_pool_[id].get();
}

void StateMachine::switchTo(const std::string& id) {
    if (current_state_) current_state_->onExit();
    current_state_ = state_pool_[id].get();
    if (current_state_) current_state_->onEnter();
}

void StateMachine::registerState(const std::string& id, std::unique_ptr<StateNode> state_node) {
    state_pool_[id] = std::move(state_node);
}
} // namespace HollowKatana
