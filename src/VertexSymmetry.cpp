#include "VertexSymmetry.h"

#include <algorithm>
#include <cassert>
#include <numeric>

VertexSymmetry::VertexSymmetry(const VerticesNum& verticesOfGivenValencyCount)
    : halfedgesNum(getHalfedgesCount(verticesOfGivenValencyCount))
{
    assert(halfedgesNum % 2 == 0);
    //vertNum = verticesOfGivenValencyCount;
    const auto& vertNum = verticesOfGivenValencyCount;

    vertSymGroup.resize(vertNum.size());
    for (Index valency = 0; valency < vertNum.size(); ++valency)
    {
        auto& [topGroup, baseGroups] = vertSymGroup[valency];

        topGroup.resize(vertNum[valency]);
        std::ranges::iota(topGroup, static_cast<Index>(0));
        if (topGroup.size() > 1)
        {
            nonTrivialPerms.push_back(&topGroup);
        }

        baseGroups.resize(vertNum[valency]);
        for (auto& baseGroup : baseGroups)
        {
            baseGroup.resize(valency);
            std::ranges::iota(baseGroup, static_cast<Index>(0));
            if (valency > 1)
            {
                nonTrivialPerms.push_back(&baseGroup);
            }
        }
    }
}

Number VertexSymmetry::groupOrder() const noexcept
{
    Number totalOrder = 1;

    const Index valencyBound = static_cast<Index>(vertSymGroup.size());
    for (Index valency = 0; valency < valencyBound; ++valency)
    {
        const auto& [topGroup, baseGroups] = vertSymGroup[valency];
        assert(topGroup.size() == baseGroups.size());

        const Index verticesNum = static_cast<Index>(topGroup.size());

        const Number directProductOrder = intPow(factorial(valency), verticesNum);
        const Number semidirectProductOrder = factorial(verticesNum) * directProductOrder;
        totalOrder *= semidirectProductOrder;
    }

    return totalOrder;
}

void VertexSymmetry::halfedgesPermutation(Permutation& perm) const noexcept
{
    assert(perm.size() == halfedgesNum);

    // Semidirect group acts on indices [semidirectStart, semidirectStart + d * vertCount[d]) in the S_{2m}.
    Index semidirectStart = 0;
    const Index valencyBound = static_cast<Index>(vertSymGroup.size());
    for (Index valency = 1; valency < valencyBound; ++valency)
    {
        const auto& [topGroup, baseGroups] = vertSymGroup[valency];
        assert(topGroup.size() == baseGroups.size());

        const Index verticesNum = static_cast<Index>(baseGroups.size());
        for (Index baseGroupId = 0; baseGroupId < verticesNum; ++baseGroupId)
        {
            const auto& basePerm = baseGroups[baseGroupId];
            assert(basePerm.size() == valency);

            // i-th base group acts on half-edges with indices
            // [semidirectStart + i * d, semidirectStart + (i + 1) * d)
            const Index minHalfedge = semidirectStart + baseGroupId * valency;

            // Position in the set of groups of corolla permutations.
            const Index baseGroupPos = topGroup[baseGroupId];
            // Position in S_{2m} at which indices of half-edges of a given corolla begin.
            const Index baseGroupStart = semidirectStart + baseGroupPos * valency;
            for (Index i = 0; i < valency; ++i)
            {
                perm[baseGroupStart + i] = minHalfedge + basePerm[i];
            }
        }

        semidirectStart += valency * verticesNum;
    }
}

bool VertexSymmetry::next()
{
    bool morePerm = false;

    for (Permutation* perm : nonTrivialPerms)
    {
        morePerm = std::next_permutation(perm->begin(), perm->end());
        if (morePerm)
            break;
    }

    return morePerm;
}

std::ostream& operator <<(std::ostream& os, const VertexSymmetry& vertSym)
{
    const auto& group = vertSym.vertSymGroup;
    for (Index valency = 0; valency < group.size(); ++valency)
    {
        const auto& [topGroup, baseGroups] = group[valency];

        if (not topGroup.empty())
        {
            os << "d=" << +valency << ": ";
            os << topGroup << ", ";

            const char* separator = "";
            for (const auto& baseGroup : baseGroups)
            {
                os << separator << baseGroup;
                separator = "x";
            }
            os << '\n';
        }
    }

    return os;
}