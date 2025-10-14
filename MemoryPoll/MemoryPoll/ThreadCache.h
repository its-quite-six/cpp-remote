#pragma once
#include "Common.h"
#include "CentralCache.h"

// 线程cache，哈希桶结构
class ThreadCache
{
public:
	void* Allocate(size_t size);
	void Deallocate(void* obj, size_t size);
	// 没有内存块了，向central cache要
	void* FetchFromCentralCache(size_t index, size_t size);
private:
	FreeList _freeLists[NFREELIST];
};

// 线程局部存储，每个线程都有一个ThreadCache
static __declspec(thread) ThreadCache* pTLSThreadCache = nullptr;