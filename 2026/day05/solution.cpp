#include <bits/stdc++.h>
typedef long long ll;

using namespace std;

constexpr int PART1_MAX_DIGITS = 18; // effectively "no cap" for part 1, but safe from ll overflow
constexpr int PART2_MAX_DIGITS = 4;

string decToOct(const string &dec)
{
    ll n = stoll(dec);
    ostringstream oss;
    oss << oct << n;
    return oss.str();
}

void normalize(string &d)
{
    size_t p = d.find_first_not_of('0');
    d = (p == string::npos) ? "0" : d.substr(p);
}

// Applies one button press to `value`.
// If the result would exceed maxDigits digits, the button does nothing.
ll applyButton(ll value, const string &button, int maxDigits)
{
    string digits = to_string(value);
    size_t opPos;

    if (button.find('*') != string::npos)
    {
        ll arg = stoll(button.substr(2, button.size() - 3));
        __int128 res = (__int128)value * arg;
        __int128 limit = 1;
        for (int i = 0; i < maxDigits; i++)
            limit *= 10;
        if (res >= limit)
            return value;
        digits = to_string((ll)res);
    }
    else if (button.find('/') != string::npos)
    {
        ll arg = stoll(button.substr(2, button.size() - 3));
        if (arg == 0)
            return value;
        digits = to_string(value / arg);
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
                if (digits.size() > 100) // runaway growth, certainly over the cap
                    return value;
            }
        }
    }
    else if (button.find("oct") != string::npos)
    {
        digits = decToOct(digits);
    }
    else if (button.find("bksp") != string::npos)
    {
        digits.pop_back(); // empty -> normalized to "0"
    }
    else
    {
        digits += button.substr(1, button.size() - 2);
    }

    normalize(digits);
    if ((int)digits.size() > maxDigits)
        return value; // would exceed the display: no effect
    return stoll(digits);
}

// Part 1: every distinct number reachable with at most 3 presses
ll solvePart1(const vector<string> &buttons)
{
    set<ll> all = {0};
    set<ll> frontier = {0};

    for (int step = 0; step < 3; step++)
    {
        set<ll> next;
        for (ll v : frontier)
            for (const string &b : buttons)
                next.insert(applyButton(v, b, PART1_MAX_DIGITS));

        for (ll v : next)
            all.insert(v);
        frontier = next;
    }

    ll sum = 0;
    for (ll v : all)
        sum += v;
    return sum;
}

// Part 2: every number reachable with any number of presses on a 4-digit display
ll solvePart2(const vector<string> &buttons)
{
    int limit = 1;
    for (int i = 0; i < PART2_MAX_DIGITS; i++)
        limit *= 10;

    vector<bool> seen(limit, false);
    queue<int> q;
    seen[0] = true;
    q.push(0);
    ll sum = 0;

    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        sum += v;
        for (const string &b : buttons)
        {
            int nv = (int)applyButton(v, b, PART2_MAX_DIGITS);
            if (!seen[nv])
            {
                seen[nv] = true;
                q.push(nv);
            }
        }
    }
    return sum;
}

int main()
{
    cout << "2026 5" << endl;

    string inp;
    vector<string> buttons;
    while (cin >> inp)
        buttons.push_back(inp);

    cout << "Leste " << buttons.size() << " buttons " << endl;

    cout << "p1: " << solvePart1(buttons) << endl;
    cout << "p2: " << solvePart2(buttons) << endl;
}