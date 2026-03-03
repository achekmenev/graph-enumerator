#pragma once

#include "basics.h"

class Fenwik
{
public:
    Fenwik(Index size)
        : fenw(size)
    {
    }
    void add(Index index)
    {
        for (; index < fenw.size(); index = (index | (index + 1)))
            ++fenw[index];
    }

    Index get_pref(Index index)
    {
        Index res = 0;
        for (; index != static_cast<decltype(index)>(-1); index = (index & (index + 1)) - 1)
            res += fenw[index];
        return res;
    }
private:
    std::vector<Index> fenw;
};

inline Number permNum(const Permutation& perm)
{
    const Index n = static_cast<Index>(perm.size());
    Fenwik fen(n);
    Number answer = 0;
    Number fac = 1;
    //for (int i = perm.size() - 1; i >= 0; --i)
    for (Index i = n - 1; i != static_cast<Index>(-1); --i)
    {
        answer += fen.get_pref(perm[i]) * fac;
        fen.add(perm[i]);

        fac *= n - i;
    }

    return answer;
}

inline Number matchNum(const Permutation& perm)
{
    const Index pairsCount = static_cast<Index>(perm.size()) / 2;

    Fenwik fen(2 * pairsCount);
    Number answer = 0;
    Number dfac = 1;
    for (Index pairNum = pairsCount - 1; pairNum != static_cast<Index>(-1); --pairNum)
    {
        const Index first = perm[2 * pairNum];
        const Index second = perm[2 * pairNum + 1];

        fen.add(first);
        fen.add(second);

        answer += (fen.get_pref(second) - fen.get_pref(first) - 1) * dfac;

        dfac *= 2 * (pairsCount - pairNum) - 1;
    }

    return answer;
}

using namespace std;

struct fenwik {
    vector <int> fenw;
    fenwik(int size) {
        fenw.resize(size + 1);
    }
    void add(int index) {
        for (; index < fenw.size(); index += index & -index) {
            fenw[index]++;
        }
    }

    int get_pref(int index) {
        int res = 0;
        for (; index > 0; index -= index & -index) {
            res += fenw[index];
        }
        return res;
    }
};

inline int get_number_of_equivalence_class(const vector<int>& permutation) {
    const int array_length = permutation.size();
    const int pairs_count = array_length / 2;

    int answer = 1;
    int dfac = 1;
    fenwik fen(array_length);

    for (int pair_num = pairs_count - 1; pair_num >= 0; --pair_num) {
        const int first = permutation[2 * pair_num];
        const int second = permutation[2 * pair_num + 1];

        fen.add(first);
        fen.add(second);

        const int pair_index = fen.get_pref(second) - fen.get_pref(first) - 1;
        answer += pair_index * dfac;

        dfac *= 2 * (pairs_count - pair_num) - 1;
    }

    return answer;
}