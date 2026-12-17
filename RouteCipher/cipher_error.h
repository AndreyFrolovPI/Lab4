/** @file cipher_error.h
 * @brief Исключение для ошибок шифрования.
 * @author Фролов А. П., 25ПИ1
 */
#pragma once
#include <stdexcept>
#include <string>
/** @brief Ошибка входных данных шифратора.
 * @details Наследует конструкторы std::invalid_argument для передачи
 * диагностического сообщения, доступного через what().
 */
class cipher_error : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument; ///< Наследуемые конструкторы исключения.
};
