#include <gtest/gtest.h>
#include <vector>
#include "ftiqa/statistical_analysis.hpp"

TEST(StatisticalAnalysisTest, EachKurtosisRowHasOneValuePerDescriptor) {
    const std::vector<std::vector<double>> dataset = {{5, 1, 4, 2, 3}, {9, 2, 2, 7, 1}};
    std::vector<std::vector<double>> probabilities, kurtosisArray;

    StatisticalAnalysis analysis;
    analysis.computeKurtosisAllCropSizes(dataset, probabilities, kurtosisArray);

    ASSERT_EQ(kurtosisArray.size(), 5u);
    EXPECT_NEAR(kurtosisArray[0][0], -1.3, 1e-12);
    for (const auto& row : kurtosisArray) {
        EXPECT_EQ(row.size(), dataset.size());
    }
}
