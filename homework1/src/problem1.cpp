#include <iostream>
using namespace std;

long long Ackermann(long long m, long long n)
{
    // 依照題目的三種情況計算
    if (m == 0)
        return n + 1;
    else if (n == 0)
        return Ackermann(m - 1, 1);
    else
        return Ackermann(m - 1, Ackermann(m, n - 1));
}

int main()
{
    long long m, n;
    cout << "Enter m and n: ";
    if (!(cin >> m >> n) || m < 0 || n < 0)
    {
        cout << "Invalid input\n";
        return 1;
    }
    cout << "A(" << m << ", " << n << ") = " << Ackermann(m, n) << endl;
    return 0;
}
