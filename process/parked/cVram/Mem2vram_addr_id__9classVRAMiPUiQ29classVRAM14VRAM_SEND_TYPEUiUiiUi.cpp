/* 99.10%, regs, 2 places: the 6 of `kind == VRAM_SYSTEM` gets $a1, needs $v0, because the third arm below uses it again.
   The `li $v0, 11` that nothing reads is `if (kind == VRAM_EM)` with the same statement in both arms: they are merged after the registers are dealt
   out. With only two arms (`if (kind == VRAM_EM) count++; else count++;`) all 223 instructions are the game's, but `this` gets $s4 and `kind` $s3, the
   other way round (lreg.py --flags "-O2": kind 236.8, this 224.5): `this` needs one more use that disappears.
   `addOn == sent` gives the game's `lw` of sent; with `addOn == 1` it is a constant (GUESS: something else keeps sent == 1 known there).
   Excluded: the rest of the function in both arms (not merged), a third arm on type or map (its test stays), an assignment nobody reads
   in the arm, an inline function or a reference for the counter, switch.
   Next idea: another statement with `this` in both arms, or a pair of equal arms elsewhere in the function. */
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
        if (kind == VRAM_EM) {
            count++;
        } else if (kind == VRAM_SYSTEM) {
            count++;
        } else {
            count++;
        }
        if (addOn == sent) {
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
