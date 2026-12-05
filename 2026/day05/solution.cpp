#include "bits/stdc++.h"

using namespace std;

vector<vector<string>> generatePermutationsOfMaxLen3(vector<string> &buttons)
{
    vector<vector<string>> permutations;

    return permutations;
}

int listOfButtonsToValue(vector<string> buttons)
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

    auto permutations = generatePermutationsOfMaxLen3(buttons);

    int p1 = 0;
    for (auto permutation : permutations)
    {
        int val = listOfButtonsToValue(permutation);
        p1 += val;
    }
    cout << "p1: " << p1 << endl;
    // Too low: 5109, 5833
}
