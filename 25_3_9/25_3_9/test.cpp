#include<iostream>
using namespace std;

template<class T>
bool func(const T& x,const T& y)
{
	return x < y;
}

template<>
bool func<const int*>(const int* const& p1,const int* const& p2)
{
	return *p1 < *p2;
}


int main()
{

	return 0;
}