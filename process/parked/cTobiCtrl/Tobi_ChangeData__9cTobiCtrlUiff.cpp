/* 88.5%. Stuck: the address of work[no] is made anew behind each test (addu), ours keeps it.
   Next: work[no] through an inline getter for tobi. */
int cTobiCtrl::Tobi_ChangeData(u32 no, f32 syosoku, f32 gravity)
{
    if (work[no].state) {
        if (syosoku != 9999.9f)
            work[no].tobi->set_Syosoku(syosoku);
        if (gravity != 9999.9f)
            work[no].tobi->set_Gravity(gravity);
        return 0;
    }
    return 1;
}
