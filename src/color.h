#ifndef __COLOR__
#define __COLOR__

#include <cmath>
#include <limits>
#include <string>
#include <algorithm>

#include "ValueRGB.h"

namespace color {

namespace channel {

template<typename T> T minValue() { return (T) 0; }
template<typename T> T maxValue() { return std::numeric_limits<T>::max(); }
template<typename T> T midValue() { return maxValue<T>() / T(2); }

template<> float minValue();
template<> float maxValue();

template<> double minValue();
template<> double maxValue();

template<typename T> T clamp(T value) {
    return std::max(minValue<T>(), std::min(maxValue<T>(), value));
}

}; // namespace channel

// sRGB transfer functions (IEC 61966-2-1) for a single channel value.
// Negative values, which have no display encoding, map to zero.
namespace srgb {

// Linear -> sRGB encoded
inline float encode(float linear)
{
    if(linear <= 0.0f) { return 0.0f; }
    return linear <= 0.0031308f ? 12.92f * linear
                                : 1.055f * std::pow(linear, 1.0f / 2.4f) - 0.055f;
}

// sRGB encoded -> linear
inline float decode(float encoded)
{
    if(encoded <= 0.0f) { return 0.0f; }
    return encoded <= 0.04045f ? encoded / 12.92f
                               : std::pow((encoded + 0.055f) / 1.055f, 2.4f);
}

}; // namespace srgb

}; // namespace color

#endif
