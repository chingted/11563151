# 11563151

**Homework 3：Polynomial with Circular Linked List**

## 解題說明

這次和 Homework 2 一樣是多項式運算，不過這次改用有頭節點的環狀鏈結串列，係數使用整數。

### 解題策略

1. 使用 ChainNode 儲存每一項的係數、指數和下一個節點的位址。
2. 使用 Chain 管理節點，最後一個節點指回 header。
3. 使用 ChainIterator 從 Begin() 走到 End()，依序讀取各項。
4. 建立 Polynomial，完成輸入輸出、複製、指派、解構、加減乘及代入計算。
5. 使用 Available List 回收不用的節點，下次新增時可以直接取用。

加法和減法依序比較兩個多項式的指數；乘法使用兩層迴圈，將係數相乘、指數相加，再合併同類項。

輸入和輸出都使用題目指定的格式：項數、係數、指數，並按照指數由大到小排列。

## 程式實作

原始碼：[main.cpp](src/main.cpp)

```cpp
#include <iostream>
#include <cmath>
using namespace std;

// 1. 節點：data 存資料，link 指向下一個節點
template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;
};

// 2. 帶有頭節點的環狀鏈結串列
template <class T> class ChainIterator;
template <class T>
class Chain {
private:
    ChainNode<T>* header;
    ChainNode<T>* last;
    int count;

    // Available List：回收不再使用的節點
    struct AvailableList {
        ChainNode<T>* first = nullptr;
        ~AvailableList() {
            while (first != nullptr) {
                ChainNode<T>* p = first;
                first = first->link;
                delete p;
            }
        }
    };

    static AvailableList& Pool() {
        static AvailableList pool;
        return pool;
    }

    static ChainNode<T>* GetNode() {
        ChainNode<T>*& first = Pool().first;
        if (first == nullptr)
            return new ChainNode<T>();
        ChainNode<T>* p = first;
        first = first->link;
        return p;
    }

    static void RetNode(ChainNode<T>* p) {
        p->link = Pool().first;
        Pool().first = p;
    }

public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = GetNode();
        header->link = header;
        last = header;
        count = 0;
    }

    Chain(const Chain& a) : Chain() {
        for (ChainNode<T>* p = a.header->link; p != a.header; p = p->link)
            Append(p->data);
    }

    Chain& operator=(const Chain& a) {
        if (this != &a) {
            Clear();
            for (ChainNode<T>* p = a.header->link; p != a.header; p = p->link)
                Append(p->data);
        }
        return *this;
    }

    ~Chain() {
        Clear();
        RetNode(header);
    }

    ChainNode<T>* Header() { return header; }
    int Size() const { return count; }

    void InsertAfter(ChainNode<T>* prev, const T& data) {
        ChainNode<T>* p = GetNode();
        p->data = data;
        p->link = prev->link;
        prev->link = p;
        if (prev == last)
            last = p;
        count++;
    }

    void Append(const T& data) { InsertAfter(last, data); }

    void EraseAfter(ChainNode<T>* prev) {
        ChainNode<T>* p = prev->link;
        if (p == header) return;
        prev->link = p->link;
        if (p == last) last = prev;
        RetNode(p);
        count--;
    }

    void Clear() {
        while (header->link != header)
            EraseAfter(header);
    }

    iterator Begin() const { return iterator(header->link); }
    iterator End() const { return iterator(header); }
};

// 3. Iterator：沿著 link 走訪串列
template <class T>
class ChainIterator {
private:
    const ChainNode<T>* current;
public:
    ChainIterator(const ChainNode<T>* p) : current(p) {}
    const T& operator*() const { return current->data; }
    ChainIterator& operator++() {
        current = current->link;
        return *this;
    }
    bool operator!=(const ChainIterator& a) const {
        return current != a.current;
    }
};

// 多項式的一項：係數與指數
template <class T>
struct Term {
    T coef;
    int exp;
};

// 4. Polynomial：使用環狀鏈結串列儲存多項式
template <class T>
class Polynomial {
private:
    Chain<Term<T>> terms;
    typedef typename Chain<Term<T>>::iterator iterator;

    // 新增一項，維持指數由大到小排列
    void NewTerm(T c, int e) {
        if (c == 0) return;
        ChainNode<Term<T>>* prev = terms.Header();
        ChainNode<Term<T>>* p = prev->link;
        while (p != terms.Header() && p->data.exp > e) {
            prev = p;
            p = p->link;
        }
        if (p != terms.Header() && p->data.exp == e) {
            p->data.coef += c;
            if (p->data.coef == 0) terms.EraseAfter(prev);
        } else {
            terms.InsertAfter(prev, Term<T>{c, e});
        }
    }

    // 加法與減法共用，sign 為 1 或 -1
    Polynomial Combine(const Polynomial& b, int sign) const {
        Polynomial result;
        iterator i = terms.Begin();
        iterator j = b.terms.Begin();
        while (i != terms.End() && j != b.terms.End()) {
            if ((*i).exp > (*j).exp) {
                result.terms.Append(*i);
                ++i;
            } else if ((*i).exp < (*j).exp) {
                result.terms.Append(Term<T>{sign * (*j).coef, (*j).exp});
                ++j;
            } else {
                T c = (*i).coef + sign * (*j).coef;
                if (c != 0) result.terms.Append(Term<T>{c, (*i).exp});
                ++i;
                ++j;
            }
        }
        while (i != terms.End()) {
            result.terms.Append(*i);
            ++i;
        }
        while (j != b.terms.End()) {
            result.terms.Append(Term<T>{sign * (*j).coef, (*j).exp});
            ++j;
        }
        return result;
    }

public:
    Polynomial() {}
    // (c) 複製建構子：Chain 會逐項複製
    Polynomial(const Polynomial& a) : terms(a.terms) {}
    // (d) 指派運算子
    const Polynomial& operator=(const Polynomial& a) {
        terms = a.terms;
        return *this;
    }
    // (e) 解構子：Chain 解構時將節點交回 Available List
    ~Polynomial() = default;

    // (a) 輸入：項數、係數、指數，指數必須遞減
    friend istream& operator>>(istream& is, Polynomial& x) {
        int n, e, previous = 0;
        T c;
        if (!(is >> n)) return is;
        if (n < 0) {
            is.setstate(ios::failbit);
            return is;
        }
        Polynomial temp;
        for (int i = 0; i < n; i++) {
            if (!(is >> c >> e)) return is;
            if (e < 0 || (i > 0 && e >= previous)) {
                is.setstate(ios::failbit);
                return is;
            }
            if (c != 0) temp.terms.Append(Term<T>{c, e});
            previous = e;
        }
        x = temp;
        return is;
    }

    // (b) 輸出：使用與輸入相同的格式
    friend ostream& operator<<(ostream& os, const Polynomial& x) {
        os << x.terms.Size();
        for (iterator i = x.terms.Begin(); i != x.terms.End(); ++i)
            os << ' ' << (*i).coef << ' ' << (*i).exp;
        return os;
    }

    // (f) 加法、(g) 減法
    Polynomial operator+(const Polynomial& b) const { return Combine(b, 1); }
    Polynomial operator-(const Polynomial& b) const { return Combine(b, -1); }

    // (h) 乘法：係數相乘，指數相加，再合併同類項
    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (iterator i = terms.Begin(); i != terms.End(); ++i)
            for (iterator j = b.terms.Begin(); j != b.terms.End(); ++j)
                result.NewTerm((*i).coef * (*j).coef, (*i).exp + (*j).exp);
        return result;
    }

    // (i) 代入 x 計算
    float Evaluate(float x) const {
        float result = 0;
        for (iterator i = terms.Begin(); i != terms.End(); ++i)
            result += (*i).coef * static_cast<float>(pow(x, (*i).exp));
        return result;
    }
};

int main() {
    Polynomial<int> p, q;
    float x;
    cout << "Input P (count, coefficient, exponent):\n";
    if (!(cin >> p)) return 1;
    cout << "Input Q (count, coefficient, exponent):\n";
    if (!(cin >> q)) return 1;
    cout << "Input x for Evaluate:\n";
    if (!(cin >> x)) return 1;

    Polynomial<int> copy(p); // 複製建構子
    Polynomial<int> assigned;
    assigned = q;           // 指派運算子
    cout << "P = " << p << '\n';
    cout << "Q = " << q << '\n';
    cout << "Copy of P = " << copy << '\n';
    cout << "Assigned Q = " << assigned << '\n';
    cout << "P + Q = " << p + q << '\n';
    cout << "P - Q = " << p - q << '\n';
    cout << "P * Q = " << p * q << '\n';
    cout << "P(" << x << ") = " << p.Evaluate(x) << '\n';
    cout << "Q(" << x << ") = " << q.Evaluate(x) << '\n';
    return 0;
}
```

## 效能分析

假設 P 有 $m$ 項，Q 有 $n$ 項，並將 pow() 視為固定成本。

### 時間複雜度

- 輸入、輸出及複製：$O(m+1)$，逐項處理。
- 指派：$O(m+n+1)$，清除原本的 m 項，再複製 n 項。
- 解構：$O(m+1)$，將各節點及頭節點放回 Available List。
- 加法、減法：$O(m+n+1)$，兩個串列各走訪一次。
- 乘法：最壞 $O(1+m+mn(1+mn))$，兩層迴圈共產生 mn 個乘積，每次新增時還需要尋找插入位置。當兩個多項式皆非空時，可簡寫成 $O(m^2n^2)$。
- Evaluate：$O(m+1)$，依序計算每一項。

### 空間複雜度

- 輸入、複製：$O(m+1)$，需要建立新的節點。
- 指派：$O(n+1)$，以新複製的節點為計算上界。
- 加法、減法：$O(m+n+1)$，結果最多 m+n 項。
- 乘法：$O(mn+1)$，結果最多 mn 項。
- 輸出、Evaluate、解構：$O(1)$，只需要少量暫存變數。

上述空間包含運算結果，不包含原本的輸入及先前累積的 Available List。Available List 會保留回收的節點，因此程式實際保留的記憶體與過去配置的節點數有關。

## 測試與驗證

使用 Visual Studio 測試程式時，沿用 Homework 2 的多項式，輸入以下資料。

$$
P(x)=3x^2+2x+1
$$

$$
Q(x)=x-1
$$

Input P (count, coefficient, exponent):

```text
3 3 2 2 1 1 0
```

Input Q (count, coefficient, exponent):

```text
2 1 1 -1 0
```

Input x for Evaluate:

```text
2
```

預期輸出（已使用 g++ 核對）：

```text
P = 3 3 2 2 1 1 0
Q = 2 1 1 -1 0
Copy of P = 3 3 2 2 1 1 0
Assigned Q = 2 1 1 -1 0
P + Q = 2 3 2 3 1
P - Q = 3 3 2 1 1 2 0
P * Q = 4 3 3 -1 2 -1 1 -1 0
P(2) = 17
Q(2) = 1
```

例如 P - Q 的輸出 3 3 2 1 1 2 0，代表有三項，即 $3x^2+x+2$。其他運算也符合手算結果。

先前使用 g++ 的測試指令（在 src 資料夾）：

```shell
$ g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o main
$ ./main
```

另外測試過複製後修改原物件，確認兩份資料不會互相影響。清除串列後再新增節點，也確認能取回 Available List 中的節點。

## 申論及開發報告

Homework 2 是用動態陣列存放多項式，這次改用環狀鏈結串列，新增或刪除節點時，只要修改 link，不需要搬動後面的資料。

使用 header 可以讓空串列和一般串列用相同的方式處理。Iterator 則可以依序走訪各項，走回 header 就代表結束。

這次也加入 Available List，把不用的節點先收起來，下次需要節點時再使用。複製和指派則逐項複製，避免兩個多項式共用同一條串列。

程式以一般整數範圍內的非負指數多項式為主，沒有另外處理整數溢位。
