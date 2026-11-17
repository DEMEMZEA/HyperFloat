#include "HyperFloat.hpp"
#include <cmath>
#include <string>
//#define tttt template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type>
//#define hfts HyperFloat<floating_mantissa_type,integral_exponent_type>
//#define uti unsigned_integral_exponent_type
constinit unsigned char POSITIVE_INFINITY_TYPE{1}, NEGATIVE_INFINITY_TYPE{2}, NAN_TYPE{4};



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> std::ostream& operator<<(std::ostream& os, const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
os << (std::string)(val);
return os;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> std::istream& operator>>(std::istream& is, HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
std::string transform_string;
is >> transform_string;
val = HyperFloat(transform_string);
return is;
}

// HyperFloat operator""_D(unsigned integral_exponent_type ullint){
// return HyperFloat(ullint);
// }

// HyperFloat operator""_D(floating_mantissa_type ld){
// return HyperFloat(ld);
// }

// HyperFloat operator""_D(const char* charptr, std::size_t size){
// return HyperFloat(std::string(charptr,size));
// }
 
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> void HyperFloat<floating_mantissa_type,integral_exponent_type>::mantissaFix(){
if(value_type) return;
if(mantissa==0.0l){
exponent=0;
return;
}
floating_mantissa_type mantissa_abs = std::abs(mantissa);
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> void HyperFloat<floating_mantissa_type,integral_exponent_type>::mantissaSingleFix(){
if(value_type) return;
if(mantissa==0.0l) return;
floating_mantissa_type mantissa_abs = std::abs(mantissa);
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> void HyperFloat<floating_mantissa_type,integral_exponent_type>::mantissaSingleFixPositive(){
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> void HyperFloat<floating_mantissa_type,integral_exponent_type>::mantissaSingleFixNegative(){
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> bool HyperFloat<floating_mantissa_type,integral_exponent_type>::isNaN()const{
return value_type==NAN_TYPE;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> bool HyperFloat<floating_mantissa_type,integral_exponent_type>::isFinite()const{
return value_type!=0;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> bool HyperFloat<floating_mantissa_type,integral_exponent_type>::isLong()const{
if(value_type) return false;
if(0>exponent) return false;
if(exponent>18) return false;
if(exponent==18&&std::abs(mantissa)>9.223372036854775808L) return false;
return !fmodl(mantissa,HyperFloat::nonpositive_powers_of_10[exponent]);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::log10()const{
return std::log10(mantissa)+exponent;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::ln()const{
return ln_10*log10();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::log2()const{
return l2_10*log10();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::log(floating_mantissa_type base)const{
if(base==TEN) return log10();
if(base==E) return ln();
if(base==TWO) return log2();
return (std::log10(mantissa)+exponent)/std::log10(base);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::log(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return log10()/val.log10();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> floating_mantissa_type HyperFloat<floating_mantissa_type,integral_exponent_type>::toNumber() const{
if(exponent>LDBL_MAX_10_EXP) return HUGE_VALL;
return mantissa*powl(10l,exponent); // might still return infinity
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> integral_exponent_type HyperFloat<floating_mantissa_type,integral_exponent_type>::toIntegral() const{
return std::floor(toNumber());
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> std::pair<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::getState() const{
if(value_type) return {0,value_type};
return {mantissa,exponent};
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> std::string HyperFloat<floating_mantissa_type,integral_exponent_type>::toString() const{
return (std::string)(*this);
}

// std::string HyperFloat::toString(std::string string_generator(floating_mantissa_type, integral_exponent_type, unsigned char, std::array<unsigned char,4>)) const{
// return string_generator(mantissa,exponent,value_type,{precision_digits,absolute_rounding_exponent,exponent_digits,double_exponent});
// }

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat():mantissa(0),exponent(0){};

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(unsigned_integral_exponent_type value):mantissa(value),exponent(0){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(unsigned char value_type):value_type(value_type){};

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(integral_exponent_type value):mantissa(value),exponent(0){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(unsigned int value):mantissa(value),exponent(0){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(int value):mantissa(value),exponent(0){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(floating_mantissa_type value):mantissa(value),exponent(0){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(floating_mantissa_type mantissa, integral_exponent_type exponent): mantissa(mantissa),exponent(exponent){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(floating_mantissa_type mantissa, unsigned_integral_exponent_type exponent): mantissa(mantissa),exponent(exponent){
if(this->exponent<0){
mantissa=0;
exponent=0;
value_type=POSITIVE_INFINITY_TYPE;
}
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(std::pair<floating_mantissa_type, integral_exponent_type> pair): mantissa(pair.first),exponent(pair.second){
mantissaFix();
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(std::pair<floating_mantissa_type, unsigned_integral_exponent_type>pair): mantissa(pair.first),exponent(pair.second){
if(exponent<0){
mantissa=0;
exponent=0;
value_type=POSITIVE_INFINITY_TYPE;
}
mantissaFix();
}

std::string tolower(std::string str){std::transform(str.begin(), str.end(), str.begin(),[](unsigned char c) { return std::tolower(c); });return str;}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::HyperFloat(std::string string_representation){
    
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator-() const{
if(value_type){
if(value_type==NAN_TYPE) return HyperFloat(*this);
return HyperFloat(static_cast<unsigned char>(3-value_type));
}
HyperFloat copy(*this);
copy.mantissa=-copy.mantissa;
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator+(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return HyperFloat(static_cast<unsigned char>(4));
if(!value_type) return HyperFloat(val.value_type);
if(!val.value_type) return HyperFloat(value_type);
//both are non-0 now
if(!(value_type&val.value_type)) return HyperFloat(static_cast<unsigned char>(4));
return HyperFloat(value_type);
}
integral_exponent_type diff = exponent-val.exponent;
HyperFloat copy(*this);
if(diff>=35) return copy;
if(diff<=-35) return val;
floating_mantissa_type multiplier = (diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)];
copy.mantissa*=multiplier;
copy.mantissa+=val.mantissa;
copy.mantissa/=multiplier;
copy.mantissaFix();
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator-(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)+(-val);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator*(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator/(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator%(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
if(value_type||val.value_type){
if((value_type&4)|val.value_type) return HyperFloat(static_cast<unsigned char>(4));
return HyperFloat();
}
integral_exponent_type diff = exponent-val.exponent;
if(0>diff) return (*this);
if(diff>=35) return HyperFloat();
const auto preRet{fmodl(mantissa*(diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)],std::abs(val.mantissa))};
auto ret=HyperFloat(preRet>=0?preRet:preRet+std::abs(val.mantissa),exponent-diff);
return ret;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator^(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
if(value_type||val.value_type){
if((value_type&4)|val.value_type) return HyperFloat(static_cast<unsigned char>(4));
if(0>val) return HyperFloat();
if(value_type==POSITIVE_INFINITY_TYPE) return HyperFloat(value_type); 
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%(unsigned_integral_exponent_type)2)==HyperFloat((unsigned_integral_exponent_type)1)) return HyperFloat(static_cast<unsigned char>(2));
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%(unsigned_integral_exponent_type)2)==HyperFloat((unsigned_integral_exponent_type)0)) return HyperFloat(static_cast<unsigned char>(1));
}
HyperFloat copy(*this);
floating_mantissa_type newExp = copy.log10()*val.toNumber();
if(newExp-LLONG_MAX>1) return HyperFloat(static_cast<unsigned char>(1)); 
if(0>newExp-LLONG_MIN) return HyperFloat();
copy.exponent=std::floor(newExp);
copy.mantissa=std::pow(10,fmodl(newExp, 1));
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator^(integral_exponent_type val) const{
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> bool HyperFloat<floating_mantissa_type,integral_exponent_type>::operator==(const HyperFloat& other) const {
if(value_type||other.value_type){
if((value_type|other.value_type)&4) return false;
return value_type==other.value_type;
}
return mantissa==other.mantissa&&exponent==other.exponent;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> std::partial_ordering HyperFloat<floating_mantissa_type,integral_exponent_type>::operator<=>(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{

if(value_type||val.value_type){
if((value_type|val.value_type)&4) return std::partial_ordering::unordered;
if(value_type==val.value_type) return std::partial_ordering::unordered;
if(value_type==POSITIVE_INFINITY_TYPE||val.value_type==NEGATIVE_INFINITY_TYPE) return std::partial_ordering::greater;
if(value_type==NEGATIVE_INFINITY_TYPE||val.value_type==POSITIVE_INFINITY_TYPE) return std::partial_ordering::less;
}
//incredible math hacking
int signthis = (mantissa>0)-(mantissa<0);
int signval = (val.mantissa>0)-(val.mantissa<0);
if(signthis>signval) return std::partial_ordering::greater;
if(signval>signthis) return std::partial_ordering::less;
//their signs must be equal
if(mantissa==0) return std::partial_ordering::equivalent;
return (static_cast<floating_mantissa_type>(exponent)-(1/mantissa))<=>(static_cast<floating_mantissa_type>(val.exponent)-(1/val.mantissa));
// if(std::signbit(mantissa))
// return exponent==val.exponent? mantissa<=>val.mantissa : exponent<=>val.exponent;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator bool() const{
return value_type!=4&&mantissa;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator std::string() const{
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
if(mantissa==0) return "0";
bool negman = std::signbit(mantissa);
if(std::abs(exponent)>=absolute_rounding_exponent){
int expexp = std::log10(std::abs(exponent));
if(double_exponent&&expexp>=double_exponent){
floating_mantissa_type expman = (floating_mantissa_type)exponent/nonnegative_powers_of_10[expexp];
std::string manstr = omit_mantissa_in_double_exponent?(negman?"-":""):std::to_string(mantissa);
if(manstr.contains('.')) manstr = manstr.substr(0,2+(precision_digits?precision_digits:-1));
std::string expstr = std::to_string(expman);
if(expstr.contains('.')) expstr = expstr.substr(0,std::min(expexp,2+(exponent_digits?exponent_digits:-1)));
return manstr + 'e' + expstr + 'e' + std::to_string(expexp);
}
else{
std::string manstr = std::to_string(mantissa);
if(manstr.contains('.')) manstr = manstr.substr(0,2+(precision_digits?precision_digits:-1));
return manstr + 'e' + std::to_string(exponent);// + '[' + std::to_string(precision_digits) + ',' + std::to_string(2+(precision_digits?precision_digits:-1))+']';
}
}
else{
floating_mantissa_type man = mantissa*(std::signbit(exponent)?nonpositive_powers_of_10:nonnegative_powers_of_10)[std::abs(exponent)];
std::string ret = std::to_string(man);
if(std::abs(man-std::round(man))<nonpositive_powers_of_10[precision_digits])return ret.substr(0,ret.find('.'));
return ret.contains('.')?ret.substr(0,exponent+1+precision_digits):ret;
}
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator++(){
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator++(int){
if(value_type) return (*this);
HyperFloat copy(*this);
++(*this);
mantissaFix();
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator--(){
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::operator--(int){
if(value_type) return (*this);
HyperFloat copy(*this);
--(*this);
mantissaFix();
copy.mantissaFix();
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator+=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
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
integral_exponent_type diff = exponent-val.exponent;
if(diff>=35) return (*this);
if(diff<=-35){
*this = val;
return (*this);
}
floating_mantissa_type multiplier = (diff>=0?HyperFloat::nonnegative_powers_of_10:HyperFloat::nonpositive_powers_of_10)[std::abs(diff)];
mantissa*=multiplier;
mantissa+=val.mantissa;
mantissa/=multiplier;
mantissaFix();
return (*this);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator-=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
return (*this)+=(-val);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator*=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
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
integral_exponent_type before_exponent{exponent};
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator/=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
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
integral_exponent_type before_exponent{exponent};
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator%=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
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
integral_exponent_type diff = exponent-val.exponent;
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator^=(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val){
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
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%(unsigned_integral_exponent_type)2)==HyperFloat((unsigned_integral_exponent_type)1)){
value_type=NEGATIVE_INFINITY_TYPE;
return (*this);
}
if(value_type==NEGATIVE_INFINITY_TYPE&&(val%(unsigned_integral_exponent_type)2)==HyperFloat((unsigned_integral_exponent_type)0)){
value_type=POSITIVE_INFINITY_TYPE;
return (*this);
}
}
floating_mantissa_type newExp = log10()*val.toNumber();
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::operator^=(integral_exponent_type val){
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

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::add(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)+(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::plus(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)+(val);
}



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::subtract(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)-(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::minus(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)-(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::sub(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)-(val);
}



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::multiply(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)*(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::times(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)*(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::prod(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)*(val);
}



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::divided(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)/(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::div(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)/(val);
}



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::pow(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)^(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::exp(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)^(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::exponentiate(const HyperFloat<floating_mantissa_type,integral_exponent_type>& val) const{
return (*this)^(val);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::pow(integral_exponent_type val) const{
return (*this)^(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::exp(integral_exponent_type val) const{
return (*this)^(val);
}
template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::exponentiate(integral_exponent_type val) const{
return (*this)^(val);
}



template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::sqrt() const{
HyperFloat copy(*this);
bool mult_sqrt_10 = copy.exponent&1;
copy.exponent/=2;
copy.mantissa=(mult_sqrt_10?sqrt_10:1)*(std::sqrt(copy.mantissa));
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::cbrt() const{
if(0>mantissa) return -((-*this).cbrt());
const floating_mantissa_type values[3]={1,cbrt_10,cbrt_10_squared};
HyperFloat copy(*this);
int mod3 = copy.exponent%3;
if(0>mod3) mod3+=3;
copy.mantissa = std::cbrtl(copy.mantissa)*values[mod3];
copy.exponent/=3;
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::square() const{
HyperFloat copy(*this);
copy.exponent*=2;
copy.mantissa*=copy.mantissa;
if(copy.mantissa>=10){
copy.mantissa/=10;
copy.exponent++;
}
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::inverse() const{
HyperFloat copy(*this);
if(std::abs(copy.mantissa)==1){copy.exponent*=-1;return copy;}
copy.exponent=-1-copy.exponent;
copy.mantissa=10/copy.mantissa;
copy.mantissaSingleFixNegative();
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>& HyperFloat<floating_mantissa_type,integral_exponent_type>::toInverse(){
if(std::abs(mantissa)==1){exponent*=-1;return (*this);}
exponent=-1-exponent;
mantissa=10/mantissa;
mantissaSingleFixNegative();
return (*this);
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::abs() const{
HyperFloat copy(*this);
if(std::signbit(copy.mantissa)) copy.mantissa*=-1;
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::floor() const{
HyperFloat copy(*this);
if(0.0l>copy) return -((-copy).ceil());
if(copy%(unsigned_integral_exponent_type)1==(unsigned_integral_exponent_type)0) return copy;
copy-=copy%(unsigned_integral_exponent_type)1;
return copy;
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::ceil() const{
HyperFloat copy(*this);
if(0.0l>copy) return -((-copy).floor());
if(copy%(unsigned_integral_exponent_type)1==(unsigned_integral_exponent_type)0) return copy;
copy-=copy%(unsigned_integral_exponent_type)1;
copy++;
return copy; 
}

template<std::floating_point floating_mantissa_type, std::signed_integral integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type> HyperFloat<floating_mantissa_type,integral_exponent_type>::round(short int rounding_type, short int rounding_subtype) const{
if(exponent>=35) return (*this);
if(*this==*this+1) return (*this);
if(exponent<=-35&&rounding_type!=3&&rounding_type!=5) return HyperFloat();
HyperFloat m1 = (*this)%(unsigned_integral_exponent_type)2;
if(m1==0&&rounding_type!=3&&rounding_type!=4) return (*this);
HyperFloat m2 = (*this)%(unsigned_integral_exponent_type)2;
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
for(integral_exponent_type i=1;i<1e8;i++){
b*=i;
}
std::cout << std::chrono::steady_clock::now()-t << std::endl << b << std::endl;
}
*/