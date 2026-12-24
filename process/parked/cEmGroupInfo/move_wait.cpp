/* 46 %, 351 instructions of 350: the whole function is read, the frame is 0x10 too large. Stuck: x and z live on the stack in the game (0x20,
   0x24), i in $s5 and the block of the camera in $fp; ours have x and z in $fp and $s7 and the addresses of clipBlock on the stack.
   Next idea: own counters for the four loops (as in Initialize), center inside of the loop, lreg.py. */
/* Whether two squares of the stage are more than two apart. */
static inline int blockFarCk(int a, int b)
{
    int ax = a % cEmGroupInfo::BLOCK_NUM;
    int az = a / cEmGroupInfo::BLOCK_NUM;
    int bx = b % cEmGroupInfo::BLOCK_NUM;
    int bz = b / cEmGroupInfo::BLOCK_NUM;

    return bx < ax - 2 || ax + 2 < bx || bz < az - 2 || az + 2 < bz;
}

/* Takes the groups that come near the camera out of the squares of the stage. */
void cEmGroupInfo::move_wait()
{
    VEC pos;
    VEC center;
    int i;

    if (Game.get_pRoom()->startEvtFlag == 1)
        gameStart = 1;
    full = 0;
    copyVec(pos, CamWork.get_pos());
    int x = (int)(pos[0] / 200.0f);
    int z = (int)(pos[2] / 200.0f);
    int blockNo = EmCtrl.getBlockNo(pos);
    clipBlockNum = 0;
    for (i = 0; i < 27; i++) {
        int no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no >= 0) {
            center[0] = (no % BLOCK_NUM) * 200.0f + 100.0f;
            center[1] = pos[1];
            center[2] = (no / BLOCK_NUM) * 200.0f + 100.0f;
            if (blockNo == no || CamWork.CheckViewVolumeXZEm(center, 40.0f, 0) == 1) {
                clipBlock[clipBlockNum].dist = lengthXZ(center, pos);
                clipBlock[clipBlockNum].no = no;
                clipBlockNum++;
            }
        }
    }
    for (i = 0; i < clipBlockNum; i++) {
        for (; i < clipBlockNum; i++) {
            if (clipBlock[i + 1].dist < clipBlock[i].dist) {
                CLIP_BLOCK tmp = clipBlock[i];
                clipBlock[i] = clipBlock[i + 1];
                clipBlock[i + 1] = tmp;
            }
        }
    }
    EM_GROUP_INFO *p = geneHozon[geneHozonNo].group;
    if (p && p->state == GROUP_WAIT) {
        if (blockFarCk(blockNo, p->blockNo - 1) == 1)
            clrGeneHozon(geneHozonNo);
    }
    geneHozonNo++;
    if (geneHozonNo >= GENE_HOZON_MAX)
        geneHozonNo = 0;
    for (i = 0; i < clipBlockNum; i++) {
        int no = clipBlock[i].no;
        EM_GROUP_INFO *next;

        for (p = block.first[no]; p; p = next) {
            u8 force = 0;

            next = p->next;
            if (p->flag & GROUP_NO_DISP)
                continue;
            if (p->flag & GROUP_LEFT) {
                p->flag &= ~GROUP_LEFT;
                continue;
            }
            if (p->flag & GROUP_BEATEN)
                continue;
            if (p->flag & GROUP_REMOVE) {
                delArray(p, p->blockNo - 1);
                p->blockNo = 0;
                AddEmGroupInfo_die(p);
                p->flag &= ~GROUP_REMOVE;
                continue;
            }
            p->liveNum = 0;
            for (int j = 0; j < p->infoNum; j++) {
                if (!(p->info[j].flag & EM_INFO_DEAD))
                    p->liveNum++;
            }
            if (p->liveNum == 0)
                continue;
            if (p->flag & GROUP_FORCE)
                force = 1;
            else if (emNum + p->liveNum > EM_NUM_MAX)
                continue;
            f32 rate = 0;
            if (CamWork.CheckViewVolumeXZEm(p->pos, 1.0f, force) == 1)
                rate = 1.0f;
            if (rate == 0)
                continue;
            if (emNum + p->liveNum > EM_NUM_MAX && ckEmGroupInfo_act_wait(p, p->liveNum)) {
                full = 1;
                return;
            }
            emNum += p->liveNum;
            p->timer = 120;
            delArray(p, p->blockNo - 1);
            p->blockNo = 0;
            AddEmGroupInfo_act_wait(p);
            if (gameStart == 0)
                return;
        }
    }
}
