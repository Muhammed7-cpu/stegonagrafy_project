#pragma once

#include <string>

/**
 * @brief Получает секретное сообщение от пользователя.
 *
 * Запрашивает ввод строки через консоль и проверяет,
 * помещается ли сообщение в изображение.
 *
 * @param sum_pic Количество доступных байтов изображения.
 * @return Строка с секретным сообщением.
 */


std::string GetSecret(int sum_pic);

/**
 * @brief Алгоритм LSB (Least Significant Bit).
 *
 * Позволяет скрывать или извлекать текстовое сообщение,
 * используя младшие биты пикселей изображения.
 *
 * @param img Указатель на массив пикселей изображения.
 * @param choice Режим работы:
 *               - 1 — скрытие сообщения
 *               - 2 — извлечение сообщения
 * @param sum_pic Размер массива изображения в байтах.
 * @param secret_for_test Сообщение для внедрения (используется в тестах).
 */

void lsb(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");

/**
 * @brief Алгоритм PM1 (Plus Minus One).
 *
 * Внедряет информацию путём изменения значения пикселя
 * на +1 или -1.
 *
 * @param img Указатель на массив пикселей изображения.
 * @param choice Режим работы:
 *               - 1 — скрытие сообщения
 *               - 2 — извлечение сообщения
 * @param sum_pic Размер массива изображения.
 * @param secret_for_test Сообщение для внедрения.
 */

void pm1(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");

/**
 * @brief Алгоритм QIM (Quantization Index Modulation).
 *
 * Использует квантование значений пикселей для
 * кодирования битов сообщения.
 *
 * @param img Указатель на массив пикселей.
 * @param choice Режим работы:
 *               - 1 — скрытие сообщения
 *               - 2 — извлечение сообщения
 * @param sum_pic Размер массива изображения.
 * @param key Ключ квантования.
 * @param secret_for_test Сообщение для внедрения.
 */

void qim(unsigned char* img, int choice, int sum_pic, int key, std::string secret_for_test = "");

/**
 * @brief Алгоритм PVD (Pixel Value Differencing).
 *
 * Скрывает данные, используя разницу между соседними
 * пикселями изображения.
 *
 * @param img Указатель на массив пикселей.
 * @param choice Режим работы:
 *               - 1 — скрытие сообщения
 *               - 2 — извлечение сообщения
 * @param sum_pic Размер массива изображения.
 * @param secret_for_test Сообщение для внедрения.
 */

void pvd(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");