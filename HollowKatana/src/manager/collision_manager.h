#ifndef _COLLISION_MANAGER_H_
#define _COLLISION_MANAGER_H_

#include <memory>
#include <vector>

#include "base/singleton.h"
#include "collision_box.h"

namespace HollowKatana {
class CollisionManager : public Singleton<CollisionManager> {
    friend class Singleton<CollisionManager>;
public:
    std::shared_ptr<CollisionBox> createCollisionBox();
    void destroyCollisionBox(std::shared_ptr<CollisionBox> box);

    void processCollide();
    void onDebugRender();
private:
    std::vector<std::shared_ptr<CollisionBox>> collision_box_list_;
private:
    CollisionManager() = default;
    ~CollisionManager() = default;
};
} // namespace HollowKatana

#endif // _COLLISION_MANAGER_H_
