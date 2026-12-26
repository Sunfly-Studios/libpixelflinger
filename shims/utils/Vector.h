#pragma once
#include <stddef.h>
#include <stdint.h>
#include <vector>
// ensure_ssize_t_is_defined
#ifndef _SSIZE_T_DEFINED
typedef ptrdiff_t ssize_t;
#define _SSIZE_T_DEFINED
#endif

// noop_android_type_traits_macro
#ifndef ANDROID_BASIC_TYPES_TRAITS
#define ANDROID_BASIC_TYPES_TRAITS(T)
#endif

namespace android {
// minimal_vector_shim
template <typename TYPE>
class Vector {
public:
    typedef TYPE value_type;
    Vector() = default;
    Vector(const Vector<TYPE>& rhs) = default;
    virtual ~Vector() = default;
    inline size_t size() const { return mData.size(); }
    inline bool isEmpty() const { return mData.empty(); }
    inline size_t capacity() const { return mData.capacity(); }
    inline void clear() { mData.clear(); }
    inline ssize_t setCapacity(size_t size) {
        mData.reserve(size);
        return static_cast<ssize_t>(mData.capacity());
    }
    inline ssize_t resize(size_t size) {
        mData.resize(size);
        return static_cast<ssize_t>(mData.size());
    }
    inline const TYPE* array() const { return mData.data(); }
    inline TYPE* editArray() { return mData.data(); }
    inline const TYPE& operator[](size_t index) const { return mData[index]; }
    inline const TYPE& itemAt(size_t index) const { return mData[index]; }
    inline TYPE& editItemAt(size_t index) { return mData[index]; }
    inline const TYPE& top() const { return mData.back(); }
    inline TYPE& editTop() { return mData.back(); }
    inline ssize_t push() {
        mData.emplace_back();
        return static_cast<ssize_t>(mData.size() - 1);
    }
    inline ssize_t push(const TYPE& item) {
        mData.push_back(item);
        return static_cast<ssize_t>(mData.size() - 1);
    }
    inline void push_back(const TYPE& item) { mData.push_back(item); }
    inline void pop() {
        if (!mData.empty()) mData.pop_back();
    }
    inline ssize_t add() { return push(); }
    inline ssize_t add(const TYPE& item) { return push(item); }
    inline ssize_t insertAt(size_t index, size_t numItems = 1) {
        mData.insert(mData.begin() + index, numItems, TYPE());
        return static_cast<ssize_t>(index);
    }
    inline ssize_t insertAt(const TYPE& item, size_t index, size_t numItems = 1) {
        mData.insert(mData.begin() + index, numItems, item);
        return static_cast<ssize_t>(index);
    }
    inline ssize_t replaceAt(const TYPE& item, size_t index) {
        mData[index] = item;
        return static_cast<ssize_t>(index);
    }
    inline ssize_t removeItemsAt(size_t index, size_t count = 1) {
        if (index < mData.size()) {
            size_t end = index + count;
            if (end > mData.size()) end = mData.size();
            mData.erase(mData.begin() + index, mData.begin() + end);
        }
        return static_cast<ssize_t>(index);
    }
    inline ssize_t removeAt(size_t index) { return removeItemsAt(index, 1); }
    inline typename std::vector<TYPE>::iterator begin() { return mData.begin(); }
    inline typename std::vector<TYPE>::iterator end() { return mData.end(); }
    inline typename std::vector<TYPE>::const_iterator begin() const { return mData.begin(); }
    inline typename std::vector<TYPE>::const_iterator end() const { return mData.end(); }
private:
    std::vector<TYPE> mData;
};
} // namespace_android