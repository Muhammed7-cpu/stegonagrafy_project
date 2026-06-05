#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "../path/doctest.h"
#include "../include/stego.h"

#include <sstream>
#include <vector>
#include <string>

/* ===================== HELPERS ===================== */

std::string capture_output_lsb(unsigned char* img, int size)
{
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());

    lsb(img, 2, size);

    std::cout.rdbuf(old);

    return buffer.str();
}

std::string capture_output_pm1(unsigned char* img, int size)
{
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());

    pm1(img, 2, size);

    std::cout.rdbuf(old);

    return buffer.str();
}

std::string capture_output_qim(unsigned char* img, int size, int key)
{
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());

    qim(img, 2, size, key);

    std::cout.rdbuf(old);

    return buffer.str();
}

/* ===================== LSB ===================== */

TEST_CASE("LSB encode/decode Hello")
{
    std::vector<unsigned char> img(1000, 100);

    lsb(img.data(), 1, img.size(), "Hello");

    CHECK(capture_output_lsb(img.data(), img.size()) == "Hello");
}

TEST_CASE("LSB encode/decode one char")
{
    std::vector<unsigned char> img(100, 100);

    lsb(img.data(), 1, img.size(), "A");

    CHECK(capture_output_lsb(img.data(), img.size()) == "A" );
}

/* ===================== PM1 ===================== */

TEST_CASE("PM1 encode/decode")
{
    std::vector<unsigned char> img(1000, 120);

    pm1(img.data(), 1, img.size(), "Test");

    CHECK(capture_output_pm1(img.data(), img.size()) == "Test");
}

TEST_CASE("PM1 pixel bounds")
{
    std::vector<unsigned char> img(64);

    for(int i = 0; i < 32; i++)
        img[i] = 0;

    for(int i = 32; i < 64; i++)
        img[i] = 255;

    pm1(img.data(), 1, img.size(), "A");

    for(auto p : img){
        CHECK(p <= 255);
    }
}

/* ===================== QIM ===================== */

TEST_CASE("QIM key 16")
{
    std::vector<unsigned char> img(2000, 128);

    qim(img.data(), 1, img.size(), 16, "QIM");

    CHECK(capture_output_qim(img.data(), img.size(), 16) == "QIM");
}

TEST_CASE("QIM key 8")
{
    std::vector<unsigned char> img(2000, 128);

    qim(img.data(), 1, img.size(), 8, "ABC");

    CHECK(capture_output_qim(img.data(), img.size(), 8) == "ABC");
}

/* ===================== PVD ===================== */

TEST_CASE("PVD encode")
{
    std::vector<unsigned char> img(5000, 120);

    pvd(img.data(), 1, img.size(), "ABC");

    bool changed = false;

    for(auto pixel : img)
    {
        if(pixel != 120)
        {
            changed = true;
            break;
        }
    }

    CHECK(changed);
}

TEST_CASE("PVD one character")
{
    std::vector<unsigned char> img(5000, 120);

    pvd(img.data(), 1, img.size(), "A");

    bool changed = false;

    for(auto pixel : img)
    {
        if(pixel != 120)
        {
            changed = true;
            break;
        }
    }

    CHECK(changed);
}
