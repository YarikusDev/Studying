/*
Find sum and change values
[l.....r) && (idx and value)

You can change sum to any other operation, but there is one important thing:
    !!! (a op b) op c = a op (b op c)

Also, there are functions with same name but it will be compliled because of differrent parametrs
*/


#include <iostream>
#include <vector>
using namespace std;

vector<int> t;
int n;

// Building Segmentation Tree; Recursive function using binary tree where t[node] = operation(t[node * 2 + 1], t[node * 2 + 2])
void build(vector<int>& a, int node, int l, int r) {
    if (l + 1 == r) {
        t[node] = a[r];
        return ;
    }

    int mid = (l + r) / 2;
    build(a, node * 2 + 1, l, mid);
    build(a, node * 2 + 2, mid, r);
    t[node] = t[node * 2 + 1] + t[node * 2 + 2];
}

void build(vector<int>& a) {
    t.resize(4 * n);
    build(a, 0, 0, n);
}


// Finding sum
int sum(int node, int l, int r, int I_l, int I_r) {
    if (r <= I_l || l >= I_r) {
        return 0;
    }
    if (I_l <= l && r <= I_r) {
        return t[node];
    }

    int mid = (l + r) / 2;
    return sum(node * 2 + 1, l, mid, I_L, I_r) + sum(node * 2 + 2, mid, r, I_L, I_r);
}

int sum(int L, int R) {
    return sum(0, 0, n, L, R);
}



// Changing value
void upd(int node, int l, int r, int idx, int val) {
    if (l + 1 == r) {
        t[node] = a[r];
        return ;
    }
    
    int mid = (l + r) / 2;
    if (idx < mid) {
        upd(node * 2 + 1, l, mid, idx, val);
    } else {
        upd(node * 2 + 2, mid, r, idx, val);
    }

    t[node] = sum(
        t[node * 2 + 1], t[node * 2 + 2]
    );
}

void upd(int idx, int val) {
    upd(0, 0, n, idx, val);
}


int main() {
    cin >> n; // Global variable
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    build(a);

    int q; cin >> q; // Requests
    while (q--) {
        string op; cin >> op;
        if (op == "sum") {
            int l, r; cin >> l >> r;
            cout << sum(l, r) << "\n";
        } else if (op == "update") {
            int idx, val; cin >> idx >> val;
            upd(idx, val);
        }
    }
    return 0;
}