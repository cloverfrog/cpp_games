#include <iostream>
#include <chrono>

#include "graphics.h"

#include "timer.h"
#include "vector2.h"
#include "animation.h"
#include "manager/resources_manager.h"

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;
constexpr int FPS = 60;
constexpr int FRAME_INTERVAL_US = static_cast<int>(1000'000.0 / FPS);

int main() {
    //≤‚ ‘animation¿‡
    initgraph(WIDTH, HEIGHT);
    BeginBatchDraw();
    timeBeginPeriod(1);

    try {
        HollowKatana::ResourcesManager::getInstance().load();
    } catch (const std::exception& e) {
        std::cerr << "Error loading resources: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Unknown error occurred while loading resources." << std::endl;
        return -1;
    }
    

    HollowKatana::Animation animation;
    animation.setInterval(500.0f);
    animation.setLoop(true);
    animation.setOnFinished([]() {
        std::cout << "Animation finished!" << std::endl;
    });
    HollowKatana::Vector2 position(100.0f, 100.0f);    
    animation.setPosition(position);
    animation.addFrame(HollowKatana::ResourcesManager::getInstance().findImage("player_dead_right"), 6);
    animation.reset();

    auto last_time = std::chrono::steady_clock::now();
    while (true) {
        animation.onUpdate(FRAME_INTERVAL_US / 1000.0f);

        cleardevice();
        animation.onRender();
        FlushBatchDraw();

        auto target_time = last_time + std::chrono::microseconds(FRAME_INTERVAL_US);
        auto now_time = std::chrono::steady_clock::now();
        if(target_time > now_time)
            Sleep(static_cast<DWORD>(std::chrono::duration_cast<std::chrono::milliseconds>(target_time - now_time).count()));
        last_time = target_time;
    }

    EndBatchDraw();
    timeEndPeriod(1);

    return 0;
}