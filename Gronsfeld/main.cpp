/**
 * @file main.cpp
 * @brief Демонстрация шифра Гронсфельда на русском алфавите.
 * @author Фролов А. П., 25ПИ1
 */
#include <iostream>
#include <locale>
#include "modAlphaCipher.h"
using namespace std;

/**
 * @brief Шифрует сообщение и выводит результат обратного преобразования.
 * @param[in] text Открытый текст до удаления посторонних символов.
 * @param[in] key Буквенный ключ для создания объекта modAlphaCipher.
 * @param[in] destructCipherText При значении true первая буква шифртекста
 * заменяется строчной русской буквой для проверки обработки ошибки.
 * @details При ошибке функция выводит сообщение из cipher_error и возвращает
 * управление вызывающей функции, чтобы продолжить следующие проверки.
 */
void check(const wstring& text, const wstring& key,
           bool destructCipherText = false) {
    wcout << L"key=" << key << L"; text=" << text << endl;
    try {
        modAlphaCipher cipher(key);
        auto cipherText = cipher.encrypt(text);
        wcout << cipherText << endl;
        if (destructCipherText) cipherText.front() = L'а';
        wcout << cipher.decrypt(cipherText) << endl;
    } catch (const cipher_error& e) {
        wcout << L"Error: " << e.what() << endl;
    }
}

/**
 * @brief Запускает готовые примеры и проверяет обработку ошибочных данных.
 * @return Ноль при штатном завершении программы.
 */
int main() {
    setlocale(LC_ALL, "");
    check(L"ПРОГРАММИРОВАНИЕ", L"КЛЮЧ");
    check(L"Привет, мир!", L"секрет");
    check(L"ПРИВЕТ", L"");
    check(L"ПРИВЕТ", L"КЛЮЧ123");
    check(L"123", L"ПАРОЛЬ");
    check(L"ПРИВЕТ", L"КЛЮЧ", true);
    try { modAlphaCipher(L"КЛЮЧ").decrypt(L""); }
    catch (const cipher_error& e) { wcout << e.what() << endl; }
}
