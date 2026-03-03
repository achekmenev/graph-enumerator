#include "GraphsData.h"

#include <algorithm>

std::vector<Index> getIncidence(const VerticesNum& vertNum)
{
    const auto halfedgesCount = getHalfedgesCount(vertNum);
    std::vector<Index> incidenceMap(halfedgesCount);

    Index vertex = 0;
    Index halfedge = 0;
    for (Index valency = 0; valency < vertNum.size(); ++valency)
    {
        for (Index vertexNum = 0; vertexNum < vertNum[valency]; ++vertexNum)
        {
            for (Index i = 0; i < valency; ++i)
            {
                incidenceMap[halfedge++] = vertex;
            }
            ++vertex;
        }
    }
    assert(vertex == getVertexCount(vertNum));
    assert(halfedge == halfedgesCount);

    return incidenceMap;
}

GraphsData::VerticesIncidence getVertIncidence(const VerticesNum& vertsNum)
{
    const auto vertexCount = getVertexCount(vertsNum);
    GraphsData::VerticesIncidence vertIncidence(vertexCount);

    Index vertIndex = 0;
    Index vertStart = 0;
    for (Index valency = 0; valency < vertsNum.size(); ++valency)
    {
        for (Index vertId = 0; vertId < vertsNum[valency]; ++vertId)
        {
            const Index vertEnd = vertStart + valency;
            vertIncidence[vertIndex] = std::pair(vertStart, vertEnd);

            vertIndex += 1;
            vertStart += valency;
        }
    }
    assert(vertIndex == vertexCount);
    assert(vertStart == getHalfedgesCount(vertsNum));

    return vertIncidence;
}

GraphsData::GraphsData(const VerticesNum& vertNum)
    : verticesNum(vertNum)
    , edgesCount(getHalfedgesCount(vertNum) / 2)
    , vertexCount(getVertexCount(vertNum))
    , incidence(getIncidence(vertNum))
    , vertexIncidence(getVertIncidence(vertNum))
    , verticesVisited(vertexCount)
{
    if (not isValidValences(vertNum))
    {
        throw std::invalid_argument("Invalid vertex valencies");
    }
    if (edgesCount > maxPossibleEdgesCount)
    {
        throw std::invalid_argument("Too many edges");
    }
}

bool GraphsData::hasLoops(const Permutation& matching) const noexcept
{
    for (Index edgeNum = 0; edgeNum < edgesCount; ++edgeNum)
    {
        const auto edgeVertices = getEdgeVertices(matching, edgeNum);
        if (edgeVertices.first == edgeVertices.second)
        {
            return true;
        }
    }

    return false;
}

bool GraphsData::hasMultiedges(const Permutation& matching) const noexcept
{
    for (Index edge1Num = 0; edge1Num < edgesCount; ++edge1Num)
    {
        const auto edge1Vertices = getEdgeVertices(matching, edge1Num);

        for (Index edge2Num = edge1Num + 1; edge2Num < edgesCount; ++edge2Num)
        {
            const auto edge2Vertices = getEdgeVertices(matching, edge2Num);
            const auto edge2VerticesSwapped = std::pair(edge2Vertices.second, edge2Vertices.first);

            if (edge1Vertices == edge2Vertices ||
                edge1Vertices == edge2VerticesSwapped)
            {
                return true;
            }
        }
    }

    return false;
}


constexpr bool inInterval(Index x, std::pair<Index, Index> interval) noexcept
{
    return interval.first <= x && x < interval.second;
}

Index GraphsData::markConnectedComponent(const Permutation& matching, Index vertex) const noexcept
{
    Index verticesMarked = 1;
    verticesVisited[vertex] = true;

    // Half-edges incident to a given vertex.
    const auto halfedgesInterval = vertexIncidence[vertex];
    for (Index halfedgeFromPos = 0; halfedgeFromPos < matching.size(); ++halfedgeFromPos)
    {        
        const Index halfedgeFrom = matching[halfedgeFromPos];   
        if (inInterval(halfedgeFrom, halfedgesInterval))
        {
            const Index halfedgeToPos = halfedgeFromPos % 2 == 0 ? halfedgeFromPos + 1 : halfedgeFromPos - 1;
            const Index halfedgeTo = matching[halfedgeToPos];

            const Index anotherVertex = incidence[halfedgeTo];
            if (not verticesVisited[anotherVertex])
            {
                verticesMarked += markConnectedComponent(matching, anotherVertex);
            }
        }
    }

    return verticesMarked;
}

bool GraphsData::isConnected(const Permutation& matching) const
{
    if (vertexCount == 0)
    {
        return true;
    }

    std::ranges::fill(verticesVisited, false);
    // Mark all vertices in the connected component of the first vertex.
    const Index componentSize = markConnectedComponent(matching, 0);
    // A graph is connected iff all vertices were visited.
    return componentSize == vertexCount;
}

Number GraphsData::vertexSymmetryGroupOrder() const noexcept
{
    Number totalOrder = 1;

    const Index valencyBound = (Index)verticesNum.size();
    for (Index valency = 0; valency < valencyBound; ++valency)
    {
        const Index vertNum = verticesNum[valency];

        const Number directProductOrder = intPow(factorial(valency), vertNum);
        const Number semidirectProductOrder = factorial(vertNum) * directProductOrder;
        totalOrder *= semidirectProductOrder;
    }

    return totalOrder;
}