#ifndef BIGDECIMAL_HPP
#define BIGDECIMAL_HPP
#include <math.h>
#include <utility>

class BigDecimal{
private:
long double mantissa;
long long int exponent;
constexpr static long double sqrt_10{3.1622776601683793319988935};
constexpr static long double ln_10{2.3025850929940456840179914};
constexpr static long double l2_10{3.3219280948873623478703194};
unsigned char value_type{0};
//0: normal BigDecimal
//1: +infinity
//2: -infinity
//4: NaN
static inline short int rounding_type{0};
//0: rounds to nearest integer, #.5 goes to #+1.
//1: rounds to nearest integer, #.5 goes to #. 
//2: rounds to nearest integer, #.5 goes to #+1 iff #>0.
//3: rounds to nearest integer, #.5 goes to # iff #>0.
//4: rounds to nearest even, except if x is odd integer.
//5: rounds to nearest odd, except if x is even integer.

//Anything outside this range: WILL NOT ROUND!! BEWARE
public:
// long double get_mantissa()const{return this->mantissa;};
// long long int get_exponent()const{return this->exponent;};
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
BigDecimal operator ^(const BigDecimal&) const;
BigDecimal operator ++();
BigDecimal operator ++(int);
BigDecimal operator --();
BigDecimal operator --(int);
BigDecimal& operator =(BigDecimal&);
BigDecimal& operator +=(BigDecimal&);
BigDecimal& operator -=(BigDecimal&);
BigDecimal& operator *=(BigDecimal&);
BigDecimal& operator /=(BigDecimal&);
BigDecimal& operator ^=(BigDecimal&);
// bool operator >(BigDecimal&) const;
// bool operator >=(BigDecimal&) const;
// bool operator ==(BigDecimal&) const;
// bool operator <=(BigDecimal&) const;
// bool operator <(BigDecimal&) const;
std::partial_ordering operator <=>(BigDecimal&) const;
void mantissaFix();
BigDecimal add(BigDecimal& val) const;
BigDecimal plus(BigDecimal& val) const;
BigDecimal subtract(BigDecimal& val) const;
BigDecimal minus(BigDecimal& val) const;
BigDecimal sub(BigDecimal& val) const;
BigDecimal multiply(BigDecimal& val) const;
BigDecimal times(BigDecimal& val) const;
BigDecimal prod(BigDecimal& val) const;
};

#endif