#include "resources_manager.h"

namespace HollowKatana {
namespace {
    struct ImageResInfo {
        std::string id;
        std::string path;
    };
    struct AtlasResInfo {
        std::string id;
        std::string path;
        int num_frame = 0;
    };

    static const std::vector<ImageResInfo> image_info_list = {
        {"background", "resources/background.png"},
        {"ui_heart", "resources/ui_heart.png"},

        {"player_attack_right", "resources/player/attack.png"},
        {"player_dead_right", "resources/player/dead.png"},
        {"player_fall_right", "resources/player/fall.png"},
        {"player_idle_right", "resources/player/idle.png"},
        {"player_jump_right", "resources/player/jump.png"},
        {"player_roll_right", "resources/player/roll.png"},
        {"player_run_right", "resources/player/run.png"},

        {"player_vfx_attack_down", "resources/player/vfx_attack_down.png"},
        {"player_vfx_attack_left", "resources/player/vfx_attack_left.png"},
        {"player_vfx_attack_right", "resources/player/vfx_attack_right.png"},
        {"player_vfx_attack_up", "resources/player/vfx_attack_up.png"},
        {"player_vfx_jump", "resources/player/vfx_jump.png"},
        {"player_vfx_land", "resources/player/vfx_land.png"}
    };
}

} // namespace HollowKatana
