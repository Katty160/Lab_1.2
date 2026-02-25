#include "BigInt.h"

int main() {
    // --- Створення об'єктів BigInt ---
    BigInt a, b;

    // --- Введення чисел ---
    cout << "Enter first number (a): ";
    a.Read();
    cout << "Enter second number (b): ";
    b.Read();

    cout << "\n--- Enter numbers ---\n";
    cout << "a = ";
    a.Display();
    cout << "b = ";
    b.Display();

    // --- Додавання ---
    BigInt sum = a.Add(b);
    cout << "\na + b = ";
    sum.Display();

    // --- Віднімання ---
    BigInt diff = a.Subtract(b);
    cout << "a - b = ";
    diff.Display();

    // --- Множення ---
    BigInt prod = a.Multiply(b);
    cout << "a * b = ";
    prod.Display();

    // --- Ділення ---
    if (b.getValue() != "0") { // перевірка на нуль
        BigInt quot = a.Divide(b);
        cout << "a / b = ";
        quot.Display();
    }
    else {
        cout << "Division by zero is impossible!" << endl;
    }

    // --- Порівняння ---
    int cmp = a.Compare(b);
    cout << "Comparison of a and b: ";
    if (cmp == 0) cout << "a = b" << endl;
    else if (cmp < 0) cout << "a < b" << endl;
    else cout << "a > b" << endl;

    // --- Виклик дружньої функції makeBigInt() ---
    BigInt c = makeBigInt("12345678901234567890");
    cout << "\nmakeBigInt('12345678901234567890') = ";
    c.Display();

    return 0;
}