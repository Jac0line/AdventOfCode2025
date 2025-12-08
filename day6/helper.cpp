#include "helper.hpp"
#include <cctype>
#include <iostream>

// Identify column segments separated by all-space columns
static std::vector<std::pair<int, int>> findProblemColumns(const std::vector<std::string> &lines)
{
    if (lines.empty())
        return {};
    int width = lines[0].size();

    std::vector<bool> emptyCol(width, true);
    for (int c = 0; c < width; ++c)
    {
        for (const auto &row : lines)
        {
            if (c < (int)row.size() && row[c] != ' ')
            {
                emptyCol[c] = false;
                break;
            }
        }
    }

    std::vector<std::pair<int, int>> ranges;
    int start = -1;
    for (int c = 0; c < width; ++c)
    {
        if (!emptyCol[c] && start == -1)
            start = c;
        if ((emptyCol[c] || c == width - 1) && start != -1)
        {
            int end = (emptyCol[c] ? c - 1 : c);
            ranges.emplace_back(start, end);
            start = -1;
        }
    }
    return ranges;
}

std::vector<Problem> parseWorksheet(const std::vector<std::string> &lines)
{
    auto cols = findProblemColumns(lines);
    std::vector<Problem> problems;

    for (auto [L, R] : cols)
    {
        Problem p;
        // Extract column slice for each line
        for (int r = 0; r < (int)lines.size(); ++r)
        {
            std::string slice;
            if (L < (int)lines[r].size())
                slice = lines[r].substr(L, R - L + 1);

            // Trim
            int a = 0, b = slice.size() - 1;
            while (a <= b && slice[a] == ' ')
                a++;
            while (b >= a && slice[b] == ' ')
                b--;
            if (a > b)
                continue;
            std::string token = slice.substr(a, b - a + 1);

            // Last row is operator
            if (r == (int)lines.size() - 1)
            {
                if (token.size() == 1 && (token[0] == '+' || token[0] == '*'))
                    p.op = token[0];
            }
            else
            {
                // If numeric
                bool numeric = true;
                for (char c : token)
                    if (!std::isdigit(c))
                        numeric = false;
                if (numeric)
                    p.nums.push_back(std::stoll(token));
            }
        }
        problems.push_back(p);
    }
    return problems;
}

long long evaluateProblem(const Problem &p)
{
    long long result = (p.op == '*') ? 1 : 0;
    for (auto v : p.nums)
    {
        if (p.op == '*')
            result *= v;
        else
            result += v;
    }
    return result;
}

std::vector<Problem> parseWorksheetPart2(const std::vector<std::string> &lines)
{
    auto cols = findProblemColumns(lines);
    std::vector<Problem> problems;

    for (auto [L, R] : cols)
    {
        Problem p;
        int height = lines.size();

        // operator is still bottom row
        std::string opSlice = lines.back().substr(L, R - L + 1);
        for (char c : opSlice)
            if (c == '+' || c == '*')
                p.op = c;

        // Number rows = all rows except last
        int rows = height - 1;

        // For each column inside the problem, build a number top-to-bottom
        for (int c = L; c <= R; ++c)
        {
            std::string digits;

            for (int r = 0; r < rows; ++r)
            {
                char ch = (c < (int)lines[r].size() ? lines[r][c] : ' ');
                if (std::isdigit(ch))
                    digits.push_back(ch);
            }

            if (!digits.empty())
            {
                p.nums.push_back(std::stoll(digits));
            }
        }

        problems.push_back(p);
    }
    return problems;
}
