#include "JoltageSolver.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>

long long JoltageSolver::solvePart1(const std::vector<std::string>& banks) {
    long long sum = 0;

    for (const auto& s : banks) {
        sum += maxTwoDigitJoltage(s);
    }
    return sum;
}

std::string JoltageSolver::solvePart2(const std::vector<std::string>& banks) {
    const int K = 12;
    __int128 total = 0;

    for (const auto& s : banks) {
        if ((int)s.size() < K)
            continue;

        std::string best = maxSubsequenceDigits(s, K);
        total += strToInt128(best);
    }

    return int128ToString(total);
}

// ------------------------
//        PART 1
// ------------------------
int JoltageSolver::maxTwoDigitJoltage(const std::string& s) {
    int n = s.size();
    int best = 0;

    for (int i = 0; i < n; i++) {
        int a = s[i] - '0';
        for (int j = i + 1; j < n; j++) {
            int b = s[j] - '0';
            best = std::max(best, a * 10 + b);
        }
    }
    return best;
}

// ------------------------
//        PART 2
// ------------------------
std::string JoltageSolver::maxSubsequenceDigits(const std::string& s, int k) {
    int n = s.size();
    int toRemove = n - k;

    std::string st;
    st.reserve(k);

    for (char c : s) {
        while (!st.empty() && toRemove > 0 && st.back() < c) {
            st.pop_back();
            --toRemove;
        }
        st.push_back(c);
    }

    if ((int)st.size() > k)
        st.resize(k);

    return st;
}

__int128 JoltageSolver::strToInt128(const std::string& s) {
    __int128 v = 0;
    for (char c : s) {
        v = v * 10 + (c - '0');
    }
    return v;
}

std::string JoltageSolver::int128ToString(__int128 x) {
    if (x == 0)
        return "0";

    bool neg = false;
    if (x < 0) {
        neg = true;
        x = -x;
    }

    std::string out;
    while (x > 0) {
        int digit = (int)(x % 10);
        out.push_back('0' + digit);
        x /= 10;
    }
    if (neg)
        out.push_back('-');

    std::reverse(out.begin(), out.end());
    return out;
}
