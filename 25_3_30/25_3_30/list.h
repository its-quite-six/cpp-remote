#pragma once


namespace quiteSix
{
    // List的节点类
    template<class T>
    struct ListNode
    {
        //ListNode(const T& val = T())
        //    :_prev(nullptr)
        //    ,_next(nullptr)
        //    ,_val(val)
        //{}

        template<class ...Args>
        ListNode(Args&&... val)
            :_prev(nullptr)
            , _next(nullptr)
            , _val(forward<Args>(val)...)
        {}

        ListNode<T>* _prev;
        ListNode<T>* _next;
        T _val;
    };

    //List的迭代器类
    template<class T, class Ref, class Ptr>
    struct ListIterator
    {
        typedef ListNode<T>* PNode;
        typedef ListIterator<T, Ref, Ptr> Self;
        //支持iterator自身拷贝构造，
        //还支持了iterator到const_iterator的隐式类型转换
        //因为begin()默认返回普通类型的迭代器iterator
        ListIterator(const ListIterator<T, T&, T*>& l)
            :_pNode(l._pNode)
        {}
        //会与隐式类型转换造成调用歧义，要另写
        //ListIterator(const Self& l)
        //    :_pNode(l._pNode)
        //{}
        //
        ListIterator(const ListIterator<T, const T&, const T*>& l)
            :_pNode(l._pNode)
        {}        
        ListIterator(PNode pNode = nullptr)
            :_pNode(pNode)
        {}
        T& operator*()
        {
            return _pNode->_val;
        }
        T* operator->()
        {
            return &(_pNode->_val);
        }
        Self& operator++()
        {
            _pNode = _pNode->_next;
            return *this;
        }
        Self operator++(int)
        {
            iterator tmp(*this);
            _pNode = _pNode->_next;
            return tmp;
        }
        Self& operator--()
        {
            _pNode = _pNode->_prev;
            return *this;
        }
        Self operator--(int)
        {
            iterator tmp(*this);
            _pNode = _pNode->_prev;
            return tmp;
        }
        bool operator!=(const Self& l)
        {
            return _pNode != l._pNode;
        }
        bool operator==(const Self& l)
        {
            return _pNode == l._pNode;
        }
        PNode _pNode;
    };


    //list类
    template<class T>
    class list
    {
        typedef ListNode<T> Node;
        typedef Node* PNode;
    public:
        typedef ListIterator<T, T&, T*> iterator;
        typedef ListIterator<T, const T&, const T&> const_iterator;
    public:
        ///////////////////////////////////////////////////////////////
        // List的构造
        //默认构造，只创建一个头结点
        list()
        {
            CreateHead();
        }
        list(int n, const T& value = T())
        {
            CreateHead();
            while (n--)
            {
                push_back(value);
            }
        }
        template <class Iterator>
        list(Iterator first, Iterator last)
        {
            CreateHead();
            while (first!=last)
            {
                push_back(*first);
                ++first;
            }
        }
        //初始化列表不能修改，要用const&接收
        list(const initializer_list<T>& il)
        {
            CreateHead();
            for (auto& ch : il)
            {
                push_back(ch);
            }
        }
        list(const list<T>& l)
        {
            CreateHead();
            for (auto& ch : l)
            {
                push_back(ch);
            }
        }
        list<T>& operator=(list<T> l)
        {
            swap(l);
            return *this;
        }
        ~list()
        {
            clear();
            delete _pHead;
            _pHead = nullptr;
        }


        ///////////////////////////////////////////////////////////////
        // List Iterator
        iterator begin()
        {
            return _pHead->_next;
        }
        iterator end()
        {
            return _pHead;
        }
        const_iterator begin() const
        {
            return _pHead->_next;
        }
        const_iterator end() const
        {
            return _pHead;
        }


        ///////////////////////////////////////////////////////////////
        // List Capacity
        size_t size()const
        {
            return _size;
        }
        bool empty()const
        {
            return _size == 0;
        }


        ////////////////////////////////////////////////////////////
        // List Access
        T& front()
        {
            assert(!empty());
            return _pHead->_next->_val;
        }
        const T& front()const
        {
            assert(!empty());
            return _pHead->_next->_val;
        }
        T& back()
        {
            assert(!empty());
            return _pHead->_prev->_val;
        }
        const T& back()const
        {
            assert(!empty());
            return _pHead->_prev->_val;
        }


        ////////////////////////////////////////////////////////////
        // List Modify

        void pop_back() { erase(--end()); }
        void push_front(const T& val) { insert(begin(), val); }
        void pop_front() { erase(begin()); }

        void push_back(const T& val) 
        { 
            insert(end(), val); 
        }

        template<class ...Args>
        void emplace_back(Args&&... args)
        {
            insert(end(), std::forward<Args>(args)...);
        }

        // 在pos位置前插入值为val的节点
        template<class ...Args>
        iterator insert(iterator pos, Args&&... val)
        {
            //new一个节点
            PNode newnode = new Node(std::forward<Args>(val)...);
            //记录前一个位置
            PNode prev = pos._pNode->_prev;
            //链接,prev newnode pos._pNode
            prev->_next = newnode;
            newnode->_prev = prev;
            newnode->_next = pos._pNode;
            pos._pNode->_prev = newnode;
            //修改_size
            ++_size;
            return iterator(newnode);
        }

        //// 在pos位置前插入值为val的节点
        //iterator insert(iterator pos, const T& val)
        //{
        //    //new一个节点
        //    PNode newnode = new Node(val);
        //    //记录前一个位置
        //    PNode prev = pos._pNode->_prev;
        //    //链接,prev newnode pos._pNode
        //    prev->_next = newnode;
        //    newnode->_prev = prev;
        //    newnode->_next = pos._pNode;
        //    pos._pNode->_prev = newnode;
        //    //修改_size
        //    ++_size;
        //    return iterator(newnode);
        //}

        // 删除pos位置的节点，返回该节点的下一个位置
        iterator erase(iterator pos)
        {
            PNode prev = pos._pNode->_prev;
            PNode next = pos._pNode->_next;
            delete pos._pNode;
            //prev pos next
            prev->_next = next;
            next->_prev = prev;
            return iterator(next);
        }
        void clear()
        {
            PNode cur = _pHead->_next;
            while (cur!=_pHead)
            {
                //记录cur的下一个位置
                PNode next = cur->_next;
                delete cur;
                cur = next;
            }
            //修改头结点的指向
            _pHead->_prev = _pHead->_next = _pHead;
            _size = 0;
        }
        void swap(list<T>& l)
        {
            std::swap(_pHead, l._pHead);
            std::swap(_size, l._size);
        }
    private:
        //头结点的prev和next都指向自身
        void CreateHead()
        {
            _pHead = new Node;
            _pHead->_next = _pHead->_prev = _pHead;
            _size = 0;
        }
        PNode _pHead;
        size_t _size;
    };
};