#include "List.h"
#pragma execution_character_set("utf-8")
// Конструктор за умовчанням звертається до сетерів
List::List()
{
    setHead(nullptr);
    setTail(nullptr);
    setSize(0);
}

// Конструктор ініціалізації звертається до сетерів
List::List(Node* headNode, Node* tailNode, int listSize)
{
    setHead(headNode);
    setTail(tailNode);
    setSize(listSize);
}

List::~List() {}

List::Node* List::getHead() const
{
    return head;
}

void List::setHead(Node* node)
{
    head = node;
}

List::Node* List::getTail() const
{
    return tail;
}

void List::setTail(Node* node)
{
    tail = node;
}

int List::getSize() const
{
    return size;
}

void List::setSize(int value)
{
    size = (value >= 0) ? value : 0;
}

bool List::isEmpty() const
{
    return getSize() == 0;
}

bool List::isCircularLink() const
{
    return !isEmpty() && getTail() != nullptr && getTail()->getNext() == getHead();
}

void List::insertMany(const int* values, int count)
{
    if (values == nullptr || count <= 0)
        return;

    for (int i = 0; i < count; ++i)
    {
        insert(values[i]);
    }
}

std::istream& operator>>(std::istream& in, List& list)
{
    return list.read(in);
}

std::ostream& operator<<(std::ostream& out, const List& list)
{
    return list.print(out);
}