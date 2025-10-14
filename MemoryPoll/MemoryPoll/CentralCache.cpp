#include "CentralCache.h"
#include "PageCache.h"

// 类内静态成员，类外初始化
CentralCache CentralCache::ins;

// 如果一个Span都没有，从page cache获取
Span* CentralCache::GetOneSpan(SpanList& list, size_t size)
{
	Span* start = list.Begin();
	Span* end = list.End();
	// 遍历spanList，查找freelist不为空的span
	while (start != end)
	{
		if (start->_freeList != nullptr)
		{
			return start;
		}
		start = start->_next;
	}
	// 走到这，说明要么spanList是空的，要么spanList内部没有空闲span了
	// 需要从page cache中获取，
	// 获取多少合适呢？一个就可以了，这一个可以是多页的，不用多个
	//size_t pageNum = 3; //需要算法
	size_t pageNum = SizeClass::NumMovePage(size);


	// 到这里可以解锁，既不影响释放，
	// 又不影响申请（申请卡在page cache表锁那里）
	list._mutex.unlock();
	PageCache::GetInstance()->_mutex.lock(); // page cache表锁
	Span* ret = PageCache::GetInstance()->NewSpan(pageNum);
	//记录对齐数
	ret->_size = size; 
	PageCache::GetInstance()->_mutex.unlock(); //page cache表锁

	assert(ret);
	// 先切分，按size切分内存块
	// 起始虚拟地址 = 页起始编址时偏移 + 页数量*页大小 
	// = 0（平坦模式）+ 当前span起始pageid*页大小
	//char* startAddr = (char*)(ret->_pageId * PAGE_SIZE);
	char* startAddr = (char*)(ret->_pageId << PAGE_SHIFT);

	// 结束虚拟地址 = 起始虚拟地址 + span页数量*页大小
	//char* endAddr = (char*)((ret->_pageId + ret->_num) * PAGE_SIZE);
	char* endAddr = (char*)((ret->_pageId + ret->_num) << PAGE_SHIFT);

	//尾插，记录尾，先切一块出来做尾（一定能切出一块）
	ret->_freeList = startAddr;
	void* tail = ret->_freeList;
	NextObj(tail) = nullptr;
	startAddr += size;

	size_t pieces = 1;  // for debug
	// startAddr endAddr
	while (startAddr < endAddr)
	{
		pieces++;

		// 按size切
		void* obj = startAddr;
		startAddr += size;

		NextObj(tail) = obj; // 尾插
		tail = obj; //迭代 
	}
	NextObj(tail) = nullptr; //尾最后指向nullptr

	// 后插入
	//插入时再上锁，就可以提高切分效率（并行）
	list._mutex.lock();
	list.PushFront(ret);

	return ret;
}

// 取batchNum个内存块，反给上层，上层插入到thread cache对应的桶中（自由链表）
size_t CentralCache::FetchRangeObj(void*& start, void*& end, size_t batchNum, size_t size)
{
	// 计算出对应哈希桶下标
	size_t index = SizeClass::Index(size);
	_spanLists[index]._mutex.lock(); //桶锁

	//获取一个span对象，同时span对象的自由链表上至少有一块内存
	Span* span = GetOneSpan(_spanLists[index], size);

	assert(span);
	assert(span->_freeList);
	// 自由链表有内存块，根据要的batchNum给，如果不够有多少给多少		
	start = end = span->_freeList; //从自由链表头开始截取
	size_t actualNum = 1; // 至少取一个内存块
	for (size_t i = 0; i < batchNum - 1; i++)
	{
		if (NextObj(end) == nullptr) //不够的情况
			break;
		end = NextObj(end);
		actualNum++; // 只要走了一步就要加
	}

	// 特别注意：截取一段，需要断开，并且_freeList要改变
	span->_freeList = NextObj(end);
	NextObj(end) = nullptr; //给end断开来

	span->_usecount += actualNum; // 添加引用计数

	_spanLists[index]._mutex.unlock(); // 注意返回前释放锁
	return actualNum;
}

// index为了标识对象在哪个桶
void CentralCache::RecycleOneObj(void* obj,size_t index)
{
	// 除以页大小，页内偏移会被丢弃，就拿到具体所在页了
	//PageID pageid = (PageID)obj / PAGE_SIZE;
	PageID pageid = (PageID)obj >> PAGE_SHIFT;

	// 暂时加锁
	//PageCache::GetInstance()->_mutex.lock();
	//auto pos = PageCache::GetInstance()->_table.find(pageid);
	//if (pos == PageCache::GetInstance()->_table.end())
	//	assert(false); //已经切好分配出去的内存都没建立好映射，断死
	//PageCache::GetInstance()->_mutex.unlock();
	//Span* span = pos->second;

	// 基数树：读写不在一个位置 && 写不改变结构 -> 读不用加锁
	void* ret = PageCache::GetInstance()->_table.get(pageid);
	if (ret == nullptr)
		assert(false);
	Span* span = (Span*)ret;

	span->_usecount--; //还回来一个，引用计数--

	// 正常还，头插内存块obj
	// new(span->_freeList) obj old(span->_freeList)
	NextObj(obj) = span->_freeList;
	span->_freeList = obj;

	if (span->_usecount == 0)
	{
		// 先不头插内存块，反正也不要了
		span->_freeList = nullptr;
		// 把span从_spanLists中删除
		_spanLists[index].erase(span);

		// 在访问page cache时可以解锁，因为不影响原central cache的桶
		_spanLists[index]._mutex.unlock();
		// 往page cache还Span
		PageCache::GetInstance()->_mutex.lock();  // page cache表锁
		PageCache::GetInstance()->RecycleOneSpan(span);
		PageCache::GetInstance()->_mutex.unlock();  //page cache表锁
		// 要修改了，把锁加回去
		_spanLists[index]._mutex.lock();
	}
}

// 接收thread cache归还的内存块
void CentralCache::ReceiveRangeObj(void* start, size_t index)
{
	_spanLists[index]._mutex.lock(); //桶锁
	while (start != nullptr)
	{
		// 特别注意：需要记录一下start的next
		void* next = NextObj(start);
		RecycleOneObj(start,index);
		// 特别注意：回收之后，start就不能用了
		start = next;
	}
	_spanLists[index]._mutex.unlock(); //桶锁
}