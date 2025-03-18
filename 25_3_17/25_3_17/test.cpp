#include <iostream>
using namespace std;

class A
{
public:
	virtual void print()
	{
		cout << "A::print()" << endl;
	}
	virtual void funcA()
	{
		cout << "A::funcA()" << endl;
	}
private:
	int _a;
};

class B :public A
{
public:
	virtual void print()
	{
		cout << "B::print()" << endl;
	}
	virtual void funcB()
	{
		cout << "B::funcB()" << endl;
	}
private:
	int _b;
};

class C :public B
{
public:
	virtual void print()
	{
		cout << "C::print()" << endl;
	}
	virtual void funcC()
	{
		cout << "C::funcC()" << endl;
	}
private:
	int _c;
};


int main()
{
	C c;
	c.funcB();

	return 0;
}


//class Base {
//public:
//	virtual void func1() { cout << "Base::func1" << endl; }
//	virtual void func2() { cout << "Base::func2" << endl; }
//	void func5() { cout << "Base::func5" << endl; }
//protected:
//	int a = 1;
//};
//class Derive : public Base
//{
//public:
//	// 重写基类的func1
//	virtual void func1() { cout << "Derive::func1" << endl; }
//	virtual void func3() { cout << "Derive::func1" << endl; }
//	void func4() { cout << "Derive::func4" << endl; }
//protected:
//	int b = 2;
//};
//
//int main()
//{
//	int i = 0;
//	static int j = 1;
//	int* p1 = new int;
//	const char* p2 = "xxxxxxxx";
//	printf("栈:%p\n", &i);
//	printf("静态区:%p\n", &j);
//	printf("堆:%p\n", p1);
//	printf("常量区:%p\n", p2);
//	Base b;
//	Derive d;
//	Base* p3 = &b;
//	Derive* p4 = &d;
//	printf("Person虚表地址:%p\n", *(int*)p3);
//	printf("Student虚表地址:%p\n", *(int*)p4);
//	printf("虚函数地址:%p\n", &Base::func1);
//	printf("普通函数地址:%p\n", &Base::func5);
//	return 0;
//}

//class A
//{
//public:
//	virtual void func1()
//	{}
//};
//
//class B
//{
//public:
//	virtual void func2()
//	{}
//};
//
//class C :public A, public B
//{
//public:
//	virtual void func3()
//	{}
//};
//
//typedef void(C::* P)();
//int main()
//{
//	A a;
//	B b;
//	C c;
//	P p = &C::func3;
//	int n = 0;
//	return 0;
//}

//class Person
//{
//public:
//	virtual void func()
//	{
//		cout << "Person::func()" << endl;
//	}
//protected:
//	string _name;
//};
//class Student :public Person
//{
//public:
//	virtual void func()
//	{
//		cout << "Student::func()" << endl;
//	}
//private:
//	int _sid;
//};
//class Teacher :public Person
//{
//public:
//	virtual void func()
//	{
//		cout << "Teacher::func()" << endl;
//	}
//private:
//	int _tid;
//};
//void f(Person* ptr)
//{
//	ptr->func();
//}
//
//int main()
//{
//	Person p;
//	Student s;
//	Teacher t;
//
//	f(&p);
//	f(&s);
//	f(&t);
//	return 0;
//}

//class A
//{
//public:
//	virtual void func() = 0;
//};
//class B :public A
//{
//public:
//	virtual void func()
//	{
//		cout << "B::func()" << endl;
//	}
//};
//
//int main()
//{
//	return 0;
//}


//class A
//{
//public:
//	virtual ~A()
//	{
//		cout << "~A()" << endl;
//	}
//protected:
//	int _a;
//};
//class B :public A
//{
//public:
//	virtual ~B()
//	{
//		delete[] _b;
//		cout << "~B()" << endl;
//	}
//private:
//	int* _b = new int[10];
//};
//
//int main()
//{
//	B* b = new B;
//	A* a = new B;
//
//	delete b;
//	delete a;
//	return 0;
//}


//class Person
//{
//public:
//	virtual void BuyTicket()
//	{}
//};
//
//class Teacher :public Person
//{
//public:
//	virtual void BuyTicket()
//	{
//		cout << "老师，买全票" << endl;
//	}
//};
//
//class Student :public Person
//{
//public:
//	virtual void BuyTicket()
//	{
//		cout << "学生，优惠买票" << endl;
//	}
//};
//
//void Buy(Person& ptr)
//{
//	ptr.BuyTicket();
//}
//
//int main()
//{
//	Student s;
//	Teacher t;
//
//	Buy(s);
//	Buy(t);
//	return 0;
//}

