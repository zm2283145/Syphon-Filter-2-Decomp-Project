; SCRIPT/TRAIN2.SS: 4 level scripts (format: docs/LEVEL_SCRIPTS.md)

script DAMNIT
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssVarSetRandom #0 0x0005
    ssVarInc #0
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlay 0x0157
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x013F
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0158
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x010E
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0140
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script ACTIVATION
  flags 0x02FF1901
  data 0x0010 0x0011 0x0012 0x0013 0x0014 0x0015 0x0016 0x0017 0x0018 0x0019 0x001A 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0027 0x0028 0x0000
  timers 0 0
  start 0x388
  event 1 0x0000
    ssNpcDisable 0x9900
    ssNpcStop 0x9900
    ssNpcCrouch #19 0x0001
    ssNpcCrouch #22 0x0001
    ssNpcSetAwareness 0x9900 #2
    ssNpcSetAwareness #22 0x0000
    end
  endevent
  event 3 0x0021
    ssBoxDisable #33
    ssNpcEnable #16
    ssNpcEnable #17
    ssNpcEnable #18
    ssNpcEnable #19
    ssNpcEnable #20
    ssNpcForcePath #16 0x0003
    ssNpcForcePath #17 0x0002
    end
  endevent
  event 3 0x002A
    ssBoxDisable #42
    ssNpcForcePath #18 0x0002
    end
  endevent
  event 9 0x0012
    ssNpcMoveNormal #18
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssNpcEnable #21
    ssNpcForcePath #21 0x0001
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    ssNpcEnable #22
    ssNpcEnable #23
    ssNpcEnable #25
    ssNpcForcePath #23 0x0003
    ssNpcForcePath #25 0x0005
    end
  endevent
  event 3 0x002B
    ssBoxDisable #43
    ssNpcSetAwareness #22 0x0002
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    ssNpcEnable #26
    ssNpcEnable #27
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssNpcEnable #24
    ssNpcEnable #28
    ssNpcEnable #29
    ssSceneryOp #2 0x000D
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssNpcEnable #30
    ssNpcEnable #31
    ssNpcForcePath #30 0x0008
    if
      cond ssHARD 0x0000
    then
      ssNpcForcePath #31 0x0004
    else
      ssNpcForcePath #31 0x0003
    endif
    ssSceneryOp #2 0x000D
    ssXAPlayGobj 0x00AF #30
    end
  endevent
  event 9 0x001E
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcSetTarget #30 0x000F
      ssNpcSetAwareness #30 0x0002
      ssNpcSetFireMode #30 0x0003
    endif
    end
  endevent
  event 8 0x0000
    ssGobjDamage #30 0x03E8
    end
  endevent
  event 9 0x001F
    ssNpcCrouch #31 0x0001
    ssGobjLookAt #31 0x000F
    ssNpcSetAwareness #31 0x0002
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    ssNpcEnable #32
    ssNpcForcePath #32 0x0002
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssNpcEnable #33
    ssNpcEnable #34
    ssNpcEnable #35
    ssNpcForcePath #33 0x0002
    end
  endevent
  event 3 0x0028
    ssBoxDisable #40
    ssNpcEnable #36
    ssNpcEnable #37
    ssNpcForcePath #36 0x0006
    ssNpcForcePath #37 0x0006
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssNpcEnable #38
    ssNpcEnable #39
    ssNpcEnable #40
    ssNpcForcePath #38 0x0001
    ssNpcForcePath #39 0x0001
    ssNpcForcePath #40 0x0006
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot #40 0x0001
    endif
    ssSceneryOp #2 0x029A
    end
  endevent
  event 9 0x0026
    ssNpcMoveNormal #38
    end
  endevent
  event 9 0x0027
    ssNpcMoveNormal #39
    end
  endevent
  event 9 0x0028
    ssNpcMoveNormal #40
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssGobjEnable #1
    ssScriptDisable #2
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +1
  event 1 0x0000
    ssScriptEnable #1
    ssScriptEnable #2
    ssGobjEnable #53
    if
      cond ssHARD 0x0000
    then
      ssOnScreenTimerStop #0
      ssOnScreenTimerStart 0x00F0
    endif
    end
  endevent
  event 3 0x002E
    ssCheckpoint #0
    ssBoxDisable #46
    end
  endevent
  event 35 0x0000
    ssSndSetReverb 0x1999 #1
    ssGobjDisable #53
    ssGobjEnable #54
    end
  endevent
  event 39 0x0000
    ssSndSetReverb #0 0x0001
    ssGobjDisable #54
    ssGobjEnable #53
    end
  endevent
  event 3 0x003D
    ssBoxDisable #61
    ssXAPlay #29
    end
  endevent
  event 5 0x001D
    ssGobjEnable #14
    end
  endevent
  event 0 0x0000
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssScriptEnable #0
    endif
    end
  endevent
  leftover 0x00000000
endscript
