#pragma once

#include<vector>
#include<functional>
namespace quiteSix
{
    template <class T, class Container = vector<T>, class Compare = less<T> >
    class priority_queue
    {
    public:
        priority_queue()
        {

        }
        template <class InputIterator>
        priority_queue(InputIterator first, InputIterator last)
        {
            while(first != last)
            {
                push(*first);
                ++first;
            }
        }
        bool empty() const
        {
            return c.empty();
        }
        size_t size() const
        {
            return c.size();
        }
        const T& top() const
        {
            return c[0];
        }

        //向上调整算法，pos是插入位置的下标
        void adjustUp(int pos)
        {
            int child = pos;
            int parent = (child - 1) / 2;
            //parent==0也要进
            while (parent >= 0) 
            {
                //父节点小于子节点，往上调，大堆
                if (comp(c[parent], c[child]))
                {
                    std::swap(c[parent], c[child]);
                    child = parent;
                    parent = (child - 1) / 2;
                }
                else
                {
                    break;
                }
            }
        }

        void push(const T& x)
        {
            c.push_back(x);
            adjustUp(c.size() - 1);
        }
        
        //向下调整算法
        void adjustDown()
        {
            int parent = 0;
            int child = 1;
            int size = c.size();
            while (child < size)
            {
                //右孩子比左孩子大
                if (child + 1 < size && comp(c[child], c[child + 1]))
                {
                    ++child;
                }
                //父节点比孩子小
                if (comp(c[parent], c[child]))
                {
                    std::swap(c[parent], c[child]);
                    parent = child;
                    child = 2 * parent + 1;
                }
                else
                {
                    break;
                }
            }
        }
        void pop()
        {
            //开始位置和结束位置交换后删除，然后向下调整
            std::swap(c[0], c[c.size() - 1]);
            c.pop_back();
            adjustDown();
        }
    private:
        Container c;
        Compare comp;
    };
};