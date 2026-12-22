#include <gtest/gtest.h>
#include <cstdio>
#include "texture.h"

namespace {

class TextureLoad : public ::testing::Test {
protected:
    void SetUp() override {
        // Single RGBA pixel
        Image<uint8_t> image(1, 1, 4);
        image.data = { 0, 128, 255, 128 };
        ASSERT_TRUE(writePNG(image, filename));
    }
    void TearDown() override { std::remove(filename.c_str()); }

    const std::string filename = "texture_unittest.png";
    const float mid = 128.0f / 255.0f;
    TextureCache cache;
};

TEST_F(TextureLoad, ColorIsLinearizedExceptAlpha) {
    auto id = cache.loadTextureFromFile("", filename, TextureEncoding::Color);
    auto & texture = *cache.textures[id];
    EXPECT_FLOAT_EQ(texture.get(0, 0, 0), 0.0f);
    EXPECT_NEAR(texture.get(0, 0, 1), 0.215861f, 1e-5f);
    EXPECT_NEAR(texture.get(0, 0, 2), 1.0f, 1e-6f);
    EXPECT_FLOAT_EQ(texture.get(0, 0, 3), mid);
}

TEST_F(TextureLoad, LinearIsUnchanged) {
    auto id = cache.loadTextureFromFile("", filename, TextureEncoding::Linear);
    EXPECT_FLOAT_EQ(cache.textures[id]->get(0, 0, 1), mid);
}

TEST_F(TextureLoad, SharedNormalMapIsConvertedOnce) {
    auto id1 = cache.loadTextureFromFile("", filename, TextureEncoding::NormalMap);
    auto id2 = cache.loadTextureFromFile("", filename, TextureEncoding::NormalMap);
    EXPECT_EQ(id1, id2);
    EXPECT_FLOAT_EQ(cache.textures[id1]->get(0, 0, 0), -1.0f);
    EXPECT_FLOAT_EQ(cache.textures[id1]->get(0, 0, 1), mid * 2.0f - 1.0f);
    EXPECT_FLOAT_EQ(cache.textures[id1]->get(0, 0, 2), 1.0f);
}

TEST_F(TextureLoad, CacheSeparatesEncodings) {
    auto color = cache.loadTextureFromFile("", filename, TextureEncoding::Color);
    auto linear = cache.loadTextureFromFile("", filename, TextureEncoding::Linear);
    EXPECT_NE(color, linear);
}

TEST_F(TextureLoad, CacheHitsWithPath) {
    auto id1 = cache.loadTextureFromFile(".", filename, TextureEncoding::Color);
    auto id2 = cache.loadTextureFromFile(".", filename, TextureEncoding::Color);
    EXPECT_EQ(id1, id2);
    EXPECT_EQ(cache.textures.size(), 1u);
}

} // namespace

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
