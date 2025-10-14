#include "PageCache.h"

PageCache PageCache::_ins; //静态成员类外初始化


//static bool CheckInTable(PageID pageid, Span* span)
//{
//	auto ret = PageCache::GetInstance()->_table.find(pageid);
//	if (ret == PageCache::GetInstance()->_table.end())
//		return false;
//	if (ret->second != span)
//		return false;
//	return true;
//}

// 返回一个span对象，可能存在多页
Span* PageCache::NewSpan(size_t pageNum)
{
	// 大于128page走这
	if (pageNum > MAX_PAGE - 1)
	{
		//Span* span = new Span;
		Span* span = _objectPool.New();
		void* ptr = SystemAlloc(pageNum); //直接向堆申请
		PageID pageid = (PageID)ptr >> PAGE_SHIFT; 
		span->_pageId = pageid;
		span->_num = pageNum;

		span->_use = true;

		//特别注意：需要添加映射，要保证释放时能找到
		//_table.emplace(span->_pageId, span); 
		_table.set(span->_pageId, span);


		return span;
	}

	assert(pageNum <= MAX_PAGE - 1);
	// 第0号桶空着，pageNum直接映射到pageNum页数量对应的桶
	if (!_spanLists[pageNum].Empty())
	{
		Span* nSpan = _spanLists[pageNum].PopFront();

		assert(nSpan->_num == pageNum);
		if (pageNum > (MAX_BYTES >> PAGE_SHIFT))
		{
			// 大于256KB的，小于等于128page的
			_table.set(nSpan->_pageId, nSpan);
		}
		else
		{
			// nSpan页交给central cache会被切很碎
			// 为了保证每一个内存块都能找到其页，每一页都需要有映射
			for (size_t i = 0; i < nSpan->_num; i++)
			{
				//_table.emplace(nSpan->_pageId + i, nSpan);
				_table.set(nSpan->_pageId + i, nSpan);
			}
		}

		// 返给central cache，use设置为true，在用了，不能被合并
		nSpan->_use = true;

		return  nSpan; //头删一个
	}

	// 先找，找到了进行切分
	size_t n = pageNum;
	for (; n < MAX_PAGE; n++)
	{
		// 找到了，进行切
		if (!(_spanLists[n].Empty()))
			break;
	}
	// 找到了，进行切分
	if (n < MAX_PAGE)
	{
		// 头切出一个pageNum 和 n-pageNum
		Span* nSpan = _spanLists[n].PopFront();
		nSpan->_prev = nSpan->_next = nullptr;

		// 把之前这个页映射全部删了，
		// 之前这个页是大页没有用于切分，只存了首尾两页
		//_table.erase(nSpan->_pageId);
		//_table.erase(nSpan->_pageId + nSpan->_num - 1);
		_table.set(nSpan->_pageId, nullptr);
		_table.set(nSpan->_pageId + nSpan->_num - 1, nullptr);


		// 切分成pageNum个
		nSpan->_num = pageNum;
		
		//Span* leftSpan = new Span; //n-pageNum
		Span* leftSpan = _objectPool.New();
		leftSpan->_pageId = nSpan->_pageId + pageNum;
		leftSpan->_num = n - pageNum;

		// 大于256KB的不会给central cache，只存第一页映射即可
		if (nSpan->_num > (MAX_BYTES >> PAGE_SHIFT))
		{
			//_table.emplace(nSpan->_pageId, nSpan);
			_table.set(nSpan->_pageId, nSpan);

		}
		else
		{
			// nSpan页交给central cache会被切很碎
			// 为了保证每一个内存块都能找到其页，每一页都需要有映射
			for (size_t i = 0; i < nSpan->_num; i++)
			{
				//_table.emplace(nSpan->_pageId + i, nSpan);
				_table.set(nSpan->_pageId + i, nSpan);
			}

		}
		// leftSpan主要是用于合并的，只需要记录头尾两页映射就行了
		//_table.emplace(leftSpan->_pageId, leftSpan);
		//_table.emplace(leftSpan->_pageId + leftSpan->_num - 1, leftSpan);
		_table.set(leftSpan->_pageId, leftSpan);
		_table.set(leftSpan->_pageId + leftSpan->_num - 1, leftSpan);


		// leftSpan头插回其对应位置
		_spanLists[leftSpan->_num].PushFront(leftSpan);


		nSpan->_use = true; //使用状态必须置为true，防止在使用过程中被合并
		return nSpan;
	}
	// 找不到，向系统申请一个128页挂到桶末尾，递归调用，复用找到了切分的逻辑
	void* ptr = SystemAlloc(MAX_PAGE - 1);
	// 根据ptr计算出起始页号
	//PageID pageid = (PageID)ptr / PAGE_SIZE;
	PageID pageid = (PageID)ptr >> PAGE_SHIFT;

	// new一个新的span对象，初始化
	//Span* newSpan = new Span;
	Span* newSpan = _objectPool.New();
	newSpan->_pageId = pageid;
	newSpan->_num = MAX_PAGE - 1;

	// 头插到相应位置
	_spanLists[newSpan->_num].PushFront(newSpan);

	return NewSpan(pageNum); //递归调用一下，复用查找切分的逻辑
}


// 回收一个Span对象
void PageCache::RecycleOneSpan(Span* span)
{
	//assert(span->_num == 3);
	//if (span->_num == 3)
	//{
	//	int x = 0;
	//}
	
	// 回收了Span，其之前建立的映射要删干净
	// 因为要用于合并，最后只能保留首尾两页的映射
	// 如果直接还给堆了，也需要删干净映射
	if (span->_num > (MAX_BYTES >> PAGE_SHIFT))
	{
		// 大于256KB小于128page 和 大于128page的都只存了首页映射，删首页即可
		//_table.erase(span->_pageId);
		_table.set(span->_pageId, nullptr);

	}
	else
	{
		// central cache来的span，每一页都有映射，要删干净
		for (size_t i = 0; i < span->_num; i++)
		{
			//_table.erase(span->_pageId + i);
			_table.set(span->_pageId + i, nullptr);
		}

	}


	// 大于128page，直接还给堆
	if (span->_num > MAX_PAGE - 1)
	{
		void* ptr = (void*)(span->_pageId << PAGE_SHIFT);
		SystemFree(ptr);
		//delete span;
		_objectPool.Delete(span);
		return;
	}

	// 要一直向左合并，直到合并不了
	size_t leftPageId = span->_pageId - 1;
	while (true)
	{
		//auto ret = _table.find(leftPageId);
		void* ret = _table.get(leftPageId);

		// 不存在的内存页，不能合并
		//if (ret == _table.end())
		//	break;
		if (ret == nullptr)
			break;

		Span* cur = (Span*)ret;
		// 还在central cache，不能合并
		if (cur->_use == true)
			break;

		// 超出128page，无法管理，不合并
		if (cur->_num + span->_num > MAX_PAGE - 1)
			break;

		// 存在，且在当前page cache内部，可以合并
		assert(!_spanLists[cur->_num].Empty());

		// 特别注意：需要先从_spanList移除cur
		// 且需要更新leftPageId，让其能一直往前
		_spanLists[cur->_num].erase(cur);
		leftPageId -= cur->_num;

		span->_pageId = cur->_pageId;
		span->_num += cur->_num;
		
		// 差一个删除pageid与cur的映射
		//_table.erase(cur->_pageId);
		//_table.erase(cur->_pageId + cur->_num - 1);
		_table.set(cur->_pageId, nullptr);
		_table.set(cur->_pageId + cur->_num - 1, nullptr);


		//delete cur;
		_objectPool.Delete(cur);
	}

	size_t rightPageId = span->_pageId + span->_num;
	// 向右一直合并，直到合并不了
	while (true)
	{
		//auto ret = _table.find(rightPageId);
		void* ret = _table.get(rightPageId);

		// 不存在的内存页，不能合并
		//if (ret == _table.end())
		//	break;
		if (ret == nullptr)
			break;

		Span* cur = (Span*)ret;
		// 还在central cache，不能合并
		if (cur->_use == true)
			break;

		// 超出128page，无法管理，不合并
		if (cur->_num + span->_num > MAX_PAGE - 1)
			break;

		// 存在，且在当前page cache内部，可以合并
		assert(!_spanLists[cur->_num].Empty());

		// 特别注意：需要先从_spanList移除cur
		_spanLists[cur->_num].erase(cur);
		rightPageId += cur->_num;

		span->_num += cur->_num;

		// 差一个删除pageid与cur的映射
		//_table.erase(cur->_pageId);
		//_table.erase(cur->_pageId + cur->_num - 1);
		_table.set(cur->_pageId, nullptr);
		_table.set(cur->_pageId + cur->_num - 1, nullptr);

		//delete cur;
		_objectPool.Delete(cur);
	}

	// 合并到不能再合并了
	// 链入到对应的桶内，并且建立首尾两页的映射
	_spanLists[span->_num].PushFront(span);
	//_table.emplace(span->_pageId, span);
	//_table.emplace(span->_pageId + span->_num - 1, span);
	_table.set(span->_pageId, span);
	_table.set(span->_pageId + span->_num - 1, span);



	//将span的使用情况设置为false，表示可以合并
	span->_use = false; 
}