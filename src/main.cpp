#include "../include/stego.h"

#include <iostream>
#include <string>
#include <clocale>

#define STB_IMAGE_IMPLEMENTATION
#include "../path/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../path/stb_image_write.h"

int main(){
    
    std::setlocale(LC_ALL, ".UTF-8");

    int width, height, channels, metod, k;
    std::string image = "";
    unsigned char* img;

    while(true){
        
        std::cout << "\n МЕНЮ: \n 1)LSB \n 2)PM1 \n 3)QIM \n 4)PVD \n 5)выход \n Выбор : ";
        std::cin >> metod;
        std::cin.ignore();
        
        if (metod < 1 || metod > 5){ 
            std::cout <<"\n Ввели не правильный метод, введите заново \n";
            continue;
        }
        else if(metod == 5) return 0;

        std::cout << "\n Введите имя фотографии: ";
        std::getline(std::cin, image);

        img = stbi_load(image.c_str(), &width, &height, &channels, 0);
        
        if(img == nullptr){
            std::cout << "\n ERROR! не удалось найти файл \n";
            continue;
        }

        int sum_pic = width * height * channels;

        std::cout << "\n 1)Скрыть \n 2)Вскрыть \n Выбор : ";
        std::cin >> k;
        std::cin.ignore();

        if(k != 1 && k != 2){
            std::cout<< "\n ERROR!: неверный выбор \n";
            stbi_image_free(img);
            continue;
        }

        if(metod == 1) 
            lsb(img, k, sum_pic, "");
        
        else if(metod == 2) 
            pm1(img, k, sum_pic, "");

        else if(metod == 3){
            int key;
            std::cout << "\n ВВедите ключ : ";
            std::cin >> key;
            std::cin.ignore();
            
            if(key <= 0){
                std::cout << "Некорректный ключ\n";
                stbi_image_free(img);
                continue;
            }

            qim(img, k, sum_pic, key, "");
        } 

        else if(metod == 4) 
            pvd(img, k, sum_pic, "");
        
        if(k == 1){
            stbi_write_png("output.png", width, height, channels, img, width * channels);
            std::cout<< "\n Успешно сохранен в (output.png) \n";
        }
        //очистка памяти
        stbi_image_free(img);
    }

    return 0;
}
