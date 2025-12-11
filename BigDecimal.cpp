#include "BigDecimal.hpp"
#include <cmath>
#include <compare>
#include <cstdlib>

constinit unsigned char POSITIVE_INFINITY_TYPE{1}, NEGATIVE_INFINITY_TYPE{2}, NAN_TYPE{4};

void BigDecimal::mantissaFix(){
if(value_type) return;
if(mantissa==0.0l) return;
if(abs(mantissa)>=10){
int l = log10(abs(mantissa));
mantissa/=pow(10,l);
exponent+=l;
if(exponent<0){
value_type=1+signbit(mantissa);
mantissa=0;
exponent=0;
};
return;
}
else if(abs(mantissa)<1){
int l = -log10(abs(mantissa));
mantissa*=pow(10,l);
exponent-=l;
if(exponent>0){
mantissa=0;
exponent=0;
};
return;
}
return;
}

BigDecimal::BigDecimal():mantissa(0),exponent(0){};
BigDecimal::BigDecimal(unsigned long long int value):mantissa(value),exponent(0){
mantissaFix();
}

BigDecimal::BigDecimal(long long int value):mantissa(value),exponent(0){
mantissaFix();
}

BigDecimal::BigDecimal(long double value):mantissa(value),exponent(0){
mantissaFix();
}

BigDecimal::BigDecimal(long double mantissa, long long int exponent): mantissa(mantissa),exponent(exponent){
mantissaFix();
}

BigDecimal::BigDecimal(long double mantissa, unsigned long long int exponent): mantissa(mantissa),exponent(exponent){
if(exponent<0){
mantissa=0;
exponent=0;
value_type=POSITIVE_INFINITY_TYPE;
}
mantissaFix();
}

BigDecimal::BigDecimal(const BigDecimal& copied){
exponent=copied.exponent;
mantissa=copied.mantissa;
mantissaFix();
}

BigDecimal BigDecimal::operator-() const{
if(value_type){
if(value_type==4) return BigDecimal(*this);
return BigDecimal(static_cast<unsigned char>(3-value_type));
}
BigDecimal copy(*this);
copy.mantissa=-copy.mantissa;
return copy;
}

BigDecimal BigDecimal::operator+(const BigDecimal& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return BigDecimal(static_cast<unsigned char>(4));
if(!value_type) return BigDecimal(val.value_type);
if(!val.value_type) return BigDecimal(value_type);
//both are non-0 now
if(!(value_type&val.value_type)) return BigDecimal(static_cast<unsigned char>(4));
return BigDecimal(value_type);
}
long long int diff = exponent-val.exponent;
BigDecimal copy(*this);
if(diff>20) return copy;
if(diff<-20) return val;
copy.mantissa*=pow(10,diff);
copy.mantissa+=val.mantissa;
copy.mantissa/=pow(10,diff);
copy.mantissaFix();
return copy;
}

BigDecimal BigDecimal::operator-(const BigDecimal& val) const{
return (*this)+(-val);
}

BigDecimal BigDecimal::operator*(const BigDecimal& val) const{
if(value_type||val.value_type){
if((value_type|val.value_type)&4) return BigDecimal(static_cast<unsigned char>(4));
return BigDecimal(static_cast<unsigned char>(1+(value_type+val.value_type)%2/*¹*/));
}
BigDecimal copy(*this);
bool sametype = (signbit(copy.exponent)==signbit(val.exponent)); 
// if sametype then signbit(exponent)==signbit(copy's end exponent) must be true, else there's been an under/overflow
copy.mantissa*=val.mantissa; 
copy.exponent+=val.exponent;
if(sametype){
if(signbit(exponent)&&!signbit(copy.exponent)){
copy.mantissa = 0;
copy.exponent = 0;
copy.value_type = 2+signbit(copy.mantissa);
return copy;
}
if(!signbit(exponent)&&signbit(copy.exponent)){
copy.mantissa=0;
copy.exponent=0;
}
}
copy.mantissaFix();
return copy;
}

BigDecimal BigDecimal::operator/(const BigDecimal& val) const{
if(value_type||val.value_type){
if(value_type!=0&&val.value_type!=0) return BigDecimal(static_cast<unsigned char>(4));
if(value_type==0) return BigDecimal(0.0l);
if(val.value_type==0) return BigDecimal(value_type);
}
if(val.mantissa==0) return BigDecimal(static_cast<unsigned char>(4)); 
BigDecimal copy(*this);
bool sametype = (signbit(copy.exponent)==signbit(val.exponent));
copy.mantissa/=val.mantissa;
copy.exponent-=val.exponent;
if(!sametype){
if(signbit(exponent)&&copy.exponent<0){
copy.mantissa=0;
copy.exponent=0;
} 
}

copy.mantissaFix();
return copy;
}

std::partial_ordering BigDecimal::operator<=>(BigDecimal& val) const{

if(value_type||val.value_type){
if((value_type|val.value_type)&4) return std::partial_ordering::unordered;
if(value_type==val.value_type) return std::partial_ordering::unordered;
if(value_type==1||val.value_type==2) return std::partial_ordering::greater;
if(value_type==2||val.value_type==1) return std::partial_ordering::less;
}
//incredible math hacking
int signthis = (mantissa>0)-(mantissa<0);
int signval  = (val.mantissa>0)-(val.mantissa<0);
if(signthis>signval) return std::partial_ordering::greater;
if(signval>signthis) return std::partial_ordering::less;
//their signs must be equal
if(mantissa==0) return std::partial_ordering::equivalent;
return (static_cast<long double>(exponent)-(1/mantissa))<=>(static_cast<long double>(val.exponent)-(1/val.mantissa));
// if(signbit(mantissa))
// return exponent==val.exponent? mantissa<=>val.mantissa : exponent<=>val.exponent;
}



BigDecimal BigDecimal::add(BigDecimal& val) const{
return (*this)+(val);
}
BigDecimal BigDecimal::plus(BigDecimal& val) const{
return (*this)+(val);
}



BigDecimal BigDecimal::subtract(BigDecimal& val) const{
return (*this)-(val);
}
BigDecimal BigDecimal::minus(BigDecimal& val) const{
return (*this)-(val);
}
BigDecimal BigDecimal::sub(BigDecimal& val) const{
return (*this)-(val);
}



BigDecimal BigDecimal::multiply(BigDecimal& val) const{
return (*this)*(val);
}
BigDecimal BigDecimal::times(BigDecimal& val) const{
return (*this)*(val);
}
BigDecimal BigDecimal::prod(BigDecimal& val) const{
return (*this)*(val);
}


/*¹*/
// explanation for this weird magic:
// if both are of different types, this will resunt on a 1.
// if both are of the same type, this will result on a 0.
// then, you add it to 1, 1+1=2->negative, 1+0=1->postitive