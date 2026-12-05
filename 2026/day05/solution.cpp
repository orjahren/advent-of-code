#include <bits/stdc++.h>
typedef long long ll;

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
        // if (used[i])
        // continue; // remove this line to allow repeats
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

string decToOct(const string &dec)
{
    long long n = stoll(dec); // decimal string -> number
    ostringstream oss;
    oss << oct << n; // number -> octal string
    return oss.str();
}
void normalize(string &d)
{
    size_t p = d.find_first_not_of('0');
    d = (p == string::npos) ? "0" : d.substr(p);
}

ll listOfButtonsToValue(const vector<string> &buttons)
{
    string digits = "0";
    for (const string &button : buttons)
    {
        size_t opPos;
        if (button.find('*') != string::npos)
        {
            ll arg = stoll(button.substr(2, button.size() - 3));
            digits = to_string(stoll(digits) * arg);
        }
        else if (button.find('/') != string::npos)
        {
            ll arg = stoll(button.substr(2, button.size() - 3));
            digits = to_string(stoll(digits) / arg);
        }
        else if ((opPos = button.find("->")) != string::npos)
        {
            string A = button.substr(1, opPos - 1);
            string B = button.substr(opPos + 2, button.size() - opPos - 3);
            if (!A.empty())
            {
                size_t n = 0;
                while ((n = digits.find(A, n)) != string::npos)
                {
                    digits.replace(n, A.size(), B);
                    n += B.size();
                }
            }
        }
        else if (button.find("oct") != string::npos)
            digits = decToOct(digits);
        else if (button.find("bksp") != string::npos)
            digits.pop_back(); // "0" -> "" -> normalized to "0" below
        else
            digits += button.substr(1, button.size() - 2);

        normalize(digits);
    }
    return stoll(digits);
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

    vector<int> vocabulary;

    for (const auto &permutation : permutations)
    {
        int val = listOfButtonsToValue(permutation);
        if (val != 0)
        {

            cout << vecToString(permutation) << " -> " << val << endl;
            vocabulary.push_back(val);
        }
    }
    long long p1 = 0;
    unordered_set<int> seen;
    cout << "Lagbare numre: ";
    sort(vocabulary.begin(), vocabulary.end());
    for (int num : vocabulary)
    {
        if (seen.find(num) == seen.end())
        {
            cout << num << ", ";
            seen.insert(num);
            p1 += num;
        }
    }
    cout << endl;
    cout << "p1: " << p1 << endl;
    // 15870 too low
}