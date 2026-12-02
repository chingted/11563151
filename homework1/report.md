# 11563151

**Homework 1：Recursion**

## 解題說明

### Problem 1：Ackermann Function

這題要用遞迴和非遞迴兩種方式計算 Ackermann 函數，公式如下（$m,n$ 為非負整數）：

$$
A(m,n)=
\begin{cases}
n+1 & m=0\\
A(m-1,1) & m>0,\ n=0\\
A(m-1,A(m,n-1)) & m>0,\ n>0
\end{cases}
$$

- 遞迴：直接用 if / else if / else 判斷三種情況，再呼叫自己。例如 $A(1,1)=A(0,A(1,0))=A(0,2)=3$。
- 非遞迴：用 while 迴圈和 Stack 記住還沒算完的 m。每次取出一個 m，依照公式更新 n 或將新的 m 放回 Stack，直到 Stack 為空。

### Problem 2：Power Set

找出集合 S 的所有子集合。我用遞迴依序選出 0 到 n 個元素，用陣列 current 記錄選到的元素，選滿 k 個就輸出，再回到上一層繼續選擇。

例如 S = {a, b, c}，共有 $2^3=8$ 個子集合。

## 程式實作

三支程式各有自己的 main()，需分別編譯。以下程式與 src 資料夾內的原始碼相同，皆只使用 iostream 標頭檔。

### Problem 1 (1)：遞迴

檔案：[problem1.cpp](src/problem1.cpp)

```cpp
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
```

### Problem 1 (2)：非遞迴

檔案：[problem1_2.cpp](src/problem1_2.cpp)

```cpp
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
```

### Problem 2：Power Set

檔案：[problem2.cpp](src/problem2.cpp)

```cpp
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
```

## 效能分析

### Problem 1：Ackermann Function

令 $C(m,n)$ 為遞迴呼叫總次數，$D(m,n)$ 為最大遞迴深度，$P(m,n)$ 為非遞迴版本 Stack 的最大元素數量。

$$
C(m,n)=
\begin{cases}
1 & m=0\\
1+C(m-1,1) & m>0,\ n=0\\
1+C(m,n-1)+C(m-1,A(m,n-1)) & m>0,\ n>0
\end{cases}
$$

| 實作方式 | 時間複雜度 | 空間複雜度 |
|---|---|---|
| 遞迴 | $O(C(m,n))$ | $O(D(m,n))$ |
| 非遞迴 | $O(C(m,n))$ | $O(P(m,n))$ |

非遞迴的每次迴圈對應一次遞迴呼叫，陣列加倍擴充的總成本為 $O(P(m,n))$，所以時間複雜度相同。兩種方法的記憶體用量則分別取決於遞迴深度和 Stack 大小。

### Problem 2：Power Set

假設集合有 n 個元素（$n\geq 1$）。

- 時間複雜度：$O(n2^n)$，共有 $2^n$ 個子集合，每個最多輸出 n 個元素；輸入時的重複檢查 $O(n^2)$ 不影響整體上界。
- 空間複雜度：$O(n)$，使用長度為 n 的陣列，遞迴深度最多為 n+1，不另外儲存所有子集合。

空集合的時間與空間皆為 $O(1)$。

## 測試與驗證

重新整理時使用 Linux、g++（C++17）編譯及測試，三支程式皆無編譯警告。

### Problem 1：兩種 Ackermann 函數

| 輸入 (m, n) | 預期輸出 | 遞迴實際輸出 | 非遞迴實際輸出 |
|---|---:|---:|---:|
| (0, 0) | 1 | 1 | 1 |
| (1, 2) | 4 | 4 | 4 |
| (2, 2) | 7 | 7 | 7 |
| (3, 3) | 61 | 61 | 61 |
| (3, 5) | 253 | 253 | 253 |

編譯與執行範例：

```shell
$ g++ -std=c++17 -Wall -Wextra -Wpedantic problem1.cpp -o problem1
$ ./problem1
Enter m and n: 3 3
A(3, 3) = 61
$ g++ -std=c++17 -Wall -Wextra -Wpedantic problem1_2.cpp -o problem1_2
$ ./problem1_2
Enter m and n: 3 3
A(3, 3) = 61
```

在 src 資料夾分別編譯執行。另測試 m = 0 至 3、n = 0 至 5 共 24 組，兩種寫法均符合預期，負數及非數字輸入會顯示 Invalid input。

### Problem 2：Power Set

```shell
$ g++ -std=c++17 -Wall -Wextra -Wpedantic problem2.cpp -o problem2
$ ./problem2
Enter set size: 3
Enter distinct elements: a b c
{}
{a}
{b}
{c}
{a, b}
{a, c}
{b, c}
{a, b, c}
```

實際輸出 8 個子集合，與題目範例一致。

| 測試集合 | 預期子集合數 | 實際子集合數 |
|---|---:|---:|
| {} | 1 | 1 |
| {a} | 2 | 2 |
| {a, b, c} | 8 | 8 |
| {a, b, c, d, e, f} | 64 | 64 |

另外也測試了 0 至 6 個元素的集合及錯誤輸入（負數、重複元素、輸入不足）。

## 申論及開發報告

### Problem 1

遞迴可以直接照題目的公式寫，比較容易理解。非遞迴則用 Stack 保存還沒算完的資料，因為要先處理內層，再計算外層，剛好符合後進先出的特性。

這次將原本的 stack 改成動態陣列，空間不足時再擴充。兩種方法都不適合直接計算太大的數值，因為可能超出 long long 的範圍或記憶體限制，程式也沒有完整的溢位檢查。

### Problem 2

每次選完一個元素後，下一步還是做相同的選擇，所以使用遞迴。原本用 vector 存資料，這次改成陣列和 count，選滿需要的元素就直接輸出，不用把所有子集合存起來。

這次主要是補上原本缺少的分析和測試，並改用老師允許的標頭檔。
