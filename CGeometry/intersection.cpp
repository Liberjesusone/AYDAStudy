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

    double double_ep = std::numeric_limits<double>::epsilon();

    auto det = [double_ep](coord _p1, coord _p2, coord _p3) -> double
    {
        double area = (_p2.x - _p1.x)*(_p3.y - _p1.y) - (_p2.y - _p1.y)*(_p3.x - _p1.x);
        return (abs(area) <= double_ep ? 0 : area);
    };

    auto in_segment = [](coord _p1, coord _p2, coord _p3) -> bool 
    {
        return _p3.x >= min(_p1.x, _p2.x) && _p3.x <= max(_p1.x, _p2.x)
               && _p3.y >= min(_p1.y, _p2.y) && _p3.y <= max(_p1.y, _p2.y);
    };

    coord p1(0, 0);
    coord p2(3, 3);
    coord p3(1, 0);
    coord p4(3, 3);

    double det1 = det(p1, p2, p3);
    double det2 = det(p1, p2, p4);
    double det3 = det(p3, p4, p1);
    double det4 = det(p3, p4, p2);

    // verify collinear or 2 points are equal
    if (det1 == 0 && in_segment(p1, p2, p3) ||
        det2 == 0 && in_segment(p1, p2, p4) ||
        det3 == 0 && in_segment(p3, p4, p1) ||
        det4 == 0 && in_segment(p3, p4, p2))
    {
        cout << "There is intersection" << endl;
        return 0;        
    }

    // verify that both extremes are in different sides of each line
    if ( (signbit(det1) != signbit(det2)) && 
         (signbit(det3) != signbit(det4)) )
        cout << "There is instersection" << endl;
    else
        cout << "There is not intersection" << endl;

    return 0;
}