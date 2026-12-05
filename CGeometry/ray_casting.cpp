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
const double DOUBLE_EP = std::numeric_limits<double>::epsilon();

struct coord
{
    double x;
    double y;

    bool operator==(const coord& a) const noexcept
    {
        return a.x == this->x && a.y == this->y;
    }
};

double det(coord _p1, coord _p2, coord _p3)
{
    double area = (_p2.x - _p1.x)*(_p3.y - _p1.y) - (_p2.y - _p1.y)*(_p3.x - _p1.x);
    return (abs(area) <= DOUBLE_EP ? 0 : area);
};

bool in_segment(coord _p1, coord _p2, coord _p3)
{
    return _p3.x >= min(_p1.x, _p2.x) && _p3.x <= max(_p1.x, _p2.x)
            && _p3.y >= min(_p1.y, _p2.y) && _p3.y <= max(_p1.y, _p2.y);
}



/** @brief this algorithm checks if a dot is inside of a regular polygon, by casting an 
 * infite ray to +X, this ray starts on P=(x_p, y_p) and it's an horizontal line that goes 
 * to the right side, if P is not a Vetex of the polygon nor on its edges, then the amount 
 * of intersections that this ray makes in the polygon allows us to determine wether P 
 * is in or out of the polygon
 * 
 * Is the amount of intersections is even P is inside, if dot P is out.
 */
int main()
{
    io_boost;

    coord P(2.5, 1); 
    vector<coord> dots = 
    {
        coord(1,2),
        coord(1.5,1.5),
        coord(2,1),
        coord(3,1),
        coord(4,1),
        coord(4.5,1.5),
        coord(5,1.8),
        coord(5,3),
        coord(4.5,4),
        coord(4,3.5),
        coord(3.8,2.5),
        coord(3.5,2.5),
        coord(3,2),
        coord(2.5,1.8),
        coord(2,2.5),
        coord(1.6,3.2),
        coord(1,2.9)
    }; ll n = dots.size();


    // 1. First we check if the given dot is a Vertex
    for (coord dot : dots)
        if (P == dot) 
        {
            cout << "P is inside" << endl;
            return 0;
        }

    // 2. Then we check if the P is in a edge (det(A,B,P) == 0 and P within A and B (in_segment))
    for (ll i = 0; i < dots.size() - 1; ++i)
        if (det(dots[i], dots[i+1], P) == 0 && in_segment(dots[i], dots[i+1], P))
        {
            cout << "P is inside" << endl;
            return 0;
        }
    if (det(dots[n-1], dots[0], P) == 0 && in_segment(dots[n-1], dots[0], P))
    {   // the last edge                            
        cout << "P is inside" << endl;
        return 0;
    }

    // 3. If not a vertex or edge, then we count the intersections 
    ll intersections = 0; 
    for (ll i = 0; i < dots.size() - 1; ++i)
    {
        // 3.1 if y_1 adn y_2 are on different sides from P.y
        // 3.2 and P.x < X_int where x_int is the x intersection of this ray in the AB segment
        if ((dots[i].y > P.y) != (dots[i+1].y > P.y) && 
             P.x < dots[i].x + ((P.y - dots[i].y) * (dots[i+1].x - dots[i].x)) / (dots[i+1].y - dots[i].y))
            ++intersections;
    }
    if ((dots[n-1].y > P.y) != (dots[0].y > P.y) && 
         P.x < dots[n-1].x + ((P.y - dots[n-1].y) * (dots[0].x - dots[n-1].x)) / (dots[0].y - dots[n-1].y))
        ++intersections;
    cout << (intersections % 2 == 0 ? "P is outside" : "P is inside") << endl; 

    return 0;
}