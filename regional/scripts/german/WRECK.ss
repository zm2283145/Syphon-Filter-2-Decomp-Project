; SCRIPT/WRECK.SS: 6 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x0112
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x00E9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x00D2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x012E
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x00EA
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script CHOPPER
  flags 0x02050801
  data 0x0027 0x0028 0x0029 0x002A 0x002B 0x0000 0x0000 0x0000
  timers 0 0
  start 0x140
  event 1 0x0000
    ssGobjShow #13
    ssGobjShow #50
    ssGobjShow #2
    ssGobjEnable #13
    ssNpcEnable #1
    ssNpcActivateImmediate #1
    ssGobjSetDisableNever #1 0x0001
    ssHelicopterAttachNpc #13 0x0001
    ssNpcCASAction #1 0x0090
    ssTimerSet #0 0x0244
    ssNpcGetAmmoCountFcn #60 0x000E
    ssVarSetPoint@97 #6
    end
  endevent
  event 8 0x0000
    ssObjectiveFailed #1
    ssScriptEnable #0
    end
  endevent
  event 13 0x000D
    ssObjectiveFailed #1
    ssScriptEnable #0
    end
  endevent
  event 40 0x0001
    ssTimerSet #1 0x003C
    ssNpcGetAmmoCountFcn #60 0x000E
    ssVarSetPoint@97 #7
    ssVarInc #7
    if
      cond ssVarIsEqual 0x0007 0x2006
    then
      ssCheatEnable #11
      ssXAPlay 0x00F6
    endif
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssCheatEnable #5
      ssXAPlay 0x00F6
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsAlive 0x000D
    then
      ssGobjEnable #49
    endif
    end
  endevent
  event 5 0x00F6
    ssGobjEnable #49
    end
  endevent
  event 31 0x0001
    ssNpcSetHitpoints #1 0x1388
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0001 0x0010
      cond ssNpcIsDown 0x0001 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0001
      ssGobjEnable #49
    endif
    end
  endevent
  leftover 0x00000000
endscript

script FIGHT_TO_TAIL
  flags 0x02323401
  data 0x001D 0x001E 0x0014 0x0015 0x0016 0x0017 0x001F 0x001A 0x001B 0x0019 0x0018 0x001A 0x001C 0x0019 0x0018 0x001B 0x001C 0x0019 0x0018 0x0000 0x0001 0x0014 0x0015 0x0016 0x0017 0x0018 0x0019 0x001A 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0027 0x0028 0x0029 0x002A 0x002B 0x002C 0x002D 0x002E 0x002F 0x0030 0x0000 0x0000
  timers 0 0
  start 0x720
  event 1 0x0000
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable #7
    ssLevelDisableNPCs #0
    ssNpcSetHeadAimingTarget 0x8200 #60
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetHeadShot #24 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x9F13 #1
    endif
    end
  endevent
  event 16 0x0000
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable #7
    ssLevelDisableNPCs #0
    ssNpcSetHeadAimingTarget 0x8200 #60
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #1
    end
  endevent
  event 28 0x0000
    ssGobjEnable #4
    ssXAPlay #54
    ssTimerSet #0 0x0046
    end
  endevent
  event 8 0x0000
    ssNpcRadio #30 0x0001
    end
  endevent
  event 18 0x0004
    ssXAStop #0
    end
  endevent
  event 5 0x0036
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0014
    ssGobjChangeData #14 0x0000
    ssNpcSetFireMode 0x8200 #0
    ssNpcMoveNormal 0x8200
    end
  endevent
  event 8 0x0001
    ssNpcRadio #30 0x0000
    end
  endevent
  event 23 0x003C
    ssBoxDisable #0
    ssBoxDisable #1
    ssNpcSetFireMode 0x8200 #0
    ssNpcSetMissFire 0x8200 #0
    ssNpcMoveNormal 0x8200
    ssBoxEnable #5
    ssNpcRadio #30 0x0000
    ssBoxEnable #6
    ssBoxEnable #7
    end
  endevent
  event 40 0x001D
    if
      cond ssNpcIsDown 0x001E
    then
      ssDo #0
    endif
    end
  endevent
  event 40 0x001E
    if
      cond ssNpcIsDown 0x001D
    then
      ssDo #0
    endif
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    if
      cond ssNpcIsAlive 0x001D
      cond ssNpcIsAlive 0x001E /or
    then
      ssNpcEnable #20
      ssNpcEnable #23
      ssNpcEnable #31
      ssNpcSetAwareness 0x8502 #2
      ssVarSet #51 0x0001
    endif
    end
  endevent
  event 11 0x0000
    ssNpcEnable 0x8502
    ssXAPlayGobj 0x00B0 #21
    end
  endevent
  event 14 0x8502
    ssNpcSetAwareness 0x8502 #2
    if
      cond ssNpcIsAlive 0x0014
    then
      ssVarSet #50 0x0014
    endif
    if
      cond ssNpcIsAlive 0x0015
    then
      ssVarSet #50 0x0015
    endif
    if
      cond ssNpcIsAlive 0x0016
    then
      ssVarSet #50 0x0016
    endif
    if
      cond ssNpcIsAlive 0x0017
    then
      ssVarSet #50 0x0017
    endif
    if
      cond ssNpcIsAlive 0x001F
    then
      ssVarSet #50 0x001F
    endif
    if
      cond ssVarIsEqual 0x0033 0x0000
    then
      ssXAPlayGobj 0x00FF 0x2032
      ssVarSet #51 0x0001
    endif
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssNpcDisable 0x8200
    ssNpcDisable 0x8502
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssXAPlay 0x00B1
    ssNpcEnable 0x8407
    ssDo #1
    end
  endevent
  event 3 0x0003
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssXAPlay 0x00B1
    ssNpcEnable 0x840B
    ssDo #1
    end
  endevent
  event 3 0x0004
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssXAPlay 0x00B1
    ssNpcEnable 0x840F
    ssDo #1
    end
  endevent
  event 11 0x0001
    ssNpcSetFireMode #24 0x0002
    ssNpcForcePath #26 0x0003
    ssNpcForcePath #27 0x0004
    ssNpcForcePath #28 0x0004
    end
  endevent
  leftover 0x00000000
endscript

script FIGHT_BACK_FROM_TAIL
  flags 0x01333A01
  data 0x0000 0x0001 0x0014 0x0015 0x0016 0x0017 0x0018 0x0019 0x001A 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0027 0x0028 0x0029 0x002A 0x002B 0x002C 0x002D 0x002E 0x002F 0x0030 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0027 0x0028 0x0029 0x002A 0x002B 0x002C 0x002D 0x002E 0x002F 0x0030 0x000D 0x0002 0x0032 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x7F4
  event 1 0x0000
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable #7
    ssNpcRun 0x9F00 #1
    ssNpcSetHeadShot 0x9F00 #1
    ssNpcSetHeadShot #1 0x0000
    ssNpcEnable #0
    ssNpcInvulnerable #0
    ssNpcSetFireMode #0 0x0000
    ssXAPlayGobj 0x009B #0
    ssObjectiveAdd #1 0x0001
    ssObjectiveCompleted #0
    end
  endevent
  event 16 0x0000
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable #7
    ssLevelDisableNPCs #0
    ssNpcRun 0x9F00 #1
    ssNpcSetHeadShot 0x9F00 #1
    ssNpcSetHeadShot #1 0x0000
    ssNpcEnable #0
    ssNpcInvulnerable #0
    ssTimerSet #0 0x0005
    ssNpcForcePath #0 0x0004
    ssNpcEnable 0x841F
    if
      cond ssVarIsEqual 0x0039 0x0001
    then
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0038 0x0000
    then
      ssXAPlayGobj 0x009B #0
    endif
    end
  endevent
  event 5 0x009B
    ssNpcForcePath #0 0x0004
    ssNpcEnable 0x841F
    end
  endevent
  event 9 0x0000
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcDisable #0
      ssNpcForcePath #32 0x0007
      ssNpcForcePath #33 0x0008
      ssNpcForcePath #34 0x000C
      ssNpcForcePath #35 0x0009
    endif
    end
  endevent
  event 9 0x0020
    ssNpcMoveNormal #32
    end
  endevent
  event 9 0x0021
    ssNpcMoveNormal #33
    end
  endevent
  event 9 0x0022
    ssNpcMoveNormal #34
    end
  endevent
  event 9 0x0023
    ssNpcMoveNormal #35
    end
  endevent
  event 40 0x841F
    if
      cond ssNpcIsDown 0x841F /all
      cond ssVarIsEqual 0x0033 0x0000 /and
    then
      ssVarSet #56 0x0001
      ssVarSet #51 0x0001
      ssVarSet #57 0x0001
      if
        cond ssHARD 0x0000 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 40 0x8323
    if
      cond ssNpcIsDown 0x8323 /all
      cond ssVarIsEqual 0x0034 0x0000 /and
    then
      ssVarSet #56 0x0001
      ssVarSet #52 0x0001
      ssVarSet #57 0x0001
      if
        cond ssHARD 0x0000 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 40 0x8326
    if
      cond ssNpcIsDown 0x8326 /all
      cond ssVarIsEqual 0x0035 0x0000 /and
    then
      ssVarSet #56 0x0001
      ssVarSet #53 0x0001
      ssVarSet #57 0x0001
      if
        cond ssHARD 0x0000 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 40 0x832D
    if
      cond ssNpcIsDown 0x832D /all
      cond ssVarIsEqual 0x0036 0x0000 /and
    then
      ssVarSet #56 0x0001
      ssVarSet #54 0x0001
      ssVarSet #57 0x0001
      if
        cond ssHARD 0x0000 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 40 0x822B
    if
      cond ssNpcIsDown 0x822B /all
      cond ssVarIsEqual 0x0037 0x0000 /and
    then
      ssVarSet #56 0x0001
      ssVarSet #55 0x0001
      ssVarSet #57 0x0001
      if
        cond ssHARD 0x0000 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssXAPlay #75
    ssNpcDisable 0x841F
    ssNpcEnable 0x8323
    ssNpcForcePath #36 0x0005
    ssNpcForcePath #37 0x0007
    ssNpcForcePath #38 0x0007
    end
  endevent
  event 3 0x000D
    ssBoxDisable #13
    ssXAPlay 0x0090
    ssNpcDisable 0x8323
    ssNpcEnable 0x8326
    ssNpcForcePath #39 0x0004
    ssNpcForcePath #40 0x0004
    ssNpcForcePath #41 0x0004
    ssGobjShow 0x8330
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssXAPlay #119
    ssNpcEnable 0x822B
    ssNpcForcePath #44 0x0001
    ssNpcForcePath #45 0x0001
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssXAPlay 0x00CB
    ssNpcDisable 0x8323
    ssNpcEnable 0x832D
    ssNpcForcePath #46 0x0002
    ssNpcForcePath #47 0x0002
    ssNpcForcePath #48 0x0002
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssNpcDisable 0x8326
    ssVarSet #57 0x0000
    ssScriptEnable #1
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script ARCHER
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #3
    end
  endevent
  event 33 0x0003
    ssLevelDisableNPCs #0
    ssNpcActivateImmediate #0
    ssNpcSetMissFire #0 0x0001
    ssNpcSetFireMode #0 0x0001
    ssNpcStop #0
    ssNpcCrouch #0 0x0000
    ssXAPlay #74
    end
  endevent
  event 18 0x0003
    ssXAStop #0
    end
  endevent
  event 5 0x004A
    ssGobjDisable #3
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x5F4F
  start event 1 +2
  event 1 0x0000
    ssNpcSetFireMode NPCS #2
    ssScriptEnable #2
    ssGobjHide #13
    ssGobjHide #50
    ssGobjHide #2
    ssNpcInvulnerable #13
    ssTimerSet #0 0x1068
    end
  endevent
  event 8 0x0000
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssNpcCASAction #60 0x0073
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    ssNpcCASAction #60 0x0073
    end
  endevent
  event 10 0x0010
    ssBoxDisable #11
    ssScriptDisable #2
    ssScriptEnable #4
    end
  endevent
  leftover 0x00000013
endscript
