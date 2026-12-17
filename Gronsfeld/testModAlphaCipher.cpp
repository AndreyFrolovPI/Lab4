/** @file testModAlphaCipher.cpp
 * @brief Модульные тесты шифратора modAlphaCipher.
 * @details Содержит 27 тестов UnitTest++ из лабораторной работы №3.
 * Наборы KeyTest, EncryptTest и DecryptTest проверяют ключ,
 * зашифровывание и расшифровывание соответственно.
 * Функция main() этого файла вызывает UnitTest::RunAllTests().
 * Тесты собираются отдельно от программы из main.cpp.
 * Данные для каждого теста приведены на странице @ref scenarios.
 * @author Фролов А. П., 25ПИ1
 */
#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"
#include <codecvt>
#include <locale>

// CHECK_EQUAL выводит обычные строки UTF-8, а шифраторы используют wstring.
/** @brief Преобразование широкой строки в UTF-8 для CHECK_EQUAL.
 * @param [in] s Исходная широкая строка.
 * @return Строка в кодировке UTF-8.
 */
static std::string utf8(const std::wstring& s) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(s);
}

/** @brief Общая фикстура для тестов шифрования и расшифрования.
 * @details Создаёт шифратор с фиксированным ключом Б.
 */
struct CipherFixture {
    modAlphaCipher cipher{L"Б"}; ///< Шифратор для повторного использования в тестах.
};

// Макросы UnitTest++ и вторая точка входа описаны в разделе сценариев и в описании файла.
/// @cond UNITTEST_IMPLEMENTATION
// Проверки допустимых и недопустимых ключей.
SUITE(KeyTest) {
    TEST(ValidKey) {
        CHECK_EQUAL(utf8(L"БВГБВ"), utf8(modAlphaCipher(L"БВГ").encrypt(L"ААААА")));
    }
    TEST(LongKey) {
        CHECK_EQUAL(utf8(L"БВГДЕ"), utf8(modAlphaCipher(L"БВГДЕЁЖЗИЙ").encrypt(L"ААААА")));
    }
    TEST(LowCaseKey) {
        CHECK_EQUAL(utf8(L"БВГБВ"), utf8(modAlphaCipher(L"бвг").encrypt(L"ААААА")));
    }
    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б1"), cipher_error);
    }
    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б,В"), cipher_error);
    }
    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б В"), cipher_error);
    }
    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher cp(L""), cipher_error);
    }
    TEST(WeakKey) {
        CHECK_THROW(modAlphaCipher cp(L"ААА"), cipher_error);
    }
    TEST(MostlyZeroKey) {
        CHECK_THROW(modAlphaCipher cp(L"ААБ"), cipher_error);
    }
    TEST(HalfZeroKey) {
        CHECK_EQUAL(utf8(L"АБАБ"), utf8(modAlphaCipher(L"АБ").encrypt(L"АААА")));
    }
    TEST(LatinKey) {
        CHECK_THROW(modAlphaCipher cp(L"B"), cipher_error);
    }
}

// Проверки зашифровывания и обработки ошибок открытого текста.
SUITE(EncryptTest) {
    TEST_FIXTURE(CipherFixture, UpCaseString) {
        CHECK_EQUAL(utf8(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"), utf8(cipher.encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ")));
    }
    TEST_FIXTURE(CipherFixture, LowCaseString) {
        CHECK_EQUAL(utf8(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"), utf8(cipher.encrypt(L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя")));
    }
    TEST_FIXTURE(CipherFixture, StringWithWhitespaceAndPunct) {
        CHECK_EQUAL(utf8(L"БВГДЕЁЖЗИ"), utf8(cipher.encrypt(L"АБВ, ГДЕ! ЁЖЗ")));
    }
    TEST_FIXTURE(CipherFixture, StringWithNumbers) {
        CHECK_EQUAL(utf8(L"БВГДЕЁ"), utf8(cipher.encrypt(L"АБВ 2026 ГДЕ")));
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(CipherFixture, NoAlphaString) {
        CHECK_THROW(cipher.encrypt(L"1234+8765=9999"), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL(utf8(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"), utf8(modAlphaCipher(L"Я").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ")));
    }
    TEST_FIXTURE(CipherFixture, YoLetter) {
        CHECK_EQUAL(utf8(L"ЖЖ"), utf8(cipher.encrypt(L"ёЁ")));
    }
}

// Проверки расшифровывания и обработки ошибок шифртекста.
SUITE(DecryptTest) {
    TEST_FIXTURE(CipherFixture, UpCaseString) {
        CHECK_EQUAL(utf8(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"), utf8(cipher.decrypt(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА")));
    }
    TEST_FIXTURE(CipherFixture, LowCaseString) {
        CHECK_THROW(cipher.decrypt(L"бВГ"), cipher_error);
    }
    TEST_FIXTURE(CipherFixture, WhitespaceString) {
        CHECK_THROW(cipher.decrypt(L"Б ВГ"), cipher_error);
    }
    TEST_FIXTURE(CipherFixture, DigitsString) {
        CHECK_THROW(cipher.decrypt(L"БВ1"), cipher_error);
    }
    TEST_FIXTURE(CipherFixture, PunctString) {
        CHECK_THROW(cipher.decrypt(L"Б,В"), cipher_error);
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.decrypt(L""), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL(utf8(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"), utf8(modAlphaCipher(L"Я").decrypt(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ")));
    }
    TEST_FIXTURE(CipherFixture, LatinString) {
        CHECK_THROW(cipher.decrypt(L"ABC"), cipher_error);
    }
}

/** @brief Запуск всех зарегистрированных тестов UnitTest++.
 * @return Количество неуспешных тестов (0 при успешном прохождении всех тестов).
 */
int main() {
    return UnitTest::RunAllTests();
}
/// @endcond
