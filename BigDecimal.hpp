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
unsigned char value_type{0};
//0: normal BigDecimal
//1: +infinity
//2: -infinity
//4: NaN
static inline short int rounding_type{0};
//0: rounds to nearest integer, #.5 goes to #+1.
//1: rounds to nearest integer, #.5 goes to #. 
//2: rounds to nearest integer at least as far away from 0 as #
//3: rounds to nearest integer at least as close to 0 as #
//4: rounds to nearest even, except if x is odd integer.
//5: rounds to nearest odd, except if x is even integer.

//Anything outside this range: WILL NOT ROUND!! BEWARE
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

#endif