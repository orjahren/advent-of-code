#include "bits/stdc++.h"
#define TOP_K 3
using namespace std;

int main()
{
    vector<int> rawFreqs;
    int inp;
    while (cin >> inp)
        rawFreqs.push_back(inp);
    map<int, int> freqMap;
    for (auto &num : rawFreqs)
        freqMap[num]++;
    vector<pair<int, int>> frequencies; // <id, freq>
    copy(freqMap.begin(), freqMap.end(), back_inserter(frequencies));
    sort(frequencies.begin(), frequencies.end(), [](const pair<int, int> &p1, const pair<int, int> &p2)
         { return p1.second > p2.second; });
    for (int p : {1, 2})
    {
        long ans = 1;
        int offset = p == 2 ? frequencies.size() - TOP_K : 0;
        for (int i = 0; i < TOP_K; i++)
            ans *= frequencies[i + offset].first;
        cout << "p" << p << ": " << ans << endl;
    }
}