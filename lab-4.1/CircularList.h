#pragma once
#include "List.h"

// Похідний клас — кільцевий однозв'язний список (tail->next == head)
class CircularList : public List
{
public:
    CircularList();
    explicit CircularList(int value);
    CircularList(const int* values, int count);
    CircularList(const CircularList& other);
    ~CircularList() override;

    CircularList& operator=(const CircularList& other);

    void insert(int value) override;
    bool remove(int value) override;
    void clear() override;
    std::istream& read(std::istream& in) override;
    std::ostream& print(std::ostream& out) const override;
};