#ifndef __SINGLE_LIST_CPP__
#define __SINGLE_LIST_CPP__

#include "headers/SingleList.hpp"

/// const_iterator ///

template <typename T>
SingleList<T>::const_iterator::const_iterator()
    : ptr_(NULL)
{
}

template <typename T>
SingleList<T>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{
}

template <typename T>
SingleList<T>::const_iterator::const_iterator(Node* node)
    : ptr_(node)
{
}

template <typename T>
SingleList<T>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename T>
typename SingleList<T>::const_iterator&
SingleList<T>::const_iterator::operator++()
{
    ptr_ = ptr_->next_;
    return *this;
}

template <typename T>
typename SingleList<T>::const_iterator
SingleList<T>::const_iterator::operator++(int)
{
    const_iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename T>
bool
SingleList<T>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
SingleList<T>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
typename SingleList<T>::const_reference
SingleList<T>::const_iterator::operator*() const
{
    return ptr_->data_;
}

template <typename T>
typename SingleList<T>::const_pointer
SingleList<T>::const_iterator::operator->() const
{
return &(ptr_->data_);
}

template <typename T>
typename SingleList<T>::const_iterator&
SingleList<T>::const_iterator::operator=(const const_iterator& rhv)
{
    this->ptr_ = rhv.ptr_;
    return *this;
}

template <typename T>
typename SingleList<T>::Node*
SingleList<T>::const_iterator::getPtr() const
{
    return ptr_;
}

/// iterator ///

template <typename T>
SingleList<T>::iterator::iterator()
    : const_iterator(NULL)
{
}

template <typename T>
SingleList<T>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{
}

template <typename T>
SingleList<T>::iterator::~iterator()
{
}

template <typename T>
SingleList<T>::iterator::iterator(Node* node)
    : const_iterator(node)
{
}

template <typename T>
typename SingleList<T>::iterator&
SingleList<T>::iterator::operator++()
{
    this->ptr_ = this->ptr_->next_;
    return *this;
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::iterator::operator++(int)
{
    iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename T>
typename SingleList<T>::reference
SingleList<T>::iterator::operator*()
{
    return getPtr()->data_;
}

template <typename T>
typename SingleList<T>::pointer
SingleList<T>::iterator::operator->()
{
    return getPtr();
}

template <typename T>
typename SingleList<T>::iterator&
SingleList<T>::iterator::operator=(const iterator& rhv)
{
    this->ptr_ = rhv.ptr_;
    return *this;
}

template <typename T>
typename SingleList<T>::Node*
SingleList<T>::iterator::getPtr()
{
    return this->ptr_;
}

/// SingleList ///

template <typename T>
SingleList<T>::SingleList()
    : begin_(new Node(T(), NULL))
    , end_(begin_)
{
    end_->next_ = begin_;
}

template <typename T>
template <typename InputIterator>
SingleList<T>::SingleList(InputIterator first, InputIterator last)
    : begin_(new Node())
    , end_(begin_)
{
    end_->next_ = begin_;
    push_front(*first);
    ++first;
    insert_after(begin(), first, last);
}

template <typename T>
SingleList<T>::SingleList(const SingleList& rhv)
    : begin_(new Node(T(), NULL))
    , end_(begin_)
{
    end_->next_ = begin_;
    if (rhv.empty()) return;
    push_front(*(rhv.begin()));
    insert_after(begin(), rhv.begin().next(), rhv.end());
}

template <typename T>
SingleList<T>::SingleList(const size_type size, const_reference value)
    : begin_(new Node(T(), NULL))
    , end_(begin_)
{
    end_->next_ = begin_;
    resize(size, value);
}

template <typename T>
SingleList<T>::SingleList(const int size, const_reference value)
    : begin_(new Node(T(), NULL))
    , end_(begin_)
{
    end_->next_ = begin_;
    resize(size, value);
}

template <typename T>
SingleList<T>::~SingleList()
{
    clear();
    delete end_;
    begin_ = NULL;
    end_ = NULL;
}

template <typename T>
SingleList<T>& SingleList<T>::operator=(const SingleList& rhv)
{
    if (this != &rhv) {
        SingleList temp(rhv);
        swap(temp);
    }
    return *this;
}

template <typename T>
bool
SingleList<T>::operator==(const SingleList<T>& rhv) const
{
    if (this == &rhv) return true;
    if (size() != rhv.size()) return false;

    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();

    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 != *it2) {
            return false;
        }
        ++it1;
        ++it2;
    }
    return true;
}

template <typename T>
bool
SingleList<T>::operator!=(const SingleList<T>& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
bool
SingleList<T>::operator<(const SingleList<T>& rhv) const
{
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();

    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 < *it2) return true;
        if (*it1 > *it2) return false;
        ++it1;
        ++it2;
    }
    return (it1 == end() && it2 != rhv.end());
}

template <typename T>
bool
SingleList<T>::operator<=(const SingleList<T>& rhv) const
{
    return !(*this > rhv);
}

template <typename T>
bool
SingleList<T>::operator>(const SingleList<T>& rhv) const
{
    return rhv < *this;
}

template <typename T>
bool
SingleList<T>::operator>=(const SingleList<T>& rhv) const
{
    return !(*this < rhv);
}

template <typename T>
void
SingleList<T>::clear()
{
    while (!empty()) {
        pop_front();
    }
}

template <typename T>
typename SingleList<T>::reference
SingleList<T>::front()
{
    assert(!empty());
    return begin_->data_;
}

template <typename T>
typename SingleList<T>::const_reference
SingleList<T>::front() const
{
    assert(!empty());
    return begin_->data_;
}

template <typename T>
void
SingleList<T>::resize(size_type newSize, const_reference value)
{
    const size_type currentSize = size();
    if (currentSize == newSize) return;
    if (0 == newSize) {
        clear();
        return;
    }

    if (currentSize < newSize) {
        size_type targetSize = newSize;
        if (empty()) {
            push_front(value);
            --targetSize;
        }
        Node* temp = begin_;
        while (temp->next_ != end_) {
            temp = temp->next_;
        }
        for (size_type i = currentSize; i < targetSize; ++i) {
            insert_after(iterator(temp), value);
        }
        return;
    }

    if (currentSize > newSize) {
        Node* it1 = begin_;
        size_type total = 1;
        while (total < newSize) {
            it1 = it1->next_;
            ++total;
        }
        for (size_type i = newSize; i < currentSize; ++i) {
            erase_after(iterator(it1));
        }
    }
}

template <typename T>
typename SingleList<T>::size_type
SingleList<T>::size() const
{
    const_iterator it(begin_);
    size_type count = 0;

    for (const_iterator it1 = begin(); it1 != end(); ++it1) {
        ++count;
    }
    return count;
}

template <typename T>
typename SingleList<T>::size_type
SingleList<T>::max_size() const
{
    return std::numeric_limits<size_type>::max()/sizeof(Node);
}

/// Begin(), End() ///

template <typename T>
typename SingleList<T>::const_iterator
SingleList<T>::begin() const
{
    return const_iterator(begin_);
}

template <typename T>
typename SingleList<T>::const_iterator
SingleList<T>::end() const
{
    return const_iterator(end_);
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::begin()
{
    return iterator(begin_);
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::end()
{
    return iterator(end_);
}

template <typename T>
void
SingleList<T>::swap(SingleList& rhv)
{
    std::swap(begin_, rhv.begin_);
    std::swap(end_, rhv.end_);
}

template <typename T>
bool
SingleList<T>::empty() const
{
    return begin_ == end_;
}

/// Push_front, Pop_front ///

template <typename T>
void
SingleList<T>::push_front(const_reference value)
{
    Node* newNode = new Node(value, begin_);
    begin_ = newNode;
    end_->next_ = begin_;
}

template <typename T>
void
SingleList<T>::pop_front()
{
    assert(!empty());
    Node* temp = begin_;
    begin_ = begin_->next_;
    delete temp;
    end_->next_ = begin_;
}

/// Insert ///

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::insert(iterator position, const_reference value)
{
    if (position.getPtr() == begin_) {
        push_front(value);     /// O(1)
        return begin();
    }

    iterator newIt = insert_after(position, value);
    std::swap(position.getPtr()->data_, newIt.getPtr()->data_);

    return position;
}

template <typename T>
void
SingleList<T>::insert(iterator position, size_type n, const_reference value)
{
    if (position.getPtr() == begin_) {
        push_front(value);  ///push_front
        --n;
        if (n == 0) return;
        /// begin()
        position = begin();
    }

    /// insert_after
    for (size_type i = 0; i < n; ++i) {
        position = insert_after(position, value);
    }
}

template <typename T>
void
SingleList<T>::insert(iterator position, int n, const_reference value)
{
    if (position.getPtr() == begin_) {
        push_front(value);
        --n;
        if (n == 0) return;
        position = begin();
    }
    for (size_type i = 0; i < n; ++i) {
        position = insert_after(position, value);
    }
}


template <typename T>
template <class InputIterator>
void
SingleList<T>::insert(iterator position, InputIterator first, InputIterator last)
{
    if (position.getPtr() == begin_ && first != last) {
        push_front(*first);
        ++first;
        position = begin();
    }

    /// range insert_after
    while (first != last) {
        position = insert_after(position, *first);
        ++first;
    }
}

/// Insert - After ///

template <typename T>
void
SingleList<T>::insert_after(iterator position, int n, const_reference value)
{
    for (int i = 0; i < n; ++i) {
        position = insert_after(position, value);
    }
}

template <typename T>
void
SingleList<T>::insert_after(iterator position, size_type n, const_reference value)
{
    for (int i = 0; i < n; ++i) {
        position = insert_after(position, value);
    }
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::insert_after(iterator position, const_reference value)
{
    Node* current = position.getPtr();
    Node* newNode = new Node(value, current->next_);

    current->next_ = newNode;

    if (current == end_) end_ = newNode;
    return iterator(newNode);
}

template <typename T>
template <class InputIterator>
void
SingleList<T>::insert_after(iterator position, InputIterator first, InputIterator last)
{
    while (first != last) {
        position = insert_after(position, *first);
        ++first;
    }
}

/// Erase ///

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::erase(iterator position)
{
    assert(position.getPtr() != end_);
    if (position.getPtr() == begin_) {
        pop_front();
        return begin();
    }

    iterator it1 = begin();
    while (it1.getPtr()->next_ != position.getPtr()) {
        ++it1;
    }
    return erase_after(it1);
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::erase(iterator first, iterator last)
{

    iterator it1 = begin();
    if (first == begin()) ++first;
    while (it1.next() != first) {
        ++it1;
    }
    while (it1.next() != last) {
        erase_after(it1);
    }
    if (first == begin()) {
        pop_front();
    }
    return last;

}

/// Erase_After ///

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::erase_after(iterator position)
{
    assert(position.getPtr()->next_ != end_);
    Node* toDelete = position.getPtr()->next_;
    position.getPtr()->next_ = toDelete->next_;
    delete toDelete;
    return iterator(position.getPtr()->next_);
}

template <typename T>
typename SingleList<T>::iterator
SingleList<T>::erase_after(iterator first, iterator last)
{
    while (first.getPtr()->next_ != last.getPtr()) {
        erase_after(first);
    }
    return last;
}

#endif /// __SINGLE_LIST_CPP__

