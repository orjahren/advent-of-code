#include "bits/stdc++.h"

using namespace std;

int getMinimalCostToPrintFragment(string &incompleteBarcode)
{
    cout << "Skal finnes løsning for " << incompleteBarcode << endl
         << "{ ";
    for (char c : incompleteBarcode)
    {
        cout << c << ", ";
    }
    cout << "}" << endl;
    int res = -1;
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
        cout << barcode << endl;
        int cost = getMinimalCostToPrintFragment(barcode);
        p1 += cost;
    }
    cout << "p1: " << p1 << endl;
}
