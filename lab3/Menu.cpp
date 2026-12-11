#include "Menu.h"
#include "WristWatch.h"
#include "DeskWatch.h"
#include "SmartWatch.h"
#include <iostream>
#include <iomanip>

void showCatalog(Watch* catalog[], int size, int filtermenuChoice)
{
	std::cout << "\nТЕКУЩИЙ КАТАЛОГ:\n" << std::endl;
	if (size == 0)
	{
		std::cout << "Нет элементов!!!";
		return;
	}

	bool printHeader = true;
	for (int i = 0; i < size; i++)
	{
		WristWatch* ww = dynamic_cast<WristWatch*>(catalog[i]);
		DeskWatch* dw = dynamic_cast<DeskWatch*>(catalog[i]);
		SmartWatch* sw = dynamic_cast<SmartWatch*>(catalog[i]);
		
		if ((filtermenuChoice == 1 && ww) || (filtermenuChoice == 2 && dw) || (filtermenuChoice == 3 && sw))
		{
			if (printHeader)
			{

				catalog[i]->printHeader();
				std::cout << std::endl;
				printHeader = false;
			}

			std::cout << std::setw(7) << i;

			if (ww)                       // Только наручные
				std::cout << *ww;
			else if (dw)                  // Только настольные
				std::cout << *dw;
			else if (sw)                  // Только умные
				std::cout << *sw;

			std::cout << std::endl;
		}
	}
	std::cout << std::endl;
}

void fillCatalog(Watch* catalog[], int& size, int mode)
{
	if (mode == 1)
	{
		std::cout << "Введите кол-во часов -  ";
		std::cin >> size;

		for (int i = 0; i < size; i++)
		{
			int menuChoice;
			std::cout << "\nВыберите тип для часов #" << i + 1 << ":" << std::endl;
			std::cout << "1. Наручные" << std::endl;
			std::cout << "2. Настольные" << std::endl;
			std::cout << "3. Умные" << std::endl;
			std::cout << "Ваш выбор : ";
			std::cin >> menuChoice;
			std::cin.ignore();

			if (menuChoice == 1)
			{
				std::cout << "Введите через пробел: Бренд Цену Точность(сек/д) Влагозащиту(1/0): ";
				catalog[i] = new WristWatch();
				std::cin >> *catalog[i];
			}
			else if (menuChoice == 2)
			{
				std::cout << "Введите через пробел: Бренд Цену Точность(сек/д) Будильник(1/0): ";
				catalog[i] = new DeskWatch();
				std::cin >> *catalog[i];
			}
			else
			{
				std::cout << "Введите через пробел: Бренд Цену Заряд(мес) Пульсометр(1/0): ";
				catalog[i] = new SmartWatch();
				std::cin >> *catalog[i];
			}
		}
	}
	else
	{
		size = 5;                                                       // подготовленный вариант каталога из 5 штук
		catalog[0] = new WristWatch("Rolex", 8500.0f, 2, true);
		catalog[1] = new WristWatch("Casio", 120.0f, 15, true);
		catalog[2] = new DeskWatch("Hermle", 1450.0f, 5, true);
		catalog[3] = new SmartWatch("Apple", 499.0f, 1, true);
		catalog[4] = new SmartWatch("Xiaomi", 150.0f, 14, false);
	}
}

void editWatchPrice(Watch* catalog[], int size)
{
	//showCatalog(catalog, size, 1);                                      

	int id;
	float newPrice;
	std::cout << "Введите номер часов по порядку: ";
	std::cin >> id;

	if (id >= 0 && id < size)
	{
		std::cout << "Введите новую цену для " << catalog[id]->getBrand() << " (руб.): ";
		std::cin >> newPrice;

		catalog[id]->setPrice(newPrice);
		std::cout << "Цена успешно обновлена! Новая цена: " << catalog[id]->getPrice() << " руб." << std::endl;
	}
	else
	{
		std::cout << "Ошибка: неверный номер часов!" << std::endl;
	}
}

void addWatch(Watch* catalog[], int& size, int menuChoice)
{
	std::cout << "\n ДОБАВЛЕНИЕ НОВЫХ ЧАСОВ" << std::endl;

	if (menuChoice == 1)
	{
		catalog[size] = new WristWatch();
		std::cout << "Введите через пробел: Бренд Цену Точность(сек/д) Влагозащиту(1/0): ";
		std::cin >> *(dynamic_cast<WristWatch*>(catalog[size]));
	}
	else if (menuChoice == 2)
	{
		catalog[size] = new DeskWatch();
		std::cout << "Введите через пробел: Бренд Цену Точность(сек/д) Будильник(1/0): ";
		std::cin >> *(dynamic_cast<DeskWatch*>(catalog[size]));
	}
	else
	{
		catalog[size] = new SmartWatch();
		std::cout << "Введите через пробел: Бренд Цену Заряд(мес) Пульсометр(1/0): ";
		std::cin >> *(dynamic_cast<SmartWatch*>(catalog[size]));
	}

	size++;
	std::cout << "Часы успешно добавлены!" << std::endl;
}


bool fillSmartWatches(SmartWatch* arr[], int& amount)                   // заполнение массива смарт-часов
{
	int choice = 0;
	std::cout << "Выберите вариант ввода (с клавиатуры - 1, подготовленный - 2): ";
	std::cin >> choice;

	if (choice == 1)
	{
		std::cout << "Введите кол-во смарт-часов - ";
		std::cin >> amount;

		if (amount <= 0 || amount > MAX_SIZE)
		{
			std::cout << "Некорректное количество!" << std::endl;
			return false;
		}

		for (int i = 0; i < amount; i++)
		{
			arr[i] = new SmartWatch();
			std::cout << "Введите через пробел: Бренд Цену Заряд(мес) Пульсометр(1/0): ";
			std::cin >> *arr[i];
		}
		return true;
	}
	else if (choice == 2)
	{
		amount = 3;                                                     // подготовленный вариант каталога из 3 штук
		arr[0] = new SmartWatch("Apple", 850.0f, 2, true);
		arr[1] = new SmartWatch("Samsung", 950.0f, 3, true);
		arr[2] = new SmartWatch("Huawei", 900.0f, 2, true);
		return true;
	}
	else
	{
		std::cout << "Неверный выбор!" << std::endl;
		return false;
	}
}

void showSmartWatches(SmartWatch* arr[], int amount, const char* title) // вывод каталога на экран
{
	if (amount <= 0 || arr[0] == nullptr)
		return;

	std::cout << std::endl << title << std::endl;
	arr[0]->printHeader();

	for (int i = 0; i < amount; i++)
	{
		if (arr[i] != nullptr)
		{
			std::cout << std::setw(7) << i;
			std::cout << *arr[i] << std::endl;
		}
	}
}

void editSmartWatch(SmartWatch* arr[], int amount)                      // демонстрация геттеров и сеттеров
{
	int id = 0;
	std::cout << std::endl << "Введите номер часов, которые хотите изменить - ";
	std::cin >> id;

	if (id >= 0 && id < amount && arr[id] != nullptr)
	{
		std::cout << "\nВыбраны часы:\n Бренд: " << arr[id]->getBrand()
			<< ", Цена: " << arr[id]->getPrice()
			<< ", Заряд: " << arr[id]->getBatteryLife()
			<< ", Пульсометр: " << (arr[id]->getHeartRate() ? "Да" : "Нет") << std::endl;

		char newBrand[100];
		float newPrice;
		int newBatt, newHeart;

		std::cout << "\nВведите новые (Бренд Цена Заряд Пульсометр(1 - да, 0 - нет)): ";
		std::cin >> newBrand >> newPrice >> newBatt >> newHeart;

	
		arr[id]->setBrand(newBrand);
		arr[id]->setPrice(newPrice);
		arr[id]->setBatteryLife(newBatt);
		arr[id]->setHeartRate(newHeart == 1);
	}
	else
	{
		std::cout << "Ошибка: неверный номер часов!" << std::endl;
	}
}

void clearSmartWatches(SmartWatch* arr[], int amount)                   // очистка памяти
{
	std::cout << std::endl;
	for (int i = 0; i < amount; i++)
	{
		delete arr[i];
		arr[i] = nullptr;
	}
}