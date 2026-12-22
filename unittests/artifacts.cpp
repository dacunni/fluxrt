#include <gtest/gtest.h>
#include <cstdio>
#include <limits>
#include "artifacts.h"

namespace {

struct TestArtifacts : public Artifacts {
    TestArtifacts() : Artifacts(1, 1) { prefix = "artifacts_unittest_"; }
    ~TestArtifacts() {
        for(auto name : { "color.hdr", "color.png", "color_tone_mapped.png" }) {
            std::remove((prefix + name).c_str());
        }
    }
    std::shared_ptr<Image<float>> writtenColor() {
        writePixelColor();
        return readImage<float>(prefix + "color.hdr");
    }
};

TEST(Artifacts, NegativeSamplesContributeToMean) {
    TestArtifacts artifacts;
    artifacts.accumPixelColor(0, 0, { -1.0f, 0.5f, 1.0f });
    artifacts.accumPixelColor(0, 0, {  2.0f, 0.5f, 0.0f });
    auto image = artifacts.writtenColor();
    // RGBE has 8 bits of mantissa
    EXPECT_NEAR(image->get(0, 0, 0), 0.5f, 0.01f);
    EXPECT_NEAR(image->get(0, 0, 1), 0.5f, 0.01f);
    EXPECT_NEAR(image->get(0, 0, 2), 0.5f, 0.01f);
}

TEST(Artifacts, NegativeMeanIsClampedOnOutput) {
    TestArtifacts artifacts;
    artifacts.accumPixelColor(0, 0, { -1.0f, 0.5f, 0.5f });
    auto image = artifacts.writtenColor();
    EXPECT_EQ(image->get(0, 0, 0), 0.0f);
    EXPECT_NEAR(image->get(0, 0, 1), 0.5f, 0.01f);
}

TEST(Artifacts, NonFiniteSamplesAreRejected) {
    TestArtifacts artifacts;
    artifacts.accumPixelColor(0, 0, { std::numeric_limits<float>::quiet_NaN(), 1.0f, 1.0f });
    artifacts.accumPixelColor(0, 0, { 1.0f, 1.0f, 1.0f });
    auto image = artifacts.writtenColor();
    EXPECT_NEAR(image->get(0, 0, 0), 0.5f, 0.01f);
}

} // namespace

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
