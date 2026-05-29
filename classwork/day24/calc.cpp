#include<iostream>
#include<exception>
#include "calc.h"
using namespace std;

int Calculator::addition(int v1,int v2){
    return v1+v2;
}
int Calculator::sub(int v1,int v2){
    return v1-v2;
}
int Calculator::mul(int v1,int v2){
    return v1*v2;
}
float Calculator::division(int v1,int v2){
    if(v2==0)
    throw runtime_error("Divide by zero");
    return v1/v2;
}/*

ar rcs lib<className/filename>.a<className/filename>.o


*/