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
    long ans[] = {1, 1};
    int p2Offset = frequencies.size() - TOP_K;
    for (int i = 0; i < TOP_K; i++)
    {
        ans[0] *= frequencies[i].first;
        ans[1] *= frequencies[i + p2Offset].first;
    }
    cout << "p1: " << ans[0] << endl;
    cout << "p2: " << ans[1] << endl;
}