#include "string.h"

namespace quiteSix
{
	//定义npos
	const size_t string::npos = -1;

    // modify
    //尾插一个字符
    void string::push_back(char c)
    {
        if (_size == _capacity)
        {
            size_t newcapacity = _capacity > 0 ? _capacity * 2 : 4;
            char* tmp = new char[newcapacity + 1];
            memcpy(tmp, _str, _size + 1);
            //释放_str，_str指向tmp,更新_capacity
            delete[] _str;
            _str = tmp;
            _capacity = newcapacity;
        }
        _str[_size++] = c;
        _str[_size] = '\0';
    }

    //追加一个字符串
    void string::append(const char* str)
    {
        size_t sz = strlen(str);
        //超出容量
        if (sz + _size > _capacity)
        {
            size_t len = sz + _size >= 2 * _capacity ? sz + _size : 2 * _capacity;
            reserve(len);
        }
        //追加逻辑
        int k = 0;
        for (size_t i = _size; i <= sz + _size; i++)
        {
            _str[i] = str[k++];
        }
        //注意修改_size
        _size = sz + _size;
    }    
    
    //重载+=
    string& string::operator+=(char c)
    {
        this->push_back(c);
        return *this;
    }
    string& string::operator+=(const char* str)
    {
        this->append(str);
        return *this;
    }

    //清除数据，不改变容量
    void string::clear()
    {
        _size = 0;
        _str[_size] = '\0';
    }

    //交换所有成员变量的值
    void string::swap(string& s)
    {
        std::swap(_str,s._str);
        std::swap(_size, s._size);
        std::swap(_capacity, s._capacity);
    }

    //返回C类型的字符串
    const char* string::c_str()const
    {
        return _str;
    }

    // capacity
    size_t string::size()const
    {
        return _size;
    }
    size_t string::capacity()const
    {
        return _capacity;
    }
    bool string::empty()const
    {
        return _size == 0;
    }

    //将size的大小搞成n，不够用字符c填充，默认'\0'填充
    void string::resize(size_t n, char c)
    {
        //_size赋值为n，放'\0'
        if (_size > n)
        {
            _size = n;
            _str[_size] = '\0';
        }
        //插入'\0'长度不变，_size不变
        if(_size < n && c!='\0')
        {
            //扩容
            reserve(n);
            for (size_t i = _size; i < n; i++)
            {
                _str[i] = c;
            }
            _size = n;
            _str[_size] = '\0';
        }
    }

    //使容量变为n,大于等于2倍_capacity，按n扩，
    //小于2倍_capacity,按2倍_capacity扩
    void string::reserve(size_t n)
    {
        if (n > _capacity)
        {
            size_t newcapacity = n >= 2 * _capacity ? n : 2 * _capacity;
            char* tmp = new char[newcapacity + 1];
            //注意'\0'
            memcpy(tmp, _str, _size + 1);
            //释放旧空间，更改指针指向，改容量
            delete[] _str;
            _str = tmp;
            _capacity = newcapacity;
        }
    }

    // access，重载[]，返回字符数组对应位置的引用
    char& string::operator[](size_t index)
    {
        return _str[index];
    }
    const char& string::operator[](size_t index)const
    {
        return _str[index];
    }

    //relational operators
    bool string::operator<(const string& s) const
    {
        return strcmp(_str, s._str) < 0;
    }
    bool string::operator<=(const string& s)const
    {
        return (*this < s) || (*this == s);
    }
    bool string::operator>(const string& s)const
    {
        return !((*this < s) || (*this == s));
    }
    bool string::operator>=(const string& s)const
    {
        return !(*this < s);
    }
    bool string::operator==(const string& s)const
    {
        return strcmp(_str, s._str) == 0;
    }
    bool string::operator!=(const string& s)const
    {
        return !(*this == s);
    }

    // 返回c在string中第一次出现的位置,pos缺省值为0
    size_t string::find(char c, size_t pos) const
    {
        assert(pos < _size);
        for (size_t i = pos; i < _size; i++)
        {
            if (_str[i] == c)
            {
                return i;
            }
        }
        return npos;
    }

    // 返回子串s在string中第一次出现的位置
    size_t string::find(const char* s, size_t pos) const
    {
        assert(pos < _size);
        char* substr = strstr(_str + pos, s);
        //没有找到返回npos
        if (substr == nullptr)
        {
            return npos;
        }
        return substr - _str;
    }

    // 在pos位置上插入字符c/字符串str，并返回该字符的位置
    string& string::insert(size_t pos, char c)
    {
        assert(pos < _size);
        //留足容量
        reserve(_size + 1);
        //把[pos,size+1)往后移动一次,包含'\0'
        for (size_t i = _size+1; i > pos; i--)
        {
            _str[i] = _str[i-1];
        }
        //c放到pos位置
        _str[pos] = c;
        //插入，_size更新
        ++_size;
        return *this;
    }

    string& string::insert(size_t pos, const char* str)
    {
        assert(pos < _size);
        size_t sz = strlen(str);
        //留足空间
        reserve(sz + _size);
        //挪动数据,[pos,pos+sz)挪动到[pos+sz,_size+sz]
        for (size_t i = _size + sz; i > pos + sz - 1; i--)
        {
            _str[i] = _str[i - sz];
        }
        //填充[pos,pos+sz)
        int k = 0;
        for (size_t i = pos; i < sz + pos; i++)
        {
            _str[i] = str[k++];
        }
        //更新_size
        _size += sz;
        return *this;
    }

    
    // 删除pos位置上的元素，并返回该元素的下一个位置
    string& string::erase(size_t pos, size_t len)
    {
        //最多删除的个数
        size_t maxe = _size - pos;
        if (len > maxe)
        {
            len = maxe;
        }
        for (size_t i = pos+len; i <= _size; i++)
        {
            _str[i - len] = _str[i];
        }
        _size -= len;
        return *this;
    }

    //重载流插入和流提取
    ostream& operator<<(ostream& _cout, const quiteSix::string& s)
    {
        for (auto ch : s)
        {
            _cout << ch;
        }
        return _cout;
    }
    istream& operator>>(istream& _cin, quiteSix::string& s)
    {
        s.clear();
        //搞一个buff，折中方法
        char buff[256];
        buff[255] = '\0';
        size_t i = 0;
        char ch = _cin.get();
        //读到空格或者换行停止
        while ((ch != ' ') && (ch != '\n'))
        {
            if (i < 255)
            {
                buff[i++] = ch;
            }
            else
            {
                i = 0;
                s += buff;
            }
            //读取下一个字符
            ch = _cin.get();
        }
        //i位置是个数位置，放'\0'
        buff[i] = '\0';
        //buff还有剩余
        if (i < 255)
        {
            s += buff;
        }
        return _cin;
    }

    //获取一行
    void getline(istream& _cin, quiteSix::string& s)
    {
        s.clear();
        //搞一个buff，折中方法
        char buff[256];
        buff[255] = '\0';
        size_t i = 0;
        char ch = _cin.get();
        //读到空格或者换行停止
        while (ch != '\n')
        {
            if (i < 255)
            {
                buff[i++] = ch;
            }
            else
            {
                i = 0;
                s += buff;
            }
            //读取下一个字符
            ch = _cin.get();
        }
        //i位置是个数位置，放'\0'
        buff[i] = '\0';
        //buff还有剩余
        if (i < 255)
        {
            s += buff;
        }
    }
};