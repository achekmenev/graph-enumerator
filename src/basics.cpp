#include "basics.h"

#include <numeric>

Number factorial(Index n) noexcept
{
    Number res = 1;
    for (; n > 1; --n)
        res *= n;
    return res;
}

Number intPow(Number base, Index exp) noexcept
{
    Number res = 1;
    for (; exp >= 1; --exp)
        res *= base;
    return res;
}

Index getVertexCount(const VerticesNum& vertNum)
{
    return std::reduce(vertNum.cbegin(), vertNum.cend(), static_cast<Index>(0), std::plus<Index>());
}

Index getHalfedgesCount(const VerticesNum& vertNum) noexcept
{
    Index halfEdgesCount = 0;
    for (Index valency = 1; valency < vertNum.size(); ++valency)
    {
        halfEdgesCount += valency * vertNum[valency];
    }

    return halfEdgesCount;
}

bool isValidValences(const VerticesNum& vertNum) noexcept
{
    return getHalfedgesCount(vertNum) % 2 == 0;
}

std::ostream& operator <<(std::ostream& os, const Permutation& perm)
{
    const char* separator = "";
    os << '(';
    for (const auto i : perm)
    {
        // Unary + operator converts a value to a printable integer (if it isn't already).
        // https://stackoverflow.com/questions/14644716/how-to-output-a-character-as-an-integer-through-cout
        os << separator << +i;
        separator = " ";
    }
    os << ')';

    return os;
}
