#pragma once

#include <string>

std::string GetSecret(int sum_pic);

void lsb(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");

void pm1(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");

void qim(unsigned char* img, int choice, int sum_pic, int key, std::string secret_for_test = "");

void pvd(unsigned char* img, int choice, int sum_pic, std::string secret_for_test = "");