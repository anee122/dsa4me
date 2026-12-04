#include <bits/stdc++.h>
using namespace std;

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}
bool isOp(char c) { return c=='+' || c=='-' || c=='*' || c=='/' || c=='^'; }
bool rightAssoc(char c) { return c == '^'; }

// ---------- 1. Infix -> Postfix (Shunting-yard) ----------
string infixToPostfix(const string& s) {
    string out; stack<char> st;
    for (char c : s) {
        if (c == ' ') continue;
        if (isalnum(c)) out += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (st.top() != '(') { out += st.top(); st.pop(); }
            st.pop();                                   // bỏ '('
        } else {
            while (!st.empty() && st.top() != '(' &&
                   (prec(st.top()) > prec(c) ||
                   (prec(st.top()) == prec(c) && !rightAssoc(c)))) {
                out += st.top(); st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) { out += st.top(); st.pop(); }
    return out;
}

// ---------- 2. Infix -> Prefix ----------
string infixToPrefix(string s) {
    reverse(s.begin(), s.end());
    for (char& c : s) {
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
    }
    string out; stack<char> st;
    for (char c : s) {
        if (c == ' ') continue;
        if (isalnum(c)) out += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (st.top() != '(') { out += st.top(); st.pop(); }
            st.pop();
        } else {
            // ĐẢO luật kết hợp so với infixToPostfix
            while (!st.empty() && st.top() != '(' &&
                   (prec(st.top()) > prec(c) ||
                   (prec(st.top()) == prec(c) && rightAssoc(c)))) {
                out += st.top(); st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) { out += st.top(); st.pop(); }
    reverse(out.begin(), out.end());
    return out;
}

// ---------- 3. Postfix -> Infix ----------
string postfixToInfix(const string& s) {
    stack<string> st;
    for (char c : s) {
        if (isalnum(c)) st.push(string(1, c));
        else if (isOp(c)) {
            string b = st.top(); st.pop();              // pop đầu = toán hạng PHẢI
            string a = st.top(); st.pop();
            st.push("(" + a + c + b + ")");
        }
    }
    return st.top();
}

// ---------- 4. Prefix -> Infix ----------
string prefixToInfix(const string& s) {
    stack<string> st;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        char c = s[i];
        if (isalnum(c)) st.push(string(1, c));
        else if (isOp(c)) {
            string a = st.top(); st.pop();              // pop đầu = toán hạng TRÁI
            string b = st.top(); st.pop();
            st.push("(" + a + c + b + ")");
        }
    }
    return st.top();
}

// ---------- 5. Postfix -> Prefix ----------
string postfixToPrefix(const string& s) {
    stack<string> st;
    for (char c : s) {
        if (isalnum(c)) st.push(string(1, c));
        else if (isOp(c)) {
            string b = st.top(); st.pop();
            string a = st.top(); st.pop();
            st.push(string(1, c) + a + b);
        }
    }
    return st.top();
}

// ---------- 6. Prefix -> Postfix ----------
string prefixToPostfix(const string& s) {
    stack<string> st;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        char c = s[i];
        if (isalnum(c)) st.push(string(1, c));
        else if (isOp(c)) {
            string a = st.top(); st.pop();
            string b = st.top(); st.pop();
            st.push(a + b + c);
        }
    }
    return st.top();
}

// ---------- 7 & 8. Tính giá trị ----------
long long apply(long long a, long long b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': { long long r = 1; while (b--) r *= a; return r; }
    }
    return 0;
}

long long evalPostfix(const string& s) {
    stack<long long> st;
    for (char c : s) {
        if (isdigit(c)) st.push(c - '0');
        else if (isOp(c)) {
            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();
            st.push(apply(a, b, c));
        }
    }
    return st.top();
}

long long evalPrefix(const string& s) {
    stack<long long> st;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        char c = s[i];
        if (isdigit(c)) st.push(c - '0');
        else if (isOp(c)) {
            long long a = st.top(); st.pop();
            long long b = st.top(); st.pop();
            st.push(apply(a, b, c));
        }
    }
    return st.top();
}

int main() {
    string in = "A+B*(C-D)/E";
    string post = infixToPostfix(in);   // ABCD-*E/+
    string pre  = infixToPrefix(in);    // +A/*B-CDE
    cout << post << '\n' << pre << '\n';
    cout << postfixToInfix(post) << '\n';
    cout << prefixToInfix(pre) << '\n';
    cout << postfixToPrefix(post) << '\n';  // +A/*B-CDE
    cout << prefixToPostfix(pre) << '\n';   // ABCD-*E/+

    cout << infixToPrefix("a-b-c") << ' ' << infixToPrefix("a^b^c") << '\n'; // --abc ^a^bc
    cout << evalPostfix("231*+9-") << ' ' << evalPrefix("-+2*319") << '\n';  // -4 -4
}