#ifndef _ATLAS_H
#define _ATLAS_H

#include <memory>
#include <vector>

#include <graphics.h>

namespace HollowKatana {
class Atlas {
public:
    Atlas() = default;
    ~Atlas() = default;

    void load(LPCTSTR path_template, size_t num) {
        img_list_.clear();
        img_list_.resize(num);

        TCHAR path_file[256];
        for (size_t i = 0; i < num; ++i) {
            img_list_[i] = std::make_shared<IMAGE>();
            _stprintf_s(path_file, path_template, i + 1);
            loadimage(img_list_[i].get(), path_file);
        }
    }

    void clear() {
        img_list_.clear();
    }

    size_t getSize() const {
        return img_list_.size();
    }

    std::shared_ptr<IMAGE> getImage(size_t idx) const{
        if (idx < 0 || idx >= img_list_.size()) return nullptr;
        return img_list_[idx];
    }

    void addImage(std::unique_ptr<IMAGE> img) {
        img_list_.push_back(std::move(img));
    }
private:
    std::vector<std::shared_ptr<IMAGE>> img_list_;
};
}

#endif // _ATLAS_H