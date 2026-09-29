#include "HyperFloat.hpp"
#include <string>
constinit unsigned char POSITIVE_INFINITY_TYPE{1}, NEGATIVE_INFINITY_TYPE{2}, NAN_TYPE{4};

std::ostream& operator<<(std::ostream& os, const HyperFloat& val){
os << (std::string)(val);
return os;
}

std::istream& operator>>(std::istream& is, HyperFloat& val){
std::string transform_string;
is >> transform_string;
val = HyperFloat(transform_string);
return is;
}

HyperFloat operator""_D(unsigned long long int ullint){
return HyperFloat(ullint);
}

HyperFloat operator""_D(long double ld){
return HyperFloat(ld);
}

HyperFloat operator""_D(const char* charptr, std::size_t size){
return HyperFloat(std::string(charptr,size));
}
 
void HyperFloat::mantissaFix(){
if(value_type) return;
if(mantissa==0.0l){
exponent=0;
return;
}
long double mantissa_abs = std::abs(mantissa);
if(mantissa_abs>=1.0l&&mantissa_abs<10.0l) return;
int l = std::floor(std::log10(mantissa_abs));
if(l>(LLONG_MAX-exponent)&&(exponent>=0)){
value_type=1+std::signbit(mantissa);
mantissa=0;
exponent=0;
return;
}
if(l<(LLONG_MIN-exponent)&&(exponent<=0)){
mantissa=0;
exponent=0;
return;
}
mantissa/=std::pow(10,l);
exponent+=l;
return;
}

void HyperFloat::mantissaSingleFix(){
if(value_type) return;
if(mantissa==0.0l) return;
long double mantissa_abs = std::abs(mantissa);
if(mantissa_abs>=10){
if(exponent==LLONG_MAX){
value_type=1+std::signbit(mantissa);
mantissa=0;
exponent=0;
return;
}
mantissa/=10;
exponent++;
}
else if(mantissa_abs<1){
if(exponent==LLONG_MIN){
mantissa=0;
exponent=0;
return;
}
mantissa*=10;
exponent--;
}
} 

void HyperFloat::mantissaSingleFixPositive(){
if(value_type) return;
if(std::abs(mantissa)>=10){
if(exponent==LLONG_MAX){
value_type=1+std::signbit(mantissa);
mantissa=0;
exponent=0;
return;
}
mantissa/=10;
exponent++;
}
}

void HyperFloat::mantissaSingleFixNegative(){
if(value_type) return;
if(std::abs(mantissa)<1){
if(exponent==LLONG_MIN){
mantissa=0;
exponent=0;
return;
}
mantissa*=10;
exponent--;
}
}

bool HyperFloat::isNaN()const{
return value_type==NAN_TYPE;
}

bool HyperFloat::isFinite()const{
return value_type!=0;
}

bool HyperFloat::isLong()const{
if(value_type) return false;
if(0>exponent) return false;
if(exponent>18) return false;
if(exponent==18&&std::abs(mantissa)>9.223372036854775808L) return false;
return !fmodl(mantissa,HyperFloat::nonpositive_powers_of_10[exponent]);
}

long double HyperFloat::log10()const{
return std::log10(mantissa)+exponent;
}

long double HyperFloat::ln()const{
return ln_10*log10();
}

long double HyperFloat::log2()const{
return l2_10*log10();
}

long double HyperFloat::log(long double base)const{
if(base==TEN) return log10();
if(base==E) return ln();
if(base==TWO) return log2();
return (std::log10(mantissa)+exponent)/std::log10(base);
}

long double HyperFloat::log(const HyperFloat& val) const{
return log10()/val.log10();
}

long double HyperFloat::toNumber() const{
if(exponent>LDBL_MAX_10_EXP) return HUGE_VALL;
return mantissa*powl(10l,exponent); // might still return infinity
}

long long int HyperFloat::toIntegral() const{
return std::floor(toNumber());
}

std::pair<long double, long long int> HyperFloat::getState() const{
if(value_type) return {0,value_type};
return {mantissa,exponent};
}

std::string HyperFloat::toString() const{
return (std::string)(*this);
}

// std::string HyperFloat::toString(std::string string_generator(long double, long long int, unsigned char, std::array<unsigned char,4>)) const{
// return string_generator(mantissa,exponent,value_type,{precision_digits,absolute_rounding_exponent,exponent_digits,double_exponent});
// }

HyperFloat::HyperFloat():mantissa(0),exponent(0){};

HyperFloat::HyperFloat(unsigned long long int value):mantissa(value),exponent(0){
mantissaFix();
}

HyperFloat::HyperFloat(unsigned char value_type):value_type(value_type){};

HyperFloat::HyperFloat(long long int value):mantissa(value),exponent(0){
mantissaFix();
}

HyperFloat::HyperFloat(unsigned int value):mantissa(value),exponent(0){
mantissaFix();
}

HyperFloat::HyperFloat(int value):mantissa(value),exponent(0){
mantissaFix();
}

HyperFloat::HyperFloat(long double value):mantissa(value),exponent(0){
mantissaFix();
}

HyperFloat::HyperFloat(long double mantissa, long long int exponent): mantissa(mantissa),exponent(exponent){
mantissaFix();
}

HyperFloat::HyperFloat(long double mantissa, unsigned long long int exponent): mantissa(mantissa),exponent(exponent){
if(this->exponent<0){
mantissa=0;
exponent=0;
value_type=POSITIVE_INFINITY_TYPE;
}
mantissaFix();
}

HyperFloat::HyperFloat(std::pair<long double, long long int> pair): mantissa(pair.first),exponent(pair.second){
mantissaFix();
}

HyperFloat::HyperFloat(std::pair<long double, unsigned long long int>pair): mantissa(pair.first),exponent(pair.second){
if(exponent<0){
mantissa=0;
exponent=0;
value_type=POSITIVE_INFINITY_TYPE;
}
mantissaFix();
}

std::string tolower(std::string str){std::transform(str.begin(), str.end(), str.begin(),[](unsigned char c) { return std::tolower(c); });return str;}

HyperFloat::HyperFloat(std::string string_representation){
    
std::string str = tolower(string_representation);
size_t place{0};
if(string_representation.contains('E')){
place = string_representation.find('E');
if(string_representation.size()-1==place){
value_type=NAN_TYPE;
return;
}
mantissa = place?std::stold(string_representation.substr(0,place)):1;
if(string_representation[place+1]=='+') place++;
exponent = std::stoll(string_representation.substr(place+1));
return;
}
if(string_representation.contains('e')){
place = string_representation.find('e');
if(string_representation.size()-1==place){
value_type=NAN_TYPE;
return;
}
mantissa = place?std::stold(string_representation.substr(0,place)):1;
if(string_representation[place+1]=='+') place++;
exponent = std::stoll(string_representation.substr(place+1));
return;
}
*this = HyperFloat(std::stold(string_representation));
}

HyperFloat HyperFloat::operator-() const{
if(value_type){
if(value_type==NAN_TYPE) return HyperFloat(*this);
return HyperFloat(static_cast<unsigned char>(3-value_type));
}
HyperFloat copy(*this);
copy.mantissa=-copy.mantissa;
return copy;
}

HyperFloat HyperFloat::operator+(const HyperFloat& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return HyperFloat(static_cast<unsigned char>(4));
if(!value_type) return HyperFloat(val.value_type);
if(!val.value_type) return HyperFloat(value_type);
//both are non-0 now
if(!(value_type&val.value_type)) return HyperFloat(static_cast<unsigned char>(4));
return HyperFloat(value_type);
}
long long int diff = exponent-val.exponent;
HyperFloat copy(*this);
if(diff>=35) return copy;
if(diff<=-35) return val;
long double multiplier = (diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)];
copy.mantissa*=multiplier;
copy.mantissa+=val.mantissa;
copy.mantissa/=multiplier;
copy.mantissaFix();
return copy;
}

HyperFloat HyperFloat::operator-(const HyperFloat& val) const{
return (*this)+(-val);
}

HyperFloat HyperFloat::operator*(const HyperFloat& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return HyperFloat(static_cast<unsigned char>(4));
return HyperFloat(static_cast<unsigned char>(1+(value_type+val.value_type)%2/*¹*/));
}
if(mantissa==0||val.mantissa==0){
return HyperFloat();
}
HyperFloat copy(*this);
bool sametype = (std::signbit(copy.exponent)==std::signbit(val.exponent)); 
// if sametype then std::signbit(exponent)==std::signbit(copy's end exponent) must be true, else there's been an under/overflow
copy.mantissa*=val.mantissa; 
copy.exponent+=val.exponent;
if(sametype){
if(exponent<0&&copy.exponent>=0){
copy.mantissa = 0;
copy.exponent = 0;
copy.value_type = 1+std::signbit(copy.mantissa);
return copy;
}
if(exponent>=0&&copy.exponent<0){
copy.mantissa=0;
copy.exponent=0;
}
}
copy.mantissaSingleFixPositive();
return copy;
}

HyperFloat HyperFloat::operator/(const HyperFloat& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return HyperFloat(static_cast<unsigned char>(4));
if(value_type!=0&&val.value_type!=0) return HyperFloat(static_cast<unsigned char>(4));
if(value_type==0) return HyperFloat();
if(val.value_type==0) return HyperFloat(value_type);
}
if(val.mantissa==0){
if(mantissa) return HyperFloat(static_cast<unsigned char>(1+std::signbit(mantissa)));
return HyperFloat(static_cast<unsigned char>(4)); 
} 
HyperFloat copy(*this);
bool sametype = (std::signbit(copy.exponent)==std::signbit(val.exponent));
copy.mantissa/=val.mantissa;
copy.exponent-=val.exponent;
if(!sametype){
if(exponent<0&&copy.exponent>0){
copy.mantissa=0;
copy.exponent=0;
}
else if(copy.exponent<0&&exponent>0){
copy.value_type=1+std::signbit(mantissa);
copy.mantissa=0;
copy.exponent=0;
}
}
copy.mantissaSingleFixNegative();
return copy;
}

HyperFloat HyperFloat::operator%(const HyperFloat& val) const{
if(value_type||val.value_type){
if((value_type&4)|val.value_type) return HyperFloat(static_cast<unsigned char>(4));
return HyperFloat();
}
long long int diff = exponent-val.exponent;
if(0>diff) return (*this);
if(diff>=35) return HyperFloat();
const auto preRet{fmodl(mantissa*(diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)],std::abs(val.mantissa))};
auto ret=HyperFloat(preRet>=0?preRet:preRet+std::abs(val.mantissa),exponent-diff);
return ret;
}

HyperFloat HyperFloat::operator^(const HyperFloat& val) const{
if(value_type||val.value_type){
if((value_type&4)|val.value_type) return HyperFloat(static_cast<unsigned char>(4));
if(0>val) return HyperFloat();
if(value_type==POSITIVE_INFINITY_TYPE) return HyperFloat(value_type);
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ull)==HyperFloat(1ull)) return HyperFloat(static_cast<unsigned char>(2));
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ull)==HyperFloat(0ull)) return HyperFloat(static_cast<unsigned char>(1));
}
HyperFloat copy(*this);
long double newExp = copy.log10()*val.toNumber();
if(newExp-LLONG_MAX>1) return HyperFloat(static_cast<unsigned char>(1)); 
if(0>newExp-LLONG_MIN) return HyperFloat();
copy.exponent=std::floor(newExp);
copy.mantissa=std::pow(10,fmodl(newExp, 1));
return copy;
}

HyperFloat HyperFloat::operator^(long long int val) const{
if(value_type){
if(value_type==NAN_TYPE) return HyperFloat(static_cast<unsigned char>(4));
if(0>val) return HyperFloat();
if(value_type==POSITIVE_INFINITY_TYPE) return HyperFloat(value_type);
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ll)==1ll) return HyperFloat(static_cast<unsigned char>(2));
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ll)==0ll) return HyperFloat(static_cast<unsigned char>(1));
}
HyperFloat copy(*this);
HyperFloat ret(1);
while(val){
if(val & 1LL)ret*=copy;
val >>= 1;
if(val)copy*=copy;
}
return ret;
}

bool HyperFloat::operator==(const HyperFloat& other) const {
if(value_type||other.value_type){
if((value_type|other.value_type)&4) return false;
return value_type==other.value_type;
}
return mantissa==other.mantissa&&exponent==other.exponent;
}

std::partial_ordering HyperFloat::operator<=>(const HyperFloat& val) const{

if(value_type||val.value_type){
if((value_type|val.value_type)&4) return std::partial_ordering::unordered;
if(value_type==val.value_type) return std::partial_ordering::unordered;
if(value_type==POSITIVE_INFINITY_TYPE||val.value_type==NEGATIVE_INFINITY_TYPE) return std::partial_ordering::greater;
if(value_type==NEGATIVE_INFINITY_TYPE||val.value_type==POSITIVE_INFINITY_TYPE) return std::partial_ordering::less;
}
//incredible math hacking
int signthis = (mantissa>0)-(mantissa<0);
int signval= (val.mantissa>0)-(val.mantissa<0);
if(signthis>signval) return std::partial_ordering::greater;
if(signval>signthis) return std::partial_ordering::less;
//their signs must be equal
if(mantissa==0) return std::partial_ordering::equivalent;
return (static_cast<long double>(exponent)-(1/mantissa))<=>(static_cast<long double>(val.exponent)-(1/val.mantissa));
// if(std::signbit(mantissa))
// return exponent==val.exponent? mantissa<=>val.mantissa : exponent<=>val.exponent;
}

HyperFloat::operator bool() const{
return value_type!=4&&mantissa;
}

HyperFloat::operator std::string() const{
if(value_type){
switch (value_type) {
case 1:
return "+Infinity";
break;
case 2:
return "-Infinity";
break;
case 4:
return "NaN";
break;
}
}
if(exponent<HyperFloat::absolute_rounding_exponent&&isLong()) return std::to_string((long long int)(mantissa*HyperFloat::nonnegative_powers_of_10[exponent]));
std::string ret;
if(std::abs(exponent)>=HyperFloat::absolute_rounding_exponent) return std::format("{:.35Lf}", mantissa).substr(0,(mantissa>=0)+(HyperFloat::precision_digits?HyperFloat::precision_digits+2:1))+'e'+std::to_string(exponent);
ret = std::format("{:.35Lf}", (exponent>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(exponent)]*mantissa);
if(ret.contains('.')) ret = ret.substr(0,ret.find('.')+HyperFloat::precision_digits?HyperFloat::precision_digits:-1);
return ret;
}

HyperFloat& HyperFloat::operator++(){
if(value_type) return (*this);
if(exponent>=35) return (*this);
if(exponent<=-35){
exponent=0;
mantissa=1;
return (*this);
} 
mantissa+=(exponent<=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(exponent)];
mantissaFix();
return (*this);
}

HyperFloat HyperFloat::operator++(int){
if(value_type) return (*this);
HyperFloat copy(*this);
++(*this);
mantissaFix();
return copy;
}

HyperFloat& HyperFloat::operator--(){
if(value_type) return (*this);
if(exponent>=35) return (*this);
if(exponent<=-35){
exponent=0;
mantissa=-1;
return (*this);
} 
mantissa-=(exponent<=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(exponent)];
mantissaFix();
return (*this);
}

HyperFloat HyperFloat::operator--(int){
if(value_type) return (*this);
HyperFloat copy(*this);
--(*this);
mantissaFix();
copy.mantissaFix();
return copy;
}

HyperFloat& HyperFloat::operator+=(const HyperFloat& val){
if(value_type||val.value_type){
if((value_type|val.value_type)&4){
value_type=NAN_TYPE;
return (*this);
}
if(!value_type){
value_type=val.value_type;
return (*this);
}
if(!val.value_type) return (*this);
//both are non-0 now
if(!(value_type&val.value_type)){
value_type=NAN_TYPE;
return (*this);
}
return (*this);
}
long long int diff = exponent-val.exponent;
if(diff>=35) return (*this);
if(diff<=-35){
*this = val;
return (*this);
}
long double multiplier = (diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)];
mantissa*=multiplier;
mantissa+=val.mantissa;
mantissa/=multiplier;
mantissaFix();
return (*this);
}

HyperFloat& HyperFloat::operator-=(const HyperFloat& val){
return (*this)+=(-val);
}

HyperFloat& HyperFloat::operator*=(const HyperFloat& val){
if(value_type||val.value_type){
if((value_type|val.value_type)&4){
value_type = 4;
return (*this);
}
value_type = (static_cast<unsigned char>(1+(value_type+val.value_type)%2/*¹*/));
return (*this);
}
if(mantissa==0||val.mantissa==0){
mantissa=0;
exponent=0;
}
long long int before_exponent{exponent};
bool sametype = (std::signbit(exponent)==std::signbit(val.exponent)); 
// if sametype then std::signbit(exponent)==std::signbit(copy's end exponent) must be true, else there's been an under/overflow
mantissa*=val.mantissa; 
exponent+=val.exponent;
if(sametype){
if(before_exponent<0&&exponent>=0){
mantissa = 0;
exponent = 0;
value_type = 1+std::signbit(mantissa);
return (*this);
}
if(before_exponent>=0&&exponent<0){
mantissa=0;
exponent=0;
}
}
mantissaSingleFixPositive();
return (*this);
}

HyperFloat& HyperFloat::operator/=(const HyperFloat& val){
if(value_type||val.value_type){
if((value_type|val.value_type)&4){
value_type=NAN_TYPE;
return (*this);
}
if(value_type!=0&&val.value_type!=0){
value_type=NAN_TYPE;
return (*this);
}
if(value_type==0){
mantissa=0;
exponent=0;
return (*this);
}
if(val.value_type==0) return (*this);
}
if(val.mantissa==0){
if(mantissa){
value_type=static_cast<unsigned char>(1+std::signbit(mantissa));
mantissa=0;
exponent=0;
return (*this);
}
value_type=NAN_TYPE;
mantissa=0;
exponent=0;
return (*this);
} 
long long int before_exponent{exponent};
bool sametype = (std::signbit(exponent)==std::signbit(val.exponent));
mantissa/=val.mantissa;
exponent-=val.exponent;
if(!sametype){
if(before_exponent<0&&exponent>0){
mantissa=0;
exponent=0;
}
else if(exponent<0&&before_exponent>0){
value_type=1+std::signbit(mantissa);
mantissa=0;
exponent=0;
}
}
mantissaSingleFixNegative();
return (*this);
}

HyperFloat& HyperFloat::operator%=(const HyperFloat& val){
if(value_type||val.value_type){
if((value_type&4)|val.value_type){
value_type=NAN_TYPE;
return (*this);
}
mantissa=0;
exponent=0;
value_type=0;
return (*this);
}
long long int diff = exponent-val.exponent;
if(0>diff) return (*this);
if(diff>=35){
mantissa=0;
exponent=0;
return (*this);
}
const auto preRet{fmodl(mantissa*(diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)],std::abs(val.mantissa))};
mantissa = preRet>=0?preRet:preRet+std::abs(val.mantissa);
exponent -= diff;
mantissaFix();
return (*this);
}

HyperFloat& HyperFloat::operator^=(const HyperFloat& val){
if(value_type||val.value_type){
if((value_type&4)|val.value_type){
value_type=NAN_TYPE;
return (*this);
}
if(0>val){
mantissa=0;
exponent=0;
value_type=0;
return (*this);
}
if(value_type==POSITIVE_INFINITY_TYPE) return (*this);
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ull)==HyperFloat(1ull)){
value_type=NEGATIVE_INFINITY_TYPE;
return (*this);
}
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ull)==HyperFloat(0ull)){
value_type=POSITIVE_INFINITY_TYPE;
return (*this);
}
}
long double newExp = log10()*val.toNumber();
if(newExp-LLONG_MAX>1){
value_type=POSITIVE_INFINITY_TYPE;
mantissa=0;
exponent=0;
return (*this);
} 
if(0>newExp-LLONG_MIN){
mantissa=0;
exponent=0;
value_type=0;
return (*this);
}
exponent=std::floor(newExp);
mantissa=std::pow(10,fmodl(newExp, 1));
return (*this);
}

HyperFloat& HyperFloat::operator^=(long long int val){
if(value_type){
if(value_type==NAN_TYPE) return (*this);
if(0>val){
mantissa=0;
exponent=0;
value_type=0;
return (*this);
}
if(value_type==POSITIVE_INFINITY_TYPE) return (*this);
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ll)==1ll){
value_type=NEGATIVE_INFINITY_TYPE;
return (*this);
}
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%2ll)==0ll){
value_type=POSITIVE_INFINITY_TYPE;
return (*this);
}
}
HyperFloat copy(*this);
mantissa=1;
exponent=0;
while(val){
if(val & 1LL)(*this)*=copy;
val >>= 1;
if(val)copy*=copy;
}
return (*this);
}

HyperFloat HyperFloat::add(const HyperFloat& val) const{
return (*this)+(val);
}
HyperFloat HyperFloat::plus(const HyperFloat& val) const{
return (*this)+(val);
}



HyperFloat HyperFloat::subtract(const HyperFloat& val) const{
return (*this)-(val);
}
HyperFloat HyperFloat::minus(const HyperFloat& val) const{
return (*this)-(val);
}
HyperFloat HyperFloat::sub(const HyperFloat& val) const{
return (*this)-(val);
}



HyperFloat HyperFloat::multiply(const HyperFloat& val) const{
return (*this)*(val);
}
HyperFloat HyperFloat::times(const HyperFloat& val) const{
return (*this)*(val);
}
HyperFloat HyperFloat::prod(const HyperFloat& val) const{
return (*this)*(val);
}



HyperFloat HyperFloat::divided(const HyperFloat& val) const{
return (*this)/(val);
}
HyperFloat HyperFloat::div(const HyperFloat& val) const{
return (*this)/(val);
}



HyperFloat HyperFloat::pow(const HyperFloat& val) const{
return (*this)^(val);
}
HyperFloat HyperFloat::exp(const HyperFloat& val) const{
return (*this)^(val);
}
HyperFloat HyperFloat::exponentiate(const HyperFloat& val) const{
return (*this)^(val);
}

HyperFloat HyperFloat::pow(long long int val) const{
return (*this)^(val);
}
HyperFloat HyperFloat::exp(long long int val) const{
return (*this)^(val);
}
HyperFloat HyperFloat::exponentiate(long long int val) const{
return (*this)^(val);
}



HyperFloat HyperFloat::sqrt() const{
HyperFloat copy(*this);
bool mult_sqrt_10 = copy.exponent&1;
copy.exponent/=2;
copy.mantissa=(mult_sqrt_10?sqrt_10:1)*(std::sqrt(copy.mantissa));
return copy;
}

HyperFloat HyperFloat::cbrt() const{
if(0>mantissa) return -((-*this).cbrt());
const long double values[3]={1,cbrt_10,cbrt_10_squared};
HyperFloat copy(*this);
int mod3 = copy.exponent%3;
if(0>mod3) mod3+=3;
copy.mantissa = std::cbrtl(copy.mantissa)*values[mod3];
copy.exponent/=3;
return copy;
}

HyperFloat HyperFloat::square() const{
HyperFloat copy(*this);
copy.exponent*=2;
copy.mantissa*=copy.mantissa;
if(copy.mantissa>=10){
copy.mantissa/=10;
copy.exponent++;
}
return copy;
}

HyperFloat HyperFloat::inverse() const{
HyperFloat copy(*this);
if(std::abs(copy.mantissa)==1){copy.exponent*=-1;return copy;}
copy.exponent=-1-copy.exponent;
copy.mantissa=10/copy.mantissa;
copy.mantissaSingleFixNegative();
return copy;
}

HyperFloat& HyperFloat::toInverse(){
if(std::abs(mantissa)==1){exponent*=-1;return (*this);}
exponent=-1-exponent;
mantissa=10/mantissa;
mantissaSingleFixNegative();
return (*this);
}

HyperFloat HyperFloat::abs() const{
HyperFloat copy(*this);
if(std::signbit(copy.mantissa)) copy.mantissa*=-1;
return copy;
}

HyperFloat HyperFloat::floor() const{
HyperFloat copy(*this);
if(0.0l>copy) return -((-copy).ceil());
if(copy%1ull==0ull) return copy;
copy-=copy%1ull;
return copy;
}

HyperFloat HyperFloat::ceil() const{
HyperFloat copy(*this);
if(0.0l>copy) return -((-copy).floor());
if(copy%1ull==0ull) return copy;
copy-=copy%1ull;
copy++;
return copy;
}

HyperFloat HyperFloat::round(short int rounding_type, short int rounding_subtype) const{
if(exponent>=35) return (*this);
if(*this==*this+1) return (*this);
if(exponent<=-35&&rounding_type!=3&&rounding_type!=5) return HyperFloat();
HyperFloat m1 = (*this)%1ull;
if(m1==0&&rounding_type!=3&&rounding_type!=4) return (*this);
HyperFloat m2 = (*this)%2ull;
switch (rounding_type) {
default:
case 0:
if(m1>0.5L) return ceil();
if(m1<0.5L) return floor();
switch (rounding_subtype) {
default:
case 1: return ceil();
case 2: return floor();
case 3: return std::signbit(mantissa)?floor():ceil();
case 4: return std::signbit(mantissa)?ceil():floor();
case 5: return m2==0.5L?ceil():floor();
case 6: return m2==1.5L?ceil():floor();
}
case 1:
return std::signbit(mantissa)?floor():ceil();
case 2:
return std::signbit(mantissa)?ceil():floor();
case 3:
if(m2){
if(!m1) return (*this);
return m2<1?ceil():floor();
}
switch (rounding_subtype) {
default:
case 0: return (*this);
case 1: return (*this)+1;
case 2: return (*this)-1;
case 3: return std::signbit(mantissa)?(*this)-1:(*this)+1;
case 4: return std::signbit(mantissa)?(*this)+1:(*this)-1;
}
break;
case 4:
if(m2!=1){
if(!m1) return (*this);
return m2>1?ceil():floor();
}
switch (rounding_subtype) {
default:
case 0: return (*this);
case 1: return (*this)+1;
case 2: return (*this)-1;
case 3: return std::signbit(mantissa)?(*this)-1:(*this)+1;
case 4: return std::signbit(mantissa)?(*this)+1:(*this)-1;
}
break;
}
}
/*¹*/
// explanation for this weird magic:
// if both are of different types, this will resunt on a 1.
// if both are of the same type, this will result on a 0.
// then, you add it to 1, 1+1=2->negative, 1+0=1->postitive
/*
int main(){
auto t=std::chrono::steady_clock::now();
HyperFloat b(1);
HyperFloat three(3);
HyperFloat oneThird(three.inverse());
for(long long int i=1;i<1e8;i++){
b*=i;
}
std::cout << std::chrono::steady_clock::now()-t << std::endl << b << std::endl;
}
*/