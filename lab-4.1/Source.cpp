#pragma execution_character_set("utf-8")
#include <iostream>
#include <typeinfo>
#include <windows.h>
#include "LinearList.h"
#include "CircularList.h"

using namespace std;

// Демонстрація поліморфного об'єкта — параметра-посилання, виведення та RTTI
void showPolymorphicInfo(const List& list)
{
    cout << "Справжній тип об'єкта (RTTI): " << typeid(list).name() << endl;
    cout << "Замкнений у кільце: " << (list.isCircularLink() ? "так" : "ні") << endl;
    cout << list << endl;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Масив вказівників на абстрактний базовий клас List
    const int COUNT = 2;
    List* lists[COUNT];

    // Присвоєння адрес об'єктів різних похідних класів
    lists[0] = new LinearList();
    lists[1] = new CircularList();

    for (int i = 0; i < COUNT; ++i)
    {
        cout << "========================================" << endl;
        cout << "Елемент масиву lists[" << i << "]" << endl;
        cout << "Тип вказівника:       " << typeid(lists[i]).name() << endl;
        cout << "Справжній тип (*ptr): " << typeid(*lists[i]).name() << endl << endl;

        // Поліморфне введення списку з клавіатури через operator>>
        cin >> *lists[i];

        cout << "\nВведений список:" << endl;
        showPolymorphicInfo(*lists[i]);

        // Перевірка віртуального включення елемента
        int valueToInsert = 0;
        cout << "\nВведіть значення для включення у список: ";
        cin >> valueToInsert;
        lists[i]->insert(valueToInsert);
        cout << "Після включення: " << *lists[i] << endl;

        // Перевірка віртуального виключення елемента
        int valueToRemove = 0;
        cout << "\nВведіть значення для виключення зі списку: ";
        cin >> valueToRemove;
        if (lists[i]->remove(valueToRemove))
            cout << "Елемент " << valueToRemove << " успішно виключено." << endl;
        else
            cout << "Елемент " << valueToRemove << " у списку не знайдено." << endl;

        cout << "Стан після виключення:" << endl;
        showPolymorphicInfo(*lists[i]);
    }

    // Коректне звільнення пам'яті завдяки віртуальному деструктору
    for (int i = 0; i < COUNT; ++i)
    {
        delete lists[i];
    }

    return 0;
}