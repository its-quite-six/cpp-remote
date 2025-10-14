#include "ThreadCache.h"

// 从central cache中获取内存块插入到自由链表中
void* ThreadCache::FetchFromCentralCache(size_t index, size_t size)
{
	size_t batchNum = min(SizeClass::NumMoveSize(size), _freeLists[index].MaxSize());
	if (batchNum == _freeLists[index].MaxSize())
	{
		_freeLists[index].MaxSize()++; //类似拥塞控制，++可以替换改多一点
	}
	//size_t batchNum = 2;

	void* start = nullptr;
	void* end = nullptr;
	size_t actualNum = CentralCache::GetInstance()->FetchRangeObj(start, end, batchNum, size);

	assert(actualNum > 0);
	if (actualNum == 1) //只有一个元素
	{
		return start;
	}
	else
	{
		_freeLists[index].PushRange(NextObj(start), end, actualNum - 1);
		return start;
	}
}

void* ThreadCache::Allocate(size_t size)
{
	// 1.计算对齐大小
	size_t alignNum = SizeClass::RoundUp(size);
	// 2.获取要用来分配内存块的桶下标
	size_t index = SizeClass::Index(alignNum);

	void* obj;
	if (!_freeLists[index].Empty())
	{
		// 不为空从桶中取
		obj = _freeLists[index].Pop();
	}
	else
	{
		// 为空向central cache申请
		obj = FetchFromCentralCache(index, alignNum);
	}
	NextObj(obj) = nullptr; 
	return obj;
}

void ThreadCache::Deallocate(void* obj, size_t size)
{
	// 1.计算对齐大小
	size_t alignNum = SizeClass::RoundUp(size);
	// 2.获取要用来分配内存块的桶下标
	size_t index = SizeClass::Index(alignNum);

	_freeLists[index].Push(obj); // 插入到_freeList中

	// 大于等于
	//if (_freeLists[index].Size() == 8)
	//_freeLists[index].PopRange(start, end, 8);
	if (_freeLists[index].Size() >= _freeLists[index].MaxSize())
	{
		// 向central cache归还 _freeList[index].MaxSize()个内存块
		void* start = nullptr;
		void* end = nullptr;
		_freeLists[index].PopRange(start, end, _freeLists[index].Size());
		CentralCache::GetInstance()->ReceiveRangeObj(start, index);
	}
}

