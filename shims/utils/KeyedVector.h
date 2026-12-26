#pragma once
#include <stddef.h>
#include <stdint.h>
#include <utility>
#include <vector>
// ensure_ssize_t_is_defined
#ifndef _SSIZE_T_DEFINED
typedef ptrdiff_t ssize_t;
#define _SSIZE_T_DEFINED
#endif
namespace android {
// minimal_keyed_vector_shim
template <typename KEY, typename VALUE>
class KeyedVector {
public:
    KeyedVector() = default;
    virtual ~KeyedVector() = default;
    inline size_t size() const { return mData.size(); }
    inline bool isEmpty() const { return mData.empty(); }
    inline void clear() { mData.clear(); }
    ssize_t indexOfKey(const KEY& key) const {
        for (size_t i = 0; i < mData.size(); ++i) {
            if (mData[i].first == key) return static_cast<ssize_t>(i);
        }
        return -1;
    }
    const VALUE& valueFor(const KEY& key) const {
        ssize_t i = indexOfKey(key);
        return mData[static_cast<size_t>(i)].second;
    }
    const VALUE& valueAt(size_t index) const {
        return mData[index].second;
    }
    const KEY& keyAt(size_t index) const {
        return mData[index].first;
    }
    VALUE& editValueFor(const KEY& key) {
        ssize_t i = indexOfKey(key);
        return mData[static_cast<size_t>(i)].second;
    }
    VALUE& editValueAt(size_t index) {
        return mData[index].second;
    }
    ssize_t add(const KEY& key, const VALUE& value) {
        ssize_t i = indexOfKey(key);
        if (i >= 0) {
            mData[static_cast<size_t>(i)].second = value;
            return i;
        }
        mData.emplace_back(key, value);
        return static_cast<ssize_t>(mData.size() - 1);
    }
    ssize_t replaceValueFor(const KEY& key, const VALUE& item) {
        return add(key, item);
    }
    ssize_t replaceValueAt(size_t index, const VALUE& item) {
        mData[index].second = item;
        return static_cast<ssize_t>(index);
    }
    ssize_t removeItem(const KEY& key) {
        ssize_t i = indexOfKey(key);
        if (i >= 0) {
            mData.erase(mData.begin() + i);
        }
        return i;
    }
    ssize_t removeItemsAt(size_t index, size_t count = 1) {
        if (index < mData.size()) {
            size_t end = index + count;
            if (end > mData.size()) end = mData.size();
            mData.erase(mData.begin() + index, mData.begin() + end);
        }
        return static_cast<ssize_t>(index);
    }
private:
    std::vector<std::pair<KEY, VALUE>> mData;
};
// keyed_vector_with_default_fallback
template <typename KEY, typename VALUE>
class DefaultKeyedVector : public KeyedVector<KEY, VALUE> {
public:
    inline DefaultKeyedVector(const VALUE& defValue = VALUE()) : mDefault(defValue) {}
    const VALUE& valueFor(const KEY& key) const {
        ssize_t i = this->indexOfKey(key);
        return i >= 0 ? this->valueAt(static_cast<size_t>(i)) : mDefault;
    }
private:
    VALUE mDefault;
};
} // namespace_android