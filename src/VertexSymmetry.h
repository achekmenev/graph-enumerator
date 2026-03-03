#pragma once

#include "basics.h"

// Group of "vertex symmetries". It's the direct product of semidirect products
class VertexSymmetry
{
public:
    VertexSymmetry(const VerticesNum& verticesOfGivenValencyCount);

    Number groupOrder() const noexcept;

    // Injection of the subgroup of symmetries of vertices with non-zero valencvy
    // to the S_{2m} group of permutation of half-edges.
    void halfedgesPermutation(Permutation& perm) const noexcept;
    const Index halfedgesNum;

    // Analogous to std::next_permutation but for a group.
    bool next();

    friend std::ostream& operator <<(std::ostream& os, const VertexSymmetry& vertSym);
private:
    using BaseGroups = std::vector<Permutation>;
    using Semidirect = std::pair<Permutation, BaseGroups>;
    using IsomGroup = std::vector<Semidirect>;

    //VerticesNum vertNum;
    IsomGroup vertSymGroup;
    std::vector<Permutation*> nonTrivialPerms; // Every nontrivial permutation group, both top and base.
};