/* 83%: only the place of one store. The game has `sw a1, 0(a0)` in the slot of the first branch, after `sd ra`; here it stands in front of
   both. Excluded: file or adr in the test, a local copy, a reference, else and switch, one return, the order of the arms.
   With the store in both arms (`if (adr == 0) { file = 0; return 0; } file = ...`) it is right in the first block, but the 0 arm
   keeps its own `sw zero`. Next idea: a form where that second store is joined or found to be useless. */
int cWorldLight::LightLitSet(u32 adr)
{
    file = (LIGHT_FILE *)adr;
    if (adr == 0)
        return 0;
    LightCutSet(0);
    return 1;
}
