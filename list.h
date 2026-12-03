//* simplified bidirectional list class template v 2026 *
#ifndef _SLISTT
#define _SLISTT
#include <cstddef>


//* forward class declarations *
template <typename T> class link;
template <typename T> class listIterator;
template <typename T> class const_listIterator;
template <typename T> class reverse_listIterator;
template <typename T> class const_reverse_listIterator;
template <typename T> class list;

//* link - a basic element of a list *
template <typename T>
class link {
private:
    link<T>* prevLink;
    link<T>* nextLink;
    T data;
    link() {}
    link(const T& v) : prevLink(0), nextLink(0), data(v) {}
    // allow list and iterator to see the data values and use the constructor
    friend class list<T>;
    friend class listIterator<T>;
    friend class const_listIterator<T>;
    friend class reverse_listIterator<T>;
    friend class const_reverse_listIterator<T>;
};

//* iterator - the tool to go through all list elements *
template <typename T>
class listIterator {
    typedef listIterator<T> iterator;
public:
    // constructors
    listIterator() : currentLink(0) {}
    listIterator(link<T>* cl) : currentLink(cl) {}

    // iterator protocol
    T& operator * () const { return currentLink->data; }
    // Note this ^^^^^ const relates only to the pointer currentLink
    bool operator != (const iterator& rhs) const { return currentLink != rhs.currentLink; }
    bool operator == (const iterator& rhs) const { return currentLink == rhs.currentLink; }
    const iterator& operator ++ () { currentLink = currentLink->nextLink; return *this; }
    iterator operator ++ (int);
    const iterator& operator -- () { currentLink = currentLink->prevLink; return *this; }
    iterator operator -- (int);

protected:
    link<T>* currentLink;
    friend class list<T>;
    friend class const_listIterator<T>;
};

// postfix form of decrement of the iterator
template <typename T>
listIterator<T> listIterator<T>::operator -- (int) {
    listIterator<T> clone(currentLink);
    currentLink = currentLink->prevLink;
    return clone;
}

// postfix form of increment of the iterator
template <typename T>
listIterator<T> listIterator<T>::operator ++ (int) {
    listIterator<T> clone(currentLink);
    currentLink = currentLink->nextLink;
    return clone;
}

//* const_iterator - the tool to go through all list elements *
template <typename T>
class const_listIterator {
    typedef listIterator<T> iterator;
    typedef const_listIterator<T> const_iterator;
public:
    // constructors
    const_listIterator() : currentLink(0) {}
    const_listIterator(const link<T>* cl) : currentLink(cl) {}
    const_listIterator(const iterator& it) : currentLink(it.currentLink) {}

    // iterator protocol
    const T& operator * () const { return currentLink->data; }
    bool operator != (const const_iterator& rhs) const { return currentLink != rhs.currentLink; }
    bool operator == (const const_iterator& rhs) const { return currentLink == rhs.currentLink; }
    const const_iterator& operator ++ () { currentLink = currentLink->nextLink; return *this; }
    const_iterator  operator ++ (int);
    const const_iterator& operator -- () { currentLink = currentLink->prevLink; return *this; }
    const_iterator  operator -- (int);

protected:
    const link<T>* currentLink;
    friend class list<T>;
};

// postfix form of decrement of the iterator
template <typename T>
const_listIterator<T> const_listIterator<T>::operator -- (int) {
    const_listIterator<T> clone(currentLink);
    currentLink = currentLink->prevLink;
    return clone;
}

// postfix form of increment of the iterator
template <typename T>
const_listIterator<T> const_listIterator<T>::operator ++ (int) {
    const_listIterator<T> clone(currentLink);
    currentLink = currentLink->nextLink;
    return clone;
}

//* reverse_iterator - the tool to go through all list elements *
template <typename T>
class reverse_listIterator {
    typedef reverse_listIterator<T> reverse_iterator;
public:
    // constructors
    reverse_listIterator() : currentLink(0) {}
    reverse_listIterator(link<T>* cl) : currentLink(cl) {}

    // reverse_iterator protocol
    T& operator * () const { return currentLink->data; }
    // Note this ^^^^^ const relates only to the pointer currentLink
    bool operator != (const reverse_iterator& rhs) const { return currentLink != rhs.currentLink; }
    bool operator == (const reverse_iterator& rhs) const { return currentLink == rhs.currentLink; }
    const reverse_iterator& operator -- () { currentLink = currentLink->nextLink; return *this; }
    reverse_iterator    operator -- (int);
    const reverse_iterator& operator ++ () { currentLink = currentLink->prevLink; return *this; }
    reverse_iterator    operator ++ (int);

    listIterator<T>     base() const { return listIterator<T>(currentLink); } // convert to a forward iterator
protected:
    link<T>* currentLink;
    friend class list<T>;
    friend class const_reverse_listIterator<T>;
};

// postfix form of decrement of the reverse_iterator
template <typename T>
reverse_listIterator<T> reverse_listIterator<T>::operator -- (int) {
    reverse_listIterator<T> clone(currentLink);
    currentLink = currentLink->nextLink;
    return clone;
}

// postfix form of increment of the reverse_iterator
template <typename T>
reverse_listIterator<T> reverse_listIterator<T>::operator ++ (int) {
    reverse_listIterator<T> clone(currentLink);
    currentLink = currentLink->prevLink;
    return clone;
}

//* const_reverse_iterator - the tool to go through all list elements *
template <typename T>
class const_reverse_listIterator {
    typedef reverse_listIterator<T>       reverse_iterator;
    typedef const_reverse_listIterator<T> const_reverse_iterator;
public:
    // constructors
    const_reverse_listIterator() : currentLink(0) {}
    const_reverse_listIterator(const link<T>* cl) : currentLink(cl) {}
    const_reverse_listIterator(const reverse_iterator& it) : currentLink(it.currentLink) {}

    // reverse_iterator protocol
    const T& operator * () const { return currentLink->data; }
    bool operator != (const const_reverse_iterator& rhs) const { return currentLink != rhs.currentLink; }
    bool operator == (const const_reverse_iterator& rhs) const { return currentLink == rhs.currentLink; }
    const const_reverse_iterator& operator -- () { currentLink = currentLink->nextLink; return *this; }
    const_reverse_iterator  operator -- (int);
    const const_reverse_iterator& operator ++ () { currentLink = currentLink->prevLink; return *this; }
    const_reverse_iterator  operator ++ (int);

    const_listIterator<T>   base() const { return const_listIterator<T>(currentLink); } // convert to a const forward iterator
protected:
    const link<T>* currentLink;
    friend class list<T>;
};

// postfix form of decrement of the reverse_iterator
template <typename T>
const_reverse_listIterator<T> const_reverse_listIterator<T>::operator -- (int) {
    const_reverse_listIterator<T> clone(currentLink);
    currentLink = currentLink->nextLink;
    return clone;
}

// postfix form of increment of the reverse_iterator
template <typename T>
const_reverse_listIterator<T> const_reverse_listIterator<T>::operator ++ (int) {
    const_reverse_listIterator<T> clone(currentLink);
    currentLink = currentLink->prevLink;
    return clone;
}

//* list - the main data structure *
template <typename T>
class list {
public:
    // type definitions
    typedef T                             value_type;
    typedef listIterator<T>               iterator;
    typedef const_listIterator<T>         const_iterator;
    typedef reverse_listIterator<T>       reverse_iterator;
    typedef const_reverse_listIterator<T> const_reverse_iterator;

    // constructors and destructor
    list();
    list(const list<T>& c);
    ~list() { clear(); }

    // operator= (assignment) is blocked - declared private and left unimplemented below,
    // because the compiler-generated one would shallow copy the pointers

    // operations
    void            clear(); // note: also used by the destructor
    bool            empty() const { return (firstLink == 0); }
    size_t          size() const { return count; }
    T& front() { return firstLink->data; }
    const T& front() const { return firstLink->data; }
    T& back() { return lastLink->data; }
    const T& back() const { return lastLink->data; }
    void            push_front(const T& newValue);
    void            push_back(const T& newValue);
    void            pop_front();
    void            pop_back();
    iterator        begin() { return iterator(firstLink); }
    const_iterator  begin() const { return const_iterator(firstLink); }
    const_iterator  cbegin() const { return const_iterator(firstLink); }
    iterator        end() { return iterator(0); }
    const_iterator  end() const { return const_iterator(0); }
    const_iterator  cend() const { return const_iterator(0); }
    iterator        insert(iterator before, const T& value);
    void            insert(iterator before, const_iterator beg2, const_iterator end2);
    void            erase(iterator start, iterator stop);
    iterator        erase(iterator iter);

    reverse_iterator        rbegin() { return reverse_iterator(lastLink); }
    const_reverse_iterator  rbegin() const { return const_reverse_iterator(lastLink); }
    const_reverse_iterator  crbegin() const { return const_reverse_iterator(lastLink); }
    reverse_iterator        rend() { return reverse_iterator(0); }
    const_reverse_iterator  rend() const { return const_reverse_iterator(0); }
    const_reverse_iterator  crend() const { return const_reverse_iterator(0); }

protected:
    link<T>* firstLink;
    link<T>* lastLink;
    size_t   count;     // current number of elements stored in the list
    friend class listIterator<T>;
    friend class const_listIterator<T>;
    friend class reverse_listIterator<T>;
    friend class const_reverse_listIterator<T>;

private:
    void sort();       // disabled for now until someone implements it - set as private and left unimplemented
    void reverse();    // disabled for now until someone implements it - set as private and left unimplemented
    void unique();     // disabled for now until someone implements it - set as private and left unimplemented
    list<T>& operator = (const list<T>& rhs); // assignment blocked - set as private and left unimplemented
};


template <typename T>
list<T>::list()
{
    firstLink = 0;
    lastLink = 0;
    count = 0;
}

template <typename T>
list<T>::list(const list<T>& c) {
    firstLink = 0;
    lastLink = 0;
    count = 0;
    insert(begin(), c.begin(), c.end()); // copy the entire list c into the current list
}

template <typename T>
void list<T>::clear() {
    while (!empty()) pop_front(); // this is a little clumsy but it will do
}

// add a new value to the front of a list
template <typename T>
void list<T>::push_front(const T& newValue) {
    link<T>* newLink = new link<T>(newValue);
    ++count;
    if (firstLink == 0) { // creating the very first link
        firstLink = newLink;
        lastLink = newLink;
    }
    else { // prepending before an existing link
        firstLink->prevLink = newLink;
        newLink->nextLink = firstLink;
        firstLink = newLink;
    }
}

// remove first element from linked list
template <typename T>
void list<T>::pop_front() {
    if (firstLink == 0) return; // nothing to remove
    link<T>* save = firstLink;
    if (firstLink == lastLink) { // removing the very last element
        firstLink = 0;
        lastLink = 0;
    }
    else { // removing the elemt that has followers
        firstLink = firstLink->nextLink;
        firstLink->prevLink = 0;
    }
    delete save;
    --count;
}

// add a new value to the end of a list
template <typename T>
void list<T>::push_back(const T& newValue) {
    link<T>* newLink = new link<T>(newValue);
    ++count;
    if (lastLink == 0) { // creating the very first link
        firstLink = newLink;
        lastLink = newLink;
    }
    else { // appending after an existing link
        lastLink->nextLink = newLink;
        newLink->prevLink = lastLink;
        lastLink = newLink;
    }
}

// remove last element from linked list
template <typename T>
void list<T>::pop_back() {
    if (lastLink == 0) return; // nothing to remove
    link<T>* save = lastLink;
    if (firstLink == lastLink) { // removing the very last element
        firstLink = 0;
        lastLink = 0;
    }
    else { // removing the element that has predecessors
        lastLink = lastLink->prevLink;
        lastLink->nextLink = 0;
    }
    delete save;
    --count;
}


template <typename T>
listIterator<T> list<T>::insert(listIterator<T> before, const T& value) {
    link<T>* newLink = new link<T>(value);
    link<T>* current = before.currentLink;
    ++count;

    if (current == 0) { // appending - inserting before the end
        if (lastLink == 0) { // the list was empty
            firstLink = newLink;
            lastLink = newLink;
        }
        else { // prepending before an existing link
            lastLink->nextLink = newLink;
            newLink->prevLink = lastLink;
            lastLink = newLink;
        }
    }
    else { // there will be at least one item after it
        newLink->nextLink = current;
        newLink->prevLink = current->prevLink;
        current->prevLink = newLink;
        if (newLink->prevLink != 0) { // inserting at the beginning
            (newLink->prevLink)->nextLink = newLink;
        }
        else {
            firstLink = newLink;
        }
    }

    return(iterator(newLink));
}

template <typename T>
void list<T>::insert(iterator before, const_iterator beg2, const_iterator end2) {
    for (const_iterator it = beg2; it != end2; ++it) insert(before, *it);
}

template <typename T>
void list<T>::erase(listIterator<T> start, listIterator<T> stop) {
    // remove values from the range of elements
    link<T>* prev = start.currentLink->prevLink;
    link<T>* last = stop.currentLink;
    if (prev == 0) {     // removing initial portion of list
        firstLink = last;
        if (last == 0)  lastLink = 0;
        else            last->prevLink = 0;
    }
    else {
        prev->nextLink = last;
        if (last == 0)  lastLink = prev;
        else            last->prevLink = prev;

    }
    // now delete the values
    while (start != stop) {
        link<T>* todelete = start.currentLink;
        ++start;
        delete todelete;
        --count;
    }
}

template <typename T>
listIterator<T> list<T>::erase(listIterator<T> iter)
{
    listIterator<T> next;
    next = iter;
    ++next;
    erase(iter, next);
    return(next);
}

#endif


