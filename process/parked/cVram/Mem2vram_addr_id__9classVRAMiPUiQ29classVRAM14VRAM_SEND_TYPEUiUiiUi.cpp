/* 90.58%, flow: ours 222 instructions, 223 in the game. `this` gets $s4, needs $s3, and `kind` the other way round; an `li $v0, 11` that
   nothing reads stands around the block of `kind == 6`. Excluded: an empty test or an empty `case` for 11 (the compiler takes it away
   without a trace), the first test as one `&&`, texNo unsigned, permute.py (1 minute). Next: a test for 11 whose body falls away late. */
/* Loads the textures of a file, if they are not there yet. Returns the first entry in Vinfo. */
u32 classVRAM::Mem2vram_addr_id(int fileNo, u32 *file, VRAM_SEND_TYPE type, u32 addr, u32 clutNo, int kind, u32 flag)
{
    int sent = 0;
    int addOn;
    int no;
    int texNo;

    if (type == VRAM_SEND_2) {
        if (fileNo != -1) {
            int found = Tex_dat_ck(fileNo, file);
            if (found != -1)
                return found;
        }
    }
    if (type != VRAM_SEND_2) {
        if (isAddOnArea(kind) == 1) {
            addOn = 1;
            texNo = VinfoSub[kind].texNo;
            if (addr == NEXT_FREE)
                addr = VinfoSub[kind].texAddr;
            if (clutNo == NEXT_FREE)
                clutNo = VinfoSub[kind].loadClutNo;
        } else {
            addOn = 0;
            texNo = VinfoSub[kind].texStart;
        }
    } else {
        texNo = GetUsefulVramInfoNo(VRAM_RTRANS0);
        addOn = 1;
    }
    if (file == 0)
        return texNo;
    if (type == VRAM_SEND_0) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            LoadImageTim2(texNo, file, addr, clutNo);
            sent = 1;
        } else {
            texNo = no;
        }
    } else if (type == VRAM_SEND_1) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            MappingT32(fileNo, kind, texNo, file, addr, clutNo, kind == VRAM_EFF ? 2 : 1, flag);
            sent = 1;
            LoadImageT32s(texNo);
        } else {
            texNo = no;
        }
    } else if (type == VRAM_SEND_2) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            MappingT32(fileNo, kind, texNo, file, addr, clutNo, kind == VRAM_EFF ? 2 : 1, flag);
            sent = 1;
        } else {
            texNo = no;
        }
    }
    if (sent == 1) {
        if (kind == VRAM_SYSTEM) {
            Vinfo[texNo].fileNo = -1;
            Vinfo[texNo].file = 0;
        }
        count++;
        if (addOn == 1) {
            if (type == VRAM_SEND_2) {
                VinfoSub[kind].texNo += Vinfo[texNo].num;
            } else {
                VinfoSub[kind].texNo += Vinfo[texNo].num;
                VinfoSub[kind].loadClutNo += Vinfo[texNo].clutTotal;
                VinfoSub[kind].texAddr += Vinfo[texNo].totalSize;
            }
        }
    }
    return texNo;
}
