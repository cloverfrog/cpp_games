#include <iostream>
#include <chrono>
#include <thread>

#include "graphics.h"

#include "timer.h"
#include "vector2.h"
#include "util.h"
#include "animation.h"
#include "manager/resources_manager.h"
#include "character/player.h"

using namespace std::chrono;
using namespace HollowKatana;

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;
constexpr int FPS = 144;

static void drawBackground() {
    auto img_background = ResourcesManager::getInstance().findImage("background");
    static Rect rect_dst = {
        (getwidth() - img_background->getwidth()) / 2,
        (getheight() - img_background->getheight()) / 2,
        img_background->getwidth(),
        img_background->getheight()
    };
    putimage_ex(img_background.get(), &rect_dst);
}

int main() {
    HWND hwnd = initgraph(WIDTH, HEIGHT);
    SetWindowText(hwnd, _T("Hollow Katana"));

    try {
        ResourcesManager::getInstance().load();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        TCHAR error_msg[512];
        _stprintf_s(error_msg, _T("%s"), e.what());
        MessageBox(hwnd, error_msg, _T("×ÊÔ´¼ÓÔØÊ§°Ü"), MB_OK | MB_ICONERROR);
        return -1;
    }

    Player player;
    player.setAnimation("idle");
    player.setPosition({ 250.f, 200.f });

    const nanoseconds frame_duration(1'000'000'000 / FPS);
    steady_clock::time_point last_tick = steady_clock::now();

    ExMessage msg;
    bool is_quit = false;

    BeginBatchDraw();

    while (!is_quit) {
        while(peekmessage(&msg)) {
            // Handle messages
            player.onInput(msg);
        }

        steady_clock::time_point frame_start = steady_clock::now();
        duration<float> delta = duration_cast<duration<float>>(frame_start - last_tick);

        // Update game state
        player.onUpdate(delta.count());

        cleardevice();
        // Render game
        drawBackground();
        player.onRender();
        FlushBatchDraw();

        last_tick = frame_start;
        nanoseconds sleep_duration = frame_duration - (steady_clock::now() - frame_start);
        if (sleep_duration > nanoseconds::zero()) {
            std::this_thread::sleep_for(sleep_duration);
        }
    }

    EndBatchDraw();

    return 0;
}