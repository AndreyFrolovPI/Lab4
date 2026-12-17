/**
 * @file main.cpp
 * @brief Консольная программа для шифра табличной маршрутной перестановки.
 * @author Фролов А. П., 25ПИ1
 */
#include <iostream>
#include <sstream>
#include <locale>
#include "RouteCipher.h"
using namespace std;

/**
 * @brief Считывает из строки одно целое число.
 * @param[in] prompt Приглашение для ввода ключа или номера операции.
 * @return Число типа int. Пробелы до и после числа допускаются.
 * @throw cipher_error Если число отсутствует, выходит за диапазон int
 * или строка содержит лишние непробельные символы.
 * @throw std::runtime_error Если прочитать строку не удалось.
 */
int readInt(const wstring& prompt) {
    wcout << prompt;
    wstring line;
    if (!getline(wcin, line)) throw runtime_error("End of input");
    wistringstream in(line);
    int value; wchar_t extra;
    if (!(in >> value) || (in >> extra))
        throw cipher_error("Expected integer");
    return value;
}

/**
 * @brief Запрашивает ключ, затем повторяет выбор операции до ввода 0 или конца потока.
 * @return Ноль при штатном завершении программы.
 */
int main() {
    setlocale(LC_ALL, "");
    while (wcin) {
        try {
            RouteCipher cipher(readInt(L"Ключ: "));
            while (wcin) {
                try {
                    int op = readInt(L"0-выход, 1-шифр, 2-дешифр: ");
                    if (op == 0) return 0;
                    if (op != 1 && op != 2)
                        throw cipher_error("Invalid operation");
                    wcout << L"Текст: ";
                    wstring text;
                    if (!getline(wcin, text)) return 0;
                    wcout << (op == 1 ? cipher.encrypt(text)
                                      : cipher.decrypt(text)) << endl;
                } catch (const cipher_error& e) {
                    wcout << L"Error: " << e.what() << endl;
                }
            }
        } catch (const cipher_error& e) {
            wcout << L"Error: " << e.what() << endl;
        } catch (const runtime_error&) { return 0; }
    }
}
