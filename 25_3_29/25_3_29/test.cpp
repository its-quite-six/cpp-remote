#define _CRT_SECURE_NO_WARNINGS 1
#include<iostream>
#include<vector>
using namespace std;

class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
		:_year(year)
		, _month(month)
		, _day(day)
	{
		cout << "Date(int year, int month, int day)" << endl;
	}
	Date(const Date& d)
		:_year(d._year)
		, _month(d._month)
		, _day(d._day)
	{
		cout << "Date(const Date& d)" << endl;
	}
	Date(Date&& d)
		:_year(d._day)
		,_month(d._month)
		,_day(d._day)
	{
		cout << "Date(Date&& d)" << endl;
	}
	Date& operator=(const Date& d)
	{
		_year = d._year;
		_month = d._month;
		_day = d._day;
		cout << "Date& operator=(const Date& d)" << endl;
	}
private:
	int _year;
	int _month;
	int _day;
};
//
int main()
{
//	//// C++98?持的
//	//int a1[] = { 1, 2, 3, 4, 5 };
//	//int a2[5] = { 0 };
//	//Point p = { 1, 2 };
//	//// C++11?持的
//	//// 内置类型?持
//	//int x1 = { 2 };
//	//// ?定义类型?持
//	//// 这?本质是?{ 2025, 1, 1}构造?个Date临时对象
//	//// 临时对象再去拷?构造d1，编译器优化后合?为?变成{ 2025, 1, 1}直接构造初始化d1
//		 /*运??下，我们可以验证上?的理论，发现是没调?拷?构造的*/
//	/*	Date d1 = { 2025, 1, 1 };*/
//	//// 这?d2引?的是{ 2024, 7, 25 }构造的临时对象
//	//const Date& d2 = { 2024, 7, 25 };
//	//// 需要注意的是C++98?持单参数时类型转换，也可以不?{}
//	//Date d3 = { 2025 };
//	//Date d4 = 2025;
//
//	//// 可以省略掉=
//	//Point p1{ 1, 2 };
//	//int x2{ 2 };
//	//Date d6{ 2024, 7, 25 };
//	//const Date& d7{ 2024, 7, 25 };
//	// 不?持，只有{}初始化，才能省略=
//	// Date d8 2025;
	/*Date d1 = { 2025, 1, 1 };*/
	Date d1(2025, 1, 1);
	vector<Date> v;
	v.push_back(d1);
	v.push_back(Date(2025, 1, 1));

	return 0;
}

//int main()
//{
//	int& r2 = rr1;
//	return 0;
//}


#include<iostream>
//using namespace std;

//template <class _Ty>
//remove_reference_t<_Ty>&& move(_Ty&& _Arg)
//{ // forward _Arg as movable
//	return static_cast<remove_reference_t<_Ty>&&>(_Arg);
//}
//
//int main()
//{
//	// 左值：可以取地址
//	// 以下的p、b、c、*p、s、s[0]就是常?的左值
//	//int* p = new int(0);
//
//	//const int c = b;
//	//*p = 10;
//	//string s("111111");
//	//s[0] = 'x';
//	
//	//// 左值引?给左值取别名
//	//int& r1 = b;
//	//int*& r2 = p;
//	//int& r3 = *p;
//	//string& r4 = s;
//	//char& r5 = s[0];//	int&& rr1 = 10;
//
//	////// 右值引?给右值取别名
//	//double x = 1.1, y = 2.2;
//	//int&& rr1 = 10;
//	//double&& rr2 = x + y;
//	//double&& rr3 = fmin(x, y);
//	//string&& rr4 = string("11111");
//	//// 左值引?不能直接引?右值，但是const左值引?可以引?右值
//	//const int& rx1 = 10;
//	//const double& rx2 = x + y;
//	//const double& rx3 = fmin(x, y);
//	//const string& rx4 = string("11111");
//	//// 右值引?不能直接引?左值，但是右值引?可以引?move(左值)	
//	//int b = 1;
//	//int* p = &b;
//	//std::string s;
//
//	//int&& rrx1 = move(b);
//	//int*&& rrx2 = move(p);
//	//int&& rrx3 = move(*p);
//	////std::string&& rrx4 = move(s);
//	//std::string&& rrx5 = (std::string&&)s;
//	//// b、r1、rr1都是变量表达式，都是左值
//	//cout << &b << endl;
//	//cout << &r1 << endl;
//	//cout << &rr1 << endl;
//
//	//// 这?要注意的是，rr1的属性是左值，所以不能再被右值引?绑定，除?move?下
//	//int& r6 = r1;
//	//// int&& rrx6 = rr1;
//	//int&& rrx6 = move(rr1);
//	return 0;
//}


//int main()
//{
//	std::string s1 = "Test";
//	// std::string&& r1 = s1; // 错误：不能绑定到左值
//	const std::string& r2 = s1 + s1; // OK：到 const 的左值引?延??存期
//	// r2 += "Test"; // 错误：不能通过到 const 的引?修改
//	std::string&& r3 = s1 + s1; // OK：右值引?延??存期
//	r3 += "Test"; // OK：能通过到? const 的引?修改
//	std::cout << r3 << '\n';
//	return 0;
//}


//#include<iostream>
//using namespace std;
//void f(int& x)
//{
//	std::cout << "左值引用重载 f(" << x << ")\n";
//}
//void f(const int& x)
//{
//	std::cout << "const 的左值引用重载 f(" << x << ")\n";
//}
//void f(int&& x)
//{
//	std::cout << "右值引用重载 f(" << x << ")\n";
//}
//int main()
//{
//	int i = 1;
//	const int ci = 2;
//	f(i); // 调用 f(int&)
//	f(ci); // 调用 f(const int&)
//	f(3); // 调用f(int&&)，如果没有 f(int&&) 重载则会调用 f(const int&)
//	f(std::move(i)); // 调用 f(int&&)
//	// 右值引用变量在用于表达式时是左值
//	int&& x = 1;
//	f(x); // 调用 f(int& x)
//	f(std::move(x)); // 调用 f(int&& x)
//	return 0;
//}


//#include<iostream>
//#include<assert.h>
//#include<string.h>
//#include<algorithm>
//using namespace std;
//
//// 场景1
//int main()
//{
//	bit::string ret = bit::addStrings("11111", "2222");
//	cout << ret.c_str() << endl;
//	return 0;
//}

//// 场景2
//int main()
//{
//	bit::string ret;
//	ret = bit::addStrings("11111", "2222");
//	cout << ret.c_str() << endl;
//	return 0;
//}

//#include<iostream>
//using namespace std;
//
//template<class T>
//void Function(T&& t)
//{
//	int a = 0;
//	T x = a;
//	//x++;
//	cout << &a << endl;
//	cout << &x << endl << endl;
//}
//int main()
//{
//	// 10是右值，推导出T为int，模板实例化为void Function(int&& t)
//	Function(10); // 右值
//	int a;
//	// a是左值，推导出T为int&，引?折叠，模板实例化为void Function(int& t)
//	Function(a); // 左值
//	//// std::move(a)是右值，推导出T为int，模板实例化为void Function(int&& t)
//	//Function(std::move(a)); // 右值
//	//const int b = 8;
//	//// a是左值，推导出T为const int&，引?折叠，模板实例化为void Function(const int&t)
//	//// 所以Function内部会编译报错，x不能++
//	//Function(b); // const 左值
//	//// std::move(b)右值，推导出T为const int，模板实例化为void Function(const int&&t)
//	//// 所以Function内部会编译报错，x不能++
//	//Function(std::move(b)); // const 右值
//	return 0;
//}

//#include<iostream>
//using namespace std;

//template <class _Ty>
//_Ty&& forward(remove_reference_t<_Ty>& _Arg) noexcept
//{ // forward an lvalue as either an lvalue or an rvalue
//	return static_cast<_Ty&&>(_Arg);
//}


//void Fun(int& x) { cout << "左值引用" << endl; }
//void Fun(const int& x) { cout << "const 左值引用" << endl; }
//void Fun(int&& x) { cout << "右值引用" << endl; }
//void Fun(const int&& x) { cout << "const 右值引用" << endl; }
//template<class T>
//void Function(T&& t)
//{
//	/*Fun(t);*/
//	Fun(forward<T>(t));
//}
//int main()
//{
//	// 10是右值，推导出T为int，模板实例化为void Function(int&& t)
//	Function(10); // 右值
//	int a;
//	// a是左值，推导出T为int&，引?折叠，模板实例化为void Function(int& t)
//	Function(a); // 左值
//	// std::move(a)是右值，推导出T为int，模板实例化为void Function(int&& t)
//	Function(std::move(a)); // 右值
//	const int b = 8;
//	// a是左值，推导出T为const int&，引?折叠，模板实例化为void Function(const int& t)
//	Function(b); // const 左值
//	// std::move(b)右值，推导出T为const int，模板实例化为void Function(const int&& t)
//	Function(std::move(b)); // const 右值
//	return 0;
//}
//
//#include<iostream>
//#include<assert.h>
//using namespace std;
//
//
//namespace bit
//{
//	class string
//	{
//	public:
//		typedef char* iterator;
//		typedef const char* const_iterator;
//		iterator begin()
//		{
//			return _str;
//		}
//		iterator end()
//		{
//			return _str + _size;
//		}
//		const_iterator begin() const
//		{
//			return _str;
//		}
//		const_iterator end() const
//		{
//			return _str + _size;
//		}
//		string(const char* str = "")
//			:_size(strlen(str))
//			, _capacity(_size)
//		{
//			cout << "string(char* str)-构造" << endl;
//			_str = new char[_capacity + 1];
//			strcpy(_str, str);
//		}
//		void swap(string& s)
//		{
//			::swap(_str, s._str);
//			::swap(_size, s._size);
//			::swap(_capacity, s._capacity);
//		}
//		string(const string& s)
//			:_str(nullptr)
//		{
//			cout << "string(const string& s) -- 拷贝构造" << endl;
//			reserve(s._capacity);
//			for (auto ch : s)
//			{
//				push_back(ch);
//			}
//		}
//		// 移动构造
//		string(string&& s)
//		{
//			cout << "string(string&& s) -- 移动构造" << endl;
//			swap(s);
//		}
//		string& operator=(const string& s)
//		{
//			cout << "string& operator=(const string& s) -- 拷贝赋值" << endl;
//			if (this != &s)
//			{
//				_str[0] = '\0';
//				_size = 0;
//				reserve(s._capacity);
//				for (auto ch : s)
//				{
//					push_back(ch);
//				}
//			}
//			return *this;
//		}
//		// 移动赋值
//		string& operator=(string&& s)
//		{
//			cout << "string& operator=(string&& s) -- 移动赋值" << endl;
//			swap(s);
//			return *this;
//		}
//		~string()
//		{
//			cout << "~string() -- 析构" << endl;
//			delete[] _str;
//			_str = nullptr;
//		}
//		char& operator[](size_t pos)
//		{
//			assert(pos < _size);
//			return _str[pos];
//		}
//		void reserve(size_t n)
//		{
//			if (n > _capacity)
//			{
//				char* tmp = new char[n + 1];
//				if (_str)
//				{
//					strcpy(tmp, _str);
//					delete[] _str;
//				}
//				_str = tmp;
//				_capacity = n;
//			}
//		}
//		void push_back(char ch)
//		{
//			if (_size >= _capacity)
//			{
//				size_t newcapacity = _capacity == 0 ? 4 : _capacity *
//					2;
//				reserve(newcapacity);
//			}
//			_str[_size] = ch;
//			++_size;
//			_str[_size] = '\0';
//		}
//		string& operator+=(char ch)
//		{
//			push_back(ch);
//			return *this;
//		}
//		const char* c_str() const
//		{
//			return _str;
//		}
//		size_t size() const
//		{
//			return _size;
//		}
//	private:
//		char* _str = nullptr;
//		size_t _size = 0;
//		size_t _capacity = 0;
//	};
//}
//
//
//#include<list>
//#include"List.h"
//
//int main()
//{
//	bit::list<bit::string> lt;
//	//bit::string s1("11111111111");
//	//lt.push_back(s1);
//
//	bit::string s2("33333333333");
//	lt.push_back(move(s2));
//
//	//lt.push_back("22222222222");
//
//	return 0;
//}