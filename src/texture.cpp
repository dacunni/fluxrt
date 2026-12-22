#include <iostream>
#include "texture.h"
#include "Logger.h"

std::ostream & operator<<(std::ostream & os, const TextureCoordinate & texcoord)
{
    os << "TexCoord u " << texcoord.u << " v " << texcoord.v;
    return os;
}

TextureID TextureCache::loadTextureFromFile(const std::string & path,
                                            const std::string & filename,
                                            TextureEncoding encoding)
{
    auto & logger = getLogger();

    // Fix separators to ensure Unix-style paths
    std::string texname = filename;
    std::replace(texname.begin(), texname.end(), '\\', '/');
    if(!path.empty()) {
        texname = path + '/' + texname;
    }
    const auto key = std::make_pair(texname, encoding);
    auto ft = fileToTextureID.find(key);

    TextureID textureID = NoTexture;
    if(ft != fileToTextureID.end()) {
        // Texture is in the cache
        logger.debugf("Texture in cache '%s'", texname.c_str());
        textureID = ft->second;
    }
    else {
        // Cache miss. Load the texture and update the cache.
        textureID = textures.size();
        std::shared_ptr<Texture> texture;
        logger.debugf("Reading image file '%s'", texname.c_str());
        if(encoding == TextureEncoding::Color) {
            texture = readColorImage(texname);
        }
        else {
            texture = readImage<float>(texname);
        }
        if(encoding == TextureEncoding::NormalMap) {
            for(auto & v : texture->data) {
                v = v * 2.0f - 1.0f;
            }
        }
        texture->outOfBoundsBehavior = Image<float>::Repeat;
        textures.push_back(texture);
        fileToTextureID[key] = textureID;
    }

    return textureID;
}

