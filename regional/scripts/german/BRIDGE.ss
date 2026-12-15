; SCRIPT/BRIDGE.SS: 6 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script ACTIVATION
  flags 0x00FF1301
  data 0x0055 0x0010 0x005A 0x005B 0x0058 0x0059 0x0055 0x0058 0x0059 0x005A 0x005B 0x0010 0x0056 0x0057 0x0067 0x0009 0x000A 0x005C 0x005D 0x0000
  start 0x2B8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcEnable 0x8200
    ssNpcEnable 0x8204
    ssNpcCrouch 0x830C #1
    ssNpcCrouch #103 0x0000
    ssNpcForcePath #88 0x000A
    ssNpcForcePath #89 0x0007
    ssNpcStop #92
    if
      cond ssHARD 0x0000 /not
    then
      ssNpcStop #87
      ssNpcStop #91
    else
      ssNpcCrouch #87 0x0000
      ssNpcCrouch #91 0x0000
    endif
    end
  endevent
  event 3 0x0012
    ssNpcDisable 0x8200
    ssNpcEnable 0x8202
    end
  endevent
  event 3 0x0015
    ssNpcDisable 0x8202
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0014
    ssNpcDisable 0x8606
    ssNpcActivateImmediate 0x830C
    end
  endevent
  event 3 0x001A
    ssNpcDisable 0x8606
    ssNpcActivateImmediate 0x830C
    end
  endevent
  event 3 0x0017
    ssNpcDisable 0x830C
    ssNpcDisable 0x8202
    ssNpcActivateImmediate 0x8204
    ssNpcActivateImmediate 0x8200
    end
  endevent
  event 3 0x0019
    ssNpcDisable 0x830C
    ssNpcDisable 0x8202
    ssNpcActivateImmediate 0x8204
    ssNpcActivateImmediate 0x8200
    end
  endevent
  event 3 0x002A
    ssNpcDisable 0x830C
    ssNpcDisable 0x8200
    ssNpcActivateImmediate 0x8204
    ssNpcActivateImmediate 0x8202
    end
  endevent
  event 3 0x002B
    ssNpcDisable 0x830C
    ssNpcDisable 0x8200
    ssNpcActivateImmediate 0x8204
    ssNpcActivateImmediate 0x8202
    end
  endevent
  event 3 0x001F
    ssNpcDisable 0x840F
    ssNpcEnable 0x8202
    ssNpcEnable 0x8204
    end
  endevent
  event 3 0x0020
    ssNpcDisable 0x8606
    ssNpcDisable 0x830C
    ssNpcEnable 0x840F
    end
  endevent
  leftover 0x00000000
endscript

script TORTURE
  flags 0x070D1001
  data 0x0009 0x000A 0x005C 0x005D 0x005E 0x005F 0x0060 0x0061 0x0062 0x0063 0x0064 0x0065 0x0066 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0
  start event 22
  event 1 0x0000
    ssNpcCrouch 0x8202 #0
    ssNpcStop 0x8200
    ssNpcStop 0x8202
    ssNpcSurrender 0x8200 #1
    ssNpcSetFireMode 0x8202 #1
    ssNpcSetTarget #93 0x0009
    ssNpcSetTarget 0x8304 0x004D
    ssNpcSetTarget 0x8307 0x004D
    ssNpcSetTarget 0x830A 0x004D
    ssNpcSetTargetHitProbability #92 0x0003
    ssNpcSetTargetHitProbability #93 0x0003
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssNpcChangeWeapon #9 0x0004
      ssNpcChangeWeapon #10 0x0004
    endif
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    ssObjectiveAdd #3 0x0001
    ssNpcForcePath #92 0x0001
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    if
      cond ssObjectiveIsCompleted 0x0003 /not
    then
      ssDo #0
    endif
    end
  endevent
  event 9 0x005C
    if
      cond ssDATAIsEqual 0x0001
    then
      ssXAPlayGobj #46 0x005C
      ssTimerSet #3 0x0019
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssNpcBeating #92
      ssTimerSet #4 0x005A
    endif
    end
  endevent
  event 8 0x0004
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssNpcBeating #92
    endif
    end
  endevent
  event 5 0x002E
    ssNpcMoveNormal #92
    end
  endevent
  event 25 0x005C
    ssDo #0
    end
  endevent
  event 25 0x005D
    ssDo #0
    end
  endevent
  event 40 0x005C
    ssTimerSet #5 0x0003
    end
  endevent
  event 40 0x005D
    ssTimerSet #5 0x0003
    end
  endevent
  event 8 0x0005
    if
      cond ssNpcIsAlive 0x005C
      cond ssNpcIsAlive 0x005D /or
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssXAStop #0
      ssXAPlayGobj #108 0x005D
      ssNpcStop #92
      ssNpcStop #93
      ssNpcSetAwareness #92 0x0002
      ssNpcSetAwareness #93 0x0002
      ssNpcSetTargetHitProbability #92 0x0003
      ssNpcSetTargetHitProbability #93 0x0003
      ssNpcSetTarget #92 0x0009
      ssNpcSetTarget #93 0x0009
      ssNpcSetHeadShot #92 0x0001
      ssNpcSetHeadShot #93 0x0001
      ssNpcSetFireMode #92 0x0003
      ssNpcSetFireMode #93 0x0003
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 40 0x0009
    ssNpcSetHeadShot 0x8202 #0
    ssNpcSetFireMode 0x8202 #0
    ssParameterFailed #0
    ssScriptDisable #2
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x005C
      cond ssNpcIsDown 0x005D /and
      cond ssNpcIsAlive 0x0009 /and
      cond ssNpcIsAlive 0x000A /and
      cond ssVarIsEqual 0x000F 0x0000 /and
    then
      ssVarSet #15 0x0001
      ssTimerSet #6 0x000F
    endif
    if
      cond ssGabeIsNear 0x0009 0x001E
      cond ssVarIsEqual 0x000D 0x0002 /and
    then
      ssVarSet #13 0x0003
      ssGobjEnable #61
    endif
    end
  endevent
  event 8 0x0006
    ssNpcSurrender 0x8200 #0
    ssXAPlayGobj 0x008F #9
    ssVarSet #13 0x0002
    ssNpcDestinationPoint 0x8200 #1
    end
  endevent
  event 33 0x003D
    ssGabeTeleport #104 0x0008
    ssGobjLookAt #77 0x002C
    ssGobjLookAt #9 0x004D
    ssGobjLookAt #10 0x004D
    ssXAPlayGobj #22 0x004D
    end
  endevent
  event 18 0x003D
    ssXAStop #0
    end
  endevent
  event 5 0x0016
    ssGobjDisable #61
    ssXARadio #12 0x0002
    ssNpcRun #10 0x0000
    ssNpcDestinationPoint #10 0x0000
    end
  endevent
  event 5 0x9001
    ssXARadio #12 0x0002
    ssNpcRun #10 0x0000
    ssNpcDestinationPoint #10 0x0000
    end
  endevent
  event 5 0x000C
    ssNpcFollowGabe #9 0x000E
    ssNpcFollowGabe #10 0x0011
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetMissFire 0x8200 #0
    ssObjectiveCompleted #3
    end
  endevent
  event 18 0x003D
    ssXAStop #0
    end
  endevent
  event 9 0x0009
    ssNpcCrouch #9 0x0001
    ssNpcChangeWeapon #9 0x0004
    ssNpcCrouch #9 0x0000
    end
  endevent
  event 9 0x000A
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcCrouch #10 0x0001
      ssNpcChangeWeapon #10 0x0004
      ssNpcCrouch #10 0x0000
    endif
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcRun #10 0x0001
    endif
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssGobjEnable #6
    ssTimerSet #0 0x0064
    end
  endevent
  event 21 0x0006
    ssNpcEnable 0x8304
    ssNpcDestinationPoint #94 0x0004
    ssNpcDestinationPoint #95 0x0003
    ssNpcDestinationPoint #96 0x0003
    ssXAPlayGobj 0x0119 #10
    end
  endevent
  event 9 0x005E
    ssNpcMoveNormal #94
    end
  endevent
  event 9 0x005F
    ssNpcMoveNormal #95
    end
  endevent
  event 9 0x0060
    ssNpcMoveNormal #96
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    ssGobjEnable #7
    ssNpcSetTarget #94 0x004D
    ssNpcSetTarget #95 0x004D
    ssNpcSetTarget #96 0x004D
    ssTimerSet #1 0x0064
    end
  endevent
  event 21 0x0007
    if
      cond ssNpcIsDown 0x005E
      cond ssNpcTargetIsLOS 0x005E /not,or
    then
      ssNpcDisable #94
      ssNpcEnable #97
    endif
    if
      cond ssNpcIsDown 0x005F
      cond ssNpcTargetIsLOS 0x005F /not,or
    then
      ssNpcDisable #95
      ssNpcEnable #98
    endif
    if
      cond ssNpcIsDown 0x0060
      cond ssNpcTargetIsLOS 0x0060 /not,or
    then
      ssNpcDisable #96
      ssNpcEnable #99
    endif
    ssNpcSetTargetHitProbability 0x8304 #3
    ssNpcDestinationPoint #97 0x0003
    ssNpcDestinationPoint #98 0x0003
    ssNpcDestinationPoint #99 0x0003
    end
  endevent
  event 9 0x0061
    ssNpcMoveNormal #98
    end
  endevent
  event 9 0x0062
    ssNpcMoveNormal #98
    end
  endevent
  event 9 0x0063
    ssNpcMoveNormal #99
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    ssGobjEnable #8
    ssNpcSetTarget #97 0x004D
    ssNpcSetTarget #98 0x004D
    ssNpcSetTarget #99 0x004D
    ssTimerSet #2 0x0064
    end
  endevent
  event 21 0x0008
    if
      cond ssNpcIsDown 0x0061
      cond ssNpcTargetIsLOS 0x0061 /not,or
    then
      ssNpcDisable #97
      ssNpcEnable #100
    endif
    if
      cond ssNpcIsDown 0x0062
      cond ssNpcTargetIsLOS 0x0062 /not,or
    then
      ssNpcDisable #98
      ssNpcEnable #101
    endif
    if
      cond ssNpcIsDown 0x0063
      cond ssNpcTargetIsLOS 0x0063 /not,or
    then
      ssNpcDisable #99
      ssNpcEnable #102
    endif
    ssNpcSetTargetHitProbability 0x8307 #3
    ssNpcDestinationPoint #100 0x0003
    ssNpcDestinationPoint #101 0x0003
    ssNpcDestinationPoint #102 0x0003
    end
  endevent
  event 9 0x0064
    ssNpcMoveNormal #100
    end
  endevent
  event 9 0x0065
    ssNpcMoveNormal #101
    end
  endevent
  event 9 0x0066
    ssNpcMoveNormal #102
    end
  endevent
  event 3 0x000F
    if
      cond ssObjectiveIsCompleted 0x0001 /not
      cond ssObjectiveIsCompleted 0x0002 /not,or
      cond ssObjectiveIsCompleted 0x0003 /not,or
    then
      if
        cond ssVarIsEqual 0x000E 0x0000
      then
        ssVarSet #14 0x0001
        ssNpcStop 0x8200
        ssXAPlayGobj #62 0x004D
      endif
    endif
    end
  endevent
  tail 0x005C
  leftover 0xFF002880
endscript

script SNEAK
  flags 0x08090C01
  data 0x0055 0x0058 0x0059 0x005A 0x005B 0x0010 0x0056 0x0057 0x0067 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0
  start events +192
  event 1 0x0000
    ssTimerSet #0 0x1770
    end
  endevent
  event 16 0x0000
    if
      cond ssObjectiveIsCompleted 0x0000
      cond ssObjectiveIsCompleted 0x0001 /not,and
    then
      ssNpcTeleportToPoint #88 0x0000
      ssNpcTeleportToPoint #89 0x0000
      ssNpcForcePath #88 0x000A
      ssNpcForcePath #89 0x0007
    endif
    ssBoxEnable #33
    if
      cond ssObjectiveIsEnabled 0x0003 /not
      cond ssBoxIsInUse 0x0021 /and
    then
      ssDo #1
    endif
    if
      cond ssObjectiveIsEnabled 0x0003
    then
      ssBoxDisable #33
    endif
    end
  endevent
  event 3 0x0021
    ssDo #1
    end
  endevent
  event 3 0x0011
    end
  endevent
  event 11 0x0001
    ssBoxDisable #33
    ssBoxDisable #17
    if
      cond ssNpcIsDown 0x0058 /not
      cond ssNpcIsDown 0x0059 /not,and
    then
      ssXAPlayGobj #42 0x0059
    endif
    end
  endevent
  event 5 0x002A
    ssVarSet 0x8000 #1
    ssObjectiveAdd #3 0x0001
    ssParameterAdd #0
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    if
      cond ssNpcIsAlive 0x0010
      cond ssNpcIsAlive 0x0056 /and
      cond ssParameterIsFailed 0x0001 /not,and
    then
      ssXAPlayGobj #83 0x0056
    endif
    end
  endevent
  event 10 0x0012
    ssVarInc #10
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssObjectiveCompleted #2
      ssGobjDisable #84
    else
      ssCheckpoint #0
    endif
    end
  endevent
  event 10 0x0013
    ssVarInc #10
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssObjectiveCompleted #2
      ssGobjDisable #84
    else
      ssCheckpoint #0
    endif
    end
  endevent
  event 10 0x0014
    ssVarInc #10
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssObjectiveCompleted #2
      ssGobjDisable #84
    else
      ssCheckpoint #0
    endif
    end
  endevent
  event 10 0x0015
    ssVarInc #10
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssObjectiveCompleted #2
      ssGobjDisable #84
    else
      ssCheckpoint #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x8900 /all
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssVarSet #11 0x0001
      ssGobjDisable #84
      ssParameterRemove #1
    endif
    end
  endevent
  event 10 0x0075
    end
  endevent
  event 15 0x8900
    ssDo #0
    end
  endevent
  event 14 0x8900
    ssDo #0
    end
  endevent
  event 3 0x0028
    ssBoxDisable #40
    if
      cond ssObjectiveIsCompleted 0x0002 /not
      cond ssObjectiveIsCompleted 0x0001 /not,or
    then
      ssXAPlay #101
      ssObjectiveFailed #2
      ssDo #2
    endif
    end
  endevent
  event 27 0x0000
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssXAPlay #101
      ssParameterFailed #2
      ssDo #2
    endif
    end
  endevent
  event 40 0x0055
    ssTimerSet #7 0x0014
    end
  endevent
  event 8 0x0007
    if
      cond ssNpcIsDown 0x0010 /not
    then
      ssParameterFailed #1
      ssDo #2
    endif
    end
  endevent
  event 40 0x0010
    ssTimerSet #6 0x0014
    ssOnScreenTimerStop #0
    end
  endevent
  event 8 0x0006
    if
      cond ssNpcIsDown 0x0055
      cond func_800B0B14 0x0000 /not,and
    then
      ssObjectiveCompleted #1
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarSet #9 0x0001
      ssXAStop #0
      ssXAPlay 0x0081
      ssBoxDisable #27
      ssBoxDisable #28
      ssBoxDisable #29
      ssBoxDisable #30
      if
        cond ssObjectiveIsCompleted 0x0002 /not
        cond ssVarIsEqual 0x000B 0x0000 /and
      then
        ssParameterFailed #1
        ssDo #2
      endif
    endif
    end
  endevent
  event 5 0x0081
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssXAPlay 0x0085
    endif
    end
  endevent
  event 11 0x0002
    ssNpcDestinationPoint #16 0x0002
    ssNpcDestinationPoint #85 0x0003
    ssNpcDestinationPoint #86 0x0001
    ssNpcDestinationPoint #87 0x0001
    ssNpcDestinationPoint #89 0x0006
    ssNpcDestinationPoint #88 0x0007
    ssNpcDestinationPoint #90 0x000C
    ssNpcDestinationPoint #91 0x0004
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0001
    ssObjectiveFailed #2
    ssGobjDamage #18 0x03E8
    ssGobjDamage #19 0x03E8
    ssGobjDamage #20 0x03E8
    ssGobjDamage #21 0x03E8
    end
  endevent
  event 9 0x0059
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcForcePath #88 0x0000
      ssTimerSet #3 0x0005
    endif
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcForcePath #88 0x000A
      ssTimerSet #5 0x0005
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcForcePath #88 0x000D
      ssTimerSet #4 0x0005
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcForcePath #88 0x0008
      ssTimerSet #2 0x0005
    endif
    end
  endevent
  event 8 0x0003
    ssNpcForcePath #89 0x0000
    end
  endevent
  event 8 0x0005
    ssNpcForcePath #89 0x0007
    end
  endevent
  event 8 0x0004
    ssNpcForcePath #89 0x000A
    end
  endevent
  event 8 0x0002
    ssNpcForcePath #89 0x000B
    end
  endevent
  event 25 0x3FFF
    if
      cond ssObjectiveIsCompleted 0x0002 /not
      cond ssObjectiveIsCompleted 0x0001 /not,or
    then
      ssDo #0
    endif
    end
  endevent
  tail 0x0DA1
  leftover 0x0006FE07
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssXAPlay #45
    ssNpcRadio #16 0x0001
    end
  endevent
  event 18 0x003C
    ssXAStop #0
    end
  endevent
  event 5 0x002D
    ssNpcRadio #16 0x0000
    ssScriptDisable #4
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000201
  data 0x0000 0x0000
  start event 3 +2
  event 1 0x0000
    ssVarSet #1 0x0014
    ssScriptEnable #1
    ssScriptEnable #3
    ssGobjEnable #60
    ssNpcRadio #16 0x0001
    ssScriptEnable #4
    ssGobjRadarBlink #18 0x0001
    ssGobjRadarBlink #19 0x0001
    ssGobjRadarBlink #20 0x0001
    ssGobjRadarBlink #21 0x0001
    end
  endevent
  event 28 0x0000
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssScriptEnable #2
    ssCheckpoint #0
    end
  endevent
  event 40 0x0009
    ssScriptEnable #0
    ssParameterFailed #0
    end
  endevent
  event 40 0x000A
    ssScriptEnable #0
    ssParameterFailed #0
    end
  endevent
  leftover 0x00000000
endscript
