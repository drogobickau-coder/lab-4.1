#include "CircularList.h"
#pragma execution_character_set("utf-8")
CircularList::CircularList() : List() {}

// Конструктор ініціалізації одним елементом
CircularList::CircularList(int value) : List()
{
    CircularList::insert(value);
}

// Конструктор ініціалізації масивом значень
CircularList::CircularList(const int* values, int count) : List()
{
    if (values != nullptr && count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            CircularList::insert(values[i]);
        }
    }
}

// Конструктор копіювання
CircularList::CircularList(const CircularList& other) : List()
{
    Node* current = other.getHead();
    int count = other.getSize();
    for (int i = 0; i < count; ++i)
    {
        CircularList::insert(current->getData());
        current = current->getNext();
    }
}

CircularList::~CircularList()
{
    CircularList::clear();
}

CircularList& CircularList::operator=(const CircularList& other)
{
    if (this != &other)
    {
        clear();
        Node* current = other.getHead();
        int count = other.getSize();
        for (int i = 0; i < count; ++i)
        {
            insert(current->getData());
            current = current->getNext();
        }
    }
    return *this;
}

// Включення елемента в кінець кільцевого списку із замиканням на голову
void CircularList::insert(int value)
{
    Node* newNode = new Node(value, nullptr);

    if (isEmpty())
    {
        setHead(newNode);
        setTail(newNode);
        newNode->setNext(newNode);
    }
    else
    {
        getTail()->setNext(newNode);
        setTail(newNode);
        getTail()->setNext(getHead());
    }

    setSize(getSize() + 1);
}

// Виключення першого знайденого елемента із збереженням кільцевого зв'язку
bool CircularList::remove(int value)
{
    if (isEmpty())
        return false;

    Node* current = getHead();
    Node* prev = getTail();
    int count = getSize();

    for (int i = 0; i < count; ++i)
    {
        if (current->getData() == value)
        {
            if (getSize() == 1)
            {
                setHead(nullptr);
                setTail(nullptr);
            }
            else if (current == getHead())
            {
                Node* newHead = current->getNext();
                setHead(newHead);
                getTail()->setNext(newHead);
            }
            else if (current == getTail())
            {
                prev->setNext(getHead());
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

// Повне очищення кільцевого списку з обнуленням полів через сетери
void CircularList::clear()
{
    if (isEmpty())
        return;

    Node* current = getHead();
    getTail()->setNext(nullptr); // Розриваємо кільце перед видаленням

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

// Введення елементів кільцевого списку з потоку
std::istream& CircularList::read(std::istream& in)
{
    clear();

    int count = 0;
    if (&in == &std::cin)
        std::cout << "Введіть кількість елементів кільцевого списку: ";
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

// Виведення елементів кільцевого списку в потік
std::ostream& CircularList::print(std::ostream& out) const
{
    out << "Кільцевий список (розмір = " << getSize() << "): ";
    if (isEmpty())
    {
        out << "[порожній]";
        return out;
    }

    Node* current = getHead();
    int count = getSize();
    for (int i = 0; i < count; ++i)
    {
        out << current->getData() << " -> ";
        current = current->getNext();
    }
    out << "(початок: " << getHead()->getData() << ")";
    return out;
}