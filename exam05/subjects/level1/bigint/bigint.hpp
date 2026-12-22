#ifndef BIGINT_HPP
# define BIGINT_HPP

#include <iostream>
#include <string>
#include <cstddef>

class bigint
{
    private:
        std::string value;

        size_t getShiftAmount(const bigint &shift, size_t limit) const;

    public:
        // 1. Constructors
        bigint();
        bigint(unsigned int n);
        bigint(const bigint &other);
        ~bigint();

        bigint &operator=(const bigint &other);

        // 2. Addition
        bigint operator+(const bigint &other) const;
        bigint &operator+=(const bigint &other);

        // 3. Increment
        bigint &operator++();
        bigint operator++(int);

        // 4. Digit shifting
        bigint operator<<(const bigint &shift) const;
        bigint operator>>(const bigint &shift) const;

        bigint &operator<<=(const bigint &shift);
        bigint &operator>>=(const bigint &shift);

        // 5. Comparisons
        bool operator==(const bigint &other) const;
        bool operator!=(const bigint &other) const;
        bool operator<(const bigint &other) const;
        bool operator>(const bigint &other) const;
        bool operator<=(const bigint &other) const;
        bool operator>=(const bigint &other) const;

        // 6. Printing
        friend std::ostream &operator<<(std::ostream &out, const bigint &n);
};

#endif
