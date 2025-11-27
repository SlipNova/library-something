#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <cmath>
#include <stack>
#include <cassert>
#include <queue>

using namespace std;

typedef long double ld;

const int D = 3;
const vector<ld> W = {1, 1, 1};

class Point {
    vector<ld> P;
public:
    Point() : P(D, 0) {}

    Point(const vector<ld>& coords) : P(coords) {
        if (coords.size() != D) {
            throw invalid_argument("Dimension mismatch");
        }
    }

    ld get(int index) const {
        if (index < 0 || index >= D) {
            throw out_of_range("Index out of range");
        }
        return P[index];
    }

    void set(int index, ld value) {
        if (index < 0 || index >= D) {
            throw out_of_range("Index out of range");
        }
        P[index] = value;
    }

    Point operator+(const Point& other) const {
        vector <ld> coords(D, 0);
        for (int i = 0; i < D; i++) {
            coords[i] = P[i] + other.P[i];
        }
        Point A(coords);
        return A;
    }

    Point operator-(const Point& other) const {
        vector <ld> coords(D, 0);
        for (int i = 0; i < D; i++) {
            coords[i] = P[i] - other.P[i];
        }
        Point A(coords);
        return A;
    }

    Point operator*(const Point& other) const {
        vector <ld> coords(D);
        for (int i = 0; i < D; i++) {
            coords[i] = P[i] * other.P[i];
        }
        Point A(coords);
        return A;
    }

    bool operator==(const Point& other) const {
        for (int i = 0; i < D; i++) {
            if (P[i] != other.P[i]) {
                return false;
            }
        }
        return true;
    }

    friend ostream& operator<<(ostream& os, const Point& p);
    friend ld Distance(const Point& p1, const Point& p2);
};

ostream& operator<<(ostream& os, const Point& coord) {
    os << '(';
    for (int i = 0; i < D; i++) {
        if (i != D - 1) {
            os << coord.P[i] << ',';
        } else {
            os << coord.P[i] << ')';
        }
    }
    return os;
}

ld Distance(const Point& p1, const Point& p2) {
    ld sum = 0;
    for (int i = 0; i < D; i++) {
        ld diff = p1.P[i] - p2.P[i];
        sum += diff * diff * W[i];
    }
    return sqrt(sum);
}

vector <Point> firstKdClose(const vector <Point>& vals, const Point& P, int K) {
    assert(K < vals.size());
    vector <Point> sol(K);
    vector <ld> dists;
    unordered_map <ld, stack <int>> mp;
    for (int i = 0; i < D; i++) {
        ld temp = Distance(P, vals[i]);
        if (temp == 0) {
            continue;
        }
        dists.push_back(temp);
        if (mp.find(temp) != mp.end()) {
            mp[temp].push(i);
        }
        else {
            stack <int> st;
            st.push(i);
            mp[temp] = st;
        }
    }
    sort(dists.begin(), dists.end());
    for (int i = 0; i < K; i++) {
        while (!mp[dists[i]].empty() && sol.size()) {
            sol.push_back(vals[mp[dists[i]].top()]);
            mp[dists[i]].pop();
            i++;
        }
        i--;
    }
    return sol;
}


vector<Point> firstKClose(const vector<Point>& vals, const Point& P, int K) {
    assert(K > 0 && K <= static_cast<int>(vals.size())); 
    vector<pair<double, int>> distances;  
    for (int i = 0; i < vals.size(); ++i) {
        double dist = Distance(P, vals[i]);
        if (dist > 0) {  
            distances.emplace_back(dist, i);
        }
    }
    sort(distances.begin(), distances.end());
    vector<Point> sol;
    for (int i = 0; i < K && i < distances.size(); ++i) {
        sol.push_back(vals[distances[i].second]);
    }

    return sol;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    vector <Point> vec(n);
    for (int i = 0; i < n; i++) {
        vector <ld> a(3);
        cin >> a[0] >> a[1] >> a[2];
        Point temp(a);
        vec[i] = temp;
    }
    vector <Point> res = firstKClose(vec, vec[n - 1], k);
    for (int i = 0; i < res.size(); i++) {
        cout << res[i] << '\n';
    }

    return 0;
}
