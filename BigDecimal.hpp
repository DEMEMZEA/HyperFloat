#ifndef BIGDECIMAL_HPP
#define BIGDECIMAL_HPP
#include <bits/stdc++.h>

class BigDecimal{
private:
long double mantissa;
long long int exponent;
constexpr static long double TEN{10};
constexpr static long double TWO{2};
constexpr static long double sqrt_10{3.1622776601683793319988935};
constexpr static long double cbrt_10{2.1544346900318837217592935};
constexpr static long double cbrt_10_squared{4.6415888336127788924100763};
//yes, 1/2, 1/3, and 2/3 are easier to let coded
constexpr static long double ln_10{2.3025850929940456840179914};
constexpr static long double l2_10{3.3219280948873623478703194};
constexpr static long double E{2.7182818284590452353602874},e{2.7182818284590452353602874};
constexpr static long double PI{3.1415926535897932384626433},pi{3.1415926535897932384626433},Pi{3.1415926535897932384626433}; // pI is not a valid way of writing this number
constexpr static long double nonnegative_powers_of_10[35]{1.0L, 10.0L, 100.0L, 1000.0L, 10000.0L, 100000.0L, 1000000.0L, 10000000.0L, 100000000.0L, 1000000000.0L, 10000000000.0L, 100000000000.0L, 1000000000000.0L, 10000000000000.0L, 100000000000000.0L, 1000000000000000.0L, 10000000000000000.0L, 100000000000000000.0L, 1000000000000000000.0L, 10000000000000000000.0L, 100000000000000000000.0L, 1000000000000000000000.0L, 10000000000000000000000.0L, 100000000000000000000000.0L, 1000000000000000000000000.0L, 10000000000000000000000000.0L, 100000000000000000000000000.0L, 1000000000000000000000000000.0L, 10000000000000000000000000000.0L, 100000000000000000000000000000.0L, 1000000000000000000000000000000.0L, 10000000000000000000000000000000.0L, 100000000000000000000000000000000.0L, 1000000000000000000000000000000000.0L, 10000000000000000000000000000000000.0L};
constexpr static long double nonpositive_powers_of_10[35]{1.0L, 0.1L, 0.01L, 0.001L, 0.0001L, 0.00001L, 0.000001L, 0.0000001L, 0.00000001L, 0.000000001L, 0.0000000001L, 0.00000000001L, 0.000000000001L, 0.0000000000001L, 0.00000000000001L, 0.000000000000001L, 0.0000000000000001L, 0.00000000000000001L, 0.000000000000000001L, 0.0000000000000000001L, 0.00000000000000000001L, 0.000000000000000000001L, 0.0000000000000000000001L, 0.00000000000000000000001L, 0.000000000000000000000001L, 0.0000000000000000000000001L, 0.00000000000000000000000001L, 0.000000000000000000000000001L, 0.0000000000000000000000000001L, 0.00000000000000000000000000001L, 0.000000000000000000000000000001L, 0.0000000000000000000000000000001L, 0.00000000000000000000000000000001L, 0.000000000000000000000000000000001L, 0.0000000000000000000000000000000001L};
unsigned char precision_digits{6}; // how many decimal digits to show
unsigned char absolute_rounding_exponent{3}; // when abs(exponent) is greater than X, switch to scientific notation
unsigned char value_type{0};
//0: normal BigDecimal
//1: +infinity
//2: -infinity
//4: NaN
static inline short int rounding_type{0};
//0: rounds to nearest integer, for when number is #.5, see rounding_subtype
//1: rounds to nearest integer at least as far away from 0 as #
//2: rounds to nearest integer at least as close to 0 as #
//3: rounds to nearest odd, if it is an even integer, check rounding_subtype
//4: rounds to nearest even, except if x is odd integer.
//Anything outside this range: WILL NOT ROUND!! BEWARE
static inline short int rounding_subtype{1};
/*
when rounding type is 0:
1: round up
2: round down
3: round to closest to 0
4: round to farthest from 0
5: round to even
6: round to odd
when rounding type is 3 or 4:
0: ignore, keep it like that
1: round up
2: round down
3: round to closest to 0
4: round to farthest from 0
*/

public:
// long double get_mantissa() const{return this->mantissa;};
// long long int get_exponent() const{return this->exponent;};
BigDecimal();
BigDecimal(unsigned long long int value);
BigDecimal(long long int value);
BigDecimal(unsigned char value_type);
BigDecimal(long double value);
BigDecimal(long double mantissa, long long int exponent);
BigDecimal(long double mantissa, unsigned long long int exponent);
BigDecimal(std::pair<long double, long long int>);
BigDecimal(std::pair<long double, unsigned long long int>);
BigDecimal(std::string string_representation);
BigDecimal(const BigDecimal&);
BigDecimal operator -() const;
BigDecimal operator +(const BigDecimal&) const;
BigDecimal operator -(const BigDecimal&) const;
BigDecimal operator *(const BigDecimal&) const;
BigDecimal operator /(const BigDecimal&) const;
BigDecimal operator %(const BigDecimal&) const;
BigDecimal operator ^(const BigDecimal&) const;
BigDecimal operator ++();
BigDecimal operator ++(int);
BigDecimal operator --();
BigDecimal operator --(int);
BigDecimal& operator =(const BigDecimal&);
BigDecimal& operator +=(const BigDecimal&);
BigDecimal& operator -=(const BigDecimal&);
BigDecimal& operator *=(const BigDecimal&);
BigDecimal& operator /=(const BigDecimal&);
BigDecimal& operator %=(const BigDecimal&);
BigDecimal& operator ^=(const BigDecimal&);
// bool operator >(BigDecimal&) const;
// bool operator >=(BigDecimal&) const;
bool operator ==(const BigDecimal&) const;
// bool operator <=(BigDecimal&) const;
// bool operator <(BigDecimal&) const;
std::partial_ordering operator <=>(const BigDecimal&) const;
void mantissaFix();
void mantissaSingleFix(); // when you're sure abs(mantissa) is between 0.1 and 100
bool isNaN() const;
bool isFinite() const;
long double log10() const;
long double ln() const;
long double log2() const;
long double log(long double base=10.0l) const;
long double log(const BigDecimal& val) const;
long double toNumber() const;
std::string toString() const;
BigDecimal add(const BigDecimal& val) const;
BigDecimal plus(const BigDecimal& val) const;
BigDecimal subtract(const BigDecimal& val) const;
BigDecimal minus(const BigDecimal& val) const;
BigDecimal sub(const BigDecimal& val) const;
BigDecimal multiply(const BigDecimal& val) const;
BigDecimal times(const BigDecimal& val) const;
BigDecimal prod(const BigDecimal& val) const;
BigDecimal divided(const BigDecimal& val) const;
BigDecimal div(const BigDecimal& val) const;
BigDecimal pow(const BigDecimal& val) const;
BigDecimal exp(const BigDecimal& val) const;
BigDecimal exponentiate(const BigDecimal& val) const;
BigDecimal sqrt() const;
BigDecimal cbrt() const;
BigDecimal square() const;
BigDecimal floor() const;
BigDecimal ceil() const;
BigDecimal round(short int=BigDecimal::rounding_type) const;
};

std::ostream& operator<<(std::ostream& os, const BigDecimal& val);
std::istream& operator>>(std::istream& is, BigDecimal& val);

#endif