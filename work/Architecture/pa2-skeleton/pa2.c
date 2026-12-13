//---------------------------------------------------------
// 
// Project #2: TinyFP Arithmetic
//
// April 5, 2018
//
// Jin-Soo Kim (jinsoo.kim@snu.ac.kr)
// Systems Software Laboratory
// Dept. of Computer Science and Engineering
// Seoul National University
//
//---------------------------------------------------------

#include "pa2.h"

tinyfp add(tinyfp tf1, tinyfp tf2){
    if (((tf1 & 0b01111111) > 120) || ((tf2 & 0b01111111) > 120))   {   return 0b01111001;}
    
    if  ((tf1 == 0b01111000) && (tf2 == 0b11111000)) {  return 0b01111001;}
    if  ((tf1 == 0b11111000) && (tf2 == 0b01111000)) {  return 0b11111001;}
    if  ((tf1 == 0b01111000) || (tf2 == 0b01111000)) {  return 0b01111000;}
    if  ((tf1 == 0b11111000) || (tf2 == 0b11111000)) {  return 0b11111000;}
    
    int expo1, expo2, manti1, manti2, sign;
    
    sign = 0;
    expo1 = (tf1 & 0b01111000) >> 3;
    expo2 = (tf2 & 0b01111000) >> 3;
    manti1 = (tf1 & 0b00000111);
    manti2 = (tf2 & 0b00000111);
    
    if (expo1)  {
        manti1 += 0b1000;
        manti1 = manti1 << (expo1-1);
    }
    if (expo2)  {
        manti2 += 0b1000;
        manti2 = manti2 << (expo2-1);
    }

    if (tf1 & 0b10000000)    {
        
        manti1 = 0 - manti1;
        
    }
    
    if (tf2 & 0b10000000)    {
        
        manti2 = 0 - manti2;
        
    }
    
    
    manti1 = manti1 + manti2;
    
    
    if (manti1 < 0) {
        sign = 0b10000000;
        manti1 = 0 - manti1;
    }
    
    if (manti1 >= 0b11111000000000000)  {return (sign + 0b1111000); }
    

   if (manti1 < 16)    {
        return (sign + manti1);
    }
    

    
    expo1 = 0;
    
    if (manti1 >= 0b10000000000000)    {
        expo1 = 11;
    }
    else if (manti1 >= 0b1000000000)    {
        expo1 = 7;
    }
    else if (manti1 >= 0b1000000)    {
        expo1 = 4;
    }
    else {expo1 = 1;}
    
    for (int i = 0; i < 3; i++) {
        if ((manti1 >> (expo1 + 2)) >= 0b10)    {
            expo1 += 1;
        }
    }
    
    
    if (((manti1 - (manti1 & (0b1111 << (expo1 - 1)))) > (0b1 << (expo1 - 2))) ||
        ((manti1 & (0b11 << (expo1 - 2))) == (0b11 << (expo1 - 2))))    {
        manti1 += (0b1 << (expo1 - 1));

        if (manti1 & (0b1000 << expo1))  {
            expo1 += 1;
        }
    }
    
    return (sign + (expo1 << 3) + ((manti1 >>(expo1 -1)) & 0b111));
    

    
}

tinyfp mul(tinyfp tf1, tinyfp tf2){
    
    
    if (((tf1 & 0b01111111) > 120) || ((tf2 & 0b01111111) > 120))   {   return 0b01111001;}
    
    if ((((tf1 & 0b01111111) == 120) && ((tf2 & 0b01111111) == 0)) ||
        (((tf1 & 0b01111111) == 0) && ((tf2 & 0b01111111) == 120)))   {   return 0b01111001;}

    
    int expo1, expo2;
    int manti1, manti2, sign;
    
    sign = (tf1 & 0b10000000) == (tf2 & 0b10000000) ? 0 : 0b10000000;
    
    if  (((tf1 & 0b01111111) == 120) || ((tf2 & 0b01111111) == 120))    { return (0b01111000 + sign);}
    


    expo1 = (tf1 & 0b01111000) >> 3;
    expo2 = (tf2 & 0b01111000) >> 3;
    manti1 = (tf1 & 0b00000111);
    manti2 = (tf2 & 0b00000111);
    
    
    if ((expo1+ expo2) < 2)     {return 0;}
    if ((expo1+ expo2) > 22)     {return (0b01111000 + sign);}
    

    if (expo1)  {
        manti1 += 0b1000;
        manti1 = manti1 << (expo1-1);
    }
    if (expo2)  {
        manti2 += 0b1000;
        manti2 = manti2 << (expo2-1);
    }
    manti1 *= manti2;
    
    manti1 = manti1 >>1;
    if (manti1 >= 0b1111100000000000000000000)  { return (0b01111000 + sign);}
    
    if (manti1 <= 128)   {return 0;}
    if (manti1 < 384)   {return (1 + sign);}
    
    if (manti1 < 4096)   {
        if (((manti1 & 0b11111111)  >  128) ||
            ((manti1 & 0b110000000) == 384))   {
            manti1 += 256;
        }
        return sign + (manti1 >> 8);
    }
    
    if (manti1 >= 2097152)    {
        expo1 = 11;
    }
    else if (manti1 >= 131072)    {
        expo1 = 7;
    }
    else if (manti1 >= 16384)    {
        expo1 = 4;
    }
    else {expo1 = 1;}
    
    for (int i = 0; i < 3; i++) {
        if ((manti1 >> (expo1 + 10)) >= 0b10)    {
            expo1 += 1;
        }
    }
    
    if (((manti1 - (manti1 & (0b1111 << (expo1 + 7)))) > (0b1 << (expo1 + 6))) ||
        ((manti1 & (0b11 << (expo1 + 6))) == (0b11 << (expo1 + 6))))    {
        manti1 += (0b1 << (expo1 + 7));
        
        if (manti1 & (0b1 << (expo1 + 11)))  {
            expo1 += 1;
        }
    }
    
    return (sign + (expo1 << 3) + ((manti1 >>(expo1 + 7)) & 0b111));
}

int gt(tinyfp tf1, tinyfp tf2){
    if (((tf1 & 0b01111111) > 120) || ((tf2 & 0b01111111) > 120))   {   return 0;}
    if (((tf1 & 0b01111111) == 0) && ((tf2 & 0b01111111) == 0)) {   return 0;}
    
    if ((tf1 & 0b10000000) == (tf2 & 0b10000000))   {
        switch(tf1 >>7)    {
            case 0 :    { return tf1 > tf2 ? 1 : 0;}
            case 1 :    { return tf2 > tf1 ? 1 : 0;}
        }
    }
    else return (tf1 & 0b10000000) == 0 ? 1 : 0;
    
    return 0;
}

int eq(tinyfp tf1, tinyfp tf2){
    if (((tf1 & 0b01111111) > 120) || ((tf2 & 0b01111111) > 120))   {   return 0;}
    if ( tf1 == tf2 )   {   return 1;}
    if (((tf1 & 0b01111111) == 0) && ((tf2 & 0b01111111) == 0)) {   return 1;}
    else return 0;
}
