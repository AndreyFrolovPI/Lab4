/** @file modAlphaCipher.h
 * @brief Объявление класса шифрования методом Гронсфельда.
 * @author Фролов А. П., 25ПИ1
 * @version 4.0
 */
#pragma once
#include "cipher_error.h"
#include <vector>
#include <map>
/** @brief Шифратор русскоязычных сообщений.
 * @details Использует русский алфавит из 33 букв и циклически
 * повторяемый ключ. Буквы ключа задают числовые сдвиги по алфавиту.
 * Открытый текст приводится к верхнему регистру, посторонние символы удаляются.
 * @warning Учебный шифр не предназначен для защиты реальных данных.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha =
        L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Русский алфавит.
    std::map<wchar_t, int> alphaNum; ///< Соответствие букв их индексам.
    std::vector<int> key; ///< Числовое представление ключа.
    /** @brief Преобразование строки в числовой вектор.
     * @param [in] s Строка из прописных русских букв.
     * @return Индексы букв в алфавите.
     * @pre Все символы входят в алфавит.
     */
    std::vector<int> convert(const std::wstring& s);
    /** @brief Преобразование числового вектора в строку.
     * @param [in] v Индексы букв.
     * @return Строка из русских букв.
     * @pre Каждый индекс находится в диапазоне от 0 до 32.
     */
    std::wstring convert(const std::vector<int>& v);
    /** @brief Проверка ключа и перевод в верхний регистр.
     * @param [in] s Исходный ключ.
     * @return Ключ из прописных русских букв.
     * @throw cipher_error Если ключ пуст или содержит недопустимые символы.
     */
    std::wstring getValidKey(const std::wstring& s);
    /** @brief Подготовка открытого текста.
     * @param [in] s Исходный текст.
     * @return Непустая строка из прописных русских букв.
     * @throw cipher_error Если после удаления посторонних символов строка пуста.
     */
    std::wstring getValidOpenText(const std::wstring& s);
    /** @brief Проверка шифртекста.
     * @param [in] s Зашифрованный текст.
     * @return Проверенный шифртекст без изменений.
     * @throw cipher_error Если строка пуста или содержит символы вне прописного русского алфавита.
     */
    std::wstring getValidCipherText(const std::wstring& s);
public:
    /** @brief Создание объекта без ключа запрещено. */
    modAlphaCipher() = delete;
    /** @brief Создание шифратора с заданным ключом.
     * @param [in] skey Ключ из русских букв любого регистра.
     * @throw cipher_error Если ключ пуст, некорректен или более половины его букв — А (нулевой сдвиг).
     */
    modAlphaCipher(const std::wstring& skey);
    /** @brief Зашифровывание открытого текста.
     * @param [in] open_text Открытый текст. Регистр нормализуется, посторонние символы удаляются.
     * @return Зашифрованная строка.
     * @throw cipher_error Если после обработки в тексте не осталось русских букв.
     */
    std::wstring encrypt(const std::wstring& open_text);
    /** @brief Расшифровывание шифртекста.
     * @param [in] cipher_text Непустой текст из прописных русских букв.
     * @return Расшифрованный нормализованный текст.
     * @throw cipher_error Если шифртекст пуст или содержит недопустимые символы.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
