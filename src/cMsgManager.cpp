/* The texts: loads the files with texts and fonts, reads the control codes, and draws the letters. */
#include "cMsgManager.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdStrManager.h"
#include "cMemory.h"
#include "hdd.h"

#define SOURCE_FILE "D:/muhon/prog/cMsgManager.cpp"

/* The colours of MSG_TAG_COLOR */
VEC f_vColorTable[] = {
    { 128.0f, 128.0f, 128.0f, 128.0f },
    { 64.0f, 64.0f, 64.0f, 128.0f },
    { 196.0f, 96.0f, 96.0f, 128.0f },
    { 96.0f, 196.0f, 96.0f, 128.0f },
    { 96.0f, 96.0f, 196.0f, 128.0f },
    { 196.0f, 196.0f, 96.0f, 128.0f },
};

/* The font textures are 256 x 256 pixels, from 0 to 255. */
#define FONT_UV_SCALE (1.0f / 255.0f)

/* Added to the texture coordinates of a letter: takes a third of a pixel off the top and the bottom, so that the
   letters above and below it do not show. */
static VEC fontUvAdd = { 0.0f, 0.35f * FONT_UV_SCALE, -0.0f, -0.35f * FONT_UV_SCALE };

/* The signs of MSG_TAG_EXTERNAL_CHAR */
static cMsgManager::EXTERNAL_CHAR externalCharTable[] = {
    { { 0.25f, 0.0f, 0.5f, 0.25f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.25f, 0.25f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { { 0.75f, 0.0f, 1.0f, 0.25f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { { 0.5f, 0.0f, 0.75f, 0.25f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.25f, 0.25f, 0.5f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
};

bool isMsgChar(s16 code)
{
    if (code >= 0) {
        return true;
    }
    return false;
}

bool isMsgCode(s16 code)
{
    if (code < 0) {
        return true;
    }
    return false;
}

bool isMsgReplaceCode(s16 code)
{
    return code <= MSG_REPLACE_TOP;
}

bool isCharDecorateMsgCode(s16 code)
{
    switch (code) {
    case MSG_TAG_COLOR:
    case MSG_TAG_COLOR_END:
    case MSG_TAG_SCALE:
    case MSG_TAG_SCALE_END:
    case MSG_TAG_SCALE_X:
    case MSG_TAG_SCALE_X_END:
    case MSG_TAG_SCALE_Y:
    case MSG_TAG_SCALE_Y_END:
        return true;
    }
    return false;
}

bool isMsgCloseCode(s16 code)
{
    switch (code) {
    case MSG_TAG_COLOR_END:
    case MSG_TAG_SCALE_END:
    case MSG_TAG_SCALE_X_END:
    case MSG_TAG_SCALE_Y_END:
        return true;
    }
    return false;
}

int getMsgCodeParamNum(s16 code)
{
    switch (code) {
    case 4:
    case MSG_TAG_PRIORITY:
    case MSG_TAG_TIME:
    case MSG_TAG_COLOR:
    case MSG_TAG_SCALE:
    case MSG_TAG_SCALE_X:
    case MSG_TAG_SCALE_Y:
    case 200:
    case MSG_TAG_TYPE_1:
    case MSG_TAG_EXTERNAL_CHAR:
        return 1;
    case MSG_TAG_TYPE_4:
        return 2;
    case MSG_TAG_TYPE_0:
    case 1004:
        return 3;
    }
    return 0;
}

cLoadFontCode::cLoadFontCode()
{
    file = NULL;
    header = NULL;
    code = NULL;
}

cLoadFontCode::~cLoadFontCode()
{
    unload();
}

int cLoadFontCode::load(void *file_)
{
    file = file_;
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    code = (FontCode *)(header + 1);
    isShared = 1;
    return 1;
}

int cLoadFontCode::load(u32 fileNo)
{
    file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    code = (FontCode *)(header + 1);
    isShared = 0;
    return 1;
}

void cLoadFontCode::unload()
{
    if (!isShared) {
        if (file) {
            Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 292);
        }
    }
    file = NULL;
    header = NULL;
    code = NULL;
}

cLoadFontCode::HEADER *cLoadFontCode::getHeader()
{
    return header;
}

FontCode *cLoadFontCode::getFontCode(u16 no)
{
    if (!header) {
        return NULL;
    }
    if (no >= header->num) {
        return NULL;
    }
    return &code[no];
}

cLoadAsciiTable::cLoadAsciiTable()
{
    file = NULL;
    header = NULL;
    code = NULL;
}

cLoadAsciiTable::~cLoadAsciiTable()
{
    unload();
}

int cLoadAsciiTable::load(void *file_)
{
    file = file_;
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    code = (s16 *)(header + 1);
    isShared = 1;
    return 1;
}

int cLoadAsciiTable::load(u32 fileNo)
{
    file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    code = (s16 *)(header + 1);
    isShared = 0;
    return 1;
}

void cLoadAsciiTable::unload()
{
    if (!isShared) {
        if (file) {
            Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 402);
        }
    }
    file = NULL;
    header = NULL;
    code = NULL;
}

cLoadAsciiTable::HEADER *cLoadAsciiTable::getHeader()
{
    return header;
}

s16 *cLoadAsciiTable::getAscii(u16 ascii)
{
    if (!code) {
        return NULL;
    }
    return &code[ascii];
}

cLoadMsgDat::cLoadMsgDat()
{
    file = NULL;
    header = NULL;
    offsetInfo = NULL;
    msg = NULL;
}

cLoadMsgDat::~cLoadMsgDat()
{
    unload();
}

int cLoadMsgDat::load(void *file_)
{
    file = file_;
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    offsetInfo = (OFFSET_INFO *)((u8 *)file + header->offsetInfo);
    msg = (s16 *)((u8 *)file + header->msg);
    isShared = 1;
    return 1;
}

int cLoadMsgDat::load(u32 fileNo)
{
    file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    header = (HEADER *)file;
    offsetInfo = (OFFSET_INFO *)((u8 *)file + header->offsetInfo);
    msg = (s16 *)((u8 *)file + header->msg);
    isShared = 0;
    return 1;
}

void cLoadMsgDat::unload()
{
    if (!isShared) {
        if (file) {
            Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 514);
        }
    }
    file = NULL;
    header = NULL;
    offsetInfo = NULL;
    msg = NULL;
}

cLoadMsgDat::HEADER *cLoadMsgDat::getHeader()
{
    return header;
}

cLoadMsgDat::OFFSET_INFO *cLoadMsgDat::getOffsetInfo(u16 line)
{
    if (!header) {
        return NULL;
    }
    if (line >= header->lineNum) {
        return NULL;
    }
    return &offsetInfo[line];
}

s16 cLoadMsgDat::getMsg(u16 no)
{
    if (!header) {
        return -1;
    }
    if (no >= header->msgNum) {
        return -1;
    }
    return msg[no];
}

s16 *cLoadMsgDat::getMsgLine(u16 line, u32 *length)
{
    if (!header || line >= header->lineNum) {
        return NULL;
    }
    if (length) {
        *length = getOffsetInfo(line)->length;
    }
    return &msg[getOffsetInfo(line)->offset];
}

cMsgTagStack::cMsgTagStack()
{
    init();
}

cMsgTagStack::~cMsgTagStack()
{
}

void cMsgTagStack::init()
{
    num = 0;
    effect.scaleX = 1.0f;
    effect.scaleY = 1.0f;
    effect.rgba[0] = 128.0f;
    effect.rgba[1] = 128.0f;
    effect.rgba[2] = 128.0f;
    effect.rgba[3] = 128.0f;
}

int cMsgTagStack::pop(s16 code)
{
    if (num <= 0) {
        return 0;
    }
    for (int i = num - 1; i >= 0; i--) {
        if (tag[i].code == code) {
            for (int j = i; j < num - 1; j++) {
                tag[j] = tag[j + 1];
            }
            num--;
            update();
            return 1;
        }
    }
    return 0;
}

int cMsgTagStack::push(s16 *msg, u32 no)
{
    s16 code = -msg[no];
    u32 paramNum = getMsgCodeParamNum(code);
    if (!isCharDecorateMsgCode(code)) {
        return paramNum + 1;
    }
    if (isMsgCloseCode(code)) {
        pop(code - 1);
        return paramNum + 1;
    }
    tag[num].code = code;
    for (u32 i = 0; i < paramNum; i++) {
        TAG &t = tag[num];
        t.param[i] = msg[no + i + 1];
    }
    num++;
    update();
    return paramNum + 1;
}

cMsgTagStack::EFFECT *cMsgTagStack::getEffect()
{
    return &effect;
}

cMsgTagStack::EFFECT *cMsgTagStack::update()
{
    effect.scaleX = 1.0f;
    effect.scaleY = 1.0f;
    effect.rgba[0] = 128.0f;
    effect.rgba[1] = 128.0f;
    effect.rgba[2] = 128.0f;
    effect.rgba[3] = 128.0f;
    for (int i = 0; i < num; i++) {
        TAG &t = tag[i];
        switch (t.code) {
        case MSG_TAG_COLOR:
            copyVec(effect.rgba, f_vColorTable[t.param[0]]);
            break;
        case MSG_TAG_SCALE:
            effect.scaleX *= t.param[0] * 0.01f;
            effect.scaleY *= t.param[0] * 0.01f;
            break;
        case MSG_TAG_SCALE_X:
            effect.scaleX *= t.param[0] * 0.01f;
            break;
        case MSG_TAG_SCALE_Y:
            effect.scaleY *= t.param[0] * 0.01f;
            break;
        }
    }
    return &effect;
}

cMsgManager::cMsgManager()
{
    texNo = 0;
}

cMsgManager::~cMsgManager()
{
    release();
}

void cMsgManager::init(u32 texNo_)
{
    release();
    texNo = texNo_;
    texNum = 0;
    priority = 5;
    marginX = -2.0f;
    marginY = -2.0f;
    isProportional = 1;
    initExternalChar();
}

void cMsgManager::initExternalChar()
{
    for (u32 i = 0; i < sizeof(externalCharTable) / sizeof(externalCharTable[0]); i++) {
        setExternalChar(i, externalCharTable[i].uv, externalCharTable[i].rgba);
    }
}

void cMsgManager::release()
{
    tagStack.init();
    fontCode.unload();
    msgDat.unload();
    replaceDat.unload();
    asciiTable.unload();
    grIdStrManager->ReleaseTexture(texNo);
    for (u32 i = 0; i < texNum; i++) {
        grIdStrManager->ReleaseTexture(texNo + i + 1);
    }
    texNum = 0;
    msgInfo.clear();
    replaceInfo.clear();
    pack.release();
}

int cMsgManager::loadTex(u32 file0, u32 file1, u32 file2, u32 file3, u32 file4, u32 file5, u32 file6, u32 file7, u32 file8, u32 file9)
{
    if (file0 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 1, VRAM_RTRANS0, priority);
        texNum = 1;
    }
    /* a slip: file0 is used for all the others too */
    if (file1 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 2, VRAM_RTRANS0, priority);
        texNum = 2;
    }
    if (file2 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 3, VRAM_RTRANS0, priority);
        texNum = 3;
    }
    if (file3 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 4, VRAM_RTRANS0, priority);
        texNum = 4;
    }
    if (file4 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 5, VRAM_RTRANS0, priority);
        texNum = 5;
    }
    if (file5 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 6, VRAM_RTRANS0, priority);
        texNum = 6;
    }
    if (file6 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 7, VRAM_RTRANS0, priority);
        texNum = 7;
    }
    if (file7 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 8, VRAM_RTRANS0, priority);
        texNum = 8;
    }
    if (file8 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 9, VRAM_RTRANS0, priority);
        texNum = 9;
    }
    if (file9 != FILE_NONE) {
        grIdStrManager->RegistTexture(file0, texNo + 10, VRAM_RTRANS0, priority);
        texNum = 10;
    }
    return 1;
}

int cMsgManager::loadMsgData(u32 msgFile, u32 replaceFile, u32 fontFile, u32 asciiFile)
{
    if (!fontCode.load(fontFile)) {
        return 0;
    }
    if (!msgDat.load(msgFile)) {
        return 0;
    }
    if (!replaceDat.load(replaceFile)) {
        return 0;
    }
    if (asciiFile != FILE_NONE) {
        if (!asciiTable.load(asciiFile)) {
            return 0;
        }
    }
    setupMsgInfo();
    return 1;
}

void cMsgManager::loadExternalFont(LanguageFlag language)
{
    int fileNo;
    switch (language) {
    case LANGUAGE_JAPANESE:
        fileNo = FILE_EXTFONT_JAPANESE;
        break;
    case LANGUAGE_ENGLISH:
        fileNo = FILE_EXTFONT_ENGLISH;
        break;
    case LANGUAGE_FRENCH:
        fileNo = FILE_EXTFONT_FRENCH;
        break;
    case LANGUAGE_GERMAN:
        fileNo = FILE_EXTFONT_GERMAN;
        break;
    case LANGUAGE_ITALIAN:
        fileNo = FILE_EXTFONT_ITALIAN;
        break;
    case LANGUAGE_SPANISH:
        fileNo = FILE_EXTFONT_SPANISH;
        break;
    default:
        fileNo = FILE_ETC_TEST00;
        break;
    }
    grIdStrManager->RegistTexture(fileNo, texNo, VRAM_RTRANS0, priority);
}

int cMsgManager::loadMsgPack(u32 fileNo)
{
    if (!pack.load(fileNo, false)) {
        return 0;
    }
    isPack = 1;
    if ((u32)pack.getPackDataNum() <= PACK_TEX_TOP) {
        return 0;
    }
    if (!fontCode.load(pack.get(PACK_FONT)) || !msgDat.load(pack.get(PACK_MSG)) || !replaceDat.load(pack.get(PACK_REPLACE))
        || !asciiTable.load(pack.get(PACK_ASCII))) {
        return 0;
    }
    setupMsgInfo();
    int num = pack.getPackDataNum() - PACK_TEX_TOP;
    for (int i = 0; i < num; i++) {
        grIdStrManager->RegistTexture(pack.get(i + PACK_TEX_TOP), cLoadPack::FILE_NONE, texNo + i + 1, VRAM_RTRANS0, priority);
    }
    texNum = num;
    return 1;
}

int cMsgManager::countMsgPageChar(s16 *msg, u32 *charNum, u32 *length)
{
    u32 num = 0;
    u32 i = 0;
    while (msg[i] != MSG_NEW_PAGE && msg[i] != MSG_END) {
        if (isMsgChar(msg[i])) {
            num++;
        } else if (isMsgReplaceCode(msg[i])) {
            countMsgPageChar(replaceDat.getMsgLine(-msg[i] + MSG_REPLACE_TOP, NULL), &num, NULL);
        } else {
            i += getMsgCodeParamNum(-msg[i]);
        }
        i++;
    }
    *charNum = num;
    if (length) {
        *length = i + 1;
    }
    return msg[i] != MSG_END;
}

void cMsgManager::setupMsgInfo()
{
    msgInfo.reserve(msgDat.getHeader()->lineNum);
    msgInfo.resize(msgDat.getHeader()->lineNum);
    for (u32 i = 0; i < msgDat.getHeader()->lineNum; i++) {
        getMsgInfo0(i, &msgInfo.at(i), false);
        MsgInfo &info = msgInfo.at(i);
        if (info.type.kind == MsgType::KIND_TALK) {
            info.page.at(0).type0 = info.type.type0;
        }
    }
    replaceInfo.reserve(replaceDat.getHeader()->lineNum);
    replaceInfo.resize(replaceDat.getHeader()->lineNum);
    for (u32 i = 0; i < replaceDat.getHeader()->lineNum; i++) {
        getMsgInfo0(i, &replaceInfo.at(i), true);
        MsgInfo &info = replaceInfo.at(i);
        if (info.type.kind == MsgType::KIND_TALK) {
            info.page.at(0).type0 = info.type.type0;
        }
    }
}

void cMsgManager::startMsg()
{
    grIdStrManager->InitFrame();
}

MsgType cMsgManager::getMsgType(u32 no)
{
    MsgType type;
    s16 *msg = msgDat.getMsgLine(no, NULL);
    cLoadMsgDat::OFFSET_INFO *info = msgDat.getOffsetInfo(no);
    if (!msg || !info || info->length == 0) {
        return type;
    }
    switch (-msg[0]) {
    case MSG_TAG_TYPE_0:
        type.kind = MsgType::KIND_TALK;
        type.type0.param[0] = msg[1];
        type.type0.param[1] = msg[2];
        type.type0.param[2] = msg[3];
        break;
    case MSG_TAG_TYPE_1:
        type.kind = MsgType::KIND_TACTICS;
        type.type1 = msg[1];
        break;
    case MSG_TAG_TYPE_3:
        type.kind = MsgType::KIND_3;
        break;
    case MSG_TAG_TYPE_4:
        type.kind = MsgType::KIND_VOICE;
        type.type4.param[0] = msg[1];
        type.type4.param[1] = msg[2];
        break;
    default:
        type.kind = MsgType::KIND_NONE;
        break;
    }
    return type;
}

/* The code is at the start of the text, but others may come before it. */
#define MSG_PRIORITY_SEARCH 8

int cMsgManager::getMsgPriority(u32 no)
{
    s16 *msg = msgDat.getMsgLine(no, NULL);
    cLoadMsgDat::OFFSET_INFO *info = msgDat.getOffsetInfo(no);
    if (!msg || !info || info->length == 0) {
        return 0;
    }
    s8 result = 0;
    for (u32 i = 0; i < MSG_PRIORITY_SEARCH; i++) {
        if (msg[i] == MSG_PRIORITY) {
            result = msg[i + 1];
            break;
        }
    }
    return result;
}

int cMsgManager::getPageInfo(s16 *msg, MsgPageInfo *page, s16 *pos)
{
    while (msg[*pos] != MSG_NEW_PAGE && msg[*pos] != MSG_END) {
        if (isMsgCode(msg[*pos])) {
            switch (-msg[*pos]) {
            case MSG_TAG_NEW_LINE:
                page->lineNum++;
                break;
            case MSG_TAG_TIME:
                page->time = msg[*pos + 1];
                break;
            case MSG_TAG_TYPE_4:
                page->type4.param[0] = msg[*pos + 1];
                page->type4.param[1] = msg[*pos + 2];
                break;
            case MSG_TAG_TYPE_0:
                page->type0.param[0] = msg[*pos + 1];
                page->type0.param[1] = msg[*pos + 2];
                page->type0.param[2] = msg[*pos + 3];
                break;
            }
            *pos += getMsgCodeParamNum(-msg[*pos]);
        } else {
            page->charNum++;
        }
        (*pos)++;
    }
    if (msg[*pos] == MSG_END) {
        (*pos)++;
        return 1;
    }
    (*pos)++;
    return 0;
}

/* Splits a text into its pages and fills info. isReplace: a text of replaceDat, which is inserted into others. Returns
   0 if there is no such text. */
int cMsgManager::getMsgInfo0(u32 no, MsgInfo *info, bool isReplace)
{
    cLoadMsgDat *dat;
    if (!isReplace) {
        dat = &msgDat;
        info->type = getMsgType(no);
        info->priority = getMsgPriority(no);
    } else {
        dat = &replaceDat;
    }
    s16 *msg = dat->getMsgLine(no, NULL);
    cLoadMsgDat::OFFSET_INFO *offsetInfo = dat->getOffsetInfo(no);
    if (!msg || !offsetInfo) {
        return 0;
    }
    s16 pos = 0;
    s16 start = 0;
    MsgPageInfo page;
    MsgPageInfo last;
    while (!getPageInfo(msg, &page, &pos)) {
        page.start = start;
        info->page.push_back(page);
        info->pageNum++;
        start = pos;
        last = page;
        page.init();
    }
    /* What follows the last complete page, if it is not empty. */
    if (start < pos) {
        page.start = start;
        if (msg[start] != MSG_END && msg[start] != MSG_NEW_PAGE) {
            info->page.push_back(page);
            info->pageNum++;
        }
    }

    /* A page without a time gets the default time; directly after a page with a time, it gets that time plus the default. */
    s16 time = 0;
    int isTimeSet = 0;
    for (s16 i = 0; i < info->pageNum; i++) {
        if (info->page.at(i).time < 0) {
            if (isTimeSet == 1) {
                time += MsgPageInfo::TIME_DEFAULT;
            } else {
                time = MsgPageInfo::TIME_DEFAULT;
            }
            info->page.at(i).time = time;
            info->page.at(i).isTimeSet = 0;
            isTimeSet = 0;
        } else {
            info->page.at(i).isTimeSet = 1;
            time = info->page.at(i).time;
            isTimeSet = 1;
        }
    }
    return 1;
}

MsgInfo *cMsgManager::getMsgInfo(u32 no, bool isReplace)
{
    vector<MsgInfo> *info;
    cLoadMsgDat *dat;
    if (!isReplace) {
        dat = &msgDat;
        info = &msgInfo;
    } else {
        dat = &replaceDat;
        info = &replaceInfo;
    }
    if (no < dat->getHeader()->lineNum) {
        return &info->at(no);
    }
    return NULL;
}

int cMsgManager::getMsgLineNum(u32 no)
{
    MsgInfo *info = getMsgInfo(no, false);
    if (info && info->pageNum > 0) {
        return info->page[0].lineNum;
    }
    return -1;
}

/* The size of a page: the widest line, and the height of its lines. A text that is inserted into it is measured by a
   call of its own. */
cMsgManager::SIZE cMsgManager::_getMsgDrawSize(u32 no, u32 pageNo, f32 scaleX, f32 scaleY, cLoadMsgDat *dat, bool isReplace)
{
    SIZE size;
    SIZE line;
    s16 *msg = dat->getMsgLine(no, NULL);
    cLoadMsgDat::OFFSET_INFO *offsetInfo = dat->getOffsetInfo(no);
    if (!msg) {
        return size;
    }
    MsgInfo *info = getMsgInfo(no, isReplace);
    MsgPageInfo *page = &info->page[pageNo];
    if (info->pageNum <= 0) {
        return size;
    }
    int height = fontCode.getHeader()->height;
    size.w = 0.0f;
    size.h = 0.0f;
    line.w = 0.0f;
    line.h = 0.0f;
    for (int i = page->start; i < offsetInfo->length; i++) {
        cMsgTagStack::EFFECT *effect = tagStack.getEffect();
        if (isMsgChar(msg[i])) {
            FontCode *code = fontCode.getFontCode(msg[i]);
            VEC xywh;
            xywh[0] = size.w;
            xywh[1] = size.h;
            xywh[2] = code->width * effect->scaleX * scaleX;
            xywh[3] = height * effect->scaleY * scaleY;
            if (!isProportional) {
                xywh[0] += (fontCode.getHeader()->width + marginX - xywh[2]) * 0.5f * scaleX;
                size.w += (fontCode.getHeader()->width + marginX - xywh[2]) * scaleX; /* a slip: this belongs to line.w */
            }
            line.w += xywh[2] + marginX;
        } else if (isMsgReplaceCode(msg[i])) {
            SIZE replace = _getMsgDrawSize(-msg[i] + MSG_REPLACE_TOP, 0, scaleX, scaleY, &replaceDat, true);
            line.w += replace.w;
            size.h += replace.h;
        } else if (isMsgCode(msg[i])) {
            switch (-msg[i]) {
            case MSG_TAG_NEW_LINE:
                size.w = line.w < size.w ? size.w : line.w;
                size.h += fontCode.getHeader()->height + marginY;
                line.w = 0.0f;
                break;
            case MSG_TAG_END:
            case MSG_TAG_NEW_PAGE:
                size.w = line.w < size.w ? size.w : line.w;
                goto end;
            default:
                tagStack.push(msg, i);
                break;
            }
            i += getMsgCodeParamNum(-msg[i]);
        }
    }
end:
    if (size.w > 0.0f) {
        size.h += fontCode.getHeader()->height;
    }
    return size;
}

cMsgManager::SIZE cMsgManager::getMsgDrawSize(u32 no, u32 pageNo, f32 scaleX, f32 scaleY)
{
    tagStack.init();
    return _getMsgDrawSize(no, pageNo, scaleX, scaleY, &msgDat, false);
}

/* Draws the page code by code: letters, inserted texts (by a call of its own), and letters from externalChar. The other
   codes change the line or the decoration (tagStack). pos: where the next letter begins; it is also the result. */
cMsgManager::POS cMsgManager::_drawMsg(u32 no, u32 pageNo, u32 lineTop, u32 lineEnd, f32 x, f32 y, u32 unused, f32 scaleX, f32 scaleY,
                                       f32 *rgba, f32 alpha, f32 rate, cLoadMsgDat *dat, u32 center, bool isReplace)
{
    POS pos;
    s16 *msg = dat->getMsgLine(no, NULL);
    cLoadMsgDat::OFFSET_INFO *offsetInfo = dat->getOffsetInfo(no);
    if (!msg) {
        return pos;
    }
    MsgInfo *info = getMsgInfo(no, isReplace);
    MsgPageInfo *page = &info->page[pageNo];
    if (info->pageNum <= 0) {
        return pos;
    }
    s16 space = *asciiTable.getAscii(' ');
    u32 line = 0;
    int width = fontCode.getHeader()->width;
    int height = fontCode.getHeader()->height;
    pos.x = x;
    pos.y = y;
    for (int i = page->start; i < offsetInfo->length; i++) {
        cMsgTagStack::EFFECT *effect = tagStack.getEffect();
        if (isMsgChar(msg[i])) {
            if (line >= lineTop && line <= lineEnd) {
                FontCode *code = fontCode.getFontCode(msg[i]);
                VEC xywh;
                xywh[0] = pos.x;
                xywh[1] = pos.y;
                xywh[2] = code->width * effect->scaleX * scaleX;
                xywh[3] = height * effect->scaleY * scaleY * rate;
                if (!isProportional) {
                    xywh[0] += (width + marginX - xywh[2]) * 0.5f * scaleX;
                    pos.x += (width + marginX - xywh[2]) * scaleX;
                }
                if (msg[i] != space) {
                    VEC uv;
                    {
                        int uvPixel[4] __attribute__((aligned(16)));
                        uvPixel[0] = code->u;
                        uvPixel[1] = code->v;
                        uvPixel[2] = code->u + code->width;
                        uvPixel[3] = code->v + height;
                        sceVu0ITOF0Vector(uv, uvPixel);
                    }
                    sceVu0ScaleVector(uv, uv, FONT_UV_SCALE);
                    sceVu0AddVector(uv, uv, fontUvAdd);
                    uv[3] = uv[1] + (uv[3] - uv[1]) * rate;
                    VEC color;
                    if (!rgba) {
                        copyVec(color, effect->rgba);
                    } else {
                        sceVu0MulVector(color, rgba, effect->rgba);
                        sceVu0DivVector(color, color, 128.0f);
                    }
                    if (alpha >= 0.0f) {
                        color[3] = alpha;
                    }
                    grIdStrManager->RegistCharacter(xywh, uv, color, texNo + (code->texNo >> 9) + 1, (code->texNo >> 8) & 1, center,
                                                    cIdObject::BLEND_ALPHA);
                }
                pos.x += xywh[2] + marginX;
            }
        } else if (isMsgReplaceCode(msg[i])) {
            if (line >= lineTop && line <= lineEnd) {
                POS next = _drawMsg(-msg[i] + MSG_REPLACE_TOP, 0, 0, LINE_ALL, pos.x, pos.y, unused, scaleX, scaleY, rgba, alpha, rate,
                                    &replaceDat, center, true);
                pos.x = next.x;
                pos.y = next.y;
            }
        } else if (isMsgCode(msg[i])) {
            switch (-msg[i]) {
            case MSG_TAG_NEW_LINE:
                if (line >= lineTop && line <= lineEnd) {
                    pos.x = x;
                    pos.y += fontCode.getHeader()->height + marginY;
                }
                line++;
                break;
            case MSG_TAG_END:
            case MSG_TAG_NEW_PAGE:
                return pos;
            case MSG_TAG_EXTERNAL_CHAR:
                if (msg[i + 1] < EXTERNAL_CHAR_MAX) {
                    VEC xywh;
                    xywh[0] = pos.x;
                    xywh[1] = pos.y;
                    xywh[2] = width * effect->scaleX * scaleX;
                    xywh[3] = height * effect->scaleY * scaleY * rate;
                    if (!isProportional) {
                        xywh[0] += (width + marginX - xywh[2]) * 0.5f * scaleX;
                        pos.x += (width + marginX - xywh[2]) * scaleX;
                    }
                    EXTERNAL_CHAR *external = &externalChar[msg[i + 1]];
                    VEC color;
                    if (!rgba) {
                        copyVec(color, effect->rgba);
                    } else {
                        sceVu0MulVector(color, rgba, effect->rgba);
                        sceVu0DivVector(color, color, 128.0f);
                    }
                    if (alpha >= 0.0f) {
                        color[3] = alpha;
                    }
                    grIdStrManager->RegistCharacter(xywh, external->uv, color, 0, 0, center, cIdObject::BLEND_ALPHA);
                    pos.x += xywh[2] + marginX;
                }
                break;
            default:
                tagStack.push(msg, i);
                break;
            }
            i += getMsgCodeParamNum(-msg[i]);
        }
    }
    return pos;
}

cMsgManager::POS cMsgManager::drawMsg(u32 no, u32 pageNo, f32 x, f32 y, u32 unused, f32 scaleX, f32 scaleY, f32 alpha, f32 rate, u32 center)
{
    tagStack.init();
    return _drawMsg(no, pageNo, 0, LINE_ALL, x, y, unused, scaleX, scaleY, NULL, alpha, rate, &msgDat, center, false);
}

cMsgManager::POS cMsgManager::_drawMsgID(u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, cLoadMsgDat *dat, u32 center, u32 lineTop,
                                         u32 lineEnd)
{
    return _drawMsg(no, 0, lineTop, lineEnd, x, y, 0, scaleX, scaleY, rgba, -1.0f, 1.0f, dat, center, false);
}

cMsgManager::POS cMsgManager::drawMsgID(u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center, u32 lineTop, u32 lineEnd)
{
    tagStack.init();
    return _drawMsgID(no, x, y, scaleX, scaleY, rgba, &msgDat, center, lineTop, lineEnd);
}

f32 cMsgManager::drawChar(FontCode *code, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center)
{
    VEC xywh;
    VEC uv;
    int height = fontCode.getHeader()->height;
    int right = code->u + code->width;
    int bottom = code->v + height;
    xywh[0] = x;
    xywh[1] = y;
    xywh[2] = code->width * scaleX;
    xywh[3] = height * scaleY;
    uv[0] = code->u * FONT_UV_SCALE;
    uv[1] = code->v * FONT_UV_SCALE;
    uv[2] = right * FONT_UV_SCALE;
    uv[3] = bottom * FONT_UV_SCALE;
    sceVu0AddVector(uv, uv, fontUvAdd);
    VEC white;
    white[0] = 128.0f;
    white[1] = 128.0f;
    white[2] = 128.0f;
    white[3] = 128.0f;
    int no = texNo + (code->texNo >> 9) + 1;
    int clutNo = (code->texNo >> 8) & 1;
    if (rgba) {
        grIdStrManager->RegistCharacter(xywh, uv, rgba, no, clutNo, center, cIdObject::BLEND_ALPHA);
    } else {
        grIdStrManager->RegistCharacter(xywh, uv, white, no, clutNo, center, cIdObject::BLEND_ALPHA);
    }
    return xywh[2];
}

f32 cMsgManager::drawChar(char c, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center)
{
    FontCode *code = fontCode.getFontCode(*asciiTable.getAscii(c));
    if (!code) {
        return 0.0f;
    }
    return drawChar(code, x, y, scaleX, scaleY, rgba, center);
}

/* The highest power of ten that an int can hold */
#define INT_TOP_MAX 1000000000

f32 cMsgManager::getValueW_int(int value, f32 scale, int digits)
{
    f32 w = 0.0f;
    if (value < 0) {
        w += fontCode.getFontCode(*asciiTable.getAscii('-'))->width * scale;
        w += marginX;
    }
    int limit = abs(value);
    if (limit > INT_TOP_MAX) {
        limit = INT_TOP_MAX;
    }
    int top = 1;
    int num = 1;
    while (limit >= top * 10) {
        top *= 10;
        num++;
    }
    FontCode *zero = fontCode.getFontCode(*asciiTable.getAscii('0'));
    w += zero->width * scale * (digits - num < 0 ? 0 : digits - num);
    w += marginX * (digits - num < 0 ? 0 : digits - num);
    while (top > 0) {
        FontCode *code = fontCode.getFontCode(*asciiTable.getAscii(abs(value) / top % 10 + '0'));
        w += code->width * scale;
        w += marginX;
        top /= 10;
    }
    return w;
}

f32 cMsgManager::getValueW_float(f32 value, f32 scale, u32 digits)
{
    f32 w = 0.0f;
    int whole = (int)value;
    w += getValueW_int(whole, scale, 0);
    w += fontCode.getFontCode(*asciiTable.getAscii('.'))->width * scale;
    w += marginX;
    int part = (int)((value - whole) * powf(10.0f, digits));
    part = abs(part);
    w += getValueW_int(part, scale, 0);
    return w;
}

f32 cMsgManager::drawInt(int value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, bool isRight, int digits, u32 center)
{
    f32 w = 0.0f;
    if (isRight == true) {
        x -= getValueW_int(value, scaleX, digits);
    }
    if (value < 0) {
        w += drawChar(fontCode.getFontCode(*asciiTable.getAscii('-')), x + w, y, scaleX, scaleY, rgba, center);
        w += marginX;
    }
    int limit = abs(value);
    if (limit > INT_TOP_MAX) {
        limit = INT_TOP_MAX;
    }
    int top = 1;
    int num = 1;
    while (limit >= top * 10) {
        top *= 10;
        num++;
    }
    FontCode *zero = fontCode.getFontCode(*asciiTable.getAscii('0'));
    for (int i = 0; i < digits - num; i++) {
        w += drawChar(zero, x + w, y, scaleX, scaleY, rgba, center);
        w += marginX;
    }
    while (top > 0) {
        FontCode *code = fontCode.getFontCode(*asciiTable.getAscii(abs(value) / top % 10 + '0'));
        w += drawChar(code, x + w, y, scaleX, scaleY, rgba, center);
        w += marginX;
        top /= 10;
    }
    return w;
}

f32 cMsgManager::drawFloat(f32 value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 digits, bool isRight, u32 center)
{
    f32 w = 0.0f;
    if (isRight == true) {
        /* a slip: 0 in place of digits, so the width of the fractional part is wrong */
        x -= getValueW_float(value, scaleX, 0);
    }
    int whole = (int)value;
    w += drawInt(whole, x + w, y, scaleX, scaleY, rgba, false, 0, center);
    w += marginX;
    if (digits != 0) {
        w += drawChar(fontCode.getFontCode(*asciiTable.getAscii('.')), x + w, y, scaleX, scaleY, rgba, center);
        w += marginX;
        int part = (int)((value - whole) * powf(10.0f, digits));
        part = abs(part);
        /* another slip: zeros right behind the point are not drawn, 2.0625 with two digits is shown as 2.6 */
        w += drawInt(part, x + w, y, scaleX, scaleY, rgba, false, 0, center);
        w += marginX;
    }
    return w;
}

int cMsgManager::setExternalChar(u32 no, f32 *uv, f32 *rgba)
{
    if (no >= EXTERNAL_CHAR_MAX) {
        return 0;
    }
    copyVec(externalChar[no].uv, uv);
    copyVec(externalChar[no].rgba, rgba);
    return 1;
}

int cMsgManager::isLoadComplete()
{
    if (!msgDat.getHeader()) {
        return 0;
    }
    if (!replaceDat.getHeader()) {
        return 0;
    }
    return fontCode.getHeader() != NULL;
}
