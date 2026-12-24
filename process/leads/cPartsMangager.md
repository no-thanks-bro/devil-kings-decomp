The leads of cPartsMangager, cInstanceParts: open are `PrepareTrans` and `SetOT` (cPartsManager), `PrepareTrans` (cInstanceParts); the drafts in `process/parked/` say what is stuck.
`PrepareTrans` and `SetOT` have one fault in common: `i` of the loop over the parts that are not transparent has too high a priority.
The data of cPartsMangager is written with the drafts: `ctbl`, `numInstTbl`.
