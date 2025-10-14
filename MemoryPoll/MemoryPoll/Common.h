#pragma once
#include <iostream>
#include <cassert>
#include <thread>
#include <mutex>
#include <algorithm>
#include <unordered_map>

static const size_t NFREELIST = 208; //thread cache和central cache哈希桶大小
static const size_t MAX_BYTES = 256 * 1024; //thread cache最大字节数256KB
static const size_t MAX_PAGE = 129; //page cache哈希桶大小，给129原因：0号桶空着，为了直接用页数映射下标
static const size_t PAGE_SIZE = 8 * 1024; //页大小
static const size_t PAGE_SHIFT = 13; //页的2进制位数

#ifdef _WIN32
	#include <Windows.h>
#elif
	// linux
#else
#endif // _WIN32

// 直接去堆上按页申请空间
inline static void* SystemAlloc(size_t kpage)
{
#ifdef _WIN32
	void* ptr = VirtualAlloc(0, kpage * (1 << PAGE_SHIFT), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
	// linux下brk mmap等
#endif
	if (ptr == nullptr)
		throw std::bad_alloc();
	return ptr;
}

// 直接去堆上按页释放空间
inline static void SystemFree(void *ptr)
{
#ifdef _WIN32
	bool success = VirtualFree(ptr, 0, MEM_RELEASE);
#else
	// linux下brk mmap等
#endif
	if (!success)
		throw std::bad_alloc();
}

// 特别注意:void*这里返回时要引用返回，因为要修改这个值
static inline void*& NextObj(void* obj)
{
	return *(void**)obj;
}

class FreeList
{
public:
	FreeList() :_freeList(nullptr),_maxSize(1),_size(0)
	{
	}
	void Push(void *obj)
	{
		//assert(_size < 10);

		//头插
		NextObj(obj) = _freeList;
		_freeList = obj;
		_size++;

		//assert(_size < 10);

	}
	// 插入start，end一段区间
	void PushRange(void* start, void* end, size_t actualNum)
	{
		//assert(_size < 10);

		if (_freeList == nullptr)
			_freeList = start;
		else
		{
			// _freeList start end next
			void* next = NextObj(_freeList);
			_freeList = start;
			NextObj(end) = next;
		}
		_size += actualNum;

		//assert(_size < 10);

	}
	void* Pop()
	{
		//assert(_size < 10);

		_size--;

		//assert(_size < 10);

		// 头删
		void* obj = _freeList;
		_freeList = NextObj(obj);
		return obj;	// 不用free，后面有逻辑往central cache还
	}
	// 删除一段区间，给freeList往central cache还内存用
	void PopRange(void*& start, void*& end, size_t size)
	{
		//assert(_size < 10);

		_size -= size;
		start = end = _freeList;
		for (size_t i = 0; i < size - 1; i++) //走size-1次
		{
			end = NextObj(end);
		}
		// _freeList start end NextObj(end)
		_freeList = NextObj(end);

		NextObj(end) = nullptr;

		//assert(_size < 10);

	}

	bool Empty()
	{
		return _freeList == nullptr;
	}
	size_t& MaxSize()
	{
		return _maxSize;
	}
	size_t Size()
	{
		//assert(_size < 10);
		return _size;
	}

	~FreeList()
	{
	}
private:
	void* _freeList;
	size_t _maxSize; //用来central cache要内存个数，最少1个
	size_t _size; //当前自由链表中内存块个数
};


class SizeClass
{
public:
	// 整体控制在最多10%左右的内碎片浪费
	// [1,128]				8byte对齐		freelist[0,16)
	// [128+1,1024]			16byte对齐		freelist[16,72)
	// [1024+1,8*1024]		128byte对齐		freelist[72,128)
	// [8*1024+1,64*1024]	1024byte对齐	freelist[128,184)
	// [64*1024+1,256*1024] 8*1024byte对齐	freelist[184,208)

	// 按照特定对齐数对齐，计算得出对齐大小 
	static inline size_t _RoundUp(size_t size,size_t alignNum)
	{
		//return (size / alignNum + 1) * alignNum;
		return (size + alignNum - 1) & ~(alignNum - 1);
		//return (size + alignNum - 1) & alignNum; //针对alignNum2进制只一个为1
	}
	// 计算对齐大小
	static size_t RoundUp(size_t size)
	{
		if (size <= 128)
		{
			return _RoundUp(size, 8);
		}
		else if (size <= 1024)
		{
			return _RoundUp(size, 16);
		}
		else if (size <= 8 * 1024)
		{
			return _RoundUp(size, 128);
		}
		else if (size <= 64 * 1024)
		{
			return _RoundUp(size, 1024);
		}
		else if (size <= 256 * 1024)
		{
			return _RoundUp(size, 8 * 1024);
		}
		else if (size > 256 * 1024)
		{
			return _RoundUp(size, 8 * 1024);
		}
		assert(false);
		return 0;
	}

	static inline size_t _Index(size_t size, size_t align_shift)
	{
		return ((size + (1 << align_shift) - 1) >> align_shift) - 1;
	}
	// 整体控制在最多10%左右的内碎片浪费
	// [1,128]				8byte对齐		freelist[0,16)
	// [128+1,1024]			16byte对齐		freelist[16,72)
	// [1024+1,8*1024]		128byte对齐		freelist[72,128)
	// [8*1024+1,64*1024]	1024byte对齐	freelist[128,184)
	// [64*1024+1,256*1024] 8*1024byte对齐	freelist[184,208)
	static size_t Index(size_t size) // 根据对齐后的大小，来获取对应哈希桶中下标
	{
		static size_t arr[] = { 16,72,128,184 };
		if (size <= 128)
		{
			return _Index(size, 3);
		}
		else if (size <= 1024)
		{
			return _Index(size - 128, 4) + arr[0]; //起始16+偏移量
		}
		else if (size <= 8 * 1024)
		{
			return _Index(size - 1024, 7) + arr[1];
		}
		else if (size <= 64 * 1024)
		{
			return _Index(size - 8 * 1024, 10) + arr[2];
		}
		else if (size <= 256 * 1024)
		{
			return _Index(size - 64 * 1024, 13) + arr[3];
		}
		else
		{
			assert(false);
			return 0;
		}
	}

	// 根据内存块大小来计算要的内存块数量
	static size_t NumMoveSize(size_t size)
	{
		assert(size > 0);
		// [2, 512]
		int num = (int)(MAX_BYTES / size);
		if (num < 2)
			num = 2;
		if (num > 512)
			num = 512;
		return num;
	}

	// 计算一次向系统获取几个页
	// 单个对象 8byte
	// ...
	// 单个对象 256KB
	static size_t NumMovePage(size_t size)
	{
		size_t num = NumMoveSize(size);
		size_t npage = num * size;

		npage >>= PAGE_SHIFT;
		if (npage == 0)
			npage = 1;

		return npage;
	}

};

#ifdef _WIN64
	typedef unsigned long long PageID;
#elif _WIN32
	typedef unsigned int PageID;
#else
	// linux
#endif // WIN64

struct Span
{
	PageID _pageId = -1; // 页号
	size_t _num = 0;//页数量

	Span* _prev = nullptr;
	Span* _next = nullptr;

	void* _freeList = nullptr; //自由链表
	size_t _usecount = 0; //被申请的个数

	bool _use = false; // 区分Span对象是在central cache 还是在 page cache
	size_t _size = 0;  // 记录对齐数，为了free不用传大小
};
// 双向带头循环链表
class SpanList 
{
public:
	SpanList()
	{
		_head = new Span;
		_head->_prev = _head->_next = _head;
	}
	// 用于GetOneSpan的遍历
	Span* Begin()
	{
		return _head->_next;
	}
	Span* End()
	{
		return _head;
	}

	// 用于GetOneSpan的插入一段区间
	// _head start tail _head->next
	void PushRange(Span* start)
	{
		assert(start);
		Span* tail = start;
		while (tail->_next != nullptr)
		{
			tail = tail->_next;
		}
		tail->_next = _head->_next;
		_head->_next->_prev = tail;

		_head = start;
		start->_prev = _head;
	}

	void PushFront(Span* span)
	{
		assert(span && _head);
		//头插， _head span next
		Span* next = _head->_next;
		_head->_next = span;
		span->_prev = _head;
		span->_next = next;
		next->_prev = span;
	}

	Span* PopFront()
	{
		assert(_head);
		assert(!Empty());
		// 头删，_head erase next
		Span* erase = _head->_next;
		Span* next = erase->_next;
		_head->_next = next;
		next->_prev = _head;
		//返回被删除节点指针,要往下交付到page cache
		return erase; 
	}

	void erase(Span* span)
	{
		assert(!Empty());

		// prev span next
		Span* prev = span->_prev;
		Span* next = span->_next;

		prev->_next = next;
		next->_prev = prev;
	}

	bool Empty()
	{
		return _head->_prev == _head && _head->_next == _head;
	}
private:
	Span* _head;
public:
	std::mutex _mutex;
};