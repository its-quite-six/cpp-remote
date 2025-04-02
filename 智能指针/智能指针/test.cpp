#define _CRT_SECURE_NO_WARNINGS 1
//#include<iostream>
//using namespace std;
//
//
//
//double Divide(int a, int b)
//{
//	// 当b == 0时抛出异常
//	if (b == 0)
//	{
//		throw "Divide by zero condition!";
//	}
//	else
//	{
//		return (double)a / (double)b;
//	}
//}
//void Func()
//{
//	// 这?可以看到如果发?除0错误抛出异常，另外下?的array和array2没有得到释放。
//	// 所以这?捕获异常后并不处理异常，异常还是交给外?处理，这?捕获了再重新抛出去。
//	// 但是如果array2new的时候抛异常呢，就还需要套?层捕获释放逻辑，这?更好解决?案
//	// 是智能指针，否则代码太戳了
//	int* array1 = new int[10];
//	int* array2 = new int[10]; // 抛异常呢
//	try
//	{
//		int len, time;
//		cin >> len >> time;
//		cout << Divide(len, time) << endl;
//	}
//	catch (...)
//	{
//		cout << "delete []" << array1 << endl;
//		cout << "delete []" << array2 << endl;
//		delete[] array1;
//		delete[] array2;
//		throw; // 异常重新抛出，捕获到什么抛出什么
//	}
//	// ...
//	cout << "delete []" << array1 << endl;
//	delete[] array1;
//	cout << "delete []" << array2 << endl;
//	delete[] array2;
//}
//int main()
//{
//	try
//	{
//		Func();
//	}
//	catch (const char* errmsg)
//	{
//		cout << errmsg << endl;
//	}
//	catch (const exception& e)
//	{
//		cout << e.what() << endl;
//	}
//	catch (...)
//	{
//		cout << "未知异常" << endl;
//	}
//	return 0;
//}


//#include<iostream>
//#include<memory>
//using namespace std;
//
//int main()
//{
//	auto_ptr<int> ap1(new int[10]);
//	auto_ptr<int> ap2(ap1);
//
//	unique_ptr<int> up1(new int[10]);
//	//unique_ptr<int> up2 = up1;
//	unique_ptr<int> up3(move(up1));
//
//
//	shared_ptr<int> sp1(new int[10]);
//	shared_ptr<int> sp2(sp1);
//	shared_ptr<int> sp3(move(sp1));
//
//	int n = 10;
//
//	return 0;
//}

//#include<iostream>
//#include<functional>
//using namespace std;
//
//class Date
//{
//public:
//	Date(int year = 1970, int month = 1, int day = 1)
//		:_year(year)
//		,_month(month)
//		,_day(day)
//	{
//		cout << "Date(int year = 1970, int month = 1, int day = 1)" << endl;
//	}
//
//	Date(const Date& d)
//		:_year(d._year)
//		,_month(d._month)
//		,_day(d._day)
//	{
//		cout << "Date(const Date& d)" << endl;
//	}
//
//	Date& operator=(const Date& d)
//	{
//		cout << "Date& operator=(const Date& d)" << endl;
//		_year = d._day;
//		_month = d._month;
//		_day = d._day;
//	}
//
//	~Date()
//	{
//		cout << "~Date()" << endl;
//	}
//private:
//	int _year;
//	int _month;
//	int _day;
//};
//
//
//namespace quiteSix
//{
//	template<class T>
//	class shared_ptr
//	{
//	public:
//		shared_ptr(T* ptr)
//			:_ptr(ptr)
//			,_pcount(new int(1))
//		{}
//
//		shared_ptr(T* ptr,function<void(T*)> del)
//			:_ptr(ptr)
//			,_pcount(new int(1))
//			,_del(del)
//		{}
//
//		//拷贝构造
//		shared_ptr(const shared_ptr& sp)
//			:_ptr(sp._ptr)
//			, _pcount(sp._pcount)
//		{
//			++(*_pcount);
//		}
//
//		//拷贝赋值
//		//两种特殊情况
//		//1.sp1 = sp1
//		//2.shared_ptr sp2(sp1);
//		//sp2 = sp1;
//		//正常情况
//		//sp3 = sp1
//		shared_ptr& operator=(const shared_ptr& sp)
//		{
//			//资源相同判断
//			if (_ptr != sp._ptr)
//			{
//				if (--(*_pcount) == 0)
//				{
//					_del(_ptr);
//					delete _pcount;
//				}
//				_ptr = sp._ptr;
//				_pcount = sp._pcount;
//				++(*_pcount);
//			}
//			return *this;
//		}
//
//		~shared_ptr()
//		{
//			if (--(*_pcount) == 0)
//			{
//				_del(_ptr);
//				delete _pcount;
//			}
//		}
//
//		T& operator*()
//		{
//			return *_ptr;
//		}
//		T* operator->()
//		{
//			return _ptr;
//		}
//		T& operator[](const size_t pos)
//		{
//			return _ptr[pos];
//		}
//	private:
//		T* _ptr;
//		int* _pcount;
//		//删除器，默认delete
//		function<void(T*)> _del = [](T* ptr) {delete ptr; };
//	};
//}
//
//struct Fclose
//{
//	void operator()(FILE* ptr)
//	{
//		cout << "fclose()" << endl;
//		fclose(ptr);
//	}
//};
//
//int main()
//{
//	//quiteSix::shared_ptr<int> sp1(new int);
//	//quiteSix::shared_ptr<int> sp2(sp1);
//	//sp2 = sp1;
//	//quiteSix::shared_ptr<Date> sp1(new Date);
//	//quiteSix::shared_ptr<FILE> sp2(fopen("test.cpp", "r"), Fclose());
//
//	auto fcloseFunc = [](FILE* ptr) {fclose(ptr); };
//	unique_ptr<FILE, decltype(fcloseFunc)> up1(fopen("test.cpp", "r"),fcloseFunc);
//
//	int n = 10;
//	return 0;
//}

//#include<iostream>
//using namespace std;
//
//
//struct ListNode
//{
//	int _data;
//	std::weak_ptr<ListNode> _next;
//	std::weak_ptr<ListNode> _prev;
//	// 这?改成weak_ptr，当n1->_next = n2;绑定shared_ptr时
//	// 不增加n2的引?计数，不参与资源释放的管理，就不会形成循环引?了
//	/*std::weak_ptr<ListNode> _next;
//	std::weak_ptr<ListNode> _prev;*/
//	~ListNode()
//	{
//		cout << "~ListNode()" << endl;
//	}
//};
//int main()
//{
//	// 循环引? -- 内存泄露
//	std::shared_ptr<ListNode> n1(new ListNode);
//	std::shared_ptr<ListNode> n2(new ListNode);
//	cout << n1.use_count() << endl;
//	cout << n2.use_count() << endl;
//	n1->_next = n2;
//	n2->_prev = n1;
//	cout << n1.use_count() << endl;
//	cout << n2.use_count() << endl;
//	// weak_ptr不?持管理资源，不?持RAII
//	// weak_ptr是专?绑定shared_ptr，不增加他的引?计数，作为?些场景的辅助管理
//	//std::weak_ptr<ListNode> wp(new ListNode);
//	return 0;
//}

//#include<iostream>
//#include<memory>
//using namespace std;
//
//int main()
//{
//	std::shared_ptr<string> sp1(new string("111111"));
//	std::shared_ptr<string> sp2(sp1);
//	std::weak_ptr<string> wp = sp1;
//	//cout << wp.expired() << endl;
//	//cout << wp.use_count() << endl;
//	// sp1和sp2都指向了其他资源，则weak_ptr就过期了
//	sp1 = make_shared<string>("222222");
//	//cout << wp.expired() << endl;
//	//cout << wp.use_count() << endl;
//	sp2 = make_shared<string>("333333");
//	//cout << wp.expired() << endl;
//	//cout << wp.use_count() << endl;
//	wp = sp1;
//	//std::shared_ptr<string> sp3 = wp.lock();
//	auto sp3 = wp.lock();
//	cout << wp.expired() << endl;
//	cout << wp.use_count() << endl;
//	*sp3 += "###";
//	cout << *sp1 << endl;
//	return 0;
//}