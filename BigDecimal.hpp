#ifndef BIGDECIMAL_HPP
#define BIGDECIMAL_HPP
#include <bits/stdc++.h>
#include <cstddef>

class BigDecimal{
private:
long double mantissa;
long long int exponent;
constexpr static long double TEN{10};
constexpr static long double TWO{2};
//irrational constants must be 50 digits long when viewed as a string.
constexpr static long double cbrt_10_squared{4.641588833612778892410076350919446576551349125011};
constexpr static long double sqrt_10        {3.162277660168379331998893544432718533719555139325};
constexpr static long double cbrt_10        {2.154434690031883721759293566519350495259344942192};
constexpr static long double sqrt_2         {1.414213562373095048801688724209698078569671875376};
constexpr static long double l2_10{3.321928094887362347870319429489390175864831393024};
constexpr static long double ln_10{2.302585092994045684017991454684364207601101488628};
constexpr static long double l2_e {1.442695040888963407359924681001892137426645954152};
constexpr static long double ln_2 {0.693147180559945309417232121458176568075500134360};
constexpr static long double l10_e{0.434294481903251827651128918916605082294397005803};
constexpr static long double l10_2{0.301029995663981195213738894724493026768189881462};
constexpr static long double E    {2.718281828459045235360287471352662497757247093699},e  {2.718281828459045235360287471352662497757247093699};
constexpr static long double PI   {3.141592653589793238462643383279502884197169399375},pi {3.141592653589793238462643383279502884197169399375},Pi {3.141592653589793238462643383279502884197169399375}; // pI is not a valid way of writing this number
constexpr static long double PHI  {1.618033988749894848204586834365638117720309179805},phi{1.618033988749894848204586834365638117720309179805},Phi{1.618033988749894848204586834365638117720309179805};
constexpr static long double nonnegative_powers_of_10[35]{1.0L, 10.0L, 100.0L, 1000.0L, 10000.0L, 100000.0L, 1000000.0L, 10000000.0L, 100000000.0L, 1000000000.0L, 10000000000.0L, 100000000000.0L, 1000000000000.0L, 10000000000000.0L, 100000000000000.0L, 1000000000000000.0L, 10000000000000000.0L, 100000000000000000.0L, 1000000000000000000.0L, 10000000000000000000.0L, 100000000000000000000.0L, 1000000000000000000000.0L, 10000000000000000000000.0L, 100000000000000000000000.0L, 1000000000000000000000000.0L, 10000000000000000000000000.0L, 100000000000000000000000000.0L, 1000000000000000000000000000.0L, 10000000000000000000000000000.0L, 100000000000000000000000000000.0L, 1000000000000000000000000000000.0L, 10000000000000000000000000000000.0L, 100000000000000000000000000000000.0L, 1000000000000000000000000000000000.0L, 10000000000000000000000000000000000.0L};
constexpr static long double nonpositive_powers_of_10[35]{1.0L, 0.1L, 0.01L, 0.001L, 0.0001L, 0.00001L, 0.000001L, 0.0000001L, 0.00000001L, 0.000000001L, 0.0000000001L, 0.00000000001L, 0.000000000001L, 0.0000000000001L, 0.00000000000001L, 0.000000000000001L, 0.0000000000000001L, 0.00000000000000001L, 0.000000000000000001L, 0.0000000000000000001L, 0.00000000000000000001L, 0.000000000000000000001L, 0.0000000000000000000001L, 0.00000000000000000000001L, 0.000000000000000000000001L, 0.0000000000000000000000001L, 0.00000000000000000000000001L, 0.000000000000000000000000001L, 0.0000000000000000000000000001L, 0.00000000000000000000000000001L, 0.000000000000000000000000000001L, 0.0000000000000000000000000000001L, 0.00000000000000000000000000000001L, 0.000000000000000000000000000000001L, 0.0000000000000000000000000000000001L};
static inline unsigned char precision_digits{6}; // how many decimal digits to show
static inline unsigned char absolute_rounding_exponent{3}; // when abs(exponent) is greater than or equal to X, switch to scientific notation
static inline unsigned char double_exponent{0}; // when log(abs(exponent)) is greater than or equal to X, switch to double scientific notation
static inline unsigned char exponent_digits{0};
unsigned char value_type{0};
//0: normal BigDecimal
//1: +infinity
//2: -infinity
//4: NaN
constexpr static inline short int rounding_type{0};
//0: rounds to nearest integer, for when number is #.5, see rounding_subtype
//1: rounds to nearest integer at least as far away from 0 as #
//2: rounds to nearest integer at least as close to 0 as #
//3: rounds to nearest odd, if it is an even integer, check rounding_subtype
//4: rounds to nearest even, if it is an odd integer, check rounding_subtype
//Anything outside this range: will act as if rounding type is 0
constexpr static inline short int rounding_subtype{1};
/*
when rounding type is 0:
1: round up
2: round down
3: round to farthest to 0
4: round to closest from 0
5: round to odd
6: round to even
when rounding type is 3 or 4:
0: ignore, keep it like that
1: round up
2: round down
3: round to farthest to 0
4: round to closest from 0
*/
//Anything outside this range: will act as if rounding subtype is the smallest possible it can be.

public:
// long double get_mantissa() const{return this->mantissa;};
// long long int get_exponent() const{return this->exponent;};
BigDecimal();
BigDecimal(unsigned long long int value);
BigDecimal(long long int value);
BigDecimal(unsigned int value);
BigDecimal(int value);
BigDecimal(unsigned char value_type);
BigDecimal(long double value);
BigDecimal(long double mantissa, long long int exponent);
BigDecimal(long double mantissa, unsigned long long int exponent);
BigDecimal(std::pair<long double, long long int>);
BigDecimal(std::pair<long double, unsigned long long int>);
BigDecimal(std::string string_representation);
BigDecimal(const BigDecimal&) = default;
BigDecimal operator -() const;
BigDecimal operator +(const BigDecimal&) const;
BigDecimal operator -(const BigDecimal&) const;
BigDecimal operator *(const BigDecimal&) const;
BigDecimal operator /(const BigDecimal&) const;
BigDecimal operator %(const BigDecimal&) const;
BigDecimal operator ^(const BigDecimal&) const;
BigDecimal operator ^(long long int) const;
BigDecimal& operator ++();
BigDecimal operator ++(int);
BigDecimal& operator --();
BigDecimal operator --(int);
BigDecimal& operator = (const BigDecimal&) = default;
BigDecimal& operator +=(const BigDecimal&);
BigDecimal& operator -=(const BigDecimal&);
BigDecimal& operator *=(const BigDecimal&);
BigDecimal& operator /=(const BigDecimal&);
BigDecimal& operator %=(const BigDecimal&);
//Higher precision loss in
BigDecimal& operator ^=(const BigDecimal&);
BigDecimal& operator ^=(long long int);
// bool operator >(BigDecimal&) const;
// bool operator >=(BigDecimal&) const;
bool operator ==(const BigDecimal&) const;
// bool operator <=(BigDecimal&) const;
// bool operator <(BigDecimal&) const;
std::partial_ordering operator <=>(const BigDecimal&) const;
explicit operator bool()const;
explicit operator std::string() const;
explicit operator long double() const;
void mantissaFix();
void mantissaSingleFix(); // when you're sure abs(mantissa) is between 0.1 and 100
void mantissaSingleFixPositive(); // when you're sure abs(mantissa) is between 10 and 100
void mantissaSingleFixNegative(); // when you're sure abs(mantissa) is between 0.1 and 1
bool isNaN() const;
bool isFinite() const;
bool isLong() const;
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
BigDecimal pow(long long int val) const;
BigDecimal exp(long long int val) const;
BigDecimal exponentiate(long long int val) const;
BigDecimal sqrt() const;
BigDecimal cbrt() const;
BigDecimal square() const;
BigDecimal inverse() const;
BigDecimal&toInverse();
BigDecimal abs() const;
BigDecimal floor() const;
BigDecimal ceil() const;
BigDecimal round(short int=BigDecimal::rounding_type, short int=BigDecimal::rounding_subtype) const;
};

std::ostream& operator<<(std::ostream& os, const BigDecimal& val);
std::istream& operator>>(std::istream& is, BigDecimal& val);
BigDecimal operator""_D(unsigned long long int ullint);
BigDecimal operator""_D(long double ld);
BigDecimal operator""_D(const char* charptr, std::size_t size);


namespace std{
template<>
class numeric_limits<BigDecimal> {
public:
static constexpr bool is_specialized = true;
static constexpr bool is_signed = true;
static constexpr bool is_integer = false;
static constexpr bool is_exact = false;
static constexpr bool has_infinity = true;
static constexpr bool has_quiet_NaN = true;
static constexpr bool has_signaling_NaN = false;
static constexpr float_denorm_style has_denorm = denorm_absent;
static constexpr bool has_denorm_loss = false;
static constexpr float_round_style round_style = round_to_nearest;
static constexpr bool is_iec559 = false;
static constexpr bool is_bounded = true;
static constexpr bool is_modulo = false;

static constexpr int digits = numeric_limits<long double>::digits;
static constexpr int digits10 = numeric_limits<long double>::digits10;
static constexpr int max_digits10 = numeric_limits<long double>::max_digits10;
static constexpr int radix = numeric_limits<long double>::radix;

static BigDecimal min() noexcept { 
return BigDecimal(1.0L, LLONG_MIN); 
}
static BigDecimal max() noexcept { 
return BigDecimal(9.999999999999999999999999999999999999999999999999L, LLONG_MAX); 
}
static BigDecimal lowest() noexcept { 
return -max(); 
}
static BigDecimal epsilon() noexcept { 
return BigDecimal(numeric_limits<long double>::epsilon(), 0LL); 
}
static BigDecimal round_error() noexcept { 
return BigDecimal(0.5L, 0LL); 
}
static BigDecimal infinity() noexcept { 
return BigDecimal(static_cast<unsigned char>(1)); // POSITIVE_INFINITY_TYPE
}
static BigDecimal quiet_NaN() noexcept { 
return BigDecimal(static_cast<unsigned char>(4)); // NAN_TYPE
}
static BigDecimal signaling_NaN() noexcept { 
return BigDecimal(static_cast<unsigned char>(4)); 
}
static BigDecimal denorm_min() noexcept { 
return min(); 
}
};
}

#endif