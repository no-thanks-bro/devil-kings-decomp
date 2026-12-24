/* 57%, 425 instructions, the game 429. Beginning, first loop and the packets behind the second loop are right.
   Stuck: in the second loop the game copies TEX0 twice (`daddu t1,a2` behind the load, `daddu s4,a2` before the inner loop), and
   the value that lives over the calls is the copy; ours keeps the first one, which then takes s2 and moves all registers.
   Excluded: signed and unsigned locals, one or three variables, sceGsTex0 bit fields in a local (no copies, 419 instructions),
   inline functions that take TEX0 by value or by reference.
   The code is much closer than 57%: the operations are the game's, everything else follows from the two copies. In the game `org` (t1) is used at every place behind the first
   switch, also in front of the new value of tex0, and `old` (s4) at every place behind the inner loop: neither copy is replaced by its source.
   Excluded as well (16 forms): the member read again in place of `org`, the shift written out again behind the calls or as an inline function (437 to 441 instructions),
   `org` loaded first, chained copies, do { } while (0) around the copies, tex0 changed in two steps, `load` in front of `old`.
   Next idea: a copy that appears only after gcse: a value worked out twice, once in another width (as `s16 row` in Color_edit_cursol_disp of sub_vram).
   Older idea: what keeps gcse.c from replacing the copy: the first variable is set anew before the first use of the copy. */
/* Registers the textures of a file from Vinfo[no] on and makes a chain of its packets that the drawing chain can call.
   mode: 1 = a texture loads its palette when it is used; flag 1 = make the chain again. */
void MappingT32(int fileNo, u32 kind, u32 no, u32 *file, u32 addr, u32 clutNo, u32 mode, int flag)
{
    T32_FILE *t32 = (T32_FILE *)file;
    VRAM_INFO *first = &Vinfo[no];
    T32_TEXTURE *texture = t32->texture;
    QWORD *image = (QWORD *)((u8 *)file + t32->image);
    QWORD *clut = (QWORD *)((u8 *)file + t32->clut);
    u32 num = t32->num & T32_NUM;
    u32 clutNow = clutNo;
    u32 clutTotal = 0;
    u32 i;
    QWORD *gif;
    VRAM_INFO *info;
    u64 tex0;

    for (i = 0; i < num; i++, texture++) {
        info = &Vinfo[no + texture->no];
        info->used = 1;
        info->isT32 = 1;
        tex0 = texture->tex0;
        if (texture->clutNum) {
            switch (tex0 >> 20 & 0x3f) {
            case SCE_GS_PSMT8:
                for (u32 j = 0; j < texture->clutNum; j++)
                    clutTotal += 4;
                break;
            case SCE_GS_PSMT4:
                for (u32 j = 0; j < texture->clutNum; j++) {
                    if (kind == VRAM_EFF)
                        clutTotal += 4;
                    else
                        clutTotal += 1;
                }
                break;
            }
        }
    }

    texture = t32->texture;
    for (i = 0; i < num; i++, texture++) {
        info = &Vinfo[no + texture->no];
        info->used = 1;
        info->isT32 = 1;
        tex0 = texture->tex0;
        u64 org = tex0;
        info->clutTotal = clutTotal;
        if (texture->clutNum) {
            switch (tex0 >> 20 & 0x3f) {
            case SCE_GS_PSMT8:
                info->clutNum = texture->clutNum;
                break;
            case SCE_GS_PSMT4:
                info->clutNum = texture->clutNum;
                break;
            default:
                info->clutNum = 0;
                info->clutTotal = 0;
                break;
            }
        }
        u32 size = texture->size >> 8;
        info->size = size;
        first->totalSize += size;
        int offset = org & 0x3fff;
        tex0 = (org & ~(u64)0x3fff) | (((org & 0x3fff) + addr) & 0x3fff);
        info->height = 1 << (int)(org >> 30 & 0xf);
        info->width = 1 << (int)(org >> 26 & 0xf);
        info->clutAddr = clutNo + ((u16)(tex0 >> 37) & 0x3fff);
        info->image = image;
        info->clut = clut;
        info->num = num;
        info->imageNum = t32->imageNum;
        info->offset = offset;
        u64 old = tex0;
        u32 load = mode ^ 1;
        for (u32 j = 0; j < texture->clutNum; j++) {
            if (kind == VRAM_EFF)
                RegistClutInfo(VRAM_EFF, clutNow + j, SCE_GS_PSMT8, 1);
            else
                RegistClutInfo(kind, clutNow + j, tex0 >> 20 & 0x3f, 1);
        }
        info->file = file;
        info->fileNo = fileNo;
        clutNow += texture->clutNum;
        tex0 = (old & ~((u64)0x3fff << 37)) | (u64)(Get_clut_addr(kind, info->clutAddr) & 0x3fff) << 37;
        switch (load == 0) {
        case 1:
            tex0 = (tex0 & ~((u64)7 << 61)) | (u64)4 << 61;
            break;
        case 2:
            tex0 = (tex0 & ~((u64)7 << 61)) | (u64)5 << 61;
            break;
        }
        if (kind == VRAM_RTRANS0)
            tex0 = (tex0 & ~((u64)7 << 61)) | (u64)1 << 61;
        tex0 |= (u64)1 << 34;
        info->tex0 = tex0;
        info->tex1 = texture->tex1;
    }

    if (!(t32->num & T32_IS_MAPPED) || (flag & 1)) {
        u32 base;
        first->callImage[0].d[0] = (u64)((u32)image & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
        first->callImage[0].w[2] = 0;
        first->callImage[0].w[3] = 0;
        base = (u32)image;
        for (i = 0; i < t32->imageNum; i++) {
            image->w[1] += base;
            image->w[2] = VIF_FLUSH;
            image->w[3] = VIF_DIRECT | (u16)image->w[0];
            gif = (QWORD *)image->w[1] + 1;
            copyVec(&first->bitblt, gif);
            gif->w[1] += addr;
            image++;
        }
        image->d[0] = (u64)((u32)&first->callImage[1] & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
        image->w[2] = 0;
        image->w[3] = 0;
        first->imageEnd = image;
        first->callImage[1].d[0] = DMATAG_END | 2;
        first->callImage[1].w[2] = 0;
        first->callImage[1].w[3] = VIF_DIRECT | 2;
        first->callImage[2].d[0] = GIF_TAG(1, GIF_PACKED, 1);
        first->callImage[2].d[1] = 0xE;
        first->callImage[3].d[0] = 0xFF;
        first->callImage[3].d[1] = SCE_GS_TEXFLUSH;

        first->callClut[0].d[0] = (u64)((u32)clut & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
        first->callClut[0].w[2] = 0;
        first->callClut[0].w[3] = 0;
        base = (u32)clut;
        for (i = 0; i < t32->clutTagNum; i++) {
            clut->w[1] += base;
            clut->w[2] = VIF_FLUSH;
            clut->w[3] = VIF_DIRECT | (u16)clut->w[0];
            gif = (QWORD *)clut->w[1] + 1;
            *(u16 *)&gif->w[1] = Get_clut_addr(kind, clutNo + i);
            clut++;
        }
        clut->d[0] = (u64)((u32)&first->callClut[1] & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
        clut->w[2] = 0;
        clut->w[3] = 0;
        first->clutEnd = clut;
        first->callClut[1].d[0] = DMATAG_END | 2;
        first->callClut[1].w[2] = 0;
        first->callClut[1].w[3] = VIF_DIRECT | 2;
        first->callClut[2].d[0] = GIF_TAG(1, GIF_PACKED, 1);
        first->callClut[2].d[1] = 0xE;
        first->callClut[3].d[0] = 0xFF;
        first->callClut[3].d[1] = SCE_GS_TEXFLUSH;
        t32->num |= T32_IS_MAPPED;
    }
    FlushCache(0);
}
