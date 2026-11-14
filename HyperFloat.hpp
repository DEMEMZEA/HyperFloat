#ifndef HYPERFLOAT_HPP
#define HYPERFLOAT_HPP
#include <bits/stdc++.h>
template<std::floating_point floating_mantissa_type=long double, std::signed_integral integral_exponent_type=std::make_signed_t<size_t>>
class HyperFloat{
public:
using unsigned_integral_exponent_type = std::make_unsigned_t<integral_exponent_type>;
using signed_integral_exponent_type = integral_exponent_type;
using mantissa_type = floating_mantissa_type;

private:
floating_mantissa_type mantissa;
integral_exponent_type exponent;
public:
constexpr static floating_mantissa_type TEN{10};
constexpr static floating_mantissa_type TWO{2}; 
//irrational constants must be 50 digits long when viewed as a string.
constexpr static floating_mantissa_type cbrt_10_squared{4.641588833612778892410076350919446576551349125011};
constexpr static floating_mantissa_type sqrt_10        {3.162277660168379331998893544432718533719555139325};
constexpr static floating_mantissa_type cbrt_10        {2.154434690031883721759293566519350495259344942192};
constexpr static floating_mantissa_type sqrt_2         {1.414213562373095048801688724209698078569671875376};
constexpr static floating_mantissa_type l2_10{3.321928094887362347870319429489390175864831393024};
constexpr static floating_mantissa_type ln_10{2.302585092994045684017991454684364207601101488628};
constexpr static floating_mantissa_type l2_e {1.442695040888963407359924681001892137426645954152};
constexpr static floating_mantissa_type ln_2 {0.693147180559945309417232121458176568075500134360};
constexpr static floating_mantissa_type l10_e{0.434294481903251827651128918916605082294397005803};
constexpr static floating_mantissa_type l10_2{0.301029995663981195213738894724493026768189881462};
constexpr static floating_mantissa_type E    {2.718281828459045235360287471352662497757247093699},e  {2.718281828459045235360287471352662497757247093699};
constexpr static floating_mantissa_type PI   {3.141592653589793238462643383279502884197169399375},pi {3.141592653589793238462643383279502884197169399375},Pi {3.141592653589793238462643383279502884197169399375}; // pI is not a valid way of writing this number
constexpr static floating_mantissa_type PHI  {1.618033988749894848204586834365638117720309179805},phi{1.618033988749894848204586834365638117720309179805},Phi{1.618033988749894848204586834365638117720309179805};
constexpr static floating_mantissa_type nonnegative_powers_of_10[35]{1.0L, 10.0L, 100.0L, 1000.0L, 10000.0L, 100000.0L, 1000000.0L, 10000000.0L, 100000000.0L, 1000000000.0L, 10000000000.0L, 100000000000.0L, 1000000000000.0L, 10000000000000.0L, 100000000000000.0L, 1000000000000000.0L, 10000000000000000.0L, 100000000000000000.0L, 1000000000000000000.0L, 10000000000000000000.0L, 100000000000000000000.0L, 1000000000000000000000.0L, 10000000000000000000000.0L, 100000000000000000000000.0L, 1000000000000000000000000.0L, 10000000000000000000000000.0L, 100000000000000000000000000.0L, 1000000000000000000000000000.0L, 10000000000000000000000000000.0L, 100000000000000000000000000000.0L, 1000000000000000000000000000000.0L, 10000000000000000000000000000000.0L, 100000000000000000000000000000000.0L, 1000000000000000000000000000000000.0L, 10000000000000000000000000000000000.0L};
constexpr static floating_mantissa_type nonpositive_powers_of_10[35]{1.0L, 0.1L, 0.01L, 0.001L, 0.0001L, 0.00001L, 0.000001L, 0.0000001L, 0.00000001L, 0.000000001L, 0.0000000001L, 0.00000000001L, 0.000000000001L, 0.0000000000001L, 0.00000000000001L, 0.000000000000001L, 0.0000000000000001L, 0.00000000000000001L, 0.000000000000000001L, 0.0000000000000000001L, 0.00000000000000000001L, 0.000000000000000000001L, 0.0000000000000000000001L, 0.00000000000000000000001L, 0.000000000000000000000001L, 0.0000000000000000000000001L, 0.00000000000000000000000001L, 0.000000000000000000000000001L, 0.0000000000000000000000000001L, 0.00000000000000000000000000001L, 0.000000000000000000000000000001L, 0.0000000000000000000000000000001L, 0.00000000000000000000000000000001L, 0.000000000000000000000000000000001L, 0.0000000000000000000000000000000001L};
constexpr static std::size_t m = []{integral_exponent_type n = std::numeric_limits<integral_exponent_type>::max();std::size_t count = 0;while (n >= 10) {n /= 10;++count;}return count;}();
constexpr static auto integer_powers_of_10 = [] {std::array<integral_exponent_type, m + 1> arr{}; arr[0] = 1;for (std::size_t i = 1; i <= m; ++i)arr[i] = arr[i - 1] * 10;return arr;}();
static inline unsigned char precision_digits{6}; // maximum decimal places; snap to an integer within half the last decimal place
static inline unsigned char absolute_rounding_exponent{3}; // scientific notation when abs(log10(abs(value))) >= X
static inline unsigned char exponent_digits{0}; // maximum decimal places in the scientific exponent's mantissa
static inline unsigned char double_exponent{0}; // double scientific notation when abs(log10(abs(value))) >= 10^X; 0 disables it
static inline bool omit_mantissa_in_double_exponent{false}; // keep the value's sign when omitting its mantissa
unsigned char value_type{0};
//0: normal HyperFloat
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

// long double get_mantissa() const{return this->mantissa;};
// long long int get_exponent() const{return this->exponent;};
HyperFloat();
HyperFloat(unsigned_integral_exponent_type value);
HyperFloat(integral_exponent_type value);
HyperFloat(unsigned int value);
HyperFloat(int value);
HyperFloat(unsigned char value_type);
HyperFloat(floating_mantissa_type value);
HyperFloat(floating_mantissa_type mantissa, integral_exponent_type exponent);
HyperFloat(floating_mantissa_type mantissa, unsigned_integral_exponent_type exponent);
HyperFloat(std::pair<floating_mantissa_type, integral_exponent_type>);
HyperFloat(std::pair<floating_mantissa_type, unsigned_integral_exponent_type>);
HyperFloat(std::string string_representation);
HyperFloat(const HyperFloat&) = default;
HyperFloat operator -() const;
HyperFloat operator +(const HyperFloat&) const;
HyperFloat operator -(const HyperFloat&) const;
HyperFloat operator *(const HyperFloat&) const;
HyperFloat operator /(const HyperFloat&) const;
HyperFloat operator %(const HyperFloat&) const;
HyperFloat operator ^(const HyperFloat&) const;
HyperFloat operator ^(integral_exponent_type) const;
HyperFloat& operator ++();
HyperFloat operator ++(int);
HyperFloat& operator --();
HyperFloat operator --(int);
HyperFloat& operator = (const HyperFloat&) = default;
HyperFloat& operator +=(const HyperFloat&);
HyperFloat& operator -=(const HyperFloat&);
HyperFloat& operator *=(const HyperFloat&);
HyperFloat& operator /=(const HyperFloat&);
HyperFloat& operator %=(const HyperFloat&);
//Higher precision loss in
HyperFloat& operator ^=(const HyperFloat&);
HyperFloat& operator ^=(integral_exponent_type);
// bool operator >(HyperFloat&) const;
// bool operator >=(HyperFloat&) const;
bool operator ==(const HyperFloat&) const;
// bool operator <=(HyperFloat&) const;
// bool operator <(HyperFloat&) const;
std::partial_ordering operator <=>(const HyperFloat&) const;
explicit operator bool()const;
explicit operator std::string() const;
explicit operator floating_mantissa_type() const;
void mantissaFix();
void mantissaSingleFix(); // when you're sure abs(mantissa) is between 0.1 and 100
void mantissaSingleFixPositive(); // when you're sure abs(mantissa) is between 10 and 100
void mantissaSingleFixNegative(); // when you're sure abs(mantissa) is between 0.1 and 1
bool isNaN() const;
bool isFinite() const;
bool isLong() const;
floating_mantissa_type log10() const;
floating_mantissa_type ln() const;
floating_mantissa_type log2() const;
floating_mantissa_type log(floating_mantissa_type base=10.0l) const;
floating_mantissa_type log(const HyperFloat& val) const;
floating_mantissa_type toNumber() const;
integral_exponent_type toIntegral() const;
std::pair<floating_mantissa_type,integral_exponent_type> getState() const;
std::string toString() const;
//std::string toString(std::string string_generator(long double, long long int, unsigned char, std::array<unsigned char,4>))const;
HyperFloat add(const HyperFloat& val) const;
HyperFloat plus(const HyperFloat& val) const;
HyperFloat subtract(const HyperFloat& val) const;
HyperFloat minus(const HyperFloat& val) const;
HyperFloat sub(const HyperFloat& val) const;
HyperFloat multiply(const HyperFloat& val) const;
HyperFloat times(const HyperFloat& val) const;
HyperFloat prod(const HyperFloat& val) const;
HyperFloat divided(const HyperFloat& val) const;
HyperFloat div(const HyperFloat& val) const;
HyperFloat pow(const HyperFloat& val) const;
HyperFloat exp(const HyperFloat& val) const;
HyperFloat exponentiate(const HyperFloat& val) const;
HyperFloat pow(integral_exponent_type val) const;
HyperFloat exp(integral_exponent_type val) const;
HyperFloat exponentiate(integral_exponent_type val) const;
HyperFloat sqrt() const;
HyperFloat cbrt() const;
HyperFloat square() const;
HyperFloat inverse() const;
HyperFloat&toInverse();
HyperFloat abs() const;
HyperFloat floor() const;
HyperFloat ceil() const;
HyperFloat round(short int=HyperFloat::rounding_type, short int=HyperFloat::rounding_subtype) const;
};

std::ostream& operator<<(std::ostream& os, const HyperFloat<>& val);
std::istream& operator>>(std::istream& is, HyperFloat<>& val);
// HyperFloat<> operator""_D(unsigned long long int ullint);
// HyperFloat<> operator""_D(long double ld);
// HyperFloat<> operator""_D(const char* charptr, std::size_t size);


namespace std{
template<typename T1, typename T2>
class numeric_limits<HyperFloat<T1,T2>> {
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

static HyperFloat<T1,T2> min() noexcept { 
return HyperFloat(1.0L, LLONG_MIN); 
}
static HyperFloat<T1,T2> max() noexcept { 
return HyperFloat(9.999999999999999999999999999999999999999999999999L, std::numeric_limits<T2>::max()); 
}
static HyperFloat<T1,T2> lowest() noexcept { 
return -max(); 
}
static HyperFloat<T1,T2> epsilon() noexcept { 
return HyperFloat(numeric_limits<T1>::epsilon(), 0LL); 
}
static HyperFloat<T1,T2> round_error() noexcept { 
return HyperFloat(0.5L, 0LL); 
}
static HyperFloat<T1,T2> infinity() noexcept { 
return HyperFloat(static_cast<unsigned char>(1)); // POSITIVE_INFINITY_TYPE
}
static HyperFloat<T1,T2> quiet_NaN() noexcept { 
return HyperFloat(static_cast<unsigned char>(4)); // NAN_TYPE
}
static HyperFloat<T1,T2> signaling_NaN() noexcept { 
return HyperFloat(static_cast<unsigned char>(4)); 
}
static HyperFloat<T1,T2> denorm_min() noexcept { 
return min(); 
}
};
}

template class HyperFloat<>;

#endif
