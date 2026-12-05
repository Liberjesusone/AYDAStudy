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
const ull oo = numeric_limits<ull>::max(); // 18 - 446 744 073 - 709 551 615 = 1.8*10^{18}

struct coord
{
    double x;
    double y;
};


int main()
{
    io_boost;

    vector<coord> dots  // this is a proven convex fence in the given order
    {
        coord(0, 0),
        coord(2, 0),
        coord(3, 1),
        coord(3, 2),
        coord(2, 3),
        coord(1, 2),
        coord(0, 1)
    };

    double area = 0;    ll n = dots.size();
    for (ll i = 0; i < n - 1; ++i)
        area += (dots[i].x * dots[i+1].y) - (dots[i].y * dots[i+1].x);
   
    if (n >= 3)
        area += (dots[n-1].x * dots[0].y) - (dots[n-1].y * dots[0].x); // we sum the last triangle without 
                                                                       // duplicating the first dot at the end
    area = abs(area) * 0.5;                                         

    cout << "Area = " << area << endl; 

    return 0;
}