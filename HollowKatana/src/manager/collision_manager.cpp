#include "collision_manager.h"

namespace HollowKatana {
std::shared_ptr<CollisionBox> CollisionManager::createCollisionBox() {
    auto collision_box = std::shared_ptr<CollisionBox>(new CollisionBox());
    collision_box_list_.push_back(collision_box);
    return collision_box;
}
} // namespace HollowKatana
