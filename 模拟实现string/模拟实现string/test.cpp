#include "string.h"


namespace quiteSix
{
	void test_constructor()
	{
		string s1("hello");
		cout << s1.c_str() << endl;

		string s2 = s1;
		cout << s2.c_str() << endl;

		s1 = s1;
		cout << s1.c_str() << endl;

		string s3;
		s3 = s1;
		cout << s3.c_str() << endl;
	}
	void test_capacity()
	{
		string s1("abcde");
		cout << s1.capacity() << endl;

		s1.reserve(6);
		cout << s1.capacity() << endl;

		s1.reserve(100);
		cout << s1.capacity() << endl;
	}
	void test_modify()
	{
		string s1;

		s1.append("xxxx");
		s1 += "yyyy";

		s1.push_back('a');
		s1.push_back('a');
		s1.push_back('a');
		s1.push_back('a');

		s1 += 'b';
		s1 += 'b';
		s1 += 'b';
		s1 += 'b';

		s1.append("cccc");
		s1 += "dddd";

		cout << s1.c_str() << endl;

		//s1.clear();
		//cout << s1.c_str() << endl;

		string s2("hello");
		cout << s2.c_str() << endl;

		s1.swap(s2);
		cout << "s1:" << s1.c_str() << endl;
		cout << "s2:" << s2.c_str() << endl;

		s1.resize(10,'6');
		cout << s1.c_str() << endl;
	}
	void test_relation()
	{
		string s1("abc");
		string s2("bcd");
		string s3("abc");

		cout << (s1 == s2) << endl;
		cout << (s1 == s3) << endl;
		cout << (s1 < s2) << endl;
		cout << (s1 > s2) << endl;
	}
	void test_other1()
	{
		string s1("hello world");
		cout << s1.c_str() << endl;

		//size_t pos = 0;
		//while (pos<s1.size())
		//{
		//	pos = s1.find('l', pos);
		//	cout << pos << endl;
		//	if (pos == string::npos)
		//	{
		//		break;
		//	}
		//	else
		//	{
		//		++pos;
		//	
		//}
		size_t pos = 0;
		while (pos < s1.size())
		{
			pos = s1.find("lc", pos);
			cout << pos << endl;
			if (pos == string::npos)
			{
				break;
			}
			else
			{
				++pos;
			}
		}
	}
	void test_other2()
	{
		string s1("abcde");
		cout << s1.c_str() << endl;

		//s1.insert(0, '1');
		//s1.insert(0, '2');
		//s1.insert(0, '3');
		//s1.insert(0, '4');

		//s1.insert(0, "5678");
		s1.insert(s1.size() - 1, "910");
		s1.insert(0, "5678");
		cout << s1.c_str() << endl;

		//5678abcd910e
		s1.erase(11,2);
		cout << s1.c_str() << endl;
	}
	void test_other3()
	{
		string s1("hello world");
		cout << s1 << endl;

		cin >> s1;
		cout << s1 << endl;

		string s2;
		cin >> s2;
		cout << s2 << endl;
	}

	void test()
	{
		string s1("hello world");
		cout << s1 << endl;

		//cout << string::npos << endl;

		if (s1 == "hello world")
		{
			cout << "true" << endl;
		}
		else
		{
			cout << "false" << endl;
		}
	}
	void test_copy()
	{
		string s1("hello world");
		string s2 = s1;
		printf("%p\n", s1.c_str());
		printf("%p\n", s2.c_str());
	}
}	

int main()
{
	quiteSix::test_copy();
	return 0;
}