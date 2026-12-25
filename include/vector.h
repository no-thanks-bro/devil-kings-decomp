/* The STLport vector of the C++ library, as far as the game uses it. */
#ifndef VECTOR_H
#define VECTOR_H

#include <new>
#include "libc.h"
#include "types.h"

namespace _STL
{

struct __true_type
{
};
struct __false_type
{
};

/* Whether a type can be copied as bytes: numbers and pointers. */
template <class T> struct __type_traits
{
    typedef __false_type is_POD_type;
};
template <class T> struct __type_traits<T *>
{
    typedef __true_type is_POD_type;
};

template <class T> class allocator
{
public:
    allocator() {}
    allocator(const allocator &) {}
    T *allocate(u32 n, const void * = 0) const { return n != 0 ? (T *)::operator new(n * sizeof(T)) : 0; }
    void deallocate(T *p, u32) const
    {
        if (p != 0)
            ::operator delete(p);
    }
};

template <class T> inline const T &max(const T &a, const T &b) { return a < b ? b : a; }

/* The allocator (empty, but takes 4 bytes) and the end of the allocated memory. */
template <class T, class Alloc> class _STLP_alloc_proxy : public Alloc
{
public:
    _STLP_alloc_proxy(const Alloc &a, T p) : Alloc(a), _M_data(p) {}

    T _M_data; /* 0x04 */
};

template <class T> inline void _Destroy(T *p) { p->~T(); }

template <class T> inline void __destroy(T *first, T *last, const __false_type &)
{
    for (; first != last; ++first)
        _Destroy(first);
}
template <class T> inline void __destroy(T *, T *, const __true_type &) {}

template <class T> inline void _Destroy(T *first, T *last)
{
    __destroy(first, last, typename __type_traits<T>::is_POD_type());
}

template <class T> inline void _Construct(T *p, const T &value) { new (p) T(value); }

template <class T> inline T *__uninitialized_copy(const T *first, const T *last, T *result, const __false_type &)
{
    T *cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(cur, *first);
    return cur;
}

template <class T> inline T *__uninitialized_copy(const T *first, const T *last, T *result, const __true_type &)
{
    return last == first ? result : (T *)memmove(result, first, (const char *)last - (const char *)first) + (last - first);
}

template <class T> inline T *__copy(const T *first, const T *last, T *result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template <class T> inline T *__copy_ptrs(const T *first, const T *last, T *result, const __false_type &)
{
    return __copy(first, last, result);
}

template <class T> inline T *__copy_ptrs(const T *first, const T *last, T *result, const __true_type &)
{
    return __uninitialized_copy(first, last, result, __true_type());
}

template <class T> inline T *__copy_backward_ptrs(const T *first, const T *last, T *result)
{
    for (int n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}

template <class T> inline void fill(T *first, T *last, const T &value)
{
    for (; first != last; ++first)
        *first = value;
}

template <class T> inline T *fill_n(T *first, u32 n, const T &value)
{
    for (; n > 0; --n, ++first)
        *first = value;
    return first;
}

template <class T> inline T *uninitialized_fill_n(T *first, u32 n, const T &value)
{
    T *cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(cur, value);
    return cur;
}

inline void __stl_throw_out_of_range(const char *name)
{
    puts(name);
    abort();
}

template <class T, class Alloc> class _Vector_base
{
public:
    _Vector_base(const Alloc &a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0) {}
    _Vector_base(u32 n, const Alloc &a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
    {
        _M_start = _M_end_of_storage.allocate(n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + n;
    }
    ~_Vector_base()
    {
        if (_M_start != 0)
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }

protected:
    T *_M_start;                                     /* 0x00 */
    T *_M_finish;                                    /* 0x04 */
    _STLP_alloc_proxy<T *, Alloc> _M_end_of_storage; /* 0x08 */
};

template <class T, class Alloc = allocator<T> > class vector : public _Vector_base<T, Alloc>
{
public:
    typedef T value_type;
    typedef T *iterator;
    typedef const T *const_iterator;
    typedef u32 size_type;
    typedef typename __type_traits<T>::is_POD_type _IsPODType;

    vector(const Alloc &a = Alloc()) : _Vector_base<T, Alloc>(a) {}
    vector(const vector &x) : _Vector_base<T, Alloc>(x.size(), x.get_allocator())
    {
        _M_finish = __uninitialized_copy(x._M_start, x._M_finish, _M_start, _IsPODType());
    }
    ~vector() { _Destroy(_M_start, _M_finish); }

    Alloc get_allocator() const { return (const Alloc &)_M_end_of_storage; }

    iterator begin() { return _M_start; }
    const_iterator begin() const { return _M_start; }
    iterator end() { return _M_finish; }
    const_iterator end() const { return _M_finish; }
    size_type size() const { return size_type(_M_finish - _M_start); }
    size_type capacity() const { return size_type(_M_end_of_storage._M_data - _M_start); }
    bool empty() const { return begin() == end(); }
    T &operator[](size_type n) { return *(begin() + n); }
    const T &operator[](size_type n) const { return *(begin() + n); }
    T &at(size_type n)
    {
        _M_range_check(n);
        return (*this)[n];
    }
    T &front() { return *begin(); }
    T &back() { return *(end() - 1); }

    void reserve(size_type n);
    vector &operator=(const vector &x);

    void push_back(const T &x)
    {
        if (_M_finish != _M_end_of_storage._M_data) {
            _Construct(_M_finish, x);
            ++_M_finish;
        } else {
            _M_insert_overflow(_M_finish, x, _IsPODType(), 1, true);
        }
    }
    void pop_back()
    {
        --_M_finish;
        _Destroy(_M_finish);
    }
    iterator erase(iterator position)
    {
        if (position + 1 != end())
            __copy_ptrs(position + 1, _M_finish, position, _IsPODType());
        --_M_finish;
        _Destroy(_M_finish);
        return position;
    }
    iterator erase(iterator first, iterator last)
    {
        T *i = __copy_ptrs(last, _M_finish, first, _IsPODType());
        _Destroy(i, _M_finish);
        _M_finish = i;
        return first;
    }
    void resize(size_type n, T x)
    {
        if (n < size())
            erase(begin() + n, end());
        else
            _M_fill_insert(end(), n - size(), x);
    }
    void resize(size_type n) { resize(n, T()); }
    void clear() { erase(begin(), end()); }

protected:
    void _M_range_check(size_type n) const
    {
        if (n >= size())
            __stl_throw_out_of_range("vector");
    }
    T *_M_allocate_and_copy(size_type n, const T *first, const T *last)
    {
        T *result = _M_end_of_storage.allocate(n);
        __uninitialized_copy(first, last, result, _IsPODType());
        return result;
    }
    void _M_clear()
    {
        _Destroy(_M_start, _M_finish);
        _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
    void _M_set(T *s, T *f, T *e)
    {
        _M_start = s;
        _M_finish = f;
        _M_end_of_storage._M_data = e;
    }
    /* For numbers and pointers. */
    void _M_insert_overflow(T *position, const T &x, const __true_type &, size_type n, bool atend = false)
    {
        const size_type old_size = size();
        const size_type len = old_size + max(old_size, n);
        T *new_start = _M_end_of_storage.allocate(len);
        T *new_finish = __uninitialized_copy(_M_start, position, new_start, __true_type());
        new_finish = fill_n(new_finish, n, x);
        if (!atend)
            new_finish = __uninitialized_copy(position, _M_finish, new_finish, __true_type());
        _M_clear();
        _M_set(new_start, new_finish, new_start + len);
    }
    void _M_insert_overflow(T *position, const T &x, const __false_type &, size_type n, bool atend = false)
    {
        const size_type old_size = size();
        const size_type len = old_size + max(old_size, n);
        T *new_start = _M_end_of_storage.allocate(len);
        T *new_finish = new_start;
        new_finish = __uninitialized_copy(_M_start, position, new_start, _IsPODType());
        if (n == 1) {
            _Construct(new_finish, x);
            ++new_finish;
        } else {
            new_finish = uninitialized_fill_n(new_finish, n, x);
        }
        if (!atend)
            new_finish = __uninitialized_copy(position, _M_finish, new_finish, _IsPODType());
        _M_clear();
        _M_set(new_start, new_finish, new_start + len);
    }
    void _M_fill_insert(iterator position, size_type n, const T &x);
};

template <class T, class Alloc> void vector<T, Alloc>::reserve(size_type n)
{
    if (capacity() < n) {
        const size_type old_size = size();
        T *tmp;
        if (_M_start) {
            tmp = _M_allocate_and_copy(n, _M_start, _M_finish);
            _M_clear();
        } else {
            tmp = _M_end_of_storage.allocate(n);
        }
        _M_set(tmp, tmp + old_size, tmp + n);
    }
}

template <class T, class Alloc> vector<T, Alloc> &vector<T, Alloc>::operator=(const vector<T, Alloc> &x)
{
    if (&x != this) {
        const size_type xlen = x.size();
        if (xlen > capacity()) {
            T *tmp = _M_allocate_and_copy(xlen, (const T *)x._M_start + 0, (const T *)x._M_finish + 0);
            _M_clear();
            _M_start = tmp;
            _M_end_of_storage._M_data = _M_start + xlen;
        } else if (size() >= xlen) {
            T *i = __copy_ptrs((const T *)x._M_start + 0, (const T *)x._M_finish + 0, _M_start, _IsPODType());
            _Destroy(i, _M_finish);
        } else {
            __copy_ptrs((const T *)x._M_start, (const T *)x._M_start + size(), _M_start, _IsPODType());
            __uninitialized_copy((const T *)x._M_start + size(), (const T *)x._M_finish + 0, _M_finish, _IsPODType());
        }
        _M_finish = _M_start + xlen;
    }
    return *this;
}

template <class T, class Alloc> void vector<T, Alloc>::_M_fill_insert(iterator position, size_type n, const T &x)
{
    if (n != 0) {
        if (size_type(_M_end_of_storage._M_data - _M_finish) >= n) {
            T x_copy = x;
            const size_type elems_after = _M_finish - position;
            T *old_finish = _M_finish;
            if (elems_after > n) {
                __uninitialized_copy(_M_finish - n, _M_finish, _M_finish, _IsPODType());
                _M_finish += n;
                __copy_backward_ptrs(position, old_finish - n, old_finish);
                fill(position, position + n, x_copy);
            } else {
                uninitialized_fill_n(_M_finish, n - elems_after, x_copy);
                _M_finish += n - elems_after;
                __uninitialized_copy(position, old_finish, _M_finish, _IsPODType());
                _M_finish += elems_after;
                fill(position, old_finish, x_copy);
            }
        } else {
            _M_insert_overflow(position, x, _IsPODType(), n);
        }
    }
}

} /* namespace _STL */

using _STL::vector;

#endif
