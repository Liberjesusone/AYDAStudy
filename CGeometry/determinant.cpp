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

/** @brief The area of the parallelogram represents also the direction where you have to 
 * turn, if you go from 1 to 2 in a straight line, and the you have to go to 3 in a straight
 * line, the direction of that turn is given by the sign of the determinant made with vectors
 * v1 = p2-p1          det(v1 v2) > 0    ==> turns left
 * v2 = p3-p1                    == 0    ==> collinear
 *                                < 0    ==> turns right
 * and also we get the area of the parallelogram           
 */

int main()
{
    io_boost;

    coord p1(0, 0);
    coord p2(2, 2);
    coord p3(4, 4.000000000000004);

    double area = (p2.x - p1.x)*(p3.y - p1.y) - (p2.y - p1.y)*(p3.x - p1.x);
    cout << "area = " << abs(area) << endl; 

    double double_ep = std::numeric_limits<double>::epsilon();
    cout << "turns = " << (abs(area) <= double_ep ? "collinear" : (area > 0 ? "left" : "right")) << endl; 
    
    return 0;
}