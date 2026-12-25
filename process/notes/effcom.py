"""The effects that more than one file starts get the names of EFF_COM (cEffSys.h): put the new files into FILES and run it in the root."""
import re
COM={"KAGE_SHINOBI":0x27,"KAGE":0x28,"GUARD":0x43,"KABE":0x5B,"HIT":0x85,"ITEM_FLASH":0x9E,"STEP_WATER":0xA7,"FALL_WATER":0xA8,"LAND":0xBE,"BAKUHATU":0x109,"CANNON":0x17A,"CANNON_SMOKE":0x17B,"IWA_BROKEN":0x17C,"SP_COMBO_LOOP":0x190,"LAND_WATER":0x1AB,"UMA_JUMP":0x1CB,"UMA_FALL":0x1CC,"SP_COMBO_BODY":0x1F6,"SP_COMBO":0x1F7,"WARP":0x1FB,"UMA_JUMP_WATER":0x255,"UMA_FALL_WATER":0x256,"UMA_STEP":0x25B,"UMA_STEP_2":0x25C,"UMA_STEP_WATER":0x25D,"UMA_STEP_2_WATER":0x25E,"PIYO":0x367,"ATK_UP":0x41F,"DEVIL":0x420,"DM_REPEAT":0x4E8}
NOTE={"KAGE_SHINOBI":"the shadow of a ninja","KAGE":"and of the others","GUARD":"a blow is stopped","KABE":"thrown against a wall","HIT":"a blow without fire, ice...","ITEM_FLASH":"","LAND":"the dust of a landing or of a heavy blow from the air","SP_COMBO_LOOP":"goes on while the super combo runs","SP_COMBO_BODY":"around the body","SP_COMBO":"at its start","WARP":"the smoke in which somebody vanishes","PIYO":"it is dizzy","ATK_UP":"it gathers its strength","DEVIL":"the devil mode or the fever begins","DM_REPEAT":"one blow hits it again and again","UMA_JUMP":"the steps of a horse"}
BY={v:k for k,v in COM.items()}

FILES="cEmBase cEm06 cEm08 cEm17 cEm18 cEm20 cEm24 cEm26 cEm35 cEmWep003 cEnemyHuman cPl cPlMain cComboRewardCtrl cComboRewardItemBox".split()+["modules/cPl%02d"%i for i in (0,1,7,8,9,10,11,12,13)]
def main():
    h="include/cEffSys.h"; t=open(h,encoding="utf-8",newline="").read()
    e="/* The effects that more than one source file starts. */\nenum EFF_COM\n{\n"
    ks=list(COM)
    for i,k in enumerate(ks):
        e+="    EFF_COM_%s = 0x%X%s%s\n"%(k,COM[k],"," if i<len(ks)-1 else "","  /* %s */"%NOTE[k] if NOTE.get(k) else "")
    e+="};\n\n"
    e=e.replace("  /*"," /*")
    if "EFF_COM_KAGE" not in t:
        t=t.replace("struct EMI_DATA\n{",e+"struct EMI_DATA\n{",1)
    t=t.replace("        EFF_PL_KAGE_0 = 10,     /* the shadows of the players */\n        EFF_PL_KAGE_1 = 11,\n        EFF_PL_KAGE_2 = 12,\n","        EFF_PL_KAGE_BODY = 10, /* the shadows of the players: on the root, */\n        EFF_PL_KAGE_LIMB = 11, /* on arms and legs */\n        EFF_PL_KAGE_BODY_2 = 12,\n")
    open(h,"w",encoding="utf-8",newline="").write(t)
    f="src/cEffSys.cpp"; t=open(f,encoding="latin-1",newline="").read()
    for a,b in (("0","BODY"),("1","LIMB"),("2","BODY_2")): t=re.sub(r"\bEFF_PL_KAGE_%s\b"%a,"EFF_PL_KAGE_"+b,t)
    open(f,"w",encoding="latin-1",newline="").write(t)
    for f in FILES:
        p="src/%s.cpp"%f; t=open(p,encoding="latin-1",newline="").read(); m={}
        def d(x):
            n,v=x.group(1),int(x.group(2),16)
            if v in BY and not(f=="cEm24" and n=="EFF_KAGE"):
                m[n]="EFF_COM_"+BY[v]; return ""
            return x.group()
        t=re.sub(r"^ +(EFF_\w+) = (0x[0-9A-F]+),?(?: */\*.*?\*/)?\n",d,t,flags=re.M)
        if m: t=re.sub(r"\b(%s)\b"%"|".join(m),lambda x:m[x.group(1)],t)
        t=re.sub(r"enum\n\{\n(    /\*[^\n]*\*/\n)?\};\n\n","",t)
        t=re.sub(r",((?: */\*[^\n]*\*/)?\n\};)",r"\1",t)
        open(p,"w",encoding="latin-1",newline="").write(t); print(f,m)
main()
