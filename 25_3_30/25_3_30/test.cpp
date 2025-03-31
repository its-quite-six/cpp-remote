//#include<iostream>
//using namespace std;
//
//template<class ...Args>
//void func(Args&&... args)
//{
//	cout << sizeof...(args) << endl;
//}
//
//int main()
//{
//	func();
//	func(1);
//	func(1.1, 2.2);
//	return 0;
//}

//#include<iostream>
//#include<string>
//using namespace std;

//void ShowList()
//{
//	cout << endl;
//}
//
//template<class T,class ...Args>
//void ShowList(const T& data,Args... args)
//{
//	cout << data << " ";
//	ShowList(args...);
//}
//
//template<class ...Args>
//void Print(Args... args)
//{
//	ShowList(args...);
//}
//
//int main()
//{
//	Print(1.1, 1, true, "11111");
//	return 0;
//}


//template<class T>
//int getArgs(const T& data)
//{
//	cout << data << " ";
//	return 0;
//}
//
//template<class ...Args>
//void Unpack(Args... args)
//{}
//
//template<class ...Args>
//void Print(Args... args)
//{
//	Unpack(getArgs(args)...);
//}
//
//int main()
//{
//	Print(1.1, 1, true, "11111");
//	return 0;
//}


//int main()
//{
//	list<quiteSix::string> lt;
//	quiteSix::string s("666");
//
//	//传对象，左值
//	lt.push_back(s);
//	lt.emplace_back(s);
//	cout<< endl;
//
//	//传对象，右值
//	lt.push_back(quiteSix::string("888"));
//	lt.emplace_back(quiteSix::string("888"));
//	cout << endl;
//
//
//	//传构造string所需的参数
//	lt.push_back({ "quiteSix" });
//	lt.emplace_back("quiteSix");
//	cout << endl;
//
//
//	return 0;
//}

//#include<list>
//#include"string.h"
//#include"list.h"
//
//int main()
//{
//	quiteSix::list<quiteSix::string> lt;
//	quiteSix::string s("666");
//
//	//传对象，左值
//	lt.push_back(s);
//	lt.emplace_back(s);
//	cout<< endl;
//
//	//传对象，右值
//	lt.push_back(quiteSix::string("888"));
//	lt.emplace_back(quiteSix::string("888"));
//	cout << endl;
//
//	//传构造string所需的参数
//	lt.push_back({ "quiteSix" });
//	lt.emplace_back("quiteSix");
//	cout << endl;
//
//	return 0;
//}

//int main()
//{
//	int a = 1;
//	int b = 2;
//	auto func = [a,&b]
//		{
//			b++;
//			cout << a + b << endl;
//		};
//	func();
//
//	double c = 1.1;
//	double d = 2.2;
//	auto func2 = [&]
//		{
//			a++;
//			b++;
//			cout << a + b << endl;
//		};
//	func2();
//
//	auto func3 = [=,&c]
//		{
//			c++;
//			cout << a + b + c << endl;
//		};
//	func3();
//
//	auto func4 = [&, a]()mutable
//		{
//			a++;
//			cout << a + b + c << endl;
//		};
//
//	return 0;
//}


//#include<iostream>
//using namespace std;


//class Rate
//{
//public:
//	Rate(double rate)
//		: _rate(rate)
//	{}
//	double operator()(double money, int year)
//	{
//		return money * _rate * year;
//	}
//private:
//	double _rate;
//};
//
//int main()
//{
//	double rate = 0.49;
//	// lambda
//	auto r2 = [rate](double money, int year) {
//		return money * rate * year;
//		};
//	// 函数对象
//	Rate r1(rate);
//	r1(10000, 2);
//	r2(10000, 2);
//
//	int n = 10;
//	return 0;
//}


//class Base
//{
//public:
//	virtual void func1()
//	{
//		cout << "Base::func1()" << endl;
//	}
//};
//
//class Derive :public Base
//{
//public:
//	virtual void func1() override
//	{
//		cout << "Derive::fun1()" << endl;
//	}
//};
//
//int main()
//{
//	Derive d;
//	d.func1();
//
//	Base* b = &d;
//	b->func1();
//
//	return 0;
//}


//#include<iostream>
//using namespace std;
//#include<functional>
//
//int f1(int a, int b)
//{
//	return a * b;
//}
//
//struct multi
//{
//	int operator()(int a, int b)
//	{
//		return a * b;
//	}
//};
//
//int main()
//{
//	function<int(int, int)> func1 = f1;
//	cout << func1(1, 2) << endl;
//
//	auto f2 = [](int a, int b)
//		{
//			return a * b;
//		};
//	function<int(int, int)> func2 = f2;
//	cout << func2(1, 2) << endl;
//
//	function<int(int, int)> func3 = multi();
//	cout << func3(1, 2) << endl;
//
//	return 0;
//}



//#include<functional>
//#include<iostream>
//using namespace std;
//
//class Plus
//{
//public:
//	Plus(int n = 10)
//		:_n(n)
//	{}
//	static int plusi(int a, int b)
//	{
//		return a + b;
//	}
//	double plusd(double a, double b)
//	{
//		return (a + b) * _n;
//	}
//private:
//	int _n;
//};
//int main()
//{
//	// 包装静态成员函数
//	// 成员函数要指定类域并且前面加&才能获取地址
//	function<int(int, int)> f4 = &Plus::plusi;
//	cout << f4(1, 1) << endl;
//	// 包装普通成员函数
//	// 普通成员函数还有?个隐含的this指针参数，所以绑定时传对象或者对象的指针过去都可以
//	function<double(Plus*, double, double)> f5 = &Plus::plusd;
//	Plus pd;
//	cout << f5(&pd, 1.1, 1.1) << endl;
//	function<double(Plus, double, double)> f6 = &Plus::plusd;
//	cout << f6(pd, 1.1, 1.1) << endl;
//	cout << f6(pd, 1.1, 1.1) << endl;
//	function<double(Plus&&, double, double)> f7 = &Plus::plusd;
//	cout << f7(move(pd), 1.1, 1.1) << endl;
//	cout << f7(Plus(), 1.1, 1.1) << endl;
//
//	return 0;
//}

#include<iostream>
#include<functional>
using namespace std;

//int sub(int a, int b)
//{
//	return a - b;
//}
//
//int main()
//{
//	auto f = bind(sub, placeholders::_2, placeholders::_1);
//	cout << sub(5, 10) << endl;
//	cout << f(5, 10) << endl;
//	return 0;
//}


class Plus
{
public:
	static int plusi(int a, int b)
	{
		return a + b;
	}
	double plusd(double a, double b)
	{
		return a + b;
	}
};

int main()
{
	// bind?般?于，绑死?些固定参数
	function<double(double, double)> f1 = bind(&Plus::plusd, Plus(), placeholders::_1, placeholders::_2);
	cout << f1(1.1, 1.1) << endl;
	return 0;
}

