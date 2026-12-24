/* 44 %, 249 of 330 instructions, first round. Stuck: the game does not join the calls, each case sets up its arguments. Next idea: getId() through a local; the calls through an inline helper. */
void cEmBase::em_atk_eff_call()
{
    if (wep00Ptr) {
        VEC swordPos = {0.0f, 0.0f, 2.0f, 1.0f};
        VEC spearPos = {0.0f, 0.0f, 1.0f, 1.0f};
        switch (wep00Ptr->getId()) {
        case EM_ID_WEP060:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, swordPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, swordPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        case EM_ID_WEP000:
        case EM_ID_WEP016:
        case EM_ID_WEP017:
        case EM_ID_WEP020:
        case EM_ID_WEP025:
        case EM_ID_WEP028:
        case EM_ID_WEP036:
        case EM_ID_WEP039:
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        case EM_ID_WEP047: {
            VEC effPos = {0.0f, 0.0f, -3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP050: {
            VEC effPos = {0.0f, 0.0f, 3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP004:
        case EM_ID_WEP022:
        case EM_ID_WEP030:
        case EM_ID_WEP041:
            switch (atkType) {
            case EM_ATK_TYPE_B:
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH_12, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        case EM_ID_WEP009:
        case EM_ID_WEP023:
        case EM_ID_WEP031:
        case EM_ID_WEP042:
            effect_sys.emi_set(EFF_WEP009, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            break;
        case EM_ID_WEP061:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, spearPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        case EM_ID_WEP001:
        case EM_ID_WEP018:
        case EM_ID_WEP021:
        case EM_ID_WEP026:
        case EM_ID_WEP029:
        case EM_ID_WEP048:
        case EM_ID_WEP051:
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        case EM_ID_WEP037:
        case EM_ID_WEP040: {
            VEC effPos = {0.0f, 0.0f, 4.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, effPos, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP005:
            effect_sys.emi_set(EFF_WEP005, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            break;
        case EM_ID_WEP015:
        case EM_ID_WEP024:
        case EM_ID_WEP032:
        case EM_ID_WEP043:
        case EM_ID_WEP052:
            effect_sys.emi_set(EFF_WEP015, NULL, NULL, partsMat(wep00Ptr->child), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 2, 0);
            break;
        }
    }
}
