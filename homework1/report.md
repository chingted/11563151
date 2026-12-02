# 11563151

**Homework 1：Recursion**

## 解題說明

### Problem 1：Ackermann Function

這題的 Ackermann 函數是用遞迴的方式來定義，題目要求分別使用遞迴和非遞迴的方式計算。假設 $m$ 和 $n$ 都是非負整數，公式如下：

$$
A(m,n)=
\begin{cases}
n+1 & m=0\\
A(m-1,1) & m>0,\ n=0\\
A(m-1,A(m,n-1)) & m>0,\ n>0
\end{cases}
$$

**(1) 遞迴函數**

我直接按照題目的三個條件，使用 if / else if / else 判斷。當 m = 0 時回傳 n + 1；當 n = 0 時呼叫 A(m-1,1)；其他情況先算 A(m,n-1)，再把結果帶入外層函數。因為函式會呼叫自己，這就是上課提到的 Direct Recursion。

例如 $A(1,1)=A(0,A(1,0))=A(0,2)=3$。

**(2) 非遞迴函數**

把原本的遞迴改成 while 迴圈，使用自己建立的 Stack 保存還沒處理的 m。Stack 用動態陣列實作，不使用 STL。

1. 先將 m 放入 Stack。
2. 每次取出最上面的 m。若 m = 0，就讓 n 加 1。
3. 若 n = 0，將 m - 1 放入 Stack，並將 n 設成 1。
4. 其他情況先讓 n 減 1，再依序放入 m - 1 和 m。因為 Stack 是後進先出，所以會先處理內層的 m。
5. Stack 為空時，計算完成，回傳 n。

例如輸入 m = 1、n = 1，Stack 依序變化（右側為頂端）：[1] → [0, 1] → [0, 0] → [0] → []，最後 n = 3。

### Problem 2：Power Set

題目要求使用遞迴找出集合 S 的所有子集合，包括空集合和原本的集合。若 S 有 n 個元素，Power Set 就有 $2^n$ 個子集合。

我保留原本依照子集合大小產生的方式，先產生 0 個元素，再產生 1 個、2 個，一直到 n 個元素的子集合。

1. 使用 k 表示目前要產生幾個元素的子集合。
2. 使用 start 表示下一次可以從哪個位置開始選擇，current 陣列記錄已選的元素，count 記錄已選數量。
3. 每次選擇一個元素後，遞迴到下一個位置，避免重複選取。
4. 當 count 等於 k 時，就輸出目前的子集合。
5. 回到上一層後，直接覆寫 current 中下一個要選的位置，不需要另外刪除元素。

例如 S = {a, b, c}，會依序產生空集合、3 個單元素集合、3 個雙元素集合及原集合，共 8 個子集合。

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

Ackermann 的數值和運算量增加得非常快，因此不能只因為程式使用遞迴或 while 迴圈，就直接把時間複雜度寫成 $O(n)$。

令 $C(m,n)$ 為直接遞迴版本的總函式呼叫次數（包含目前這一次），$D(m,n)$ 為最大同時存在的遞迴呼叫層數。以每次基本整數運算為固定成本，呼叫次數可表示為：

$$
C(m,n)=
\begin{cases}
1 & m=0\\
1+C(m-1,1) & m>0,\ n=0\\
1+C(m,n-1)+C(m-1,A(m,n-1)) & m>0,\ n>0
\end{cases}
$$

最大遞迴深度則為：

$$
D(m,n)=
\begin{cases}
1 & m=0\\
1+D(m-1,1) & m>0,\ n=0\\
1+\max(D(m,n-1),D(m-1,A(m,n-1))) & m>0,\ n>0
\end{cases}
$$

| 實作方式 | 時間複雜度 | 額外空間複雜度 |
|---|---|---|
| 遞迴 | $O(C(m,n))$ | $O(D(m,n))$ |
| 非遞迴 | $O(C(m,n))$ | $O(P(m,n))$ |

非遞迴版本的 $P(m,n)$ 表示 Stack 中同時存在的最大待處理元素數。每次 while 迴圈對應原遞迴的一次呼叫；動態陣列容量不足時才加倍，所有擴充的總成本為 $O(P(m,n))$，因此總時間仍為 $O(C(m,n))$。Stack 保存的是等待處理的外層呼叫與下一個要計算的項目，所以 $P(m,n)\le D(m,n)$，額外空間也可用 $O(D(m,n))$ 作為上界。

例如 m = 0 時，時間及空間都是 $O(1)$；固定 m = 1 時，兩種寫法的時間都是 $O(n+1)$，遞迴深度及待處理 Stack 空間也會隨 n 增加。非遞迴版本只是將函式堆疊換成自己管理的陣列，並沒有讓 Ackermann 本身的成長速度變慢。

### Problem 2：Power Set

假設集合有 n 個元素。

- 時間複雜度：$O(n2^n)$（n 至少為 1）。總共有 $2^n$ 個子集合，每個子集合最多輸出 n 個元素；按大小遞迴的所有呼叫次數也不超過 $(n+1)2^n$。輸入時的重複元素檢查為 $O(n^2)$，不改變整體上界。空集合的處理為 $O(1)$。
- 空間複雜度：$O(n+1)$。current 陣列需要 n 個位置，遞迴最深為 n+1 層，輸入集合也只需 n 個位置。程式是直接輸出子集合，不會一次將全部子集合存在記憶體中。

## 測試與驗證

測試環境：Linux，g++ 14.2.0，C++17。三支程式均以 -Wall -Wextra -Wpedantic 編譯，未出現警告。以下為本次重新整理時的實際測試結果。

### Problem 1：兩種 Ackermann 函數

兩種程式分別測試相同的 m、n。預期值依題目公式計算。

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

以上指令的工作目錄為 src。互動行提示後的 3 3 為使用者輸入。另對 m = 0 至 3、n = 0 至 5 的全部 24 組輸入逐一比較預期值，兩種寫法結果均相符。負數及非數字輸入也確認會回報 Invalid input。

### Problem 2：Power Set

測試輸入：集合大小為 3，元素為 a、b、c。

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

預期應有 $2^3=8$ 個子集合，實際輸出 8 個，且順序和題目範例一致。

| 測試集合 | 預期子集合數 | 實際子集合數 |
|---|---:|---:|
| {} | 1 | 1 |
| {a} | 2 | 2 |
| {a, b, c} | 8 | 8 |
| {a, b, c, d, e, f} | 64 | 64 |

另外驗證了集合大小為 0 至 6 的所有輸出內容和順序，以及負數、重複元素、元素輸入不足的錯誤處理。

## 申論及開發報告

### Problem 1

遞迴的寫法比較接近題目給的數學公式，只需要照三個條件去寫，所以容易看出程式在做什麼。不過 Ackermann 會一直呼叫自己，當數字變大時，可能會因為函式堆疊不夠而發生 Stack Overflow。

非遞迴的部分我選擇用 Stack，主要是因為要先算內層，再把結果帶入外層，剛好符合後進先出的特性。這次將原本的 STL stack 改為動態陣列，自己管理 push 和取出資料的動作。陣列容量不夠時再擴充兩倍，不需要一開始就設定很大的空間。

兩種寫法雖然在小數值測試時結果相同，但並不代表可以計算任意大的 Ackermann 函數。程式使用 long long，數值過大可能超出型別範圍；遞迴深度、動態陣列容量及執行時間也都有實際限制。本程式沒有完整的溢位保護，因此測試以小的非負整數為主。

### Problem 2

Power Set 使用遞迴是因為每次選到一個元素後，接下來做的事情其實一樣，只是從下一個位置繼續選。我保留原本先輸出少量元素、再輸出較多元素的方式，比較容易跟題目範例核對。

原本使用 vector 記錄選到的元素，這次改成陣列和 count。回到上一層後，下一次選擇直接覆寫原本的位置即可。因為子集合數量本來就會以指數速度增加，所以我選擇直接輸出，而不是把所有子集合都存在另一個陣列裡。

### 整理後的差異

這次重整將三支程式分開存放，改為使用課程允許的標頭檔，並補上原本缺少的效能分析及測試結果。測試結果是這次重新編譯執行取得的，不是第一次繳交時的測試紀錄。
