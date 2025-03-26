#include<iostream>
using namespace std;

#include"Mymap.h"
#include"Myset.h"


void test1()
{
	quiteSix::set<int> s;
	//quiteSix::map<int,int> m;

	s.insert(7);
	s.insert(6);
	s.insert(5);
	s.insert(4);
	s.insert(3);
	s.insert(2);
	s.insert(1);

	//for (int i = 8; i < 1000; ++i)
	//{
	//	s.insert(i);
	//}
	//s<int>::iterator it = s.begin();

	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test2()
{
	quiteSix::map<int,int> m;

	//m.insert(7);
	//m.insert(6);
	//m.insert(5);
	//m.insert(4);
	//m.insert(3);
	//m.insert(2);
	//m.insert(1);

	for (int i = 1000; i > 8; --i)
	{
		m.insert({i,i});
	}

	for (auto& e : m)
	{
		cout << e.first << ":" << e.second << endl;
	}
	cout << endl;
}

void test3()
{
	quiteSix::map<int, int> m;
	for (int i = 1000; i > 8; --i)
	{
		m.insert({ i,i });
	}

	typename quiteSix::map<int, int>::iterator it = m.end();
	--it;
	while (it!=m.end())
	{
		cout << it->first << ":" << it->second << endl;
		--it;
	}
	cout << endl;
}

void test4()
{
	quiteSix::map<string, string> m;
	m.insert({ "left","×ó±ß" });
	m.insert({ "right","ÓÒ±ß" });
	m["left"] = "×ó±ß£¬Ê£Óà";

	for (auto& e : m)
	{
		cout << e.first << ":" << e.second << endl;
	}
	cout << endl;
}

void test5()
{
	quiteSix::set<int> s;
	quiteSix::map<int,int> m;

	s.insert(6);
	s.insert(5);
	s.insert(4);
	s.insert(3);
	s.insert(2);
	s.insert(1);

	m.insert({ 6,6 });
	m.insert({ 5,5 });
	m.insert({ 4,4 });
	m.insert({ 3,3 });
	m.insert({ 2,2 });
	m.insert({ 1,1 });

	auto sit = s.begin();

	auto mit = m.begin();
	(*mit).second = 100;

	for (auto& e : m)
	{
		cout << e.first << ":" << e.second << endl;
	}
	cout << endl;
}

int main()
{
	test5();
	return 0;
}


