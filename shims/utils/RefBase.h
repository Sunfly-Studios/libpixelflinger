#pragma once
#include <atomic>
#include <stdint.h>
// android_refbase_and_smart_pointer_shim
namespace android {
// lightweight_reference_counted_base
template <class T>
class LightRefBase {
public:
    inline LightRefBase() : mCount(0) {}
    inline void incStrong(const void* id = nullptr) const {
        mCount.fetch_add(1, std::memory_order_relaxed);
    }
    inline void decStrong(const void* id = nullptr) const {
        if (mCount.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete static_cast<const T*>(this);
        }
    }
    inline int32_t getStrongCount() const {
        return mCount.load(std::memory_order_relaxed);
    }
protected:
    inline ~LightRefBase() {}
private:
    mutable std::atomic<int32_t> mCount;
};
// standard_reference_counted_base
class RefBase {
public:
    RefBase() : mCount(0) {}
    virtual ~RefBase() {}
    void incStrong(const void* id = nullptr) const {
        if (mCount.fetch_add(1, std::memory_order_relaxed) == 0) {
            const_cast<RefBase*>(this)->onFirstRef();
        }
    }
    void decStrong(const void* id = nullptr) const {
        if (mCount.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            const_cast<RefBase*>(this)->onLastStrongRef(id);
            delete this;
        }
    }
    int32_t getStrongCount() const {
        return mCount.load(std::memory_order_relaxed);
    }
protected:
    virtual void onFirstRef() {}
    virtual void onLastStrongRef(const void* id) {}
private:
    mutable std::atomic<int32_t> mCount;
};
// strong_pointer_wrapper
template <typename T>
class sp {
public:
    inline sp() : m_ptr(nullptr) {}
    sp(T* other) : m_ptr(other) {
        if (other) other->incStrong(this);
    }
    sp(const sp<T>& other) : m_ptr(other.m_ptr) {
        if (m_ptr) m_ptr->incStrong(this);
    }
    ~sp() {
        if (m_ptr) m_ptr->decStrong(this);
    }
    sp& operator=(T* other) {
        if (other) other->incStrong(this);
        if (m_ptr) m_ptr->decStrong(this);
        m_ptr = other;
        return *this;
    }
    sp& operator=(const sp<T>& other) {
        T* otherPtr(other.m_ptr);
        if (otherPtr) otherPtr->incStrong(this);
        if (m_ptr) m_ptr->decStrong(this);
        m_ptr = otherPtr;
        return *this;
    }
    void clear() {
        if (m_ptr) {
            m_ptr->decStrong(this);
            m_ptr = nullptr;
        }
    }
    inline T& operator*() const { return *m_ptr; }
    inline T* operator->() const { return m_ptr; }
    inline T* get() const { return m_ptr; }
    inline bool operator==(const sp<T>& o) const { return m_ptr == o.m_ptr; }
    inline bool operator!=(const sp<T>& o) const { return m_ptr != o.m_ptr; }
    inline bool operator==(const T* o) const { return m_ptr == o; }
    inline bool operator!=(const T* o) const { return m_ptr != o; }
private:
    T* m_ptr;
};
} // namespace_android