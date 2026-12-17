/** @file testRouteCipher.cpp
 * @brief Модульные тесты шифратора RouteCipher.
 * @details Содержит 21 тест UnitTest++ из лабораторной работы №3.
 * Наборы KeyTest, EncryptTest и DecryptTest проверяют ключ,
 * зашифровывание и расшифровывание соответственно.
 * Функция main() этого файла вызывает UnitTest::RunAllTests().
 * Тесты собираются отдельно от программы из main.cpp.
 * Данные для каждого теста приведены на странице @ref scenarios.
 * @author Фролов А. П., 25ПИ1
 */
#include <UnitTest++/UnitTest++.h>
#include "RouteCipher.h"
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
 * @details Создаёт шифратор с фиксированным ключом 3.
 */
struct CipherFixture {
    RouteCipher cipher{3}; ///< Шифратор для повторного использования в тестах.
};

// Макросы UnitTest++ и вторая точка входа описаны в разделе сценариев и в описании файла.
/// @cond UNITTEST_IMPLEMENTATION
// Проверки допустимых и недопустимых ключей.
SUITE(KeyTest) {
    TEST(ValidKey) {
        CHECK_EQUAL(utf8(L"ВЕБДАГ"), utf8(RouteCipher(3).encrypt(L"АБВГДЕ")));
    }
    TEST(ZeroKey) {
        CHECK_THROW(RouteCipher cp(0), cipher_error);
    }
    TEST(NegativeKey) {
        CHECK_THROW(RouteCipher cp(-3), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"АБВ"), utf8(RouteCipher(1).encrypt(L"АБВ")));
    }
    TEST(KeyLargerThanText) {
        CHECK_EQUAL(utf8(L"ВБА"), utf8(RouteCipher(10).encrypt(L"АБВ")));
    }
}

// Проверки зашифровывания и обработки ошибок открытого текста.
SUITE(EncryptTest) {
    TEST_FIXTURE(CipherFixture, FullTable) {
        CHECK_EQUAL(utf8(L"ВЕБДАГ"), utf8(cipher.encrypt(L"АБВГДЕ")));
    }
    TEST_FIXTURE(CipherFixture, IncompleteTable) {
        CHECK_EQUAL(utf8(L"ВЕБДАГЖ"), utf8(cipher.encrypt(L"АБВГДЕЖ")));
    }
    TEST_FIXTURE(CipherFixture, SingleChar) {
        CHECK_EQUAL(utf8(L"Ё"), utf8(cipher.encrypt(L"Ё")));
    }
    TEST_FIXTURE(CipherFixture, MixedText) {
        CHECK_EQUAL(utf8(L"б? 2А!"), utf8(cipher.encrypt(L"А б!2?")));
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.encrypt(L""), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"Привет!"), utf8(RouteCipher(1).encrypt(L"Привет!")));
    }
    TEST(WideTable) {
        CHECK_EQUAL(utf8(L"ВБА"), utf8(RouteCipher(10).encrypt(L"АБВ")));
    }
    TEST(FiveColumns) {
        CHECK_EQUAL(utf8(L"ЕВИРПТ"), utf8(RouteCipher(5).encrypt(L"ПРИВЕТ")));
    }
}

// Проверки расшифровывания и обработки ошибок шифртекста.
SUITE(DecryptTest) {
    TEST_FIXTURE(CipherFixture, FullTable) {
        CHECK_EQUAL(utf8(L"АБВГДЕ"), utf8(cipher.decrypt(L"ВЕБДАГ")));
    }
    TEST_FIXTURE(CipherFixture, IncompleteTable) {
        CHECK_EQUAL(utf8(L"АБВГДЕЖ"), utf8(cipher.decrypt(L"ВЕБДАГЖ")));
    }
    TEST_FIXTURE(CipherFixture, SingleChar) {
        CHECK_EQUAL(utf8(L"Ё"), utf8(cipher.decrypt(L"Ё")));
    }
    TEST_FIXTURE(CipherFixture, MixedText) {
        CHECK_EQUAL(utf8(L"А б!2?"), utf8(cipher.decrypt(L"б? 2А!")));
    }
    TEST_FIXTURE(CipherFixture, EmptyString) {
        CHECK_THROW(cipher.decrypt(L""), cipher_error);
    }
    TEST(OneColumn) {
        CHECK_EQUAL(utf8(L"Привет!"), utf8(RouteCipher(1).decrypt(L"Привет!")));
    }
    TEST(WideTable) {
        CHECK_EQUAL(utf8(L"АБВ"), utf8(RouteCipher(10).decrypt(L"ВБА")));
    }
    TEST(FiveColumns) {
        CHECK_EQUAL(utf8(L"ПРИВЕТ"), utf8(RouteCipher(5).decrypt(L"ЕВИРПТ")));
    }
}

/** @brief Запуск всех зарегистрированных тестов UnitTest++.
 * @return Количество неуспешных тестов (0 при успешном прохождении всех тестов).
 */
int main() {
    return UnitTest::RunAllTests();
}
/// @endcond
