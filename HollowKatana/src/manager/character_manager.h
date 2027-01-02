#ifndef _CHARACTER_MANAGER_H_
#define _CHARACTER_MANAGER_H_

#include "base/singleton.h"

namespace HollowKatana {
class CharacterManager : public Singleton<CharacterManager> {
public:
    
private:
    CharacterManager() = default;
    ~CharacterManager() = default;
};
} // namespace HollowKatana

#endif // _CHARACTER_MANAGER_H_
