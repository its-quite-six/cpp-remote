#include "ConcurrentAlloc.h"
#include <thread>
#include <mutex>
#include <Windows.h>
#include <vector>

//std::mutex mtx;
void th1()
{
	for (int i = 0; i < 5; i++)
	{
		//mtx.lock();
		ConCurrentAllocate(5);
		//mtx.unlock();
		//Sleep(1000);
	}
}

void th2()
{
	for (int i = 0; i < 5; i++)
	{
		//mtx.lock();
		ConCurrentAllocate(6);
		//mtx.unlock();
		//Sleep(1000);
	}
}

void Test()
{
	std::thread t1(th1);
	std::thread t2(th2);

	t1.join();
	t2.join();
}

void TestAllocate()
{
	void* p1 = ConCurrentAllocate(1);
	void* p2 = ConCurrentAllocate(2);
	void* p3 = ConCurrentAllocate(3);
	void* p4 = ConCurrentAllocate(4);
	void* p5 = ConCurrentAllocate(5);
	void* p6 = ConCurrentAllocate(6);
	void* p7 = ConCurrentAllocate(7);

	ConCurrentFree(p1);
	ConCurrentFree(p2);
	ConCurrentFree(p3);
	ConCurrentFree(p4);
	ConCurrentFree(p5);
	ConCurrentFree(p6);
	ConCurrentFree(p7);
}

void TestBigAllocate()
{
	void* p1 = ConCurrentAllocate(257 * 1024);
	ConCurrentFree(p1);

	void* p2 = ConCurrentAllocate(129 * 8 * 1024);
	ConCurrentFree(p2);

}


void TestAllocate1()
{
	size_t n = 100000;
	size_t rounds = 5;
	std::vector<void*> v;
	v.reserve(n);

	for (size_t k = 0; k < rounds; k++)
	{
		for (size_t i = 0; i < n; i++)
		{
			v.push_back(ConCurrentAllocate(16));
		}
		for (size_t i = 0; i < n; i++)
		{
			ConCurrentFree(v[i]);
		}
		v.clear();
	}


}





//int main()
//{	
//	//TestBigAllocate();
//	TestAllocate1();
//	//TestAllocate();
//
//
//	return 0;
//}