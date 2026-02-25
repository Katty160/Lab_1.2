#pragma once
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class BigInt {
private:
    string value; // саме число у вигляді рядка (може бути дуже довгим)
    bool isNegative; // знак числа

    // допоміжна функція для перевірки рядка на коректність
    bool isValid(const string& s) const;

public:
    // --- Методи доступу ---
    string getValue() const;
    bool getSign() const;
    void setValue(const string& v);
    void setSign(bool neg);

    // --- Основні методи ---
    void Init(const string& v);
    void Read();
    void Display() const;

    // --- Арифметичні операції ---
    BigInt Add(const BigInt& other) const;
    BigInt Subtract(const BigInt& other) const;
    BigInt Multiply(const BigInt& other) const;
    BigInt Divide(const BigInt& other) const;

    // --- Порівняння ---
    int Compare(const BigInt& other) const; // -1 <, 0 =, 1 >

    // --- Дружня функція ---
    friend BigInt makeBigInt(const string& v);
};

// Global declaration so other translation units (e.g., Main.cpp) see the function
BigInt makeBigInt(const string& v);