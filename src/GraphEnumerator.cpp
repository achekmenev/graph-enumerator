#include "GraphEnumerator.h"

#include <algorithm>

GraphEnumerator::GraphEnumerator(const GraphsData& graphsData, const EnumerationOptions& options)
    : graphsData(graphsData)
    , matchingNew(graphsData.edgesCount)
    , vertSym(graphsData.verticesNum)
    , vertSymPerm(graphsData.edgesCount * 2)
    , options(options)
    , matching(graphsData.edgesCount)
    , graphVisited(matching.matchingsCount)
{
    matchingIndex = 0;
}

bool GraphEnumerator::isSkip(const Permutation& matchingPerm) const
{
    return (options.skipLoops && graphsData.hasLoops(matchingPerm)) ||
        (options.skipMultiedges && graphsData.hasMultiedges(matchingPerm)) ||
        (options.skipDisconnected && not graphsData.isConnected(matchingPerm));
}

bool GraphEnumerator::next()
{
    // Skip until the first unseen graph.
    while (graphVisited[matchingIndex] || isSkip(matching.perm))
    {
        assert(matchingIndex == matching.rank());

        const bool noMoreMatchings = not matching.next();
        if (noMoreMatchings)
        {
            return false;
        }
        ++matchingIndex;
    }

    // Traverse its orbit under the action of the group of vertex symmetries.
    autGroupOrder = markOrbitAndGetAutGroup(matching);

    return true;
}

Number GraphEnumerator::markOrbitAndGetAutGroup(const Matching& matchingCur)
{
    const auto graphCurPos = matchingCur.rank();
    //std::cout << "Orbit:\n";
    Number autGroupCurOrder = 0;
    do
    {
        vertSym.halfedgesPermutation(vertSymPerm);

        compose(matchingCur.perm, vertSymPerm, matchingNew.perm);
        //std::cout << matchingNew.perm << '\n';
        matchingNew.sort();

        const auto graphNewPos = matchingNew.rank();
        if (graphNewPos == graphCurPos)
        {
            ++autGroupCurOrder;
        }
        graphVisited[graphNewPos] = true;
    }
    while (vertSym.next());

    return autGroupCurOrder;
}

std::vector<VertexSymmetry> findAutGroup(const VerticesNum& vertNum, const Permutation& matching)
{
    const auto halfedgesCount = getHalfedgesCount(vertNum);
    assert(halfedgesCount % 2 == 0);
    assert(halfedgesCount == matching.size());

    VertexSymmetry vertSym(vertNum);
    Permutation vertSymPerm;

    Matching matchingNew(halfedgesCount / 2);

    std::vector<VertexSymmetry> autGroup;
    do
    {
        vertSym.halfedgesPermutation(vertSymPerm);

        compose(matching, vertSymPerm, matchingNew.perm);
        matchingNew.sort();

        if (matchingNew.perm == matching)
        {
            autGroup.push_back(vertSym);
        }
    }
    while (vertSym.next());

    return autGroup;
}