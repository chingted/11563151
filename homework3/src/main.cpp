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
