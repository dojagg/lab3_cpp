#pragma once
#include "Watch.h"
#include "SmartWatch.h"
#define MAX_SIZE 20

void fillCatalog(Watch* catalog[], int& size, int mode);                // заполнить каталог
void showCatalog(Watch* catalog[], int size, int filterType);           // вывести каталог
void editWatchPrice(Watch* catalog[], int size);                        // изменить цену
void addWatch(Watch* catalog[], int& size, int menuChoice);             // добавление часов в массив





bool fillSmartWatches(SmartWatch* arr[], int& amount);                   // заполнение массива смарт-часов
void showSmartWatches(SmartWatch* arr[], int amount, const char* title); // вывод каталога на экран
void editSmartWatch(SmartWatch* arr[], int amount);                      // демонстрация геттеров и сеттеров
void clearSmartWatches(SmartWatch* arr[], int amount);                   // освобождение памяти