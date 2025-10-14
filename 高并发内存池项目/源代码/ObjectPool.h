#pragma once
#include <cassert>
#include <cstdlib>
#include <Windows.h>
#include "Common.h"


static const size_t MEM_NUM = 128 * 1024;
template<class T>
class ObjectPool
{
public:
	ObjectPool()
		:_memory(nullptr),
		 _freeList(nullptr),
		 _left(0)
	{
	}

	// 申请内存
	T* New()
	{
		T* obj;
		// 1.从自由链表中拿
		if (_freeList == nullptr)
		{
			// 大块内存有可能不是T字节数的倍数 && 空间不足还要继续扩
			if (_left < sizeof(T))
			{
				//_memory = (char*)malloc(MEM_NUM);
				size_t pageNum = MEM_NUM >> PAGE_SHIFT;
				_memory = (char*)SystemAlloc(pageNum);
				if (_memory == nullptr)
				{
					exit(1);
				}
				_left = MEM_NUM;
			}
			// 2.切分大内存块
			// 2.1 T大小可能不足指针大小，不足则补到指针大小
			size_t objSize = sizeof(void*) > sizeof(T) ? sizeof(void*) : sizeof(T);
			obj = (T*)_memory;
			_memory += objSize;
			_left -= objSize;
		}
		else
		{
			// 自由链表中有内存块，直接拿（头删）
			obj = (T*)_freeList;
			// _freeList 前4/8字节（指针大小）存放下一个内存块地址
			_freeList = NextObj(_freeList);
		}

		// 定位new调用构造
		new(obj)T; //new(指针)类型(x,y,m,...);

		return obj;
	}

	//释放内存
	void Delete(T* obj)
	{
		assert(obj);
		// 显式调用析构
		obj->~T();

		// 链表头插
		NextObj(obj) = _freeList;
		_freeList = obj;
	}


	~ObjectPool()
	{
	}
private:
	char* _memory; //大块内存当前起始地址
	void* _freeList; //自由链表，存放被回收的内存块
	size_t _left; //大块内存剩余空间大小
};


//#include <vector>
//#include <ctime>
//#include <iostream>
//
//struct TreeNode
//{
//	int _val;
//	TreeNode* _left;
//	TreeNode* _right;
//	TreeNode()
//		:_val(0)
//		, _left(nullptr)
//		, _right(nullptr)
//	{
//	}
//};
//void TestObjectPool()
//{
//	// 申请释放的轮次
//	const size_t Rounds = 3;
//	// 每轮申请释放多少次
//	const size_t N = 100000;
//
//	std::vector<TreeNode*> v1;
//	v1.reserve(N);
//	size_t begin1 = clock();
//	for (size_t j = 0; j < Rounds; ++j)
//	{
//		for (int i = 0; i < N; ++i)
//		{
//			v1.push_back(new TreeNode);
//		}
//		for (int i = 0; i < N; ++i)
//		{
//			delete v1[i];
//		}
//		v1.clear();
//	}
//	size_t end1 = clock();
//
//	ObjectPool<TreeNode> TNPool;
//	std::vector<TreeNode*> v2;
//	v2.reserve(N);
//	size_t begin2 = clock();
//	for (size_t j = 0; j < Rounds; ++j)
//	{
//		for (int i = 0; i < N; ++i)
//		{
//			v2.push_back(TNPool.New());
//		}
//		for (int i = 0; i < N; ++i)
//		{
//			TNPool.Delete(v2[i]);
//		}
//		v2.clear();
//	}
//	size_t end2 = clock();
//	std::cout << "new cost time:" << end1 - begin1 << std::endl;
//	std::cout << "object pool cost time:" << end2 - begin2 << std::endl;
//}
