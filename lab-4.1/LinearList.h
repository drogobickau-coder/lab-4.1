#pragma once
#include "List.h"

// Похідний клас — лінійний однозв'язний список (tail->next == nullptr)
class LinearList : public List
{
public:
    LinearList();
    explicit LinearList(int value);
    LinearList(const int* values, int count);
    LinearList(const LinearList& other);
    ~LinearList() override;

    LinearList& operator=(const LinearList& other);

    void insert(int value) override;
    bool remove(int value) override;
    void clear() override;
    std::istream& read(std::istream& in) override;
    std::ostream& print(std::ostream& out) const override;
};