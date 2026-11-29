#include "LinearList.h"
#pragma execution_character_set("utf-8")
LinearList::LinearList() : List() {}

// Конструктор ініціалізації одним елементом (ініціалізація через базові сетери та insert)
LinearList::LinearList(int value) : List()
{
    LinearList::insert(value);
}

// Конструктор ініціалізації масивом значень
LinearList::LinearList(const int* values, int count) : List()
{
    if (values != nullptr && count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            LinearList::insert(values[i]);
        }
    }
}

// Конструктор копіювання
LinearList::LinearList(const LinearList& other) : List()
{
    Node* current = other.getHead();
    while (current != nullptr)
    {
        LinearList::insert(current->getData());
        current = current->getNext();
    }
}

LinearList::~LinearList()
{
    LinearList::clear();
}

LinearList& LinearList::operator=(const LinearList& other)
{
    if (this != &other)
    {
        clear();
        Node* current = other.getHead();
        while (current != nullptr)
        {
            insert(current->getData());
            current = current->getNext();
        }
    }
    return *this;
}

// Включення елемента в кінець лінійного списку
void LinearList::insert(int value)
{
    Node* newNode = new Node(value, nullptr);

    if (isEmpty())
    {
        setHead(newNode);
        setTail(newNode);
    }
    else
    {
        getTail()->setNext(newNode);
        setTail(newNode);
    }

    setSize(getSize() + 1);
}

// Виключення першого знайденого елемента за значенням
bool LinearList::remove(int value)
{
    if (isEmpty())
        return false;

    Node* current = getHead();
    Node* prev = nullptr;

    while (current != nullptr)
    {
        if (current->getData() == value)
        {
            if (current == getHead())
            {
                Node* newHead = current->getNext();
                setHead(newHead);
                if (newHead == nullptr)
                    setTail(nullptr);
            }
            else if (current == getTail())
            {
                prev->setNext(nullptr);
                setTail(prev);
            }
            else
            {
                prev->setNext(current->getNext());
            }

            delete current;
            setSize(getSize() - 1);
            return true;
        }

        prev = current;
        current = current->getNext();
    }

    return false;
}

// Очищення списку з обнуленням полів через сетери
void LinearList::clear()
{
    Node* current = getHead();
    while (current != nullptr)
    {
        Node* nextNode = current->getNext();
        delete current;
        current = nextNode;
    }

    setHead(nullptr);
    setTail(nullptr);
    setSize(0);
}

// Введення елементів лінійного списку з потоку
std::istream& LinearList::read(std::istream& in)
{
    clear();

    int count = 0;
    if (&in == &std::cin)
        std::cout << "Введіть кількість елементів лінійного списку: ";
    in >> count;

    if (count < 0)
        count = 0;

    for (int i = 0; i < count; ++i)
    {
        int value = 0;
        if (&in == &std::cin)
            std::cout << "  Елемент [" << i + 1 << "]: ";
        in >> value;
        insert(value);
    }

    return in;
}

// Виведення елементів лінійного списку в потік
std::ostream& LinearList::print(std::ostream& out) const
{
    out << "Лінійний список (розмір = " << getSize() << "): ";
    if (isEmpty())
    {
        out << "[порожній]";
        return out;
    }

    Node* current = getHead();
    while (current != nullptr)
    {
        out << current->getData() << " -> ";
        current = current->getNext();
    }
    out << "NULL";
    return out;
}