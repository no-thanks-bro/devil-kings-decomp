/* Merges several sound banks into one. Never called. */
#include "PhdMerge.h"
#include "emlPhd.h"
#include "libc.h"

enum { NO_PROG = 0xFFFFFFFF };

/* Merges the headers of several sound banks. No two banks may contain a program with the same number. Returns the
   size of the new header, -1 = a program number occurs twice. */
int PhdMerge(void *out, void **phd, int num)
{
    PHD_HEAD *head = (PHD_HEAD *)out;
    PHD_HEAD *in;
    u32 offset;
    u32 pos;
    int i, j, k;
    PHD_PROG_CHUNK *in_progs;

    head->id = PHD_ID_HEAD;
    head->size = sizeof(PHD_HEAD);
    head->version = 1;
    head->file_size = 0;
    head->bd_size = 0;
    head->prog_offset = 0;
    head->smpl_offset = 0;
    head->vagi_offset = 0;
    for (i = 0; i < num; i++) {
        in = (PHD_HEAD *)phd[i];
        head->bd_size += in->bd_size;
    }

    /* the programs */
    offset = sizeof(PHD_HEAD);
    head->prog_offset = offset;
    PHD_PROG_CHUNK *progs = (PHD_PROG_CHUNK *)((u8 *)head + offset);
    u16 smpl_num = 0;
    u32 max = 0;
    progs->id = PHD_ID_PROG;
    progs->size = 0;
    progs->max = 0;
    progs->reserved = 0xFFFFFFFF;
    for (i = 0; i < num; i++) {
        in = (PHD_HEAD *)phd[i];
        in_progs = (PHD_PROG_CHUNK *)((u8 *)in + in->prog_offset);
        if (max < in_progs->max)
            max = in_progs->max;
    }
    progs->max = max;
    for (i = 0; i < (int)(max + 1); i++)
        progs->offset[i] = NO_PROG;
    pos = sizeof(PHD_PROG_CHUNK) + (max + 1) * sizeof(u32);
    for (i = 0; i < num; i++) {
        in = (PHD_HEAD *)phd[i];
        in_progs = (PHD_PROG_CHUNK *)((u8 *)in + in->prog_offset);
        PHD_SMPL_CHUNK *in_smpls = (PHD_SMPL_CHUNK *)((u8 *)in + in->smpl_offset);
        for (j = 0; j < (int)(in_progs->max + 1); j++) {
            if (in_progs->offset[j] == NO_PROG)
                continue;
            PHD_PROG *src = (PHD_PROG *)((u8 *)in_progs + in_progs->offset[j]);
            if (progs->offset[j] != NO_PROG)
                return -1;
            PHD_PROG *dst = (PHD_PROG *)((u8 *)progs + pos);
            progs->offset[j] = pos;
            u32 split_pos = pos + sizeof(PHD_PROG);
            pos = split_pos + src->split_num * sizeof(PHD_SPLIT);
            *dst = *src;
            for (k = 0; k < dst->split_num; k++) {
                dst->split[k] = src->split[k];
                dst->split[k].smpl += smpl_num;
            }
        }
        smpl_num += in_smpls->max + 1;
    }
    while (pos & 0xF)
        ((u8 *)progs)[pos++] = 0xFF;
    progs->size = pos;
    offset += pos;

    /* the samples */
    head->smpl_offset = offset;
    PHD_SMPL_CHUNK *smpls = (PHD_SMPL_CHUNK *)((u8 *)head + offset);
    smpls->id = PHD_ID_SMPL;
    smpls->size = 0;
    smpls->max = 0;
    smpls->reserved = 0xFFFFFFFF;
    u16 vagi_num = 0;
    pos = sizeof(PHD_SMPL_CHUNK);
    for (i = 0; i < num; i++) {
        in = (PHD_HEAD *)phd[i];
        PHD_SMPL_CHUNK *in_smpls = (PHD_SMPL_CHUNK *)((u8 *)in + in->smpl_offset);
        PHD_VAGI_CHUNK *in_vagis = (PHD_VAGI_CHUNK *)((u8 *)in + in->vagi_offset);
        smpls->max += in_smpls->max + 1;
        PHD_SMPL *dst = (PHD_SMPL *)((u8 *)smpls + pos);
        for (j = 0; j < (int)(in_smpls->max + 1); j++) {
            dst[j] = in_smpls->smpl[j];
            dst[j].vagi += vagi_num;
        }
        pos += (in_smpls->max + 1) * sizeof(PHD_SMPL);
        vagi_num += in_vagis->max + 1;
    }
    smpls->max--;
    while (pos & 0xF)
        ((u8 *)smpls)[pos++] = 0xFF;
    smpls->size = pos;
    offset += pos;

    /* the positions of the sound data */
    head->vagi_offset = offset;
    PHD_VAGI_CHUNK *vagis = (PHD_VAGI_CHUNK *)((u8 *)head + offset);
    vagis->id = PHD_ID_VAGI;
    vagis->size = 0;
    vagis->max = 0;
    vagis->reserved = 0xFFFFFFFF;
    u32 bd_size = 0;
    pos = sizeof(PHD_VAGI_CHUNK);
    for (i = 0; i < num; i++) {
        in = (PHD_HEAD *)phd[i];
        PHD_VAGI_CHUNK *in_vagis = (PHD_VAGI_CHUNK *)((u8 *)in + in->vagi_offset);
        vagis->max += in_vagis->max + 1;
        PHD_VAGI *dst = (PHD_VAGI *)((u8 *)vagis + pos);
        for (j = 0; j < (int)(in_vagis->max + 1); j++) {
            dst[j] = in_vagis->vagi[j];
            dst[j].offset += bd_size;
        }
        pos += (in_vagis->max + 1) * sizeof(PHD_VAGI);
        bd_size += in->bd_size;
    }
    vagis->max--;
    while (pos & 0xF)
        ((u8 *)vagis)[pos++] = 0xFF;
    vagis->size = pos;
    offset += pos;
    head->file_size = offset;
    return offset;
}

/* Merges the sound data of the banks; returns its size */
int BdMerge(void *out, void **phd, void **bd, int num)
{
    int size = 0;

    for (int i = 0; i < num; i++) {
        PHD_HEAD *head = (PHD_HEAD *)phd[i];
        memcpy((u8 *)out + size, bd[i], head->bd_size);
        size += head->bd_size;
    }
    return size;
}

void PhdBdMerge(void *phd_out, void *bd_out, void **phd, void **bd, int num)
{
    PhdMerge(phd_out, phd, num);
    BdMerge(bd_out, phd, bd, num);
}
