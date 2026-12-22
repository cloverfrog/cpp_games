#ifndef _COLLISION_BOX_H_
#define _COLLISION_BOX_H_

#include <functional>

#include "vector2.h"
#include "collision_layer.h"

namespace HollowKatana {
class CollisionManager;

class CollisionBox {
    friend class CollisionManager;
public:
    void setEnabled(bool flag) { enabled_ = flag; }
    void setLayerSrc(CollisionLayer layer) { layer_src_ = layer; }
    void setLayerDst(CollisionLayer layer) { layer_dst_ = layer; }
    void setOnCollide(std::function<void()> on_collide) { on_collide_ = on_collide; }
    void setSize(const Vector2& size) { size_ = size; }
    void setPosition(const Vector2& position) { position_ = position; }

    const Vector2& getSize() const { return size_; }
private:
    Vector2 size_;
    Vector2 position_;
    bool enabled_ = true;
    std::function<void()> on_collide_;
    CollisionLayer layer_src_ = CollisionLayer::None;
    CollisionLayer layer_dst_ = CollisionLayer::None;

private:
    CollisionBox() = default;
public:
    ~CollisionBox() = default;

};
} // namespace HollowKatana

#endif // _COLLISION_BOX_H_
