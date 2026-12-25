/* A character string of variable length. */
#include "cString.h"
#include "libc.h"

const char *const cString::m_null = "";

cString::cString() : npos(-1), str((char *)m_null)
{
}

cString::cString(const char *s) : npos(-1), str((char *)m_null)
{
    if (s != NULL && strlen(s) != 0)
        copy(s);
}

cString::cString(const cString &s) : npos(-1), str((char *)m_null)
{
    if (s.size() != 0)
        copy(s.c_str());
}

cString::~cString()
{
    clear();
}

cString &cString::operator=(const cString &s)
{
    if (this != &s) {
        clear();
        if (s.size() != 0)
            copy(s.c_str());
    }
    return *this;
}

cString &cString::operator+=(const cString &s)
{
    char *sum = new char[size() + s.size() + 1];
    strcpy(sum, c_str());
    strcat(sum, s.c_str());
    clear();
    copy(sum);
    delete[] sum;
    return *this;
}

cString &cString::operator+=(const char *s)
{
    return *this += cString(s);
}

cString cString::operator+(const cString &s) const
{
    return cString(*this) += s;
}

cString cString::operator+(const char *s) const
{
    return cString(*this) += cString(s);
}

bool cString::operator==(const cString &s) const
{
    return strcmp(str, s.str) == 0;
}

bool cString::operator!=(const cString &s) const
{
    return !(*this == s);
}

const char *cString::c_str() const
{
    return str;
}

int cString::size() const
{
    return strlen(str);
}

int cString::rfind(char c) const
{
    char *found = strrchr(str, c);
    if (found != NULL)
        return found - str;
    return npos;
}

cString cString::substr(int pos) const
{
    return cString(str + pos);
}

void cString::erase(int pos)
{
    str[pos] = '\0';
}

int cString::find_last_of(const cString &set) const
{
    int last = -1;
    for (int i = 0; i < set.size(); i++) {
        int pos = rfind(set.str[i]);
        if (last < pos)
            last = pos;
    }
    return last;
}

void cString::clear()
{
    if (str != m_null) {
        if (str != NULL)
            delete[] str;
        str = (char *)m_null;
    }
}

void cString::copy(const char *s)
{
    char *p = new char[strlen(s) + 1];
    strcpy(p, s);
    str = p;
}
