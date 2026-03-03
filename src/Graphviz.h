#pragma once

#include "GraphsData.h"

void writeGraphviz(const GraphsData& graphsData, const Permutation& matching, Number autGroupOrder = 0);
void callGraphviz();