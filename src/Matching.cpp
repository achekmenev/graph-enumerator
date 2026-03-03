#include "Matching.h"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <ranges>

Matching::Matching(Index pairsCount)
    : pairsCount(pairsCount)
    , matchingsCount(pairsCount > 0 ? doubleFactorial(2 * pairsCount - 1) : 1)
    , perm(2 * pairsCount)
    , usedIndices(2 * pairsCount + 1)
#ifdef FENWICK
    , fenwick(2 * pairsCount)
#endif
{
    std::ranges::iota(perm, static_cast<Index>(0));

    std::ranges::fill(usedIndices, true);
    usedIndices.back() = false;
}

/*
Matching::next() is the non-recursive version of the following algorithm, such that

Matching m(7);
do
{
    std::cout << m.perm << std::endl;
}
while (m.next());

enumerates the same matchings as
 
std::vector<Index> v(7);
generateMatchings(v);


bool indexUsed(const std::vector<Index>& matching, Index index, Index range)
{
    const auto first = matching.cbegin();
    const auto last = matching.cbegin() + range;
    return find(first, last, index) != last;
}
void generateMatchings(std::vector<Index>& matching, Index pairNum = 0)
{
    const Index pairsCount = matching.size() / 2;
    if (pairNum == pairsCount)
    {
        // Matching generated.
        for (const auto i : matching)
            std::cout << +i << ' ';
        std::cout << std::endl;

        return;
    }

    const Index firstIndex = 2 * pairNum;
    const Index secondIndex = firstIndex + 1;

    Index first = pairNum;
    while (indexUsed(matching, first, firstIndex))
        ++first;
    matching[firstIndex] = first;

    for (Index second = first + 1; second < 2 * pairsCount; ++second)
    {
        if (indexUsed(matching, second, secondIndex))
            continue;
        matching[secondIndex] = second;

        generateMatchings(matching, pairNum + 1);
    }
}
*/
bool Matching::next() noexcept
{
    const auto pairNum = pairsToRewrite();
    nextPairsFrom(pairNum);

    return pairNum != 0;
}
Index Matching::pairsToRewrite() noexcept
{
    Index pairNum = pairsCount;
    while (pairNum != 0)
    {
        --pairNum;

        const Index first = perm[2 * pairNum];
        Index& second = perm[2 * pairNum + 1];

        usedIndices[second] = false;
        // Trying to find the right place to start generate a tail of the next matching.
        second = firstUnusedIndex(second + 1);
        // Found the leftmost pair to start and changed it.
        if (second < 2 * pairsCount)
        {
            usedIndices[second] = true;
            ++pairNum;
            break;
        }
        usedIndices[first] = false;
    }

    return pairNum;
}
void Matching::nextPairsFrom(Index pairNum) noexcept
{
    while (pairNum != pairsCount)
    {
        Index& first = perm[2 * pairNum];
        Index& second = perm[2 * pairNum + 1];

        first = firstUnusedIndex(pairNum);
        second = firstUnusedIndex(first + 1);

        usedIndices[first] = true;
        usedIndices[second] = true;

        ++pairNum;
    }
}

Index Matching::firstUnusedIndex(Index lowerBound) const noexcept
{
    while (usedIndices[lowerBound])
        ++lowerBound;
    
    return lowerBound;
    //const auto start = usedIndices.begin() + lowerBound;
    //const auto stop = std::find(start, usedIndices.end(), false);
    //*stop = true;
    //return static_cast<Index>(std::distance(usedIndices.begin(), stop));
}

#ifndef FENWICK
// Simpler algorithm with worse asymptotic.
// But the performance difference is negligible on a real data.
Number Matching::rank() const
{
    Number index = 0;

    std::ranges::fill(usedIndices, false);

    Number pairMult = matchingsCount;
    for (Index pairNum = 0; pairNum < pairsCount; ++pairNum)
    {
        const Index first = perm[2 * pairNum];
        const Index second = perm[2 * pairNum + 1];

        usedIndices[first] = true;
        usedIndices[second] = true;

        const auto start = usedIndices.cbegin() + pairNum + 1;
        const auto end = usedIndices.cbegin() + second;
        const auto pairIndex = std::count(start, end, false);
        
        pairMult /= 2 * (pairsCount - pairNum) - 1;
        index += pairIndex * pairMult;
    }

    return index;
}
#else
Number Matching::rank() const
{
    fenwick.reset();

    Number answer = 0;
    Number dfac = 1;
    for (Index pairNum = pairsCount - 1; pairNum != static_cast<Index>(-1); --pairNum)
    {
        const Index first = perm[2 * pairNum];
        const Index second = perm[2 * pairNum + 1];

        fenwick.add(first);
        fenwick.add(second);

        const Index pairIndex = fenwick.getPref(second) - fenwick.getPref(first) - 1;
        answer += pairIndex * dfac;

        dfac *= 2 * (pairsCount - pairNum) - 1;
    }

    return answer;
}
#endif

bool Matching::isValid() const noexcept
{
    return (perm.size() == 2 * pairsCount) && isSorted();
}

void Matching::fromPerm(const Permutation& permutation)
{
    perm = permutation;
    sort();

    assert(isValid());
}

bool Matching::isSorted() const noexcept
{
    // Each pair must be sorted
    for (Index i = 0; i < perm.size(); i += 2)
        if (perm[i] > perm[i + 1])
            return false;

    // Pairs must be sorted
    for (Index i = 0; i + 2 < perm.size(); i += 2)
        if (perm[i] > perm[i + 2])
            return false;

    return true;
}

void Matching::sort()
{
    assert(perm.size() == 2 * pairsCount);

    // Sort any single pair.
    for (size_t i = 0; i < perm.size(); i += 2)
        if (perm[i] > perm[i + 1])
            std::swap(perm[i], perm[i + 1]);

    // Sort pairs.
    struct alignas(Index) Pair
    {
        Index first;
        Index second;
    };
    const std::span pairs(reinterpret_cast<Pair*>(perm.data()), pairsCount);
    std::ranges::sort(pairs, [](const auto& left, const auto& right)
        {
            return left.first < right.first;
        });

    assert(isSorted());
}
