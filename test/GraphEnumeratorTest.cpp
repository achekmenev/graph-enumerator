#include "pch.h"

#include "../src/GraphEnumerator.h"

#include <vector>

namespace GraphEnumeratorTest
{
    class SomeVertNums : public testing::TestWithParam<VerticesNum>
    {
    public:
        static const std::vector<VerticesNum> vertNums;
    };

    const std::vector<VerticesNum> SomeVertNums::vertNums =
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
        {0,0,0,2},
        {1,1,1,1},
        {0,1,2,1},
        {0,1,3,1},
        {0,1,0,3},
        {0,3,2,1}
    };

    TEST_P(SomeVertNums, Next)
    {
        const VerticesNum& vertNum = GetParam();

        const GraphsData graphsData(vertNum);
        GraphEnumerator g(graphsData);

        std::vector<Number> auts;
        while (g.next())
        {
            auts.push_back(g.autGroupOrder);
        }

        // ---
        // \      1             (2m-1)!!
        // /   ------- = -----------------------
        // --- |Aut G|   \prod_d=0^D V_d! d!^V_d
        //  G
        //
        // We multiply the equality by all denominators and make calculations using the modulo arithmetic.

        ASSERT_TRUE(std::is_unsigned<Number>::value);

        Number numerator = 0;
        for (Number i = 0; i < auts.size(); ++i)
        {
            Number a = 1;
            for (Number j = 0; j < auts.size(); ++j)
            {
                if (j != i)
                {
                    a *= auts[j];
                }
            }
            numerator += a;
        }
        const Number lhs = numerator * graphsData.vertexSymmetryGroupOrder();

        Number denominator = 1;
        for(const auto a : auts)
        {
            denominator *= a;
        }
        const Number rhs = denominator * matchingsCount(graphsData.edgesCount);

        EXPECT_EQ(lhs, rhs);
    }

    //INSTANTIATE_TEST_SUITE_P(VertexSymmetry, SmallVertNums,
    INSTANTIATE_TEST_CASE_P(GraphEnumerator, SomeVertNums,
        testing::ValuesIn(SomeVertNums::vertNums));
}