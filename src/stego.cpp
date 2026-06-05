#include "../include/stego.h"

#include <iostream>
#include <random>
#include <cmath>
#include <algorithm>

std::string GetSecret(int sum_pic){

    std::string secret;
    std::cout <<"\n Введите текст : ";
    std::getline(std::cin, secret);
    
    secret += '\0';

    if(secret.length() * 8 > sum_pic){
        std::cout << "\n ERROR: текст большой для этой картинки! \n";
        return "";
    }

    return secret;
}

void lsb(unsigned char* img, int choice, int sum_pic, std::string secret_for_test){

    if(choice == 1){
        int k = 0;

        std::string secret = (!secret_for_test.empty()) ? secret_for_test + '\0' : GetSecret(sum_pic);
        if(secret.empty() || secret == "\0") return;

        for (int i = 0; i < secret.length(); i++){
            for (int j = 0; j < 8; j++){
                if (k >= sum_pic) return;
                uint8_t bit = (secret[i] >> j) & 1;
                img[k] = (img[k] & 0xFE) | bit;   
                k++;
            }
        }

    }
    else {
        int k = 0;
        while(k + 8 <= sum_pic){
            uint8_t sum = 0;
            for(int i = 0; i < 8; i++){
                uint8_t bit = img[k] & 1;
                sum |= (bit << i);
                k++;
            }
            if(sum == '\0')break;
            std::cout << sum;
        }
    }
}

void pm1(unsigned char* img, int choice, int sum_pic, std::string secret_for_test){
    
    if(choice == 1){
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0,1);

        std::string secret = (!secret_for_test.empty()) ? secret_for_test + '\0' : GetSecret(sum_pic);
        if(secret.empty() || secret == "\0")  return;

        int k = 0;

        for (int i = 0; i < secret.length(); i++){
            for(int j = 0; j < 8; j++){

                if (k >= sum_pic) return;

                uint8_t bit_sec = (secret[i] >> j) & 1;
                uint8_t bit_img = img[k] & 1;

                if(bit_img != bit_sec){

                    if(img[k] == 255)img[k]--;

                    else if(img[k] == 0)img[k]++;

                    else {
                        if(dis(gen) == 1)img[k]++;
                        else img[k]--;
                    }
                }
                k++;
            }
        }
    }

    else {
        int k = 0;
        while(k + 8 <= sum_pic){
            uint8_t sum = 0;
            for(int i = 0; i < 8; i++){
                uint8_t bit = img[k] & 1;
                sum |= bit << i;
                k++;
            }
        if(sum == '\0')break;
        std::cout << sum;
        }
    }
}

void qim(unsigned char* img, int choice, int sum_pic, int key, std::string secret_for_test){/* */
    
    if(choice == 1){
        
        int k = 0;
        
        std::string secret = (!secret_for_test.empty()) ? secret_for_test + '\0' : GetSecret(sum_pic);
        if(secret.empty() || secret == "\0") return;

        for (int i = 0; i < secret.length(); i++){
            for(int j = 0; j < 8; j++){

                if (k >= sum_pic) return;

                uint8_t bit = (secret[i] >> j) & 1;
                double shifr = (bit == 1 ) ? (key / 2.0) : 0.0;

                double new_key = std::round((img[k] - shifr) / key) * key + shifr;

                if(new_key > 255)new_key -= key;
                else if(new_key < 0)new_key += key;

                img[k] = (unsigned char) new_key;

                k++;
            }
        }
    }
    
    else {
        int k = 0;
        while (k + 8 <= sum_pic){
            uint8_t sum = 0;
            for(int i = 0; i < 8; i++){
                double remaider = std::fmod ((double) img[k], (double) key);

                uint8_t bit = (abs(remaider - (key / 2.0)) < (key / 4.0)) ? 1 : 0;

                sum |= (bit << i);
                k++;
            }
            if(sum == '\0')break;
            std::cout << sum;
        }
        
    }
}

void pvd(unsigned char* img, int choice, int sum_pic, std::string secret_for_test){/* */
    
    if(choice == 1){
        
        std::string secret = (!secret_for_test.empty()) ? secret_for_test + '\0' : GetSecret(sum_pic);
        if(secret.empty() || secret == "\0") return;

        int k = 0 , s_bit_len = 0;

        while(k + 1 < sum_pic -1 && s_bit_len < secret.length() * 8){
            
            int d = abs(img[k] - img[k + 1]);
            
            int low, bits;
            if(d <= 7)          {low = 0; bits = 3;}
            else if(d <= 15)    {low = 8; bits = 3;}
            else if(d <= 31)    {low = 16; bits = 4;}
            else if(d <= 63)    {low = 32; bits = 5;}
            else if(d <= 127)   {low = 64; bits = 6;}
            else                {low = 128; bits = 7;}
            
            int b = 0;
            
            for(int i = 0; i < bits; i++){
                int idx = s_bit_len + i;
                if (idx >= (int)secret.length() * 8) break;
                if ((secret[idx / 8] >> (idx % 8)) & 1) b |= (1 << i);  
            }
            
            
            int diff = (low + b) - d;
            int p1 = std::ceil(diff / 2.0), p2 = std::floor(diff / 2.0), new_p1, new_p2;
            
            if(img[k] >= img[k + 1]){
                new_p1 = img[k] - p1;
                new_p2 = img[k + 1] + p2;
            }
            else {
                new_p1 = img[k] + p1;
                new_p2 = img[k + 1] - p2;
            }
            
            if(new_p1 > 255 || new_p2 > 255){ 
                int max_p_max = std::max(new_p1 - 255, new_p2 - 255);
                new_p1 -= max_p_max;
                new_p2 -= max_p_max;
            }
            if(new_p1 < 0 || new_p2 < 0){ 
                int max_p_min = std::max(0 - new_p1, 0 - new_p2);
                new_p1 -= max_p_min;
                new_p2 -= max_p_min;
            }

            img[k] = (unsigned char) std::clamp(new_p1, 0 ,255);
            img[k + 1] = (unsigned char) std::clamp(new_p2, 0 ,255);
            
            s_bit_len += bits;
            k += 2;
        } 
    }

    else {
    int k = 0, bit = 0;
    unsigned char current = 0;

    while(k + 1 < sum_pic - 1){
        int d = abs(img[k] - img[k + 1]);
        int low, bits;

        if (d <= 7)        {low = 0;   bits = 3;}
        else if (d <= 15)  {low = 8;   bits = 3;}
        else if (d <= 31)  {low = 16;  bits = 4;}
        else if (d <= 63)  {low = 32;  bits = 5;}
        else if (d <= 127) {low = 64;  bits = 6;}
        else               {low = 128; bits = 7;}

        int b = d - low;

        for(int i = 0; i < bits; i++){
            if((b >> i) & 1) current |= (1 << (bit % 8));
            
            bit++;

            if(bit % 8 == 0){
                if(current == '\0') return;
                std::cout << current;
                current = 0;
            }
        }
        k += 2;
    }
    }
}
