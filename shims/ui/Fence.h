#pragma once
#include <stdint.h>
#include <utils/RefBase.h>
namespace android {
// minimal_fence_synchronization_stub
class Fence : public LightRefBase<Fence> {
public:
    static const sp<Fence> NO_FENCE;
    enum {
        TIMEOUT_NEVER = -1
    };
    Fence() : mFenceFd(-1) {}
    explicit Fence(int fenceFd) : mFenceFd(fenceFd) {}
    ~Fence() = default;
    bool isValid() const { return mFenceFd >= 0; }
    int dup() const { return -1; }
    int32_t wait(int timeout) {
        (void)timeout;
        return 0;
    }
    int32_t waitForever(const char* logname) {
        (void)logname;
        return 0;
    }
private:
    int mFenceFd;
};
// inline_no_fence_singleton
inline const sp<Fence> Fence::NO_FENCE = new Fence();
} // namespace_android