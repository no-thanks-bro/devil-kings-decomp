# Rooms

- A room is one file `src/modules/rNNN.cpp` + `include/rNNN.h`: one class per event (`cEvNNN_Name : public cREvt`, only `Event_Init` / `Event_End` of its own),
  then the class `rNNN : public RoomBase`. `r012` is complete: copy its form.
- `r_Initialize`: `set_StMsg`, `set_All_Event_Num`, `set_Event(number, &event, data, camera, NULL)`, then local arrays with their initialiser
  (`CHRCHCKSETONLY`, `HOESETONLY`, `GENESETONLY`, `ROOTMOVEONLY`), each one right in front of its `set_...`.
- Models of the scenery go through one variable for the whole function: `mdl = pScrSetWork->mdl[N]; mdl->Forced_Hide_On();`. Without it the registers differ.
- Events and states are flags: `Flg_on(Sys.roomFlag, n)`; 1 to 223 are the event numbers, from 224 on the state of the battle (`ROOM_FLAG`).
- Every compiled inline member of the header must exist in the game: `classes.py CLASS` lists them ("inline").
