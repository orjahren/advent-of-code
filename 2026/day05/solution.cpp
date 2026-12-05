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

ll listOfButtonsToValue(const vector<string> &buttons)
{
    // cout << "Skal finne verdi for vec " << vecToString(buttons) << endl;
    string digits;
    for (string button : buttons)
    {
        size_t opPos;

        // *A
        if ((opPos = button.find("*")) != string::npos)
        {
            // cout << "Fant * på pos " << opPos << endl;
            if (digits.size() > 0)
            {

                string local(button);
                // cout << "ButtoN:" << button << endl;
                // cout << "Første local: " << local << endl;
                local.erase(0, 2);
                // cout << "Local etter første sletting: " << local << endl;

                local.erase(local.size() - 1);
                // cout << local << endl;
                int arg = stoi(local);
                int num = stoi(digits);
                int res = num * arg;
                digits = to_string(res);
            }
        }
        // /A
        else if ((opPos = button.find("/")) != string::npos)
        {
            // cout << "Fant / på pos " << opPos << endl;
            if (digits.size() > 0)
            {
                string local(button);
                local.erase(0, 2);
                local.erase(local.size() - 1);
                int arg = stoi(local);
                int num = stoi(digits);
                int res = num / arg;
                digits = to_string(res);
            }
        }
        // A->B
        else if ((opPos = button.find("->")) != string::npos)
        {
            cout << "digits før substitution: " << digits << endl;
            // cout << "Fant -> på pos " << opPos << endl;

            // TODO: Tror denne logikken er feil fordi det andre argumentet er lengde på substingen, og ikke slutt-index
            string extractedDigitsA = button.substr(1, opPos - 1);
            string extractedDigitsB = button.substr(opPos + 2, button.size() - opPos - 3);

            cout << extractedDigitsA << ", " << extractedDigitsB << endl;
            // Source - https://stackoverflow.com/a/20412841
            // Posted by Vlad from Moscow
            // Retrieved 2026-12-05, License - CC BY-SA 3.0

            string::size_type n = 0;
            while ((n = digits.find(extractedDigitsA, n)) != std::string::npos)
            {
                digits.replace(n, extractedDigitsB.size(), extractedDigitsB);
                n += extractedDigitsB.size();
            }
            cout << "digits *ETTER* substitution: " << digits << endl;
        }
        // oct
        else if ((opPos = button.find("oct")) != string::npos)
        {
            // cout << "Fant oct på pos " << opPos << endl;
            if (digits.size() > 0)
            {
                string octal = decToOct(digits);
                digits = octal;
            }
        }
        // bksp
        else if ((opPos = button.find("bksp")) != string::npos)
        {
            // cout << "Fant bksp på pos " << opPos << endl;
            // Source - https://stackoverflow.com/a/23834717
            // Posted by Cameron, modified by community. See post 'Timeline' for change history
            // Retrieved 2026-12-05, License - CC BY-SA 3.0

            // :shrug:
            if (digits.size() > 0)
                digits.erase(digits.size() - 1);
        }
        // Tall, fallback/baseline
        else
        {
            // Source - https://stackoverflow.com/a/23834717
            // Posted by Cameron, modified by community. See post 'Timeline' for change history
            // Retrieved 2026-12-05, License - CC BY-SA 3.0

            string extractedDigits = button.substr(1, button.size() - 2);
            // cout << "Hentet tallet " << extractedDigits << " fra " << button << endl;
            digits += extractedDigits;
        }
    }
    return digits.size() > 0 ? stoll(digits) : 0;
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