#ifndef __TEXTURE_H__
#define __TEXTURE_H__

#include <cstdint>
#include <limits>
#include <memory>
#include <map>
#include <string>
#include <utility>

#include "image.h"

struct TextureCoordinate
{
    float u, v;
};

std::ostream & operator<<(std::ostream & os, const TextureCoordinate & texcoord);

using TextureID = uint32_t;

static const TextureID NoTexture = std::numeric_limits<TextureID>::max();

using Texture = Image<float>;
using TexturePtr = std::shared_ptr<Texture>;
using TextureArray = std::vector<TexturePtr>;

// How to interpret the values stored in a texture file
enum class TextureEncoding {
    Color,     // Color data, converted to linear RGB on load
    Linear,    // Non-color data (eg. alpha masks), used as is
    NormalMap  // Normals, converted from [0, 1] to [-1, 1] on load
};

struct TextureCache
{
    TextureID loadTextureFromFile(const std::string & path,
                                  const std::string & filename,
                                  TextureEncoding encoding);

    // The same file can be loaded with more than one encoding
    std::map<std::pair<std::string, TextureEncoding>, TextureID> fileToTextureID;
    TextureArray textures;
};


#endif
