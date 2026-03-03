#pragma once

#include "GraphsData.h"
#include "Matching.h"
#include "VertexSymmetry.h"


struct EnumerationOptions
{
    bool skipDisconnected;
    bool skipLoops;
    bool skipMultiedges;
};

struct GraphEnumerator
{
    GraphEnumerator(const GraphsData& graphsData, const EnumerationOptions& options = {});

    Matching matching;
    Number autGroupOrder;
    Number matchingIndex;

    bool next();

private:
    const GraphsData graphsData;
    const EnumerationOptions options;
    std::vector<bool> graphVisited;

    // In essence, these are temporary variables for the following orbit function.
    Matching matchingNew;
    VertexSymmetry vertSym;
    Permutation vertSymPerm;

    Number markOrbitAndGetAutGroup(const Matching& matchingCur);

    bool isSkip(const Permutation& matchingPerm) const;
};

std::vector<VertexSymmetry> findAutGroup(const VerticesNum& vertNum, const Permutation& matching);