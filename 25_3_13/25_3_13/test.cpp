#include<iostream>
#include<string>
#include<vector>
using namespace std;


//class Person
//{
//public:
//	Person(const char* s)
//		:_name(s)
//	{}
//protected:
//	string _name;
//};
//
//class Student :public Person
//{
//public:
//	Student(const char* s1,const char* s2)
//		:_name(s1)
//		,Person(s2)
//	{}
//private:
//	int _a = 0;
//	string _name;
//};
//
//int main()
//{
//	Student s = Student("a", "b");
//	cout << sizeof(s) << endl;
//
//
//	return 0;
//}

//namespace quiteSix
//{
//	template<class T>
//	class stack :public vector<T>
//	{
//	public:
//		void push(const T& x)
//		{
//			vector<T>::push_back(x);
//		}
//		void pop()
//		{
//			vector<T>::pop_back();
//		}
//		size_t size()
//		{
//			return vector<T>::size();
//		}
//		bool empty()
//		{
//			return vector<T>::empty();
//		}
//		const T& top()
//		{
//			return vector<T>::back();
//		}
//	};
//}
//
//
//
//
//int main()
//{
//	quiteSix::stack<int> st;
//	st.push(1);
//	st.push(2);
//	st.push(3);
//	st.push(4);
//
//	while (!st.empty())
//	{
//		cout << st.top() << endl;
//		st.pop();
//	}
//
//	return 0;
//}

//class Person
//{
//public:
//	Person()
//		:_name("Perter")
//		,_gender("男")
//		,_age(10)
//	{
//		cout << "Person()" << endl;
//	}
//	Person(const Person& p)
//	{
//		cout << "Person(const Person& p)" << endl;
//		_name = p._name;
//		_gender = p._gender;
//		_age = p._age;
//	}
//protected:
//	string _name;
//	string _gender;
//	int _age;
//};
//
//class Student :public Person
//{
//public:
//	Student()
//		:Person()
//		,_No("1")
//	{
//		cout << "Student()" << endl;
//	}
//private:
//	string _No;
//};
//
//int main()
//{
//	Student s;
//	
//	Person p = s;
//	Person* ptr = &s;
//	Person& pp = s;
//
//	return 0;
//}

//class A
//{
//public:
//	void func()
//	{
//		cout << "A::func()" << endl;
//	}
//};
//
//class B :public A
//{
//public:
//	void func(int i)
//	{
//		cout << "B::func(int i)" << endl;
//	}
//};
//
//int main()
//{
//	B bb;
//	bb.func();
//	bb.A::func();
//	return 0;
//}

//class Person
//{
//public:
//	Person(const char* s)
//		:_name(s)
//	{}
//	Person(const Person& p)
//		:_name(p._name)
//	{}
//	const Person& operator=(const Person& p)
//	{
//		_name = p._name;
//		return *this;
//	}
//protected:
//	string _name;
//};
//
//class Student :public Person
//{
//public:
//	Student(const char* s = "Perter",const int num = 10)
//		:Person(s)
//		,_num(num)
//	{}
//	Student(const Student& s)
//		:Person(s)
//		,_num(s._num)
//	{}
//
//	const Student& operator=(const Student& s)
//	{
//		//防止s1=s1这种情况
//		if (this != &s)
//		{
//			Person::operator=(s);
//			_num = s._num;
//		}
//		return *this;
//	}
//private:
//	int _num;
//};
//
//int main()
//{
//	Student s1;
//	Student s2("zhangsan", 12);
//
//	Student s3(s2);
//
//	s1 = s2;
//
//	return 0;
//}

//class B;
//
//class A
//{
//public:
//	friend void print(const A& a, const B& b);
//protected:
//	int _num1;
//};
//
//class B :public A
//{
//public:
//	friend void print(const A& a, const B& b);
//private:
//	int _num2;
//};
//
//void print(const A& a, const B& b)
//{
//	cout << a._num1 << endl;
//	cout << b._num2 << endl;
//}
//
//int main()
//{
//	B b;
//	print(b, b);
//	return 0;
//}

//class A
//{
//public:
//	static int _a;
//};
//int A::_a = 1;
//
//class B :public A
//{
//public:
//	static int _b;
//};
//int B::_b = 2;
//
//int main()
//{
//	B b1;
//	B b2;
//	//父类静态成员也只有一份，不是存在类对象中
//	cout << &(b1._a) << endl;
//	cout << &(b2._a) << endl;
//	cout << endl;
//	//静态成员只存一份，不是存在类对象中
//	cout << &(b1._b) << endl;
//	cout << &(b2._b) << endl;
//	cout << endl;
//	//父类静态成员也可以指定类域访问
//	cout << A::_a << endl;
//	cout << B::_a << endl;
//	return 0;
//}


class Person
{
public:
	string _name; 
};

class Student : virtual public Person
{
protected:
	int _num;
};

class Teacher : virtual public Person
{
protected:
	int _id;
};


class Assistant : public Student, public Teacher
{
protected:
	string _majorCourse; 
};
int main()
{
	Assistant a;
	a._name = "peter";
	return 0;
}