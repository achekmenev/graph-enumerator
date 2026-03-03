#pragma once

#include "basics.h"

// Grouppoid of graphs with a fixed number of vertices with a given valency.
struct GraphsData
{
    GraphsData(const VerticesNum& vertNum);

    const VerticesNum verticesNum;
    const Index vertexCount;
    const Index edgesCount;

    // Incidence is a map from a set of half-edges to a set of vertices.
    // 
    // 0 1 2  3    4     5   vertices
    //   | | / \  /|\   /|\
    //   0 1 2 3 4 5 6 7 8 9 half-edges
    // Incidence map from the set of half-edges to the set of vertices.
    const std::vector<Index> incidence;
    // Inverse of the incidence function: interval [a, b) of half-edges incident to a given vertex.
    using VertexIncidenceInterval = std::pair<Index, Index>;
    using VerticesIncidence = std::vector<VertexIncidenceInterval>;
    const VerticesIncidence vertexIncidence;

    // Functions related to the topology of a graph from the gruppoid given by a permutation.
    bool hasLoops(const Permutation& matching) const noexcept;
    bool hasMultiedges(const Permutation& matching) const noexcept;
    bool isConnected(const Permutation& matching) const;

    Number vertexSymmetryGroupOrder() const noexcept;

    std::pair<Index, Index> getEdgeVertices(const Permutation& matching, Index edgeNum) const noexcept
    {
        const auto edge = std::pair(matching[2 * edgeNum], matching[2 * edgeNum + 1]);
        return std::pair(incidence[edge.first], incidence[edge.second]);
    }
private:
    // Auxiliary array for the function isConnected.
    mutable std::vector<bool> verticesVisited;
    // Visits all vertices in the connected component of a given vertex and returns the size of the component.
    Index markConnectedComponent(const Permutation& matching, Index vertex) const noexcept;
};
