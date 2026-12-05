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

double det(coord _p1, coord _p2, coord _p3)
{
    double area = (_p2.x - _p1.x)*(_p3.y - _p1.y) - (_p2.y - _p1.y)*(_p3.x - _p1.x);
    return (abs(area) <= DOUBLE_EP ? 0 : area);
};

/** @brief Checks if a set of dots in 2d in the given order, create a convex fence or not */
bool is_convex(vector<coord>& dots)
{
    double first_det = det(dots[0], dots[1], dots[2]); 
    for (ll i = 1; i <= dots.size() - 3; ++i)
    {
        double curr_det = det(dots[i], dots[i+1], dots[i+2]);
        if (curr_det == 0) continue;

        if (signbit(first_det) != signbit(curr_det))
        {
            cout << "Is not convex" << endl << "-----------------"  << endl; 
            return false;
        }        
    }

    cout << "Is convex" << endl << "-----------------" << endl;

    return true;
}

int main()
{
    io_boost;

    vector<coord> dots = 
    { 
        coord(2, 3),
        coord(3, 2),
        coord(0, 1),
        coord(1, 2),
        coord(0, 0),
        coord(3, 1),
        coord(2, 0),
        coord(2, 2),
    };    

    is_convex(dots);
    
    // we order the dots to guaranty that we are going to pass through them in anticlockwise
    sort(dots.begin(), dots.end(), [](coord p1, coord p2) -> bool {
        return (p1.x != p2.x ? p1.x < p2.x : p1.y < p2.y);
    });

    vector<coord> new_dots;
    stack<coord> dots_stack;
    new_dots.push_back(dots[0]);
    new_dots.push_back(dots[1]);
    
    for (ll i = 2; i <= dots.size() - 1; ++i)
    {
        new_dots.push_back(dots[i]);

        if (new_dots.size() <= 2) continue;
        
        // the determinant of the last 3 elements (ABC) should be always > 0
        ll j = new_dots.size() -1;  // new_dots_indx

        double curr_det = det(new_dots[j-2], new_dots[j-1], new_dots[j]); 
        if (curr_det < 0) // we must pop the in between dot (B) because it causes a concavity
        {
            dots_stack.push(std::move(*(new_dots.end()-2))); // We save in the stack the eleminated one (B) 
            new_dots.pop_back(); new_dots.pop_back();           // We pop B and C 
            --i;                                                // We rest i to push_back C and test it again
        } 
    }
    while (!dots_stack.empty())
    {
        auto dot = dots_stack.top();     dots_stack.pop();
        new_dots.push_back(dot);

        if (new_dots.size() <= 2) continue;

        ll j = new_dots.size() -1;  // new_dots_indx

        double curr_det = det(new_dots[j-2], new_dots[j-1], new_dots[j]); 
        if (curr_det < 0) // we must pop the in between dot (B) because it causes a concavity
        {
            dots_stack.push(std::move(new_dots.back()));     // We save in the stack (C) to insert it again 
            new_dots.pop_back(); new_dots.pop_back();           // We pop B and C 
        } 
    }

    for (auto cor : new_dots)
    {
        cout << "Dot (" << cor.x << ", " << cor.y << ")" << endl;
    }

    is_convex(new_dots);

    return 0;
}