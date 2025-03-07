#pragma once
#include<iostream>
#include<algorithm>
#include<assert.h>
using namespace std;

//namespace quiteSix
//{
//	template<class T>
//	class vector
//	{
//	public:
//		typedef T* iterator;
//
//		//C++11，强制生成默认构造
//		vector() = default;
//
//		~vector()
//		{
//			delete[] _start;
//			_start = _finish = _end_of_storage = nullptr;
//		}
//
//		size_t size()
//		{
//			return _finish - _start;
//		}
//		size_t capacity()
//		{
//			return _end_of_storage - _start;
//		}
//
//		void reserve(size_t n)
//		{
//			if (n > capacity())
//			{
//				size_t old_size = size();
//				T* tmp = new T[n];
//				//拷贝数据，用赋值重载实现深拷贝
//				for (size_t i = 0; i < old_size(); i++)
//				{
//					tmp[i] = _start[i];
//				}
//				delete[] _start;
//				_start = tmp;
//				_finish = tmp + old_size;
//				_end_of_storage = tmp + n;
//			}
//		}
//
//		void push_back(const T& x)
//		{
//			//扩容
//			if (_finish == _end_of_storage)
//			{
//				reserve(capacity() == 0 ? 4 : 2 * capacity);
//			}
//			//赋值重载，内存开辟时对象就创建好了
//			*_finish = x;
//			++_finish;
//		}
//	private:
//		iterator _start = nullptr;
//		iterator _finish = nullptr;
//		iterator _end_of_storage = nullptr;
//	};
//}


namespace quiteSix
{
    template<class T>
    class vector
    {
    public:
        // Vector的迭代器是一个原生指针
        typedef T* iterator;
        typedef const T* const_iterator;
        iterator begin()
        {
            return _start;
        }
        iterator end()
        {
            return _finish;
        }
        const_iterator cbegin() const
        {
            return _start;
        }
        const_iterator cend() const
        {
            return _finish;
        }
        // construct and destroy
        //强制生成一个默认构造，C++11
        vector()
        {}
        //用n个T对象初始化
        vector(int n, const T& value = T())
        {
            //创建n个T对象，调用默认构造
            T* tmp = new T[n];
            //赋值
            for (size_t i = 0; i < (unsigned)n; i++)
            {
                tmp[i] = value;
            }
            _start = tmp;
            _finish = _end_of_storage = tmp + n;
        }


        //这个和用n个T对象初始化冲突
        //解决：将vector(size_t n,const T& value=T())改为
        //int n
        template<class InputIterator>
        vector(InputIterator first, InputIterator last)
        {
            while (first!=last)
            {
                push_back(*first);
                ++first;
            }
        }

        vector(const vector<T>& v)
        {
            T* tmp = new T[v.size()];
            for (size_t i = 0; i < v.size(); ++i)
            {
                tmp[i] = v[i];
            }
            _start = tmp;
            _finish = tmp + v.size();
            _end_of_storage = tmp + v.size();
        }
        vector<T>& operator= (vector<T> v)
        {
            swap(v);
            return *this;
        }
        ~vector()
        {
            delete[] _start;
            _start = _finish = _end_of_storage = nullptr;
        }

        // capacity
        size_t size() const
        {
            return _finish - _start;
        }

        size_t capacity() const
        {
            return _end_of_storage - _start;
        }

        void reserve(size_t n)
        {
            if (n > capacity())
            {
                size_t old_size = size();
                T* tmp = new T[n];
                for (size_t i = 0; i < old_size; ++i)
                {
                    tmp[i] = _start[i];
                }
                delete[] _start;
                _start = tmp;
                //需要提前记录，因为_start已经改变了，
                // _finish-_start结果有问题
                _finish = tmp + old_size;
                _end_of_storage = tmp + n;
            }
        }

        void resize(size_t n, const T& value = T())
        {
            assert(n >= 0);
            //防止else处，size()插入后就变化了
            size_t old_size = size();
            if (n <= old_size)
            {
                _finish -= old_size - n;
            }
            else
            {
                for (size_t i = 0; i < n - old_size; ++i)
                {
                    push_back(value);
                }
            }
        }

        ///////////////access///////////////////////////////
        T& operator[](size_t pos)
        {
            return _start[pos];
        }

        const T& operator[](size_t pos)const
        {
            return _start[pos];
        }


        ///////////////modify/////////////////////////////
        void push_back(const T& x)
        {
            //扩容
            if (_finish == _end_of_storage)
            {
                reserve(capacity() == 0 ? 4 : 2 * capacity());
            }
            *_finish = x;
            ++_finish;
        }
        void pop_back()
        {
            assert(size() > 0);
            --_finish;
        }
        void swap(vector<T>& v)
        {
            std::swap(_start, v._start);
            std::swap(_finish, v._finish);
            std::swap(_end_of_storage, v._end_of_storage);
        }
        iterator insert(iterator pos, const T& x)
        {
            assert(pos >= _start && pos <= _finish);
            //扩容，扩容会导致pos位置失效，要记录相对位置，更正pos
            if (_finish == _end_of_storage)
            {
                size_t len = pos - _start;
                reserve(capacity() == 0 ? 4 : 2 * capacity());
                pos = _start + len;
            }
            iterator end = _finish;
            //直到end等于pos位置停止，end是前一个数据的后一个位置
            while (end!=pos)
            {
                end[0] = end[-1];
                --end;
            }
            pos[0] = x;
            ++_finish;
            return pos;
        }
        iterator erase(iterator pos)
        {
            assert(size() > 0);
            assert(pos >= _start && pos < _finish);
            iterator begin = pos + 1;
            //直到begin等于_finish停止，
            // begin是当前数据位置，前一个位置是坑
            while (begin!=_finish)
            {
                begin[-1] = begin[0];
                ++begin;
            }
            //修改尾部位置
            --_finish;
            return pos;
        }

    private:
        iterator _start = nullptr; // 指向数据块的开始
        iterator _finish = nullptr; // 指向有效数据的尾
        iterator _end_of_storage = nullptr; // 指向存储容量的尾
    };
}