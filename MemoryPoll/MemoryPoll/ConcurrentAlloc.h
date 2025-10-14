#pragma once
#include "ThreadCache.h"
#include "PageCache.h"
#include "ObjectPool.h"

static void* ConCurrentAllocate(size_t size)
{
	assert(size > 0);
	if (size > MAX_BYTES)
	{
		size_t alignNum = SizeClass::RoundUp(size); //计算对齐大小
		size_t pageNum = alignNum >> PAGE_SHIFT; //计算出所占页数

		// 小于等于128page 和 大于128page走的都一个地方
		PageCache::GetInstance()->_mutex.lock(); //表锁
		Span* span = PageCache::GetInstance()->NewSpan(pageNum);
		PageCache::GetInstance()->_mutex.unlock(); //表锁

		span->_size = alignNum; //记录对齐数
		void* ptr = (void*)(span->_pageId << PAGE_SHIFT);
		return ptr;
	}
	else
	{
		if (pTLSThreadCache == nullptr)
		{
			static ObjectPool<ThreadCache> objpool;
			pTLSThreadCache = objpool.New();
			//pTLSThreadCache = new ThreadCache;
		}
		//std::cout << "id:" << std::this_thread::get_id()
		//	<< " pTLSThreadCache: " << pTLSThreadCache << std::endl;

		return pTLSThreadCache->Allocate(size);
	}
}

static void ConCurrentFree(void* obj)
{
	assert(obj);
	PageID pageid = (PageID)obj >> PAGE_SHIFT;

	// 暂时加锁
	//PageCache::GetInstance()->_mutex.lock(); 
	//// 访问这不用加锁，读写分离，
	//// 写是在page cache，读是在其他用的地方，是写完了才有用的，不用加锁
	//auto iter = PageCache::GetInstance()->_table.find(pageid);
	//if (iter == PageCache::GetInstance()->_table.end())
	//	assert(false); //不可能没有，断死
	//PageCache::GetInstance()->_mutex.unlock();

	// 基数树：读写不在一个位置 && 写不改变结构 -> 读不用加锁
	void* ret = PageCache::GetInstance()->_table.get(pageid);
	if (ret == nullptr)
		assert(false);


	Span* span = (Span*)ret;
	size_t size = span->_size;

	if (size > MAX_BYTES)
	{
		// 小于等于128page 和 大于128page走的都一个地方
		PageCache::GetInstance()->_mutex.lock();  //表锁
		PageCache::GetInstance()->RecycleOneSpan(span);
		PageCache::GetInstance()->_mutex.unlock();  //表锁
	}
	else
	{
		assert(pTLSThreadCache != nullptr);
		pTLSThreadCache->Deallocate(obj, size);
	}
}