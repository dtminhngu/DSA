#include <bits/stdc++.h>
using namespace std;

int n, k, x[100];

void Print () {
    for (int i=0; i<k; i++) cout << x[i] << " ";
    cout << endl;
}

//n=3, k=2

void Try (int i) {
    if (i==k) {
        Print ();
        return;
    }

    int start;
    if (i==0) start = 1;
    else start = x[i-1] + 1;

    for (int j=start; j<=n-k+1+i; j++) {
        x[i] = j;
        Try (i+1);
    }
}
// i = 0, start = 1
// for (j=1; j<=5; j++) x[0] = 1; Try (1)
// i=1, start = x[0] + 1 = 2;
// for (int j=2; j<=5; j++) x[1] = 2; Try (2);
// i=2, start = 3
// for (int j=3; j<=5; j++) x[2] = 3;
// i = 3 = k -> print: 1 2 3; return (i=2, j=3)
// for (int j=4; j<=5; j++) x[2] = 4
// i = 3 = k -> print: 1 2 4
//....

int main () {
    cin >> n >> k;
    Try (0);
    return 0;
}
