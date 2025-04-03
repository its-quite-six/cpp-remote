#include<iostream>
using namespace std;

class A
{
protected:
	int _a = 1;
};
class B :virtual public A
{
protected:
	int _b = 2;
};
class C :virtual public A
{
protected:
	int _c = 3;
};
class D :public B, public C
{
private:
	int _d = 4;
};

int main()
{
	D d;
	int n = 10;

	return 0;
}