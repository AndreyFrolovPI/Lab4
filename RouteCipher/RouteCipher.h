/** @file RouteCipher.h
 * @brief Объявление класса табличной маршрутной перестановки.
 * @author Фролов А. П., 25ПИ1
 * @version 4.0
 */
#pragma once
#include "cipher_error.h"
#include <vector>
/** @brief Шифратор методом табличной маршрутной перестановки.
 * @details Текст записывается по строкам слева направо, сверху вниз.
 * Считывание производится по столбцам справа налево, сверху вниз.
 * Пустые ячейки последней строки пропускаются. Символы сохраняются без изменений.
 * @warning Учебный шифр не предназначен для защиты реальных данных.
 */
class RouteCipher {
private:
    int cols; ///< Количество столбцов таблицы (ключ).
public:
    /** @brief Создание шифратора с заданным числом столбцов.
     * @param [in] key Положительное число столбцов.
     * @throw cipher_error Если ключ меньше единицы.
     */
    explicit RouteCipher(int key);
    /** @brief Зашифровывание методом маршрутной перестановки.
     * @param [in] text Непустой открытый текст.
     * @return Шифртекст той же длины.
     * @throw cipher_error Если открытый текст пуст.
     */
    std::wstring encrypt(const std::wstring& text);
    /** @brief Восстановление исходного порядка символов.
     * @param [in] cipher_text Непустой шифртекст.
     * @return Расшифрованная строка той же длины.
     * @throw cipher_error Если шифртекст пуст.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
