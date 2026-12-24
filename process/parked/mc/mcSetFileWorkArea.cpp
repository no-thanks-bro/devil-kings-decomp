/* 94.12%, order only, 4 places: the game loads the address of the request (lui, addiu) before the test of `no` and copies `buf`
   in the delay slot of its branch; ours copies first and has the addiu in the slot. With `p = buf` behind the test the
   order is right, but `no` stays in $a0. Excluded: every place of `p = buf` and of the loads of `req` and `data`, the
   parameter itself as the pointer that walks, permute.py from this form (6,237
   versions) and for 6 minutes from the other. Next: another type of the parameters. */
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

