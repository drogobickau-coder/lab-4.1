#pragma once
#include <iostream>

// Абстрактний базовий клас — список
class List
{
protected:
    // Інкапсульований вузол однозв'язного списку
    struct Node
    {
    private:
        int data;   // Значення елемента
        Node* next; // Вказівник на наступний вузол

    public:
        // Конструктор ініціалізує поля через сетери
        Node(int value = 0, Node* nextNode = nullptr)
        {
            setData(value);
            setNext(nextNode);
        }

        int getData() const { return data; }
        void setData(int value) { data = value; }

        Node* getNext() const { return next; }
        void setNext(Node* nextNode) { next = nextNode; }
    };

private:
    Node* head; // Вказівник на перший елемент списку
    Node* tail; // Вказівник на останній елемент списку
    int size;   // Кількість елементів у списку

protected:
    // Методи доступу до спільних полів для нащадків
    Node* getHead() const;
    void setHead(Node* node);

    Node* getTail() const;
    void setTail(Node* node);

    void setSize(int value);

public:
    List();
    List(Node* headNode, Node* tailNode, int listSize);
    virtual ~List(); // Віртуальний деструктор для поліморфних об'єктів

    int getSize() const;
    bool isEmpty() const;
    bool isCircularLink() const; // Перевірка кільцевого замикання tail->next == head

    // Поліморфний метод: заповнює список масивом через віртуальний insert()
    void insertMany(const int* values, int count);

    // Чисті віртуальні (абстрактні) методи
    virtual void insert(int value) = 0;                       // Включення елемента
    virtual bool remove(int value) = 0;                       // Виключення елемента
    virtual void clear() = 0;                                 // Очищення списку
    virtual std::istream& read(std::istream& in) = 0;         // Введення списку
    virtual std::ostream& print(std::ostream& out) const = 0; // Виведення списку

    // Віртуалізація зовнішніх функцій введення та виведення
    friend std::istream& operator>>(std::istream& in, List& list);
    friend std::ostream& operator<<(std::ostream& out, const List& list);
};