#include <iostream>
using namespace std;

// 自行使用動態陣列實作 Stack 的 push
void push(long long*& s, int& top, int& capacity, long long value)
{
    if (top == capacity)
    {
        capacity *= 2;
        long long* temp = new long long[capacity];
        for (int i = 0; i < top; i++)
            temp[i] = s[i];
        delete[] s;
        s = temp;
    }
    s[top++] = value;
}

long long AckermannNonRecursive(long long m, long long n)
{
    int capacity = 2;
    int top = 0; // 目前 Stack 中的元素數量
    long long* s = new long long[capacity];
    push(s, top, capacity, m);

    while (top > 0)
    {
        m = s[--top]; // 取出最上面的元素
        if (m == 0)
            n = n + 1;
        else if (n == 0)
        {
            n = 1;
            push(s, top, capacity, m - 1);
        }
        else
        {
            n = n - 1;
            // 後進先出，所以先放外層，再放內層
            push(s, top, capacity, m - 1);
            push(s, top, capacity, m);
        }
    }
    delete[] s;
    return n;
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
    cout << "A(" << m << ", " << n << ") = " << AckermannNonRecursive(m, n) << endl;
    return 0;
}
