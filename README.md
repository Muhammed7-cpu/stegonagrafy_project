# Steganography Project

Проект на C++, реализующий методы скрытия информации в изображениях.

## Реализованные алгоритмы

* LSB (Least Significant Bit)
* PM1
* QIM
* PVD

## Сборка

```bash
mkdir build
cd build

cmake ..
cmake --build .
```

## Сборка документации

```bash
cd build

cmake ..
cmake --build . --target docs
```

## Запуск программы

```bash
./stego
```

## Запуск тестов

```bash
ctest
```

или

```bash
./stego_tests
```

## Технологии

* C++17
* CMake
* Doctest
* stb_image
* stb_image_write
