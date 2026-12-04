#include "bits/stdc++.h"

using namespace std;

// https://www.geeksforgeeks.org/dsa/longest-repeating-subsequence/
int longestRepSubseq(string &s)
{

    int n = s.length();

    // Create a 1D array for the current row
    vector<int> curr(n + 1, 0);

    // Variable to store dp[i-1][j-1] for each (i, j)
    // This helps to track the diagonal value from the previous iteration
    int match = 0;

    for (int i = 1; i <= n; i++)
    {

        // Reset match to 0 for the new row
        match = 0;

        for (int j = 1; j <= n; j++)
        {

            // Store the current cell value before updating
            int tmp = curr[j];

            // If characters match and indices are different
            if (s[i - 1] == s[j - 1] && i != j)
            {
                // Add 1 to the diagonal value
                curr[j] = 1 + match;
            }
            else
            {
                // Take the maximum value between left and top cells
                curr[j] = max(curr[j], curr[j - 1]);
            }
            // Update match to the previous cell value
            match = tmp;
        }
    }

    return curr[n] == 0 ? s.size() : curr[n];
}

int getMinimalCostToPrintFragment(string &incompleteBarcode)
{
    cout << "Skal finne løsning for " << incompleteBarcode << endl
         << "{ ";
    for (char c : incompleteBarcode)
    {
        cout << c << ", ";
    }
    cout << "}" << endl;

    vector<char> dense;
    for (int i = 0; i < incompleteBarcode.size(); i++)
    {
        char c = incompleteBarcode[i];
        if (c != '?')
            dense.push_back(c);
    }

    if (dense.size() == 0)
    {
        return 1;
    }

    string stringifiedDense(dense.begin(), dense.end());
    cout << "Dense string: " << stringifiedDense << endl;
    int res = longestRepSubseq(stringifiedDense);
    // res += incompleteBarcode.length() - res;

    return res;
}

int main()
{
    cout << "2026 4" << endl;

    string inp;
    vector<string> incompleteBarcodes;

    while (cin >> inp)
        incompleteBarcodes.push_back(inp);

    cout << "Leste " << incompleteBarcodes.size() << " ufullstendige strekkoder " << endl;

    int p1 = 0;
    for (string &barcode : incompleteBarcodes)
    {
        int cost = getMinimalCostToPrintFragment(barcode);
        cout << barcode << " -> " << cost << endl;
        cout << endl;
        p1 += cost;
    }
    cout << "p1: " << p1 << endl;
    // Too low: 5109, 5833
}
