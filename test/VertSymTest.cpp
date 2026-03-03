#include "pch.h"

#include "../src/VertexSymmetry.h"

#include <algorithm>
#include <span>

namespace VertSymTest
{

    class SmallVertNums : public testing::TestWithParam<VerticesNum>
    {
    public:
        static const std::vector<VerticesNum> vertNums;
    };

    const std::vector<VerticesNum> SmallVertNums::vertNums =
    {
        {0},
        {1},
        {2},
        {0,2},
        {2,2},
        {0,0,0},
        {0,0,1},
        {0,0,2},
        {2,0,2},
        {0,3,0,1},
        {0,0,0,2}
    };

    TEST_P(SmallVertNums, VertexSymmetryNextTotalCount)
    {
        const VerticesNum& vertNum = GetParam();
        VertexSymmetry vertSym(vertNum);

        Number vertSymGenerated = 0;
        do
        {
            ++vertSymGenerated;
        }
        while (vertSym.next());

        EXPECT_EQ(vertSymGenerated, vertSym.groupOrder());
    }


    //constexpr VerticesNum vns[] = {{0, 2}, {2, 2}};
    //constexpr VerticesNum vn = []() constexpr -> VerticesNum { constexpr VerticesNum v(2);  return v; } ();
    //INSTANTIATE_TEST_SUITE_P(VertexSymmetry, SmallVertNums,
    INSTANTIATE_TEST_CASE_P(VertexSymmetry, SmallVertNums,
        testing::ValuesIn(SmallVertNums::vertNums));

    TEST(HalfedgesPermutation, SomeExamples)
    {
        using SetOfPerms = std::vector<Permutation>;
        using TestData = std::pair<VerticesNum, SetOfPerms>;
        std::vector<TestData> testsData =
        {
            {   // An empty graph has only the empty half-edges permutation
                {},
                {
                    {}
                }
            },
            {   // So a graph with one vertex only, without edges
                {1},
                {
                    {}
                }
            },
            {   // A graph with two vertices without edges has a non-trivial symmetry group, but it induces still the empty permutation of half-edges.
                {2},
                {
                    {},
                    {}
                }
            },
            {
                {0, 2},  // valency data
                {   // half-edges permutations
                    {0, 1},
                    {1, 0}
                }
            },
            {
                {0, 0, 2},  // valency data
                {   // half-edges permutations
                    {0, 1, 2, 3},
                    {0, 1, 3, 2},
                    {1, 0, 2, 3},
                    {1, 0, 3, 2},
                    {2, 3, 0, 1},
                    {2, 3, 1, 0},
                    {3, 2, 0, 1},
                    {3, 2, 1, 0}
                }
            },
            {   // One disconnected vertex should not change the symmetry group.
                { 1, 0, 2 },  // valency data
                {   // half-edges permutations
                    {0, 1, 2, 3},
                    {0, 1, 3, 2},
                    {1, 0, 2, 3},
                    {1, 0, 3, 2},
                    {2, 3, 0, 1},
                    {2, 3, 1, 0},
                    {3, 2, 0, 1},
                    {3, 2, 1, 0}
                }
            }
        };

        for (const auto& testData : testsData)
        {
            const auto& vertNum = testData.first;
            auto actualVertSymPerms = testData.second;
            std::sort(actualVertSymPerms.begin(), actualVertSymPerms.end());

            VertexSymmetry vertSym(vertNum);
            std::vector<Permutation> vertSymPerms;
            do
            {
                Permutation perm(vertSym.halfedgesNum);
                vertSym.halfedgesPermutation(perm);

                vertSymPerms.push_back(perm);
            }
            while (vertSym.next());
            std::sort(vertSymPerms.begin(), vertSymPerms.end());

            EXPECT_EQ(vertSymPerms, actualVertSymPerms);
        }
    }
}