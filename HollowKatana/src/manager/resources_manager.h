#ifndef _RESOURCES_MANAGER_H_
#define _RESOURCES_MANAGER_H_

#include <string>
#include <memory>
#include <unordered_map>

#include "graphics.h"

#include "base/singleton.h"
#include "util.h"
#include "atlas.h"

namespace HollowKatana {
class ResourcesManager : public Singleton<ResourcesManager> {
    friend class Singleton<ResourcesManager>;
public:
    void load();

    std::shared_ptr<Atlas> findAtlas(const std::string& id) const;
    std::shared_ptr<IMAGE> findImage(const std::string& id) const;
private:
    std::unordered_map<std::string, std::shared_ptr<IMAGE>> image_pool_;
    std::unordered_map<std::string, std::shared_ptr<Atlas>> atlas_pool_;
private:
    ResourcesManager() = default;
    ~ResourcesManager() = default;

    void flipImage(std::shared_ptr<IMAGE> src_image, std::shared_ptr<IMAGE> dst_image, int num_h = 1);
    void flipImage(const std::string& src_id, const std::string& dst_id, int num_h = 1);
    void flipAtlas(const std::string& src_id, const std::string& dst_id);
};
} // namespace HollowKatana

#endif // _RESOURCES_MANAGER_H_
