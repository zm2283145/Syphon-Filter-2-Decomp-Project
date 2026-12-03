; SCRIPT/TRAIN.SS: 3 level scripts (format: docs/LEVEL_SCRIPTS.md)

script ACTIVATION
  flags 0x01FF1301
  data 0x0014 0x0015 0x0016 0x0017 0x0018 0x0019 0x001A 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0000
  timers 0
  timerpad 0x424F
  start 0x2BC
  event 1 0x0000
    ssNpcDisable 0x9300
    ssNpcCrouch #27 0x0001
    ssNpcSetAwareness #27 0x0000
    ssNpcWalk #38 0x0001
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssNpcEnable #20
    ssNpcEnable #21
    ssNpcEnable #22
    ssNpcStop #22
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssNpcEnable #23
    ssNpcEnable #24
    ssNpcForcePath #22 0x0003
    ssNpcForcePath #23 0x0003
    ssNpcForcePath #24 0x0003
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    ssNpcEnable #25
    ssNpcEnable #26
    ssNpcEnable #27
    ssNpcEnable #29
    ssNpcEnable #30
    ssNpcForcePath #25 0x0009
    ssNpcForcePath #26 0x0009
    end
  endevent
  event 8 0x0000
    ssGobjLookAt #27 0x0035
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #28
    endif
    ssNpcEnable #31
    ssNpcEnable #32
    ssNpcForcePath #28 0x0004
    ssNpcForcePath #31 0x0004
    ssNpcForcePath #32 0x0003
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssNpcEnable #33
    ssNpcEnable #34
    ssNpcEnable #36
    ssNpcEnable #37
    end
  endevent
  event 3 0x002B
    ssBoxDisable #43
    ssNpcEnable #35
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    end
  endevent
  event 3 0x0032
    ssBoxDisable #50
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #38
      ssNpcForcePath #38 0x0001
    endif
    end
  endevent
  event 3 0x002E
    ssBoxDisable #46
    ssNpcSetAwareness #27 0x0002
    ssGobjLookAt #27 0x0013
    ssXAPlayGobj 0x00DF #27
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssGobjEnable #2
    ssXARadio #12 0x0001
    ssScriptDisable #1
    end
  endevent
  leftover 0x7263206F
endscript

script LEVEL
  flags 0x02000301
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 7 +7
  event 1 0x0000
    ssScriptEnable #1
    ssScriptEnable #0
    ssGeneratorDisable #1
    ssGobjEnable #56
    end
  endevent
  event 28 0x0000
    end
  endevent
  event 18 0x0001
    ssXAStop #0
    end
  endevent
  event 5 0x000C
    ssGobjDisable #1
    ssGobjEnable #10
    ssGobjMessage #10 0x000F
    end
  endevent
  event 21 0x000A
    ssGobjHide #10
    ssGobjHide #17
    ssGobjHide #0
    end
  endevent
  event 3 0x0021
    ssBoxDisable #33
    ssSceneryOp #2 0x0008
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssSceneryOp #2 0x0003
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssSceneryOp #2 0x0006
    ssTimerSet #1 0x0046
    ssVarSet #1 0x0001
    ssVarSet #2 0x0001
    end
  endevent
  event 35 0x0000
    ssSndSetReverb 0x1999 #1
    ssGobjDisable #56
    ssGobjEnable #57
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssVarSet #1 0x0000
      ssNightVision #1
      ssGeneratorEnable #1
    endif
    end
  endevent
  event 6 0x0001
    ssGobjSetDisableNever THIS #1
    ssNpcSetFireMode THIS #3
    end
  endevent
  event 39 0x0000
    ssSndSetReverb #0 0x0001
    ssGobjDisable #57
    ssGobjEnable #56
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssNightVision #0
      ssVarSet #2 0x0000
    endif
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssDo #0
    end
  endevent
  event 40 0x4000
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssGeneratorIsDead 0x0000 /not
      cond ssVarIsEqual 0x0000 0x0005 /not,and
    then
      ssVarSetRandom #0 0x0003
      ssNpcSetFireMode 0x4000 #2
      ssNpcSetAggression 0x4000 0x0063
      if
        cond ssVarIsEqual 0x0000 0x0000
      then
        ssXAPlayGobj 0x00CE #46
      endif
      if
        cond ssVarIsEqual 0x0000 0x0001
      then
        ssXAPlayGobj 0x00CF #46
      endif
      if
        cond ssVarIsEqual 0x0000 0x0002
      then
        ssXAPlayGobj 0x00DE #46
      endif
      if
        cond ssVarIsEqual 0x0000 0x0003
      then
        ssXAPlayGobj 0x00EA #46
      endif
      ssVarSet #0 0x0005
    endif
    end
  endevent
  event 3 0x002D
    ssCheckpoint #0
    ssBoxDisable #45
    end
  endevent
  event 3 0x0001
    ssGobjForceSorting #19 0x0005
    end
  endevent
  event 4 0x0001
    ssGobjForceSorting #19 0x0000
    end
  endevent
  tail 0x454D
  leftover 0x41544152
endscript
