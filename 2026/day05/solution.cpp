#include <bits/stdc++.h>

using namespace std;

constexpr size_t MAX_LEN = 3;

string vecToString(const vector<string> &vec)
{
    string ret = "{ ";
    for (auto &x : vec)
        ret += x + ", ";
    return ret + " }";
}

void generate(const vector<string> &buttons,
              vector<bool> &used,
              vector<string> &current,
              vector<vector<string>> &result)
{
    if (!current.empty())
        result.push_back(current);

    if (current.size() == MAX_LEN)
        return;

    for (size_t i = 0; i < buttons.size(); ++i)
    {
        if (used[i])
            continue; // remove this line to allow repeats
        used[i] = true;
        current.push_back(buttons[i]);

        generate(buttons, used, current, result);

        current.pop_back();
        used[i] = false;
    }
}

vector<vector<string>> generatePermutationsOfMaxLen(const vector<string> &buttons)
{
    vector<vector<string>> result;
    vector<bool> used(buttons.size(), false);
    vector<string> current;
    generate(buttons, used, current, result);
    return result;
}

long long listOfButtonsToValue(const vector<string> &buttons)
{
    return -1;
}

int main()
{
    cout << "2026 5" << endl;

    string inp;
    vector<string> buttons;
    while (cin >> inp)
        buttons.push_back(inp);

    cout << "Leste " << buttons.size() << " buttons " << endl;

    auto permutations = generatePermutationsOfMaxLen(buttons);
    cout << "Permutations (" << permutations.size() << "):" << endl;

    long long p1 = 0;
    for (const auto &permutation : permutations)
    {
        int val = listOfButtonsToValue(permutation);
        cout << vecToString(permutation) << " -> " << val << endl;
        p1 += val;
    }
    cout << "p1: " << p1 << endl;
}