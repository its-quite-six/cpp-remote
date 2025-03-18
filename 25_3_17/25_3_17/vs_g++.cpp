//#include<iostream>
//#include<vector>
//using namespace std;
//
//void test_vector_erase()
//{
//	vector<int> v;
//	const int n = 10;
//	for (size_t i = 0; i < n; i++)
//	{
//		v.push_back(i);
//	}
//	vector<int>::iterator it = v.begin();
//	v.erase(it);
//	v.erase(it);
//	for (auto ch : v)
//	{
//		cout << ch << " ";
//	}
//	cout << endl;
//}
//
//int main()
//{
//	test_vector_erase();
//	return 0;
//}


//void test_vector_reserve()
//{
//	vector<int> v(20, 1);
//	v.reserve(21);
//	cout << "v.reserve(21)" << endl;
//	cout << "size:" << v.size() << " capacity:"<<v.capacity() << endl;
//
//	v.reserve(15);
//	cout << "v.reserve(15)" << endl;
//	cout << "size:" << v.size() << " capacity:" << v.capacity() << endl;
//
//	v.reserve(20);
//	cout << "v.reserve(20)" << endl;
//	cout << "size:" << v.size() << " capacity:" << v.capacity() << endl;
//
//	v.reserve(100);
//	cout << "v.reserve(100)" << endl;
//	cout << "size:" << v.size() << " capacity:" << v.capacity() << endl;
//}
//
//int main()
//{
//	test_vector_reserve();
//	return 0;
//}