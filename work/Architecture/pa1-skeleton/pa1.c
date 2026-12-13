//---------------------------------------------------------
// 
// Project #1: TinyFP Representation
//
// March 22, 2018
//
// Jin-Soo Kim (jinsoo.kim@snu.ac.kr)
// Systems Software Laboratory
// Dept. of Computer Science and Engineering
// Seoul National University
//
//---------------------------------------------------------

#include "pa1.h"
#include <stdio.h>

typedef union _converter{
    int i;
    float f;
}converter;

tinyfp int2tinyfp(int x)    {
    tinyfp rev = 0;
    
    if  (x & 0b10000000000000000000000000000000)    {
        rev = 0b10000000;
        x = 0 - x;
    }
    
    if (x>240)  {
        rev += 0b01111000;
        return rev;
    }
    
    int temp = x & 0b11111111;
    for (int i = 0; i < 8; i++) {
        if ((temp << i) & 0b10000000)  {
            rev += ((14-i) << 3) + (((temp << i) & 0b01110000)>>4);
            i = 10;
        }
    }

	return rev;
}


int tinyfp2int(tinyfp x)    {
    int tiny_int;
    
    if ((x >> 3 & 0b1111) < 7)    {
        tiny_int = 0;
    }
    else if ((x >> 3 & 0b1111) == 15) {
        tiny_int = 0b10000000000000000000000000000000;
    }
    else    {
        tiny_int = (1<< ((x >> 3 & 0b1111) - 7))+((x & 0b111)<<((x >> 3 & 0b1111) - 10));
    }
    
    if ((x>> 7) & 0b1) {
        tiny_int = 0 - tiny_int;
    }

    
    return tiny_int;
}


tinyfp float2tinyfp(float x)    {
    tinyfp rev = 0;
    converter float_tiny;
    int sign = 0;
    int expo = 0;
    int manti = 0;
    

    
    float_tiny.f = x;
    sign = (float_tiny.i >> 31 & 0b1);
    expo = (float_tiny.i >> 23 & 0b11111111) - 118;
    manti = (float_tiny.i >> 20 & 0b111);
    

    if (expo == 137)    {
        rev = 0b01111000 + manti + (sign << 7);
        return rev;
    }
    
    if (expo < 0)    {
        rev = (sign<<7);
        return rev;
    }

    switch (expo)   {
        case 0: case 1:case 2:{
            manti = (0b1 << expo)+(manti >> (3 - expo));
            expo = 0;
            break;
        }


        default:    {
            expo -= 2;
        }
    }
    
    if (float_tiny.f > 240 || float_tiny.f < -240)    {
        rev = 0b01111000 + (sign << 7);
        return rev;
    }
    
    rev = manti + (expo << 3) + (sign << 7);
    return rev;
}


float tinyfp2float(tinyfp x)
{
    converter tiny_float;
    int expo = 0;
    
    if ((x == 0b10000000) || (x == 0)) {
        tiny_float.i = x << 24;
        return tiny_float.f;
    }
    
    expo = ((x & 0b1111000) >> 3);
    
    switch (expo) {
        case 15: {
            expo = 0b11111111;
            break;
        }
        default:    {
            expo += 120;
        }
    }
    
    if (expo == 120)    {
        if ((x & 0b111) == 1)    {
            expo -= 2;
            tiny_float.i = ((x&0b10000000) << 24) + (expo << 23);
        }
        if ((x & 0b111) > 1 && (x&0b111) < 4)    {
            expo -= 2;
            tiny_float.i = ((x&0b10000000) << 24) + (expo << 23) + ((x & 0b111) << 22);
        }
        if ((x & 0b111) > 3 && (x&0b111) < 8)    {
            expo -= 1;
            tiny_float.i = ((x & 0b10000000) << 24) + (expo << 23) + ((x & 0b111) << 21);
        }
            return tiny_float.f;
    }
    
    tiny_float.i = ((x & 0b10000000) << 24) + (expo << 23) + ((x & 0b111) << 20);

    
    
    return tiny_float.f;
}
