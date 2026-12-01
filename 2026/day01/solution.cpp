#include "bits/stdc++.h"
#define TOP_K 3
using namespace std;

int main()
{
    cout << "Hello 2026" << endl;
    vector<int> nums;
    int inp;
    while (cin >> inp)
        nums.push_back(inp);
    for (auto &x : nums)
        cout << x << endl;
    map<int, int> freqMap;
    // TODO: Bedre initialization?
    for (auto &num : nums)
    {
        freqMap[num] = 0;
    }
    for (auto &num : nums)
    {
        int currFreq = freqMap[num];
        freqMap[num] = currFreq + 1;
    }
    cout << "---" << endl;
    // <id, freq>
    vector<pair<int, int>> frequencies;
    for (auto &pair : freqMap)
    {
        cout << pair.first << ": " << pair.second << endl;
        frequencies.push_back(pair);
    }
    cout << "---" << endl;
    // https://stackoverflow.com/a/70659300
    sort(frequencies.begin(), frequencies.end(), [](const pair<int, int> &p1, const pair<int, int> &p2)
         {
        if (p1.second > p2.second) return true;
        if (p1.second < p2.second) return false;
        return p1.first < p2.first; });
    cout << "Sorterte freqs: " << endl;
    for (auto &x : frequencies)
        cout << x.first << ": " << x.second << endl;
    long p1 = 1;
    for (int i = 0; i < TOP_K; i++)
    {
        cout << "Sjekker med i=" << i << endl;
        pair<int, int> &p = frequencies[i];
        p1 *= p.first;
    }
    // Too low: 11884950
    // Too high 51441425
    cout << "p1: " << p1 << endl;

    long p2 = 1;
    for (int i = frequencies.size() - TOP_K; i < frequencies.size(); i++)
    {
        cout << "Sjekker med i=" << i << endl;
        pair<int, int> &p = frequencies[i];
        p2 *= p.first;
    }
    cout << "p2: " << p2 << endl;
}