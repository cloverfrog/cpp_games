#include "manager/resources_manager.h"

#include "util.h"

namespace HollowKatana {
namespace {
    struct ImageResInfo {
        std::string id;
        std::string path;
    };
    struct AtlasResInfo {
        std::string id;
        std::string path;
        size_t num_frame = 0;
    };

    static const std::vector<ImageResInfo> image_info_list = {
        {"background", "resources/background.png"},
        {"ui_heart", "resources/ui_heart.png"},

        {"player_attack_right", "resources/player/attack.png"},
        {"player_dead_right", "resources/player/dead.png"},
        {"player_fall_right", "resources/player/fall.png"},
        {"player_idle_right", "resources/player/idle.png"},
        {"player_jump_right", "resources/player/jump.png"},
        {"player_run_right", "resources/player/run.png"},
        {"player_roll_right", "resources/player/roll.png"},

        {"player_vfx_attack_down", "resources/player/vfx_attack_down.png"},
        {"player_vfx_attack_left", "resources/player/vfx_attack_left.png"},
        {"player_vfx_attack_right", "resources/player/vfx_attack_right.png"},
        {"player_vfx_attack_up", "resources/player/vfx_attack_up.png"},
        {"player_vfx_jump", "resources/player/vfx_jump.png"},
        {"player_vfx_land", "resources/player/vfx_land.png"}
    };

    static const std::vector<AtlasResInfo> atlas_info_list = {
        { "barb_break", "resources/enemy/barb_break/%d.png", 3 },
        { "barb_loose", "resources/enemy/barb_loose/%d.png", 3 },
        { "silk", "resources/enemy/silk/%d.png", 9 },
        { "sword_left", "resources/enemy/sword/%d.png", 3 },

        { "enemy_aim_left", "resources/enemy/aim/%d.png", 9 },
        { "enemy_dash_in_air_left", "resources/enemy/dash_in_air/%d.png", 2 },
        { "enemy_dash_on_floor_left", "resources/enemy/dash_on_floor/%d.png", 2 },
        { "enemy_fall_left", "resources/enemy/fall/%d.png", 4 },
        { "enemy_idle_left", "resources/enemy/idle/%d.png", 6 },
        { "enemy_jump_left", "resources/enemy/jump/%d.png", 8 },
        { "enemy_run_left", "resources/enemy/run/%d.png", 8 },
        { "enemy_squat_left", "resources/enemy/squat/%d.png", 10 },
        { "enemy_throw_barb_left", "resources/enemy/throw_barb/%d.png", 8 },
        { "enemy_throw_silk_left", "resources/enemy/throw_silk/%d.png", 17 },
        { "enemy_throw_sword_left", "resources/enemy/throw_sword/%d.png", 16 },

        { "enemy_vfx_dash_in_air_left", "resources/enemy/vfx_dash_in_air/%d.png", 5 },
        { "enemy_vfx_dash_on_floor_left", "resources/enemy/vfx_dash_on_floor/%d.png", 6 }
    };
}

void ResourcesManager::load() {
    for (const auto& info : image_info_list) {
        auto img = std::make_shared<IMAGE>();
        loadimage(img.get(), info.path.c_str());
        if (!checkImageValid(img.get())) {
            throw std::runtime_error("Failed to load image: " + info.path);
        }
        image_pool_[info.id] = img;
    }

    for (const auto& info : atlas_info_list) {
        auto atlas = std::make_shared<Atlas>();
        atlas->load(info.path.c_str(), info.num_frame);
        for (size_t i = 0; i < info.num_frame; ++i) {
            auto img = atlas->getImage(i);
            if (!checkImageValid(img.get())) {
                throw std::runtime_error("Failed to load atlas image: " + info.path);
            }
        }
        atlas_pool_[info.id] = atlas;
    }

    flipImage("player_attack_right", "player_attack_left");
    flipImage("player_dead_right", "player_dead_left");
    flipImage("player_fall_right", "player_fall_left");
    flipImage("player_idle_right", "player_idle_left");
    flipImage("player_jump_right", "player_jump_left");
    flipImage("player_run_right", "player_run_left");
    flipImage("player_roll_right", "player_roll_left");

    flipAtlas("sword_left", "sword_right");
    flipAtlas("enemy_aim_left", "enemy_aim_right");
    flipAtlas("enemy_dash_in_air_left", "enemy_dash_in_air_right");
    flipAtlas("enemy_dash_on_floor_left", "enemy_dash_on_floor_right");
    flipAtlas("enemy_fall_left", "enemy_fall_right");
    flipAtlas("enemy_idle_left", "enemy_idle_right");
    flipAtlas("enemy_jump_left", "enemy_jump_right");
    flipAtlas("enemy_run_left", "enemy_run_right");
    flipAtlas("enemy_squat_left", "enemy_squat_right");
    flipAtlas("enemy_throw_barb_left", "enemy_throw_barb_right");
    flipAtlas("enemy_throw_silk_left", "enemy_throw_silk_right");
    flipAtlas("enemy_throw_sword_left", "enemy_throw_sword_right");

    flipAtlas("enemy_vfx_dash_in_air_left", "enemy_vfx_dash_in_air_right");
    flipAtlas("enemy_vfx_dash_on_floor_left", "enemy_vfx_dash_on_floor_right");

    loadAudio("resources/audio/bgm.mp3", "bgm");
    loadAudio("resources/audio/barb_break.mp3", "barb_break");
    loadAudio("resources/audio/bullet_time.mp3", "bullet_time");

    loadAudio("resources/audio/enemy_dash.mp3", "enemy_dash");
    loadAudio("resources/audio/enemy_run.mp3", "enemy_run");
    loadAudio("resources/audio/enemy_hurt_1.mp3", "enemy_hurt_1");
    loadAudio("resources/audio/enemy_hurt_2.mp3", "enemy_hurt_2");
    loadAudio("resources/audio/enemy_hurt_3.mp3", "enemy_hurt_3");
    loadAudio("resources/audio/enemy_throw_barbs.mp3", "enemy_throw_barbs");
    loadAudio("resources/audio/enemy_throw_silk.mp3", "enemy_throw_silk");
    loadAudio("resources/audio/enemy_throw_sword.mp3", "enemy_throw_sword");

    loadAudio("resources/audio/player_attack_1.mp3", "player_attack_1");
    loadAudio("resources/audio/player_attack_2.mp3", "player_attack_2");
    loadAudio("resources/audio/player_attack_3.mp3", "player_attack_3");
    loadAudio("resources/audio/player_dead.mp3", "player_dead");
    loadAudio("resources/audio/player_hurt.mp3", "player_hurt");
    loadAudio("resources/audio/player_jump.mp3", "player_jump");
    loadAudio("resources/audio/player_land.mp3", "player_land");
    loadAudio("resources/audio/player_roll.mp3", "player_roll");
    loadAudio("resources/audio/player_run.mp3", "player_run");
}

std::shared_ptr<Atlas> ResourcesManager::findAtlas(const std::string& id) const {
    const auto& it = atlas_pool_.find(id);
    if (it != atlas_pool_.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<IMAGE> ResourcesManager::findImage(const std::string& id) const {
    const auto& it = image_pool_.find(id);
    if (it != image_pool_.end()) {
        return it->second;
    }
    return nullptr;
}

void ResourcesManager::flipImage(std::shared_ptr<IMAGE> src_image, std::shared_ptr<IMAGE> dst_image, int num_h) {
    int w = src_image->getwidth();
    int h = src_image->getheight();
    int w_frame = w / num_h;
    Resize(dst_image.get(), w, h);
    DWORD* src_buffer = GetImageBuffer(src_image.get());
    DWORD* dst_buffer = GetImageBuffer(dst_image.get());
    for (int i = 0; i < num_h; ++i) {
        int x_left = i * w_frame;
        int x_right = (i + 1) * w_frame;
        for (int y = 0; y < h; ++y) {
            for (int x = x_left; x < x_right; ++x) {
                int idx_src = y * w + x;
                int idx_dst = y * w + x_right - (x - x_left);
                dst_buffer[idx_dst] = src_buffer[idx_src];
            }
        }
    }
}

void ResourcesManager::flipImage(const std::string& src_id, const std::string& dst_id, int num_h) {
    auto src_image = image_pool_[src_id];
    auto dst_image = std::make_shared<IMAGE>();
    flipImage(src_image, dst_image, num_h);
    image_pool_[dst_id] = dst_image;
}

void ResourcesManager::flipAtlas(const std::string& src_id, const std::string& dst_id) {
    auto src_atlas = atlas_pool_[src_id];
    auto dst_atlas = std::make_shared<Atlas>();
    
    for (size_t i = 0; i < src_atlas->getSize(); ++i) {
        auto src_image = src_atlas->getImage(i);
        auto dst_image = std::make_shared<IMAGE>();
        flipImage(src_image, dst_image);
        dst_atlas->addImage(dst_image);
    }
    atlas_pool_[dst_id] = dst_atlas;
}

} // namespace HollowKatana
