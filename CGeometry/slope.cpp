#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
//#include <bits/chronometer.h>
//using namespace chronometer;
#define io_boost ios_base::sync_with_stdio(0);cin.tie(0);
using ll = long long;
using ull = unsigned long long;
const ll MOD = 1e9 + 7;
const ll MAXN = 2e5 + 7;
const double oo = numeric_limits<double>::max(); 

int main()
{
    io_boost;

    double x1 = 0, y1 = 0, x2 = 0.000000000000001, y2 = 100; 

    double double_ep = std::numeric_limits<double>::epsilon();
    double m = (abs(x2-x1) <= double_ep ? oo : (y2-y1) / (x2-x1) );

    cout << (m == oo ? "infty" : to_string(m)); 

    return 0;
}