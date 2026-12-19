#ifndef _UTIL_H_
#define _UTIL_H_

#include <string>

#include <graphics.h>

#ifdef _MSC_VER
#pragma comment(lib, "WINMM.lib")
#pragma comment(lib, "MSIMG32.lib")
#endif

namespace HollowKatana {
struct Rect {
    int x, y;
    int w, h;
};

inline void putimage_ex(const IMAGE* img, const Rect* rect_dst, const Rect* rect_src = nullptr) {
    static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    AlphaBlend(GetImageHDC(GetWorkingImage()), rect_dst->x, rect_dst->y, rect_dst->w, rect_dst->h,
        GetImageHDC(img), rect_src ? rect_src->x : 0, rect_src ? rect_src->y : 0,
        rect_src ? rect_src->w : img->getwidth(), rect_src ? rect_src->h : img->getheight(),
        bf);
}

inline bool checkImageValid(const IMAGE* img) {
    return GetImageBuffer(img);
}

inline void loadAudio(const std::string& path, const std::string& id) {
    mciSendString(("open \"" + path + "\" alias " + id).c_str(), nullptr, 0, nullptr);
}

inline void playAudio(const std::string& id, bool loop = false) {
    mciSendString(("play " + id + (loop ? " repeat" : "") + " from 0").c_str(), nullptr, 0, nullptr);
}

inline void stopAudio(const std::string& id) {
    mciSendString(("stop " + id).c_str(), nullptr, 0, nullptr);
}

} // namespace HollowKatana

#endif // _UTIL_H_