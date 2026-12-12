//
// Created by Dalia-Teodora Petrovici on 12/12/2026.
//

#ifndef OOP_HISTORY_H
#define OOP_HISTORY_H

#include <cstddef>
#include <deque>
#include <ostream>

template <typename T>
class History
{
private:
    std::deque<T> items;
    std::size_t maxSize;

public:
    explicit History(std::size_t newMaxSize) : maxSize(newMaxSize) {}

    void push(const T& item)
    {
        items.push_back(item);
        if (items.size() > maxSize)
        {
            items.pop_front();
        }
    }

    T pop()
    {
        T last = items.back();
        items.pop_back();
        return last;
    }

    bool empty() const
    {
        return items.empty();
    }

    std::size_t size() const
    {
        return items.size();
    }

    void print(std::ostream& os) const
    {
        for (const T& item : items)
        {
            os << "  - " << item << '\n';
        }
    }
};

#endif //OOP_HISTORY_H