/* 94.12%, order only, 4 places: the game loads the address of the request (lui, addiu) before the test of `no` and copies `buf`
   in the delay slot of its branch; ours copies first and has the addiu in the slot. With `p = buf` directly behind the test the
   slot is right, but `no` stays in $a0 (49 instructions, the copy to $t1 is missing), and i does not get $a0.
   Excluded: every place of `p = buf`, of `data = buf` and of the loads of `req` (272 versions), a copy of `no`, req->data[i], while, permute.py.
   A hint: with `req->file = no;` moved up behind the test, `no` does get $t1 (80.39%). Also excluded: buf as MC_DATA* or void*, no as int, file or req set
   at other places. Next: what else keeps `no` out of $a0. */
int mcSetFileWorkArea(u32 no, u8* buf) {
    MC_REQUEST* req = &mcWork.req;
    MC_FILE* file;
    u8* p = buf;
    MC_DATA* data;
    int i;

    if (no >= FILE_NUM) {
        return MC_ERROR_FILE_NO;
    }
    file = &mcWork.file[no];
    if (file->type == MC_FILE_NONE) {
        return MC_ERROR_NO_FILE_INFO;
    }
    if (file->type != MC_FILE_SAVE) {
        return MC_ERROR_FILE_TYPE;
    }
    req->buf = p;
    req->data = (MC_DATA*)p;
    p += file->data_num * sizeof(MC_DATA);
    req->sys = p;
    p += file->sys_size;
    req->sys_trailer = (MC_TRAILER*)p;
    p += sizeof(MC_TRAILER);
    data = (MC_DATA*)buf;
    for (i = 0; i < file->data_num; i++) {
        data->header = p;
        p += file->header_size;
        data->trailer = (MC_TRAILER*)p;
        p += sizeof(MC_TRAILER);
        data++;
    }
    req->body = p;
    p += file->body_size;
    req->body_trailer = (MC_TRAILER*)p;
    req->file = no;
    return MC_OK;
}

