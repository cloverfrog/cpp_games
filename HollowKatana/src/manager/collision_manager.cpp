#include <algorithm>

#include "graphics.h"

#include "collision_manager.h"

namespace HollowKatana {
std::shared_ptr<CollisionBox> CollisionManager::createCollisionBox() {
    auto collision_box = std::shared_ptr<CollisionBox>(new CollisionBox());
    collision_box_list_.push_back(collision_box);
    return collision_box;
}

void CollisionManager::destroyCollisionBox(std::shared_ptr<CollisionBox> box) {
    collision_box_list_.erase(std::remove(collision_box_list_.begin(), collision_box_list_.end(), box), collision_box_list_.end());
}

void CollisionManager::processCollide() {
    for(auto collision_box_src : collision_box_list_) {
        if (!collision_box_src->enabled_ || collision_box_src->layer_dst_ == CollisionLayer::None) continue;
        for(auto collision_box_dst : collision_box_list_) {
            if (!collision_box_dst->enabled_ ||collision_box_src == collision_box_dst
                || collision_box_src->layer_src_ != collision_box_dst->layer_dst_) continue;

            bool is_collide_x = (std::max(collision_box_src->position_.x - collision_box_src->size_.x / 2, collision_box_dst->position_.x - collision_box_dst->size_.x / 2) <=
                                 std::min(collision_box_src->position_.x + collision_box_src->size_.x / 2, collision_box_dst->position_.x + collision_box_dst->size_.x / 2));
            bool is_collide_y = (std::max(collision_box_src->position_.y - collision_box_src->size_.y / 2, collision_box_dst->position_.y - collision_box_dst->size_.y / 2) <=
                                 std::min(collision_box_src->position_.y + collision_box_src->size_.y / 2, collision_box_dst->position_.y + collision_box_dst->size_.y / 2));
            if (is_collide_x && is_collide_y && collision_box_dst->on_collide_) {
                collision_box_dst->on_collide_();
            }
        }
    }
}

void CollisionManager::onDebugRender() {
    for(auto collision_box : collision_box_list_) {
        setlinecolor(collision_box->enabled_ ? RGB(255, 195, 195) : RGB(115, 115, 175));
        rectangle(static_cast<int>(collision_box->position_.x - collision_box->size_.x / 2), static_cast<int>(collision_box->position_.y - collision_box->size_.y / 2),
                  static_cast<int>(collision_box->position_.x + collision_box->size_.x / 2), static_cast<int>(collision_box->position_.y + collision_box->size_.y / 2));
    }
}
} // namespace HollowKatana
