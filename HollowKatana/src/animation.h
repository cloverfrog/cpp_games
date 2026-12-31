#ifndef _ANIMATION_H
#define _ANIMATION_H

#include <memory>
#include <vector>
#include <functional>

#include "util.h"
#include "timer.h"
#include "atlas.h"
#include "vector2.h"

namespace HollowKatana {
class Animation {
public:
    enum class AnchorMode {
        Centered,
        BottomCentered,
    };
public:
    Animation() {
        timer_.setOneShot(false);
        timer_.setOnTimeout([this]() {
            idx_frame_++;
            if (idx_frame_ >= frame_list_.size()) {
                if (is_loop_) {
                    idx_frame_ = 0;
                } else {
                    idx_frame_ = frame_list_.size() - 1;
                    if (on_finished_) on_finished_();
                }
            }
        });
    };
    ~Animation() = default;

    void reset() {
        idx_frame_ = 0;
        timer_.restart();
    }

    void setAnchorMode(AnchorMode mode) {
        anchor_mode_ = mode;
    }

    void setPosition(const Vector2& position) {
        position_ = position;
    }

    void setLoop(bool is_loop) {
        is_loop_ = is_loop;
    }

    void setInterval(float interval) {
        timer_.setWaitTime(interval);
    }

    void setOnFinished(std::function<void()> on_finished) {
        on_finished_ = on_finished;
    }

    void addFrame(std::shared_ptr<IMAGE> image, int num_h) {
        int width = image->getwidth();
        int height = image->getheight();
        int width_frame = width / num_h;

        for (int i = 0; i < num_h; ++i) {
            Rect rect_src = { i * width_frame, 0, width_frame, height };
            frame_list_.emplace_back(image, rect_src);
        }
    }

    void addFrame(const Atlas& atlas) {
        for(size_t i = 0; i < atlas.getSize(); ++i) {
            std::shared_ptr<IMAGE> img = atlas.getImage(i);
            Rect rect_src = { 0, 0, img->getwidth(), img->getheight() };
            frame_list_.emplace_back(img, rect_src);
        }
    }

    void onUpdate(float delta) {
        timer_.onUpdate(delta);
    }

    void onRender() const {
        const Frame& frame = frame_list_[idx_frame_];
        Rect rect_dst = { (int)position_.x - frame.rect_src.w / 2,
            (anchor_mode_ == AnchorMode::Centered) ? (int)position_.y - frame.rect_src.h / 2 : (int)position_.y - frame.rect_src.h,
            frame.rect_src.w,
            frame.rect_src.h };

        putimage_ex(frame.img.get(), &rect_dst, &frame.rect_src);
    }
private:
    struct Frame {
        std::shared_ptr<IMAGE> img;
        Rect rect_src;

        Frame() = default;
        Frame(std::shared_ptr<IMAGE> img, const Rect& rect_src)
            : img(std::move(img)), rect_src(rect_src) {}

        ~Frame() = default;
    };
private:
    Timer timer_;
    Vector2 position_;
    bool is_loop_ = true;
    size_t idx_frame_ = 0;
    std::vector<Frame> frame_list_;
    std::function<void()> on_finished_ = nullptr;
    AnchorMode anchor_mode_ = AnchorMode::Centered;
};
} // namespace HollowKatana

#endif // _ANIMATION_H