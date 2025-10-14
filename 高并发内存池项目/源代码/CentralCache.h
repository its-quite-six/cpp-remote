#pragma once
#include "Common.h"

class CentralCache
{
private:
	// 单例模式
	CentralCache()
	{
	}
	CentralCache(const CentralCache&) = delete;
	CentralCache& operator=(const CentralCache&) = delete;
public:
	// 暂时为饿汉模式
	static inline CentralCache* GetInstance()
	{
		return &ins;
	}
	// 如果一个Span都没有，从page cache获取
	Span* GetOneSpan(SpanList& list, size_t size);
	// 取batchNum个内存块，反给上层，上层插入到thread cache对应的桶中（自由链表）
	size_t FetchRangeObj(void*& start, void*& end, size_t batchNum, size_t size);

	// 接收thread cache归还内存块
	void ReceiveRangeObj(void* start, size_t index);

	// 回收一个内存块
	void RecycleOneObj(void* obj, size_t index);

private:
	SpanList _spanLists[NFREELIST];
	static CentralCache ins;
};