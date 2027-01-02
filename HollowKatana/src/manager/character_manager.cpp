#include "character_manager.h"

namespace HollowKatana {
    void CharacterManager::onInput(const ExMessage& msg) {
        if (player_) player_->onInput(msg);
        if (enemy_) enemy_->onInput(msg);
    }

    void CharacterManager::onUpdate(float delta) {
        if (player_) player_->onUpdate(delta);
        if (enemy_) enemy_->onUpdate(delta);
    }

    void CharacterManager::onRender() const {
        if (player_) player_->onRender();
        if (enemy_) enemy_->onRender();
    }

    CharacterManager::CharacterManager() {
        player_.emplace();
        // enemy_.emplace();
    }
} // namespace HollowKatana
