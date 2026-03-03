#include "pch.h"

#include "../src/Matching.h"

#include <algorithm>
#include <random>
#include <numeric>

namespace MatchingTest
{
    class SmallPairsCount : public testing::TestWithParam<Index> {};

    TEST_P(SmallPairsCount, MatchingNextTotalCount)
    {
        const Index pairsCount = GetParam();
        Matching matching(pairsCount);

        Number matchingsGenerated = 0;
        do
        {
            ++matchingsGenerated;
        }
        while (matching.next());

        EXPECT_EQ(matchingsGenerated, matching.matchingsCount);
    }

    std::set<Permutation> allMatchings(Index pairsCount)
    {
        std::set<Permutation> matchings;

        Matching match(pairsCount);
        Permutation perm(2 * pairsCount);
        std::ranges::iota(perm, static_cast<Permutation::value_type>(0));
        do
        {
            match.fromPerm(perm);
            matchings.insert(match.perm);
        }
        while (std::ranges::next_permutation(perm).found);

        return matchings;
    }
    TEST_P(SmallPairsCount, Next)
    {
        const Index pairsCount = GetParam();

        const auto setOfMatchings = allMatchings(pairsCount);

        Number matchingsGenCount = 0;
        Matching matching(pairsCount);
        EXPECT_EQ(matching.matchingsCount, setOfMatchings.size());
        do
        {
            ++matchingsGenCount;
            EXPECT_TRUE(setOfMatchings.contains(matching.perm));
        }
        while (matching.next());
        
        EXPECT_EQ(matchingsGenCount, setOfMatchings.size());
    }

    TEST_P(SmallPairsCount, Rank)
    {
        const Index pairsCount = GetParam();
        Matching matching(pairsCount);

        Number actualPos = 0;
        do
        {
            const auto rank = matching.rank();
            EXPECT_EQ(rank, actualPos)
                //<< "Matching " << matching.perm << " rank " << rank << " differs from " << actualPos;
                << "Matching " << std::format("{}", matching.perm) << " rank " << rank << " differs from " << actualPos;
                //<< "Matching rank " << rank << " differs from " << actualPos;
            ++actualPos;
        }
        while (matching.next());
    }

    TEST_P(SmallPairsCount, FromPerm)
    {
        const Index pairsCount = GetParam();

        Matching matching(pairsCount);

        Permutation perm(2 * pairsCount);
        std::ranges::iota(perm, static_cast<Permutation::value_type>(0));
        do
        {
            matching.fromPerm(perm);
            EXPECT_TRUE(matching.isValid());
        }
        while (std::ranges::next_permutation(perm).found);
    }

    const Index minPairsCount = 0;
    const Index maxPairsCount = 5;
    //INSTANTIATE_TEST_SUITE_P(SmallPairsCountGroup, SmallPairsCountTestSuite,
    INSTANTIATE_TEST_CASE_P(Matching, SmallPairsCount,
        testing::Range(minPairsCount, maxPairsCount));

    TEST(Sort, LargePairsCount)
    {
        const Index pairsCount = 60;
        Matching matching(pairsCount);

        std::random_device rd;
        std::mt19937 g(rd());

        const int randomPermsCount = 10;
        for (int i = 0; i < randomPermsCount; ++i)
        {
            std::ranges::shuffle(matching.perm, g);
            matching.sort();
            EXPECT_TRUE(matching.isValid());
        }
    }

    TEST(Valid, SomeExamples)
    {
        // All valid permutations corresponding to perfect matchings for a first few pairs count.
        using ValidPermutations = std::vector<Permutation>;
        const std::vector<ValidPermutations> validPerms =
        {
            { {} },
            { {0, 1} },
            {
                {0, 1, 2, 3},
                {0, 2, 1, 3},
                {0, 3, 1, 2},
            }
        };

        for (Index pairsCount = 0; pairsCount < validPerms.size(); ++pairsCount)
        {
            const auto& matchings = validPerms[pairsCount];
            Matching matching(pairsCount);
            do
            {
                bool isValid = std::ranges::find(matchings, matching.perm) != matchings.cend();
                EXPECT_EQ(matching.isValid(), isValid);
            }
            while (std::ranges::next_permutation(matching.perm).found);
        }
    }
}