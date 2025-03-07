#include"vector.h"

namespace quiteSix
{
	void vector_test1()
	{
		vector<int> v;
		v.push_back(1);
		v.push_back(2);
		v.push_back(3);
		v.push_back(4);
		v.push_back(5);

		//v.pop_back();
		//v.pop_back();
		//v.pop_back();

		//v.insert(v.begin(), 666);
		//v.insert(v.begin(), 666);

		//v.insert(v.end(), 100);

		//v.erase(v.end()-1);
		//v.erase(v.begin());

		//v.resize(1);
		v.resize(1, 91);

		for (size_t i = 0; i < v.size(); i++)
		{
			cout << v[i] << " ";
		}
		cout << endl;

		for (auto& ch : v)
		{
			cout << ch << " ";
		}
		cout << endl;
	}
	void vector_test2()
	{
		vector<int> v1;
		v1.push_back(1);
		v1.push_back(2);
		v1.push_back(3);
		v1.push_back(4);
		v1.push_back(5);

		//vector<int> v2 = v1;
		vector<int> v3(10,1);
		v3 = v1;

		vector<int> v2(v3.begin()+1, v3.end()-1);

		for (auto& ch : v1)
		{
			cout << ch << " ";
		}
		cout << endl;

		for (auto& ch : v2)
		{
			cout << ch << " ";
		}
		cout << endl;

		for (auto& ch : v3)
		{
			cout << ch << " ";
		}
		cout << endl;

	}
}

int main()
{
	/*quiteSix::vector_test2();*/
	vector<int> v = { 1,2,3,4,4,5 };
	vector<int>::iterator it = v.begin();
	while (it!=v.end())
	{
		if (*it % 2 == 0)
		{
			v.erase(it);
			cout << *it << endl;
		}
		else
		{
			++it;
		}
	}
	for (auto& ch : v)
	{
		cout << ch << " ";
	}
	cout << endl;
	return 0;
}