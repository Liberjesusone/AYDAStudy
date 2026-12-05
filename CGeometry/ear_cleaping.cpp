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
};

struct Triangle
{
    coord a;
    coord b;
    coord c;
};


double det(coord _p1, coord _p2, coord _p3)
{
    double area = (_p2.x - _p1.x)*(_p3.y - _p1.y) - (_p2.y - _p1.y)*(_p3.x - _p1.x);
    return (abs(area) <= DOUBLE_EP ? 0 : area);
};


/** @brief this algorithm takes a set of dots that represents a simple polygon, that 
 * could be convex or with concavities, and returns a list of simple triangles, that togeter
 * form the initial polygon
 * 
 * in order to achive it, we need that the list of dots are given in a anticlockwise order, no
 * matter the convexity, then we are going to iterate through the list creating triangles using 
 * 3 dots, in this order we guaranty that every valid triangle must have a det(A,B,C) > 0, if that 
 * happens, that triangle is within the area of the polygon, otherwise, det(A,B,C) < 0, the area 
 * is outside of the polygon, so it would not be used as a valid triangle, and if the det(A,B,C) = 0
 * then the middle point B, should be not consider to create a triangle, because it is collinear.
 * 
 * As we are also condidering polygons with concavities, when creating a new triangle, some vertex 
 * or dots could land inside of that new triangle, so we must check at every new triangle if all 
 * the other vertex are inside of him, to check that, a dot called P is inside or in the border of 
 * a given triangle if: det(A,B,P) >= 0 && det(B,C,P) >= 0 && det(C,A,P) >= 0, if that happens, we 
 * will continue with the next trio of dots. 
 *
 * Once we find a valid triangle, we will add it and discard the dot B from the list and continue 
 * 
 * For every set of "n" dots representing a polygon, there will always be a list of simple triangles 
 * that represents the same polygon with at least "n-2" triangles  
 * 
 */
int main()
{
    io_boost;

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
    };

    vector<coord> new_dots;
    vector<Triangle> triangles;
    for (auto& dot : dots) new_dots.push_back(coord(dot.x, dot.y)); // we make a copy 

    // returns true is the given triangle is empty, false is there's at least one dot in it or its borders
    auto is_empty = [](Triangle& _triangle, vector<coord>& _dots) -> bool
    {
        for (auto& p : _dots)
            if (det(_triangle.a, _triangle.b, p) > 0 &&   // if p is left from line A-B and
                det(_triangle.b, _triangle.c, p) > 0 &&   // if p is left from line B-C and
                det(_triangle.c, _triangle.a, p) > 0)     // if p is left from line C-A 
                return false;                                       // Then p is inside A-B-C
        return true;
    };

    for (ll i = 0; new_dots.size() >= 4; i = (i+1) % (new_dots.size()-2))
    {
        Triangle triangle = Triangle(new_dots[i], new_dots[i+1], new_dots[i+2]);

        // is a valid triangle
        auto deter = det(new_dots[i], new_dots[i+1], new_dots[i+2]); 
        if (deter > 0 && is_empty(triangle, new_dots))
        {
            triangles.push_back(triangle);    // add the tri A-B-C and delete B dot
            new_dots.erase(new_dots.begin() + i + 1);
        }
        else if (deter == 0)  // then dot B is collinear so must be not consider 
            new_dots.erase(new_dots.begin() + i + 1);
    }
    triangles.push_back(Triangle(new_dots[0], new_dots[1], new_dots[2]));

    cout << "{" << endl;
    ll n = triangles.size();
    for (auto tri : triangles)
    {
        cout << "Polígono[(" << tri.a.x << ", " << tri.a.y << ")" << ", "
        << "(" << tri.b.x << ", " << tri.b.y << ")" << ", "
        << "(" << tri.c.x << ", " << tri.c.y << ")" << "]";
        if (n != 1) 
        {
            cout << "," << endl;
            --n;
        }
    }
    cout << endl << "}" << endl;

    return 0;
}