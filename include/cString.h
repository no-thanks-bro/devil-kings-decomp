#ifndef CSTRING_H
#define CSTRING_H

#include "types.h"

/* A character string of variable length. */
class cString
{
public:
    cString();
    cString(const char *s);
    cString(const cString &s);
    ~cString();
    cString &operator=(const cString &s);
    cString &operator+=(const cString &s);
    cString &operator+=(const char *s);
    cString operator+(const cString &s) const;
    cString operator+(const char *s) const;
    bool operator==(const cString &s) const;
    bool operator!=(const cString &s) const;
    const char *c_str() const;
    int size() const;
    int rfind(char c) const;
    cString substr(int pos) const;
    void erase(int pos);
    int find_last_of(const cString &set) const;
    void clear();

private:
    void copy(const char *s);

    static const char *const m_null; /* the empty string: a constant, never freed */

    const int npos; /* 0x00: the return value for "not found" */
    char *str;      /* 0x04 */
};

#endif
