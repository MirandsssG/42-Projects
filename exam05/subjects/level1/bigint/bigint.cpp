#include "bigint.hpp"
#include <algorithm>
#include <sstream>

// 1. CONSTRUCTORS

bigint::bigint()
{
    value = "0";
}

bigint::bigint(unsigned int n)
{
    std::ostringstream out;
    out << n;
    value = out.str();
}

bigint::bigint(const bigint &other)
{
    value = other.value;
}

bigint::~bigint()
{
}

bigint &bigint::operator=(const bigint &other)
{
    if (this != &other)
        value = other.value;
    return *this;
}


// 2. ADDITION

bigint bigint::operator+(const bigint &other) const
{
    std::string result = "";
    int carry = 0;

    int i = value.size() - 1;
    int j = other.value.size() - 1;

    while (i >= 0 || j >= 0 || carry)
    {
        int sum = carry;

        if (i >= 0)
            sum += value[i--] - '0';

        if (j >= 0)
            sum += other.value[j--] - '0';

        result += (sum % 10) + '0';
        carry = sum / 10;
    }

    std::reverse(result.begin(), result.end());

    bigint temp;
    temp.value = result;
    return temp;
}

bigint &bigint::operator+=(const bigint &other)
{
    *this = *this + other;
    return *this;
}


// 3. INCREMENT

bigint &bigint::operator++()
{
    *this += bigint(1);
    return *this;
}

bigint bigint::operator++(int)
{
    bigint temp(*this);
    ++(*this);
    return temp;
}


// 4. DIGIT SHIFTING

size_t bigint::getShiftAmount(const bigint &shift, size_t limit) const
{
    size_t result = 0;

    for (size_t i = 0; i < shift.value.size(); i++)
    {
        size_t digit = shift.value[i] - '0';

        if (digit > limit || result > (limit - digit) / 10)
            return limit;

        result = result * 10 + digit;

        if (result >= limit)
            return limit;
    }

    return result;
}

// Left shift: 42 << 3 = 42000

bigint bigint::operator<<(const bigint &shift) const
{
    bigint temp(*this);

    if (temp.value != "0")
    {
        size_t amount = getShiftAmount(
            shift, temp.value.max_size() - temp.value.size());

        temp.value.append(amount, '0');
    }

    return temp;
}

// Right shift: 1337 >> 2 = 13

bigint bigint::operator>>(const bigint &shift) const
{
    bigint temp(*this);

    size_t amount = getShiftAmount(shift, temp.value.size());

    if (amount >= temp.value.size())
        temp.value = "0";
    else if (amount > 0)
        temp.value.erase(temp.value.size() - amount);

    return temp;
}

// Compound shifts

bigint &bigint::operator<<=(const bigint &shift)
{
    *this = *this << shift;
    return *this;
}

bigint &bigint::operator>>=(const bigint &shift)
{
    *this = *this >> shift;
    return *this;
}


// 5. COMPARISONS

bool bigint::operator==(const bigint &other) const
{
    return value == other.value;
}

bool bigint::operator!=(const bigint &other) const
{
    return !(*this == other);
}

bool bigint::operator<(const bigint &other) const
{
    if (value.size() != other.value.size())
        return value.size() < other.value.size();

    return value < other.value;
}

bool bigint::operator>(const bigint &other) const
{
    return other < *this;
}

bool bigint::operator<=(const bigint &other) const
{
    return !(*this > other);
}

bool bigint::operator>=(const bigint &other) const
{
    return !(*this < other);
}


// 6. PRINTING

std::ostream &operator<<(std::ostream &out, const bigint &n)
{
    out << n.value;
    return out;
}
