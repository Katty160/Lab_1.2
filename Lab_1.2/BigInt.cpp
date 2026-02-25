#include "BigInt.h"

// --- Перевірка правильності ---
bool BigInt::isValid(const string& s) const {
    if (s.empty()) return false;
    for (char c : s)
        if (!isdigit(c)) return false;
    return true;
}

// --- Методи доступу ---
string BigInt::getValue() const { return value; }
bool BigInt::getSign() const { return isNegative; }

void BigInt::setValue(const string& v) {
    if (!isValid(v)) {
        cerr << "Error: Invalid number!" << endl;
        exit(1);
    }
    value = v;
}

void BigInt::setSign(bool neg) { isNegative = neg; }

// --- Ініціалізація ---
void BigInt::Init(const string& v) {
    if (v[0] == '-') {
        isNegative = true;
        setValue(v.substr(1));
    }
    else {
        isNegative = false;
        setValue(v);
    }
}

// --- Введення ---
void BigInt::Read() {
    string s;
    cout << "Enter an integer: ";
    cin >> s;
    Init(s);
}

// --- Виведення ---
void BigInt::Display() const {
    if (isNegative && value != "0")
        cout << "-";
    cout << value << endl;
}

// --- Допоміжні функції для роботи з рядками ---
static string addStrings(const string& a, const string& b) {
    string res = "";
    int carry = 0;
    int n = a.size(), m = b.size();
    for (int i = 0; i < max(n, m); ++i) {
        int ai = (i < n) ? a[n - 1 - i] - '0' : 0;
        int bi = (i < m) ? b[m - 1 - i] - '0' : 0;
        int sum = ai + bi + carry;
        carry = sum / 10;
        res.push_back((sum % 10) + '0');
    }
    if (carry) res.push_back(carry + '0');
    reverse(res.begin(), res.end());
    return res;
}

static string subtractStrings(const string& a, const string& b) {
    // a >= b
    string res = "";
    int n = a.size(), m = b.size();
    int borrow = 0;
    for (int i = 0; i < n; ++i) {
        int ai = a[n - 1 - i] - '0';
        int bi = (i < m) ? b[m - 1 - i] - '0' : 0;
        int diff = ai - bi - borrow;
        if (diff < 0) { diff += 10; borrow = 1; }
        else borrow = 0;
        res.push_back(diff + '0');
    }
    while (res.size() > 1 && res.back() == '0') res.pop_back();
    reverse(res.begin(), res.end());
    return res;
}

static string multiplyStrings(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    string res(n + m, '0');
    for (int i = n - 1; i >= 0; --i) {
        int carry = 0;
        int ai = a[i] - '0';
        for (int j = m - 1; j >= 0; --j) {
            int bi = b[j] - '0';
            int temp = (res[i + j + 1] - '0') + ai * bi + carry;
            res[i + j + 1] = (temp % 10) + '0';
            carry = temp / 10;
        }
        res[i] += carry;
    }
    size_t pos = res.find_first_not_of('0');
    if (pos != string::npos) return res.substr(pos);
    return "0";
}

static pair<string, string> divideStrings(const string& dividend, const string& divisor) {
    if (divisor == "0") {
        cerr << "Помилка: ділення на нуль!" << endl;
        exit(1);
    }
    string quotient = "", remainder = "0";
    for (char c : dividend) {
        remainder = remainder + c;
        while (remainder.size() > 1 && remainder[0] == '0') remainder.erase(0, 1);
        int q = 0;
        while (remainder.size() > 1 || remainder[0] != '0') {
            int cmp = remainder.size() - divisor.size();
            if (cmp < 0 || (cmp == 0 && remainder < divisor)) break;
            remainder = subtractStrings(remainder, divisor);
            ++q;
        }
        quotient += (q + '0');
    }
    while (quotient.size() > 1 && quotient[0] == '0') quotient.erase(0, 1);
    if (remainder.empty()) remainder = "0";
    return { quotient, remainder };
}

// Plan (pseudocode):
// 1. Read absolute values via public accessors to avoid accessing private members.
// 2. Compare lengths of the string representations.
// 3. If lengths differ, return 1 or -1 accordingly.
// 4. If equal lengths, compare lexicographically and return 1, 0, or -1.
// This replaces the previous implementation that attempted to access private 'value' directly.

static int compareAbs(const BigInt& a, const BigInt& b) {
    string aval = a.getValue();
    string bval = b.getValue();
    if (aval.size() != bval.size())
        return (aval.size() > bval.size()) ? 1 : -1;
    if (aval == bval) return 0;
    return (aval > bval) ? 1 : -1;
}

// --- Арифметичні операції ---
BigInt BigInt::Add(const BigInt& other) const {
    BigInt result;
    if (isNegative == other.isNegative) {
        // однакові знаки → просто додаємо
        result.value = addStrings(value, other.value);
        result.isNegative = isNegative;
    }
    else {
        // різні знаки → віднімаємо менше від більшого по модулю
        int cmp = compareAbs(*this, other);
        if (cmp == 0) {
            result.Init("0");
        }
        else if (cmp > 0) {
            result.value = subtractStrings(value, other.value);
            result.isNegative = isNegative;
        }
        else {
            result.value = subtractStrings(other.value, value);
            result.isNegative = other.isNegative;
        }
    }
    return result;
}

BigInt BigInt::Subtract(const BigInt& other) const {
    BigInt negOther = other;
    negOther.isNegative = !other.isNegative;
    return Add(negOther);
}

BigInt BigInt::Multiply(const BigInt& other) const {
    BigInt result;
    result.value = multiplyStrings(value, other.value);
    result.isNegative = (isNegative != other.isNegative) && result.value != "0";
    return result;
}

BigInt BigInt::Divide(const BigInt& other) const {
    BigInt result;
    pair<string, string> divResult = divideStrings(value, other.value);
    result.value = divResult.first;  // частка
    result.isNegative = (isNegative != other.isNegative) && result.value != "0";
    return result;
}

// --- Порівняння ---
int BigInt::Compare(const BigInt& other) const {
    if (isNegative != other.isNegative) return isNegative ? -1 : 1;
    if (value.size() != other.value.size()) return (value.size() > other.value.size()) ? (isNegative ? -1 : 1) : (isNegative ? 1 : -1);
    if (value == other.value) return 0;
    if (value > other.value) return isNegative ? -1 : 1;
    return isNegative ? 1 : -1;
}

// --- Функція makeBigInt ---
BigInt makeBigInt(const string& v) {
    if (v.empty() || (v[0] != '-' && !isdigit(v[0]))) {
        cerr << "Error: Invalid number!" << endl;
        exit(1);
    }
    BigInt temp;
    temp.Init(v);
    return temp;
}