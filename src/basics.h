#pragma once

#include <cassert>
#include <cstdint>
#include <format>
#include <iostream>
#include <limits>
#include <vector>

using Index = uint_fast8_t;
using Number = std::vector<bool>::size_type;

using Permutation = std::vector<Index>;
using VerticesNum = std::vector<Index>;

Number factorial(Index n) noexcept;
constexpr Number doubleFactorial(Index n) noexcept
{
    Number res = 1;
    for (; n > 1; n -= 2)
        res *= n;
    return res;
}
Number intPow(Number base, Index exp) noexcept;

// (2 * maxPossiblePairsCount - 1)!! must be less than maxArrayIndex.
const Index maxPossibleEdgesCount = []() constexpr -> Index
    {
        constexpr auto maxArrayIndex = std::numeric_limits<Number>::max();

        Index m = 1;
        while (doubleFactorial(2 * m - 1) <= maxArrayIndex / (2 * m + 1))
            ++m;

        return m;
    } ();

// Number of perfect matchings on the set of 2m elements
constexpr Number matchingsCount(Index pairsCount) noexcept
{
    return pairsCount > 0 ? doubleFactorial(2 * pairsCount - 1) : 1;
}

// Number of half-edges in a graph with vertNum[d] verdices of valency d = 0, ..., vertNum.size()-1.
Index getHalfedgesCount(const VerticesNum& vertNum) noexcept;
Index getVertexCount(const VerticesNum& vertNum);

bool isValidValences(const VerticesNum& vertNum) noexcept;

// res = perm2 \circ perm1
constexpr void compose(const Permutation& perm1, const Permutation& perm2, Permutation& res) noexcept
{
    assert(res.size() == perm1.size());
    assert(res.size() == perm2.size());

    for (Index i = 0; i < res.size(); ++i)
    {
        res[i] = perm2[perm1[i]];
    }
}

std::ostream& operator <<(std::ostream& os, const Permutation& perm);

template<>
struct std::formatter<Permutation>
{
    constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();  // no format specifiers are used here
    }

    auto format(const Permutation& perm, std::format_context& ctx) const
    {
        auto out = ctx.out();
        *out++ = '(';
        for (std::size_t i = 0; i < perm.size(); ++i)
        {
            if (i > 0) *out++ = ' ';
            // Cast to int to ensure numeric output (Index may be unsigned char)
            out = std::format_to(out, "{}", static_cast<int>(perm[i]));
        }
        *out++ = ')';
        return out;
    }
};