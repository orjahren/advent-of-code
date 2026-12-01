#include "bits/stdc++.h"
using namespace std;
// TODO: Burde være generic
void printVec(vector<int> &v)
{
    for (auto &x : v)
        cout << x << endl;
}

int main()
{
    cout << "Hello 2026" << endl;
    vector<int> nums;
    int inp;
    while (cin >> inp)
        nums.push_back(inp);
    printVec(nums);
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
    vector<int> allFreqs;
    for (auto &pair : freqMap)
    {
        cout << pair.first << ": " << pair.second << endl;
        allFreqs.push_back(pair.second);
    }
    cout << "---" << endl;
    sort(allFreqs.begin(), allFreqs.end());
    printVec(allFreqs);
    vector<int> top3Ids;
    // TODO: lul
    for (int i = allFreqs.size() - 3; i < allFreqs.size(); i++)
    {
        int desiredFreq = allFreqs[i];
        // Finner ID fra frekvens. Hva med duplikater tho??
        // TODO: Dette kan obv optimaliseres :hackercat:
        for (auto &pair : freqMap)
        {
            int id = pair.first;
            int freq = pair.second;
            if (freq == desiredFreq)
            {
                top3Ids.push_back(id);
                goto ikkeSjekkRestenAvMapet;
                // TODO: Burde man flagge at man har konsummert denne IDen? Ref uklar spec ved duplikater
            }
        }
    ikkeSjekkRestenAvMapet:
    }
    cout << "---" << endl;
    printVec(top3Ids);
    long p1 = top3Ids[0] * top3Ids[1] * top3Ids[2];
    cout << "p1: " << p1 << endl;
}