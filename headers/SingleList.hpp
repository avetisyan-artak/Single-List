#ifndef __SINGLE_LIST_HPP__
#define __SINGLE_LIST_HPP__

template <typename T>
class SingleList
{

public:
    typedef T               value_type;
    typedef T*              pointer;
    typedef const T*        const_pointer;
    typedef std::size_t     size_type;
    typedef T&              reference;
    typedef const T&        const_reference;
    typedef std::ptrdiff_t   difference_type;

private:
    struct Node
    {
        Node(const_reference data = T(), Node* next = NULL)
            : data_(data)
            , next_(next)
        {}
        value_type data_;
        Node* next_;
    };

public:
    class const_iterator {
        friend class SingleList<T>;
    public:
        const_iterator();
        const_iterator(const const_iterator& rhv);
        ~const_iterator();

        const_iterator& operator++();
        const_iterator  operator++(int);
        const_reference operator*() const;
        const_pointer   operator->() const;
        const_iterator& operator=(const const_iterator& rhv);

        bool operator==(const const_iterator& rhv) const;
        bool operator!=(const const_iterator& rhv) const;

    protected:
        Node* getPtr() const;

    private:
        explicit const_iterator(Node* node);

    private:
        Node* ptr_;
    };

    class iterator: public const_iterator {
        friend class SingleList<T>;
    public:
        iterator();
        iterator(const iterator& rhv);
        ~iterator();

        iterator& operator++();
        iterator  operator++(int);
        iterator& operator=(const iterator& rhv);

        reference operator*();
        pointer   operator->();

    protected:
        Node* getPtr();

    private:
        explicit iterator(Node* node);
    };

public:
    SingleList();
    SingleList(const SingleList<T>& rhv);
    template <typename InputIterator>
    SingleList(InputIterator first, InputIterator last);
    SingleList(const size_type size, const_reference value = T());
    SingleList(const int size, const_reference value = T());
    ~SingleList();

    SingleList<T>& operator=(const SingleList& rhv);

    reference front();
    const_reference front() const;
    size_type size() const;
    size_type max_size() const;

    void push_front(const_reference value);
    void pop_front();
    void clear();
    void resize(size_type count, const_reference value = T());
    void swap(SingleList& rhv);

    iterator insert(iterator position, const_reference value);
    template<class InputIterator>
    void insert(iterator position, InputIterator first, InputIterator last);
    void insert(iterator position, size_type n, const_reference value);
    void insert(iterator position, int n, const_reference value);

    iterator insert_after(iterator position, const_reference value);
    template<class InputIterator>
    void insert_after(iterator position, InputIterator first, InputIterator last);
    void insert_after(iterator position, size_type n, const_reference value);
    void insert_after(iterator position, int n, const_reference value);

    iterator erase(iterator position);
    iterator erase(iterator first, iterator last);

    iterator erase_after(iterator position);
    iterator erase_after(iterator first, iterator last);

    bool operator==(const SingleList& rhv) const;
    bool operator!=(const SingleList& rhv) const;
    bool operator<(const SingleList& rhv)  const;
    bool operator<=(const SingleList& rhv) const;
    bool operator>(const SingleList& rhv)  const;
    bool operator>=(const SingleList& rhv) const;
    bool empty()                           const;

    const_iterator begin() const;
    const_iterator end()   const;
    iterator begin();
    iterator end();

private:
    Node* begin_;
    Node* end_;
};

#include "../templates/SingleList.cpp"
#endif /// __SINGLE_LIST_HPP__

