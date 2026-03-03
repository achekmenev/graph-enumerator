#pragma once

#include "basics.h"

#include <algorithm>

// 2DO: implement perm gen with one swap difference
// https://rosettacode.org/wiki/Permutations/Rank_of_a_permutation#Python:_Trotter-Johnson
// https://en.wikipedia.org/wiki/Steinhaus%E2%80%93Johnson%E2%80%93Trotter_algorithm
// paper by Sedgewick entitled "Permutation generation methods"
// https://mathoverflow.net/questions/306926/loopless-algorithm-for-generating-permutations-steinhaus-johnson-trotter
// https://www.geeksforgeeks.org/johnson-trotter-algorithm/

// More sophisticated ranking algorithm
#define FENWICK

struct Matching
{
    Matching(Index pairsCount);

    bool next() noexcept;
    Number rank() const;
    bool isValid() const noexcept;

    void fromPerm(const Permutation& permutation);
    void sort();

    const Index pairsCount;
    const Number matchingsCount;

    Permutation perm;

private:
    Index firstUnusedIndex(Index lowerBound) const noexcept;

    Index pairsToRewrite() noexcept;
    void nextPairsFrom(Index pairNum) noexcept;

    bool isSorted() const noexcept;

    mutable std::vector<bool> usedIndices;
#ifdef FENWICK
    // https://cp-algorithms.com/data_structures/fenwick.html
    class Fenwick
    {
    public:
        Fenwick(Index size)
            : fenw(size)
        {
        }
        void reset()
        {
            std::ranges::fill(fenw, static_cast<Index>(0));
        }

        void add(Index index)
        {
            assert(index < fenw.size());

            for (; index < fenw.size(); index = index | (index + 1))
            {
                ++fenw[index];
            }
        }

        Index getPref(Index index)
        {
            assert(index < fenw.size());

            Index res = 0;
            // Equivalent of >= 0 working for unsigned types too.
            for (; index != static_cast<decltype(index)>(-1); index = (index & (index + 1)) - 1)
            {
                res += fenw[index];
            }

            return res;
        }
    private:
        std::vector<Index> fenw;
    };
    mutable Fenwick fenwick;
#endif
};
