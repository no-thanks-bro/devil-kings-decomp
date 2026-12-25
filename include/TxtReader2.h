#ifndef TXTREADER2_H
#define TXTREADER2_H

#include "eekernel.h"
#include "libc.h"
#include "sifdev.h"
#include "stdio.h"
#include "types.h"

/* Reads a text file on the developers' PC word by word. Not used by the game: only its strings remain. GUESS: the
   members and the behaviour of the functions are derived from the strings; none of their code is in the game. */
class TxtReader2
{
public:
    enum
    {
        NAME_SIZE = 256,
        WORD_SIZE = 256
    };

    char *text;           /* the whole file */
    char *next;           /* the part that is not read yet */
    char word[WORD_SIZE]; /* the current word */

    /* True if there are no more words. */
    bool isEnd() { return strcmp(word, "") == 0; }

    /* Converts a decimal number, or a hexadecimal one with the prefix 0x */
    static int toNumber(const char *str)
    {
        if (strncmp(str, "0x", 2) == 0)
            return strtol(str + 2, NULL, 16);
        return strtol(str, NULL, 10);
    }

    bool open(const char *name, char *buf)
    {
        char path[NAME_SIZE];

        sceSnprintf(path, NAME_SIZE, "host0:%s", name);
        int fd = sceOpen(path, SCE_RDONLY);
        if (fd >= 0) {
            int size = sceLseek(fd, 0, SCE_SEEK_END);
            sceLseek(fd, 0, SCE_SEEK_SET);
            sceRead(fd, buf, size);
            sceClose(fd);
            buf[size] = '\0';
            text = next = buf;
            scePrintf("TxtReader2 opened [%s]\n", path);
            return true;
        }
        scePrintf("TxtReader2 open failed [%s]\n", path);
        return false;
    }

    static bool isSeparator(char c) { return c != '\0' && strrchr(" ,\t\n\r", c) != NULL; }

    /* Reads the next word; it is empty at the end of the file */
    char *readWord()
    {
        while (isSeparator(*next))
            next++;
        word[0] = '\0';
        sscanf(next, "%s", word);
        while (*next != '\0' && !isSeparator(*next))
            next++;
        return word;
    }

    int readNumber() { return toNumber(readWord()); }
};

#endif
