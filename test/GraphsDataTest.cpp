#include "pch.h"

#include "../src/GraphsData.h"

namespace GraphsDataTest
{
    TEST(Incidence, SomeGraph)
    {
        const GraphsData graphsData({ 1,2,1,2 });
        const Permutation incidence = { 1,2,3,3,4,4,4,5,5,5 };
        EXPECT_EQ(graphsData.incidence, incidence);
    }

    TEST(VertexIncidence, SomeGraph)
    {
        const GraphsData graphsData({ 1,2,1,2 });
        const GraphsData::VerticesIncidence vertexIncidence =
        {
            {0, 0},
            {0, 1},
            {1, 2},
            {2, 4},
            {4, 7},
            {7, 10}
        };
        EXPECT_EQ(graphsData.vertexIncidence, vertexIncidence);
    }



    TEST(HasLoops, EmptyGraph)
    {
        const GraphsData graphsData({});
        const Permutation matching = {};
        EXPECT_FALSE(graphsData.hasLoops(matching));
    }

    TEST(HasMultiedges, EmptyGraph)
    {
        const GraphsData graphsData({});
        const Permutation matching = {};
        EXPECT_FALSE(graphsData.hasMultiedges(matching));
    }

    TEST(IsConnected, EmptyGraph)
    {
        GraphsData graphsData({});
        const Permutation matching = {};
        EXPECT_TRUE(graphsData.isConnected(matching));
    }
}