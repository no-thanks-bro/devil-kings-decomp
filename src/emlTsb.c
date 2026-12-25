/* The table of the sounds: starts a sound by its number, with the parameters from the table. */
#include "emlTsb.h"
#include "cselib.h"
#include "emlSe.h"
#include "libc.h"

static const TSB_HEAD *tsb_addr[BANK_MAX];
static TSB_EXTRA_FUNC extra_func;

int mlTsbInit()
{
    u32 i;

    for (i = 0; i < BANK_MAX; i++) {
        tsb_addr[i] = NULL;
    }
    extra_func = NULL;
    return 0;
}

int mlTsbExecServer()
{
    return 0;
}

int mlTsbStopAll()
{
    return 0;
}

int mlTsbRegistExtraFunc(TSB_EXTRA_FUNC func)
{
    extra_func = func;
    return 0;
}

int mlTsbSetBankAddr(int bank, const void *tsb)
{
    tsb_addr[bank] = tsb;
    return 0;
}

const void *mlTsbGetBankAddr(int bank)
{
    return tsb_addr[bank];
}

TSB_DATA *mlTsbGetDataAddr(u32 bank, u32 no)
{
    if (tsb_addr[bank] == NULL) {
        return NULL;
    }
    return no < tsb_addr[bank]->num ? (TSB_DATA *)&tsb_addr[bank]->data[no] : NULL;
}

int mlTsbGetCommand(u16 bank, u16 no)
{
    if (tsb_addr[bank] == NULL) {
        return TSB_NONE;
    }
    return mlTsbGetDataAddr(bank, no)->kind;
}

static int requestKeyOn(TSB_DATA *data, SE_PARAM *se, int bank, int prog)
{
    if (data->flag & SE_FLAG_GLOBAL) {
        se->flag = data->flag & ~SE_FLAG_BANK;
    } else {
        se->flag = data->flag | SE_FLAG_BANK;
    }
    if (extra_func) {
        extra_func(se, data);
    }
    PlaySe(se, bank, prog);
    return 0;
}

/* Does what the table says for a sound and for those that follow it */
int mlTsbRequest(u16 bank, u16 no, TSB_REQUEST *request)
{
    SE_PARAM se;
    TSB_DATA *data;

    memset(&se, 0, sizeof(se));
    while (1) {
        data = mlTsbGetDataAddr(bank, no);
        if (data == NULL) {
            return -1;
        }
        se.flag = data->flag;
        se.bank = bank;
        se.note = data->note;
        se.vol = data->vol;
        se.pan = data->pan;
        se.pitch = data->pitch;
        se.priority = data->priority;
        se.id1 = data->id1;
        se.id2 = data->id2;
        se.play_time = data->play_time;
        se.attr = data->attr;
        se.voice_max = data->voice_max;
        se.note += request->note;
        se.id1 += request->id1;
        se.id2 += request->id2;
        se.priority += request->priority;
        se.vol += request->vol;
        se.pan += request->pan;
        se.pitch += request->pitch;
        se.play_time += request->play_time;
        se.voice_max += request->voice_max;
        se.vol = se.vol * request->vol_rate / 100;
        se.attr |= request->attr;
        if (data->param.se.effect != 0) {
            se.attr = (se.attr & ~SE_ATTR_REAR) | SE_ATTR_FRONT;
        }
        switch (data->kind) {
        case TSB_KEY_ON:
            requestKeyOn(data, &se, bank, data->prog + request->prog);
            break;
        case TSB_KEY_OFF:
            mlSeKeyoff(&se);
            break;
        case TSB_STOP:
            mlSeStop(&se);
            break;
        case TSB_LFO:
            mlSeSetLfo(&se, data->param.lfo[0], data->param.lfo[1], data->param.lfo[2], data->param.lfo[3]);
            break;
        case TSB_NONE:
        case TSB_KIND_MAX:
            break;
        }
        if (data->next == 0xFFFF || data->next == no) {
            break;
        }
        no = data->next;
    }
    return 0;
}
