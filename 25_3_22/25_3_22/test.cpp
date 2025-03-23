#include<iostream>
#include<map>
using namespace std;

void test_map1()
{
	map<string, string> m({ {"sort","排序"},{"left","左边"} });
	//多参数的隐式类型转换,C++11
	// "right","右边"隐式类型转换成string
	//{string,string}隐式类型转换成pair<const string,string>
	m.insert({ "right","右边" });
	//利用make_pair创建一个pair<const string,string>的匿名对象
	m.insert(make_pair("right", "右边"));
}

void test_map2()
{
	map<string, string> m({ {"sort","排序"},{"left","左边"} });
	map<string, string>::iterator it = m.begin();
	while (it != m.end())
	{
		//注意it所指向的对象是一个pair结构的，不能直接解引用访问
		cout << it->first << ":" << it->second << endl;
		++it;
	}
	cout << endl;
}

void test_map3()
{
	map<string, string> m({ {"sort","排序"},{"left","左边"} });
	//insert一个已经存在的key，不会做任何修改
	m.insert({ "left","剩余" });
	for (const auto& ch : m)
	{
		cout << ch.first << ":" << ch.second << endl;
	}
	cout << endl;
}

void test_map4()
{
	// 利用find和iterator修改功能，统计水果出现的次数
	string arr[] = { "苹果", "西瓜", "苹果", "西瓜", "苹果", "苹果", "西瓜",
	"苹果", "香蕉", "苹果", "香蕉" };
	map<string, int> m;
	//插入数据
	for (const string& s : arr)
	{
		m.insert({ s,0 });
	}
	map<string, int>::iterator it;
	//再次遍历一遍arr
	// 用find查找对应key位置的迭代器，使value++
	for (const string& s : arr)
	{
		it = m.find(s);
		it->second++;
	}
	for (const auto& ch : m)
	{
		cout << ch.first << ":" << ch.second << endl;
	}
	cout << endl;
}

void test_map5()
{
	string arr[] = { "苹果", "西瓜", "苹果", "西瓜", "苹果", "苹果", "西瓜",
	"苹果", "香蕉", "苹果", "香蕉" };
	map<string, int> m;
	//operator[]有插入，查找，修改三种功能
	//key不存在，插入数据，返回value的引用，修改数据
	//key存在，根据key查找，返回value的引用，修改数据
	for (const string& s : arr)
	{
		m[s]++;
	}
	for (const auto& ch : m)
	{
		cout << ch.first << ":" << ch.second << endl;
	}
	cout << endl;
}

void test_mutimap1()
{
	multimap<string, string> m({ {"sort","排序"},{"left","左边"} });
	m.insert({ "left","剩余" });
	for (const auto& s : m)
	{
		cout << s.first << ":" << s.second << endl;
	}
	cout << endl;
	m.erase("left");
	for (const auto& s : m)
	{
		cout << s.first << ":" << s.second << endl;
	}
	cout << endl;
	auto p = m.equal_range("left");
}


int main()
{
	test_mutimap1();
	return 0;
}