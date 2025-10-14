#pragma once
#include "Common.h"
#include "ObjectPool.h"
#include <map>
#include "PageMap.h"

// 单例模式page cache
class PageCache
{
public:
	// 暂时饿汉模式
	static inline PageCache* GetInstance()
	{
		return &_ins;
	}

	// 返回一个span对象，pageNum页
	Span* NewSpan(size_t pageNum);

	// 回收一个Span对象
	void RecycleOneSpan(Span* span);

private:
	PageCache()
	{
	}
	PageCache(const PageCache&) = delete;
	PageCache& operator=(const PageCache&) = delete;

private:
	SpanList _spanLists[MAX_PAGE]; //第0号桶空着
	static PageCache _ins;
public:
	std::mutex _mutex; //表锁
	//std::unordered_map<PageID, Span*> _table; //存放pageid和Span*的映射关系
	//std::map<PageID, Span*> _table; //存放pageid和Span*的映射关系
	TCMalloc_PageMap2<32 - PAGE_SHIFT> _table;  //使用基数树优化

	ObjectPool<Span> _objectPool; //对象池，存放span对象，替代new和delete
};
