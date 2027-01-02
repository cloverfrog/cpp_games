#ifndef _CHARACTER_MANAGER_H_
#define _CHARACTER_MANAGER_H_

#include <optional>

#include <graphics.h>

#include "base/singleton.h"
#include "character/character.h"

namespace HollowKatana {
class CharacterManager : public Singleton<CharacterManager> {
    friend class Singleton<CharacterManager>;
public:
    const Character& getEnemy() {
        return *enemy_;
    }
    const Character& getPlayer() {
        return *player_;
    }

    void onInput(const ExMessage& msg);
    void onUpdate(float delta);
    void onRender() const;
private:
    std::optional<Character> enemy_;
    std::optional<Character> player_;
private:
    CharacterManager();
    ~CharacterManager();
};
} // namespace HollowKatana

#endif // _CHARACTER_MANAGER_H_
