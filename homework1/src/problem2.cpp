#include <iostream>
using namespace std;

void generate(const char S[], int n, int start, int k, char current[], int count)
{
    if (count == k)
    {
        cout << "{";
        for (int i = 0; i < count; i++)
        {
            if (i > 0)
                cout << ", ";
            cout << current[i];
        }
        cout << "}" << endl;
        return;
    }

    // 只選擇後面還有足夠元素的位置
    for (int i = start; i <= n - (k - count); i++)
    {
        current[count] = S[i];
        generate(S, n, i + 1, k, current, count + 1);
    }
}

void powerSet(const char S[], int n)
{
    char* current = new char[n];
    // 按子集合大小由小到大輸出
    for (int k = 0; k <= n; k++)
        generate(S, n, 0, k, current, 0);
    delete[] current;
}

int main()
{
    int n;
    cout << "Enter set size: ";
    if (!(cin >> n) || n < 0)
    {
        cout << "Invalid input\n";
        return 1;
    }
    char* S = new char[n];
    cout << "Enter distinct elements: ";
    for (int i = 0; i < n; i++)
    {
        if (!(cin >> S[i]))
        {
            delete[] S;
            cout << "Invalid input\n";
            return 1;
        }
        for (int j = 0; j < i; j++)
        {
            if (S[i] == S[j])
            {
                delete[] S;
                cout << "Duplicate element\n";
                return 1;
            }
        }
    }
    powerSet(S, n);
    delete[] S;
    return 0;
}
