#ifndef _TIMER_H_
#define _TIMER_H_

#include <functional>

namespace HollowKatana {
class Timer {
public:
    Timer() = default;
    ~Timer() = default;

    void restart() {
        pass_time_ = 0.0f;
        paused_ = false;
        shotted_ = false;
    }

    void setWaitTime(float val) {
        wait_time_ = val;
    }

    void setOneShot(bool flag) {
        one_shot_ = flag;
    }

    void setOnTimeout(std::function<void()> on_timeout) {
        this->on_timeout_ = on_timeout;
    }

    void pause() {
        paused_ = true;
    }

    void resume() {
        paused_ = false;
    }

    void onUpdate(float delta) {
        if (paused_) return;
        if (shotted_ && one_shot_) return;

        pass_time_ += delta;
        if (pass_time_ >= wait_time_) {
            if (on_timeout_) on_timeout_();
            shotted_ = true;
            pass_time_ -= wait_time_;
        }
    }
private:
    float pass_time_ = 0.0f;
    float wait_time_ = 0.0f;
    bool paused_ = false;
    bool shotted_ = false;
    bool one_shot_ = false;
    std::function<void()> on_timeout_ = nullptr;
};
} // namespace HollowKatana

#endif // _TIMER_H_