; SCRIPT/DARKMUSE.SS: 19 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x01FE
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01E7
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x01FF
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01B5
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01E8
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x0005
  leftover 0x00008400
endscript

script HALLOFKINGS
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #59
    ssNpcStop #19
    ssNpcStop #20
    ssNpcStop #21
    end
  endevent
  event 33 0x003B
    ssNpcTeleportToPoint #20 0x0002
    ssNpcTeleportToPoint #21 0x0008
    ssNpcStop #20
    ssNpcStop #21
    ssGobjLookAt #20 0x0015
    ssGobjLookAt #21 0x0014
    ssXAPlay #52
    end
  endevent
  event 5 0x0034
    ssGobjDisable #59
    end
  endevent
  event 34 0x003B
    ssXAStop #0
    ssNpcMoveNormal #19
    ssNpcMoveNormal #20
    ssNpcMoveNormal #21
    end
  endevent
  leftover 0x00000000
endscript

script EGYPT
  flags 0x00000201
  data 0x0000 0x0000
  start event 3 +2
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssNpcTeleportToPoint #17 0x0000
      ssNpcTeleportToPoint #18 0x0000
      ssNpcMoveNormal #17
      ssVarSet #0 0x0000
      ssNpcForcePath #18 0x0002
    endif
    end
  endevent
  event 3 0x0020
    ssVarSet #1 0x0001
    ssCheckpoint #0
    ssBoxDisable #32
    end
  endevent
  event 17 0x000E
    ssBoxEnable #32
    end
  endevent
  event 3 0x0010
    ssNpcForcePath #18 0x0002
    ssBoxDisable #16
    end
  endevent
  event 9 0x0012
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcForcePath #18 0x0003
      ssVarSet #0 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcForcePath #18 0x0000
    endif
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcForcePath #18 0x0002
      ssVarSet #0 0x0000
    endif
    end
  endevent
  event 17 0x0012
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxDisable #15
      ssNpcSetAwareness #16 0x0002
      ssNpcDestinationPoint #16 0x000A
      ssNpcSetTarget #16 0x0067
      ssXAPlayGobj 0x00D7 #16
      ssNpcMoveNormal #16
    endif
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssNpcSetAwareness #16 0x0002
    ssNpcDestinationPoint #16 0x000A
    ssNpcSetTarget #16 0x0067
    ssNpcSetFireMode #16 0x0003
    end
  endevent
  event 40 0x0010
    ssXAStop #0
    end
  endevent
  leftover 0x84000005
endscript

script VENTB
  flags 0x00020301
  data 0x0059 0x0058 0x0000 0x0000
  start event 3 +15
  event 1 0x0000
    ssNpcSetAwareness 0x8200 #3
    end
  endevent
  event 40 0x0058
    ssNpcCrouch #88 0x0001
    ssNpcSetAwareness #89 0x0002
    ssNpcSetFireMode #89 0x0003
    ssNpcSetTarget #89 0x0067
    ssNpcSetTargetHitProbability #89 0x0003
    end
  endevent
  event 40 0x0059
    ssNpcCrouch #89 0x0001
    ssNpcSetAwareness #88 0x0002
    ssNpcSetFireMode #88 0x0003
    ssNpcSetTarget #88 0x0067
    ssNpcSetTargetHitProbability #88 0x0003
    end
  endevent
  event 3 0x00AE
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssNpcIsAlive 0x0059 /and
      cond ssNpcIsAlive 0x0058 /and
    then
      ssBoxDisable 0x00AE
      ssGobjLookAt 0x8200 0x0067
      ssXAPlayGobj 0x0154 0x0058
      ssNpcSetFireMode 0x8200 #3
      ssNpcSetTarget 0x8200 0x0067
      ssNpcSetTargetHitProbability 0x8200 #3
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 25 0x8200
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssGobjLookAt 0x8200 0x0067
      ssXAPlayGobj 0x0154 0x0058
      ssNpcSetFireMode 0x8200 #3
      ssNpcSetTarget 0x8200 0x0067
      ssNpcSetTargetHitProbability 0x8200 #3
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 3 0x00AF
    if
      cond ssNpcIsAlive 0x0058
      cond ssNpcIsAlive 0x0059 /and
    then
      ssBoxDisable 0x00AF
      ssGobjLookAt #88 0x0059
      ssGobjLookAt #89 0x0058
      ssGobjEnable #120
    endif
    end
  endevent
  event 33 0x0078
    ssXAPlayGobj 0x010F 0x0059
    end
  endevent
  event 34 0x0078
    ssXAStop #0
    end
  endevent
  event 3 0x0021
    if
      cond ssNpcIsAlive 0x0058 /not
      cond ssNpcIsAlive 0x0059 /not,and
    then
      ssBoxDisable #33
      ssCheckpoint #0
      ssScriptDisable #3
    endif
    end
  endevent
  leftover 0x13008200
endscript

script SHUTTLEROOM
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +8
  event 10 0x001B
    ssXARadio #87 0x0001
    ssObjectiveCompleted #1
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x000D
      cond ssNpcIsDown 0x0016 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssBoxEnable 0x0086
    endif
    end
  endevent
  leftover 0x0009FE0D
endscript

script MAYAN
  flags 0x02050601
  data 0x0057 0x005A 0x005B 0x005C 0x005E 0x0000
  timers 0 0
  start event 8 +10
  event 1 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcSetAwareness 0x8500 #3
    end
  endevent
  event 25 0x8500
    ssBoxDisable 0x00A8
    ssBoxDisable 0x0094
    ssNpcSetVisibilityDistances #0 0x0000
    ssVarSet 0x8000 0x0063
    ssDo #0
    ssNpcCrouch #90 0x0001
    end
  endevent
  event 3 0x0092
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcSetAwareness 0x8500 #2
      ssNpcMoveNormal 0x8500
      ssVarSet #5 0x0063
      ssBoxEnable #101
      ssBoxDisable 0x009D
      ssGobjLookAt 0x8500 0x0067
      ssNpcSetTarget 0x8500 0x0067
      ssNpcSetAwareness 0x8500 #2
      ssNpcSetFireMode 0x8500 #2
      ssTimerSet #0 0x0064
      ssNpcForcePath #90 0x0007
      ssNpcForcePath #91 0x0009
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x8500 #3
      ssTimerSet #1 0x012C
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot 0x8500 #1
    end
  endevent
  event 9 0x005A
    ssNpcCrouch #90 0x0001
    end
  endevent
  event 9 0x005B
    ssNpcMoveNormal #91
    end
  endevent
  event 3 0x0065
    ssNpcDisable #94
    ssNpcDisable #90
    ssNpcEnable #95
    ssNpcEnable #96
    ssBoxDisable #101
    ssNpcForcePath #95 0x0003
    ssNpcForcePath #96 0x0003
    ssNpcSetAwareness #95 0x0002
    ssNpcSetAwareness #96 0x0002
    ssNpcSetHeadShot #95 0x0001
    ssNpcSetHeadShot #96 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability #95 0x0003
      ssNpcSetTargetHitProbability #96 0x0003
    endif
    end
  endevent
  event 9 0x005F
    ssNpcCrouch #89 0x0001
    end
  endevent
  leftover 0x4F485344
endscript

script CATWALK_RADIO_GUY
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +7
  event 1 0x0000
    ssNpcRadio #84 0x0002
    ssNpcSetAwareness #84 0x0000
    end
  endevent
  event 3 0x001A
    if
      cond ssNpcIsAlive 0x0054
    then
      ssXAPlayGobj #126 0x0054
      ssBoxDisable #26
    endif
    end
  endevent
  event 31 0x0054
    ssNpcCrouch #84 0x0000
    ssNpcRadio #84 0x0000
    ssNpcRun #84 0x0001
    ssGobjLookAt #84 0x0067
    ssNpcSetAwareness #84 0x0002
    end
  endevent
  event 13 0x0054
    ssXAStop #0
    ssBoxDisable #26
    ssScriptDisable #6
    end
  endevent
  event 17 0x0054
    ssXAStop #0
    ssBoxDisable #26
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0054 0x0014
      cond ssNpcIsAlive 0x0054 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssNpcCrouch #84 0x0000
      ssNpcRadio #84 0x0000
      ssNpcRun #84 0x0001
      ssGobjLookAt #84 0x0067
      ssNpcSetAwareness #84 0x0002
      ssNpcSetTarget #84 0x0067
      ssNpcSetFireMode #84 0x0002
    endif
    end
  endevent
  tail 0x1BD4
  leftover 0x62D40000
endscript

script VENTA
  flags 0x00FF0201
  data 0x0055 0x0056
  start event 3 +3
  event 1 0x0000
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability #85 0x0003
    endif
    end
  endevent
  event 3 0x0052
    ssBoxDisable #82
    ssXARadio #5 0x0000
    end
  endevent
  event 5 0x0005
    ssObjectiveAdd #2 0x0001
    ssObjectiveAdd #0 0x0000
    ssCheckpoint #0
    end
  endevent
  event 3 0x0078
    ssNpcSetAwareness #85 0x0002
    ssNpcForcePath #85 0x0005
    ssBoxDisable #120
    ssNpcSetTarget 0x8200 0x0067
    end
  endevent
  event 9 0x0055
    ssNpcStop #85
    end
  endevent
  event 3 0x0079
    ssNpcSetAwareness #86 0x0002
    ssNpcRun #86 0x0001
    ssNpcSetTarget #86 0x0067
    ssNpcForcePath #86 0x0001
    ssBoxDisable #121
    end
  endevent
  event 9 0x0056
    ssNpcStop #86
    ssNpcCrouch #86 0x0001
    ssGobjLookAt #86 0x0067
    end
  endevent
  event 3 0x00BC
    ssNpcEnable 0x8200
    end
  endevent
  leftover 0xFF000067
endscript

script RAT
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +5
  event 1 0x0000
    ssNpcEnable #84
    ssGobjEnable #23
    ssNpcForcePath #84 0x0001
    ssNpcRun #84 0x0001
    end
  endevent
  event 9 0x0054
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssNpcStop #84
      ssNpcCrouch #84 0x0001
      ssNpcRadio #84 0x0002
      ssXAPlayGobj 0x00D0 0x0054
      ssBoxEnable 0x0089
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcStop #84
      ssNpcCrouch #84 0x0001
      ssNpcRadio #84 0x0002
      ssBoxEnable 0x0089
    endif
    end
  endevent
  event 34 0x0017
    ssVarSet #0 0x0001
    ssXAStop #0
    end
  endevent
  leftover 0x21D40001
endscript

script ROCKET_ROOM
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcEnable #11
    end
  endevent
  event 14 0x000B
    ssXAPlayGobj 0x017C #11
    end
  endevent
  event 5 0x017C
    ssNpcRadio #11 0x0001
    ssXAPlayGobj 0x0107 #11
    end
  endevent
  event 40 0x000B
    ssXAStop #0
    ssScriptDisable #9
    end
  endevent
  leftover 0x00000000
endscript

script BOILER_ROCKET
  flags 0x03060A01
  data 0x0004 0x0005 0x0006 0x0008 0x0009 0x000A 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start 0x190
  event 1 0x0000
    ssNpcDisable 0x8300
    ssNpcEnable 0x8303
    ssNpcStop 0x8303
    end
  endevent
  event 3 0x000A
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssNpcForcePath #8 0x0002
      ssNpcForcePath #9 0x0001
      ssBoxDisable #10
      ssXAPlayGobj #56 0x0008
    endif
    end
  endevent
  event 5 0x0038
    ssBoxDisable 0x00C3
    ssNpcForcePath #8 0x000D
    ssNpcCrouch #9 0x0001
    end
  endevent
  event 3 0x00C3
    ssXAStop #0
    ssGobjLookAt 0x8303 0x0067
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetFireMode 0x8303 #3
    ssGobjMessage #115 0x0010
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcStop #8
      ssGobjLookAt #8 0x0009
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcStop #8
      ssTimerSet #0 0x03E8
      ssVarSet #7 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0013
      cond ssNpcIsIncapacitated 0x0009 /and
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0013
      cond ssNpcIsIncapacitated 0x0009 /not,and
    then
      ssNpcForcePath #8 0x000D
      ssVarSet #7 0x0000
    endif
    end
  endevent
  event 9 0x0009
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #9
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcMoveNormal #9
    endif
    end
  endevent
  event 40 0x0009
    ssBoxEnable #66
    end
  endevent
  leftover 0x00000000
endscript

script MARS
  flags 0x05040701
  data 0x0004 0x0005 0x0006 0x0007 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 7 +1
  event 1 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcEnable 0x8400
    ssNpcSetAwareness 0x8400 #3
    ssNpcStop 0x8400
    ssNpcSetFireMode 0x8400 #1
    ssNpcSetAwareness #5 0x0000
    ssNpcSetAwareness #6 0x0000
    end
  endevent
  event 16 0x0000
    ssNpcCrouch #5 0x0001
    ssGobjLookAt #5 0x0004
    ssNpcStop #6
    ssNpcCrouch #6 0x0001
    ssNpcRadio #6 0x0001
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 13 0x0080
    if
      cond ssNpcIsIncapacitated 0x0004 /not
    then
      ssXAPlayGobj 0x00FD #4
      ssNpcCrouch #4 0x0001
      ssNpcSetTarget #4 0x0067
      ssGobjLookAt #4 0x0067
      ssNpcSetAwareness #4 0x0002
      ssNpcSetFireMode #4 0x0002
      ssNpcSetTargetHitProbability #4 0x0003
      ssNpcSetHeadShot #4 0x0001
      ssParameterFailed #0
      ssGobjMessage #115 0x0010
      ssBoxDisable #55
    endif
    end
  endevent
  event 3 0x0037
    if
      cond ssNpcIsIncapacitated 0x0004 /not
    then
      ssXAPlayGobj 0x00FD #4
      ssNpcCrouch #4 0x0001
      ssNpcSetTarget #4 0x0067
      ssGobjLookAt #4 0x0067
      ssNpcSetAwareness #4 0x0002
      ssNpcSetFireMode #4 0x0002
      ssNpcSetTargetHitProbability #4 0x0003
      ssNpcSetHeadShot #4 0x0001
      ssBoxDisable #55
      ssParameterFailed #0
      ssGobjMessage #115 0x0010
    endif
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssNpcRun #5 0x0001
    ssNpcRun #6 0x0001
    ssNpcForcePath #5 0x0005
    ssNpcForcePath #6 0x0003
    ssTimerSet #1 0x003C
    end
  endevent
  event 8 0x0001
    ssXAPlayGobj 0x00EA #5
    end
  endevent
  event 5 0x003D
    ssTimerSet #4 0x0001
    end
  endevent
  event 8 0x0004
    ssNpcForcePath #6 0x0005
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 9 0x0005
    if
      cond ssDATAIsEqual 0x0005
    then
      ssTimerSet #4 0x008C
      ssXAStop #0
      ssXAPlayGobj #61 0x0006
      ssNpcStop #5
      ssNpcCrouch #5 0x0001
      ssGobjLookAt #5 0x0004
    endif
    end
  endevent
  event 14 0x0006
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssXAStop #0
    ssParameterFailed #0
    ssNpcSetAwareness #6 0x0002
    ssNpcSetFireMode #6 0x0002
    end
  endevent
  event 14 0x0005
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssXAStop #0
    ssParameterFailed #0
    ssNpcSetAwareness #5 0x0002
    ssNpcSetFireMode #5 0x0002
    end
  endevent
  event 9 0x0006
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #6
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcForcePath #6 0x000A
      ssVarSet #6 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcStop #6
      ssNpcCrouch #6 0x0001
      ssNpcRadio #6 0x0001
      ssTimerSet #0 0x0258
      ssVarSet #4 0x0001
      ssVarSet #6 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0006 0x000A
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssTimerSet #3 0x0078
      ssVarSet #4 0x0002
    endif
    end
  endevent
  event 8 0x0003
    ssXAPlayGobj 0x0106 #6
    end
  endevent
  event 5 0x0106
    ssTimerSet #2 0x0028
    ssParameterFailed #0
    end
  endevent
  event 8 0x0002
    ssXAPlayGobj #97 0x0006
    end
  endevent
  event 8 0x0000
    ssXAPlayGobj #97 0x0006
    ssParameterFailed #0
    ssVarSet #4 0x0003
    end
  endevent
  event 17 0x0006
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssTimerSet #3 0x0000
      ssXAStop #0
      ssVarSet #4 0x0003
      ssTimerSet #2 0x0000
      ssTimerSet #0 0x0000
      ssVarInc #5
      ssXAStop #0
    else
      ssXAStop #0
      ssNpcRun #5 0x0001
      ssNpcSetAwareness #5 0x0002
      ssParameterFailed #0
    endif
    end
  endevent
  event 13 0x0006
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssTimerSet #3 0x0000
      ssVarSet #4 0x0003
      ssTimerSet #2 0x0000
      ssTimerSet #0 0x0000
      ssXAStop #0
    else
      ssXAStop #0
      ssNpcRun #5 0x0001
      ssNpcSetAwareness #5 0x0002
    endif
    end
  endevent
  event 17 0x0005
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssXAStop #0
      ssVarInc #5
    else
      ssXAStop #0
      ssNpcRun #6 0x0001
      ssNpcSetAwareness #6 0x0002
      ssParameterFailed #0
    endif
    end
  endevent
  event 13 0x0005
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssXAStop #0
    else
      ssXAStop #0
      ssNpcRun #6 0x0001
      ssNpcSetAwareness #6 0x0002
    endif
    end
  endevent
  event 17 0x0004
    ssXAStop #0
    ssVarInc #5
    end
  endevent
  event 13 0x0004
    ssXAStop #0
    end
  endevent
  event 17 0x0007
    ssXAStop #0
    ssVarInc #5
    end
  endevent
  event 13 0x0007
    ssXAStop #0
    end
  endevent
  event 14 0x0007
    ssNpcSetAwareness #7 0x0002
    ssNpcRun #7 0x0001
    ssParameterFailed #0
    end
  endevent
  event 10 0x0068
    if
      cond ssVarIsEqual 0x0005 0x0004 /not
    then
      ssXAPlay 0x00BC
      ssParameterFailed #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0004
    then
      ssXAStop #0
      ssVarSet #5 0x0063
      ssScriptEnable #10
      ssCheckpoint #0
      ssScriptDisable #11
    endif
    end
  endevent
  tail 0x0281
  leftover 0x02820000
endscript

script RESERVOIR_DOGS
  flags 0x03030801
  data 0x0051 0x0052 0x0053 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 8 +30
  event 1 0x0000
    ssNpcEnable 0x8300
    ssNpcStop 0x8300
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #97
      ssNpcStop #97
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssTimerSet #2 0x0064
      ssNpcSetFireMode 0x8300 #1
      if
        cond ssHARD 0x0000
      then
        ssNpcSetFireMode #80 0x0001
        ssNpcSetFireMode #97 0x0001
      endif
    endif
    end
  endevent
  event 3 0x001C
    ssBoxDisable #28
    ssVarSet #5 0x0001
    ssCheckpoint #0
    end
  endevent
  event 8 0x0002
    ssNpcSetFireMode 0x8300 #0
    if
      cond ssHARD 0x0000
    then
      ssNpcSetFireMode #80 0x0000
      ssNpcSetFireMode #97 0x0000
    endif
    end
  endevent
  event 3 0x0075
    ssBoxDisable #117
    ssNpcForcePath #83 0x0004
    end
  endevent
  event 3 0x0074
    ssNpcMoveNormal #83
    ssBoxDisable #116
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode #83 0x0000
    ssNpcSetTargetHitProbability #83 0x0000
    ssNpcForcePath #83 0x000C
    end
  endevent
  event 3 0x0073
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssVarSet #7 0x0063
      ssBoxDisable #115
      ssGobjLookAt #83 0x0067
      ssNpcSetAwareness #83 0x0002
      ssNpcSetFireMode #83 0x0003
      ssNpcSetTarget #83 0x0067
      ssTimerSet #0 0x001E
      ssNpcSetTargetHitProbability #83 0x0003
    endif
    end
  endevent
  event 14 0x0053
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssVarSet #7 0x0063
      ssBoxDisable #115
      ssGobjLookAt #83 0x0067
      ssNpcSetAwareness #83 0x0002
      ssNpcSetFireMode #83 0x0003
      ssNpcSetTarget #83 0x0067
      ssTimerSet #0 0x001E
      ssNpcSetTargetHitProbability #83 0x0003
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssVarSet #7 0x0063
      ssBoxDisable #115
      ssGobjLookAt #83 0x0067
      ssNpcSetAwareness #83 0x0002
      ssNpcSetFireMode #83 0x0003
      ssNpcSetTarget #83 0x0067
      ssTimerSet #0 0x001E
      ssNpcSetTargetHitProbability #83 0x0003
    endif
    end
  endevent
  event 9 0x0053
    if
      cond ssDATAIsEqual 0x0004
    then
      ssVarSet #7 0x0001
      ssNpcStop #83
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcSetAwareness 0x8300 #2
      ssNpcStop #81
      ssNpcRun #82 0x0001
      ssNpcForcePath #82 0x0006
      ssXAPlayGobj 0x0187 0x0053
      ssNpcForcePath #83 0x0011
      if
        cond ssHARD 0x0000
      then
        ssNpcStop #97
      endif
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      ssNpcCrouch #83 0x0001
      ssNpcStop #83
    endif
    end
  endevent
  event 14 0x0052
    if
      cond ssVarIsEqual 0x0004 0x0000
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #3 0x0063
      ssVarSet #4 0x0063
      ssXAPlayGobj 0x0186 0x0052
      ssNpcForcePath #82 0x0006
      ssNpcSetAwareness 0x8300 #2
      ssNpcMoveNormal 0x8300
      ssNpcStop #97
      ssNpcRun #82 0x0001
    endif
    end
  endevent
  event 9 0x0052
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcMoveNormal #82
      ssNpcRun #82 0x0001
    endif
    end
  endevent
  event 3 0x0072
    ssBoxDisable #114
    ssNpcMoveNormal #81
    ssNpcSetTarget #81 0x0067
    end
  endevent
  event 31 0x0051
    ssNpcSetAwareness #81 0x0002
    ssNpcMoveNormal #81
    end
  endevent
  event 25 0x0051
    ssNpcMoveNormal #81
    end
  endevent
  event 14 0x0061
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssVarSet #6 0x0063
      ssBoxDisable #124
      ssBoxDisable #125
      ssNpcMoveNormal #97
      ssNpcSetAwareness #97 0x0002
      ssNpcSetFireMode #97 0x0002
      ssNpcSetTarget #97 0x0067
      ssNpcCrouch #97 0x0000
    endif
    end
  endevent
  event 3 0x007C
    if
      cond ssHARD 0x0000
    then
      ssBoxDisable #125
      ssNpcSetAwareness #97 0x0002
      ssNpcCrouch #97 0x0000
      ssNpcRun #97 0x0001
      ssBoxDisable #124
      ssNpcMoveNormal #97
      ssNpcSetFireMode #97 0x0000
    endif
    end
  endevent
  event 3 0x007D
    if
      cond ssHARD 0x0000
    then
      ssNpcCrouch #97 0x0000
      ssNpcRun #97 0x0001
      ssBoxDisable #125
      ssNpcForcePath #97 0x000B
      ssNpcSetFireMode #97 0x0000
    endif
    end
  endevent
  event 9 0x0061
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcSetFireMode #97 0x0000
      ssXAPlayGobj 0x00C4 0x0061
      ssTimerSet #1 0x003C
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetTargetHitProbability #97 0x0003
    ssBoxEnable #126
    ssBoxEnable #127
    ssNpcSetHeadShot #97 0x0001
    end
  endevent
  event 3 0x007E
    ssNpcSetTargetHitProbability #97 0x0000
    ssNpcSetHeadShot #97 0x0000
    end
  endevent
  event 3 0x007F
    ssNpcSetTargetHitProbability #97 0x0003
    ssNpcSetHeadShot #97 0x0001
    end
  endevent
  event 3 0x006D
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #80
      ssBoxEnable #112
      ssBoxEnable #113
      ssNpcSetAwareness #80 0x0002
      ssNpcForcePath #80 0x000A
      ssNpcRun #80 0x0001
      ssNpcSetTarget #80 0x0067
      ssNpcSetFireMode #80 0x0002
    endif
    end
  endevent
  event 9 0x0050
    if
      cond ssHARD 0x0000
    then
      ssNpcMoveNormal #80
    endif
    end
  endevent
  event 3 0x005E
    ssNpcEnable 0x8300
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #97
    endif
    end
  endevent
  event 3 0x005C
    ssNpcDisable 0x8300
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable #97
    endif
    end
  endevent
  event 3 0x005F
    ssNpcEnable 0x8300
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #97
    endif
    end
  endevent
  event 3 0x005D
    ssNpcDisable 0x8300
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable #97
    endif
    end
  endevent
  event 3 0x0060
    ssBoxDisable #96
    ssBoxEnable #94
    ssBoxEnable #92
    end
  endevent
  event 3 0x0070
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #80
    endif
    end
  endevent
  event 3 0x006E
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable #80
    endif
    end
  endevent
  event 3 0x0071
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #80
    endif
    end
  endevent
  event 3 0x006F
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable #80
    endif
    end
  endevent
  leftover 0x13E10002
endscript

script OPENING
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 3 0x0041
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetAwareness #71 0x0002
      ssNpcSetAwareness #72 0x0002
      ssNpcSetTarget #71 0x0067
      ssNpcSetTarget #72 0x0067
      ssBoxDisable #65
      ssVarSet #0 0x0001
      ssXAPlayGobj 0x017B 0x0047
    endif
    end
  endevent
  event 17 0x0047
    if
      cond ssNpcIsAlive 0x0048
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #72 0x0002
      ssNpcDestinationPoint #72 0x0005
      ssNpcSetTarget #72 0x0067
      ssXAPlayGobj 0x0167 0x0048
    endif
    end
  endevent
  event 17 0x0048
    if
      cond ssNpcIsAlive 0x0047
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #71 0x0002
      ssNpcDestinationPoint #71 0x0005
      ssNpcSetTarget #71 0x0067
      ssXAPlayGobj 0x01B7 0x0047
    endif
    end
  endevent
  event 13 0x0047
    if
      cond ssNpcIsAlive 0x0048
    then
      ssNpcSetAwareness #72 0x0002
      ssNpcDestinationPoint #72 0x0005
      ssNpcSetTarget #72 0x0067
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXAPlayGobj 0x0167 0x0048
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 9 0x0048
    ssNpcMoveNormal #72
    end
  endevent
  event 13 0x0048
    if
      cond ssNpcIsAlive 0x0047
    then
      ssNpcSetAwareness #71 0x0002
      ssNpcDestinationPoint #71 0x0005
      ssNpcSetTarget #71 0x0067
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXAPlayGobj 0x01B7 0x0047
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 9 0x0047
    ssNpcMoveNormal #71
    end
  endevent
  event 25 0x0047
    ssNpcSetAwareness #72 0x0002
    ssNpcDestinationPoint #72 0x0005
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetAwareness #71 0x0002
      ssNpcSetTarget #71 0x0067
      ssNpcSetTarget #72 0x0067
      ssBoxDisable #65
      ssVarSet #0 0x0001
      ssXAPlayGobj 0x017B 0x0047
    endif
    end
  endevent
  event 25 0x0048
    ssNpcMoveNormal #72
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetAwareness #71 0x0002
      ssNpcSetTarget #71 0x0067
      ssNpcSetTarget #72 0x0067
      ssBoxDisable #65
      ssVarSet #0 0x0001
      ssXAPlayGobj 0x017B 0x0047
    endif
    end
  endevent
  event 25 0x0048
    ssNpcSetAwareness #71 0x0002
    ssNpcDestinationPoint #71 0x0005
    end
  endevent
  event 25 0x0047
    ssNpcMoveNormal #71
    end
  endevent
  tail 0x1600
  leftover 0x0047017B
endscript

script ACTIVATION
  flags 0x03282B01
  data 0x0049 0x004A 0x004B 0x004C 0x004D 0x0047 0x0048 0x0049 0x004A 0x004B 0x004D 0x007A 0x007B 0x0008 0x0009 0x000A 0x000B 0x0004 0x0005 0x0006 0x0007 0x0008 0x0009 0x000A 0x000B 0x000E 0x000F 0x0010 0x0011 0x0012 0x0013 0x0014 0x0015 0x000C 0x000D 0x0016 0x0049 0x004C 0x004D 0x004E 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 79 +2
  event 14 0x9311
    ssXAStop #0
    ssNpcSetAwareness 0x9311 #2
    ssNpcRun 0x9311 #1
    ssNpcSetFireMode 0x9311 #2
    ssNpcSetTarget 0x9311 0x0067
    ssBoxDisable 0x0094
    ssNpcSetVisibilityDistances #0 0x0000
    ssGobjMessage #115 0x0010
    ssParameterFailed #0
    end
  endevent
  event 25 0x9311
    ssXAStop #0
    ssNpcRun 0x9311 #1
    ssNpcSetFireMode 0x9311 #2
    ssNpcSetTarget 0x9311 0x0067
    ssBoxDisable 0x0094
    ssNpcSetVisibilityDistances #0 0x0000
    ssGobjMessage #115 0x0010
    ssParameterFailed #0
    end
  endevent
  event 13 0x9311
    ssXAStop #0
    ssParameterFailed #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssNpcSetAwareness #87 0x0000
    endif
    ssNpcSetAwareness #122 0x0002
    ssNpcSetAwareness #123 0x0002
    end
  endevent
  event 3 0x00A8
    ssVarSet 0x8000 #1
    end
  endevent
  event 4 0x00A8
    ssVarSet 0x8000 #0
    end
  endevent
  event 3 0x0094
    ssNpcSetVisibilityDistances 0x0320 0x1900
    end
  endevent
  event 4 0x0094
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 3 0x0096
    ssNpcEnable #13
    ssNpcEnable #22
    end
  endevent
  event 3 0x0095
    ssNpcDisable #13
    ssNpcDisable #22
    end
  endevent
  event 3 0x000D
    ssNpcDisable #7
    ssBoxDisable #13
    end
  endevent
  event 3 0x006B
    ssNpcEnable #75
    end
  endevent
  event 3 0x006A
    ssNpcDisable #75
    end
  endevent
  event 3 0x0089
    ssNpcEnable #84
    end
  endevent
  event 3 0x0088
    ssNpcDisable #84
    end
  endevent
  event 3 0x0085
    ssLevelDisableNPCs #0
    end
  endevent
  event 3 0x00A6
    ssNpcEnable 0x8205
    end
  endevent
  event 3 0x00A7
    ssNpcEnable 0x8205
    end
  endevent
  event 3 0x00A5
    ssNpcDisable 0x8205
    end
  endevent
  event 3 0x004C
    ssBoxEnable #74
    ssBoxDisable #76
    ssNpcEnable 0x8500
    ssNpcStop 0x8500
    ssNpcSetAwareness 0x8500 #3
    end
  endevent
  event 3 0x004A
    ssNpcEnable 0x8500
    end
  endevent
  event 3 0x004B
    ssNpcEnable 0x8500
    end
  endevent
  event 3 0x0048
    ssNpcDisable 0x8500
    end
  endevent
  event 3 0x0049
    ssNpcDisable 0x8500
    end
  endevent
  event 3 0x0068
    ssXAPlayGobj 0x00E9 0x004A
    ssBoxDisable #104
    ssNpcSetAwareness #74 0x0002
    ssNpcRun #74 0x0001
    ssNpcForcePath #74 0x0010
    ssNpcSetFireMode #74 0x0002
    ssTimerSet #2 0x003C
    end
  endevent
  event 8 0x0002
    ssNpcSetFireMode #74 0x0001
    end
  endevent
  event 9 0x004A
    ssNpcSetAwareness #74 0x0002
    ssNpcSetTarget #74 0x0067
    ssNpcSetFireMode #74 0x0000
    ssNpcMoveNormal #74
    ssNpcCrouch #74 0x0001
    ssDo #0
    end
  endevent
  event 40 0x004A
    ssDo #0
    end
  endevent
  event 3 0x0067
    ssBoxDisable #103
    ssNpcSetAwareness #73 0x0002
    ssNpcCrouch #73 0x0001
    ssNpcSetFireMode #73 0x0001
    ssNpcForcePath #73 0x0009
    end
  endevent
  event 9 0x0049
    ssNpcCrouch #73 0x0001
    ssNpcSetAwareness #73 0x0002
    ssNpcSetTarget #73 0x0067
    ssNpcSetFireMode #73 0x0000
    ssVarSet #42 0x0001
    ssDo #0
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot #73 0x0001
    endif
    end
  endevent
  event 31 0x0049
    if
      cond ssVarIsEqual 0x002A 0x0000
    then
      ssBoxDisable #103
      ssVarSet #42 0x0001
      ssNpcCrouch #73 0x0000
      ssNpcSetFireMode #73 0x0003
      ssNpcRun #73 0x0001
      ssNpcSetTarget #73 0x0067
      ssNpcForcePath #73 0x0009
    endif
    end
  endevent
  event 41 0x0049
    if
      cond ssVarIsEqual 0x002A 0x0000
    then
      ssBoxDisable #103
      ssVarSet #42 0x0001
      ssNpcMoveNormal #73
      ssNpcSetFireMode #73 0x0003
      ssNpcCrouch #73 0x0000
      ssNpcRun #73 0x0001
      ssNpcSetTarget #73 0x0067
      ssNpcForcePath #73 0x0009
    endif
    end
  endevent
  event 3 0x00AC
    ssDo #0
    ssBoxDisable 0x00AC
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0029 0x0000
    then
      ssVarSet #41 0x0001
      ssNpcMoveNormal #75
      ssNpcMoveNormal #76
      ssNpcMoveNormal #77
      ssNpcSetAwareness #75 0x0002
      ssNpcSetAwareness #76 0x0002
      ssNpcSetAwareness #77 0x0002
      ssNpcRun #75 0x0001
      ssNpcRun #76 0x0001
      ssNpcRun #77 0x0001
      ssNpcForcePath #75 0x0008
      ssNpcForcePath #76 0x0014
      ssNpcForcePath #77 0x0016
    endif
    end
  endevent
  event 9 0x004B
    ssNpcMoveNormal #75
    ssNpcCrouch #75 0x0001
    ssNpcSetTarget #75 0x0067
    ssNpcSetFireMode #75 0x0000
    end
  endevent
  event 3 0x0069
    ssBoxDisable #105
    ssNpcSetHeadShot #75 0x0001
    end
  endevent
  event 9 0x004C
    ssNpcMoveNormal #76
    ssNpcSetTarget #76 0x0067
    ssNpcSetFireMode #76 0x0003
    end
  endevent
  event 9 0x004D
    ssNpcMoveNormal #77
    ssNpcSetTarget #77 0x0067
    ssNpcSetFireMode #77 0x0003
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssNpcForcePath #78 0x0002
    ssNpcSetFireMode #78 0x0002
    end
  endevent
  event 3 0x0047
    ssBoxDisable #71
    ssBoxEnable #70
    ssNpcEnable 0x8424
    ssNpcStop #78
    end
  endevent
  event 3 0x0046
    ssNpcEnable 0x8424
    end
  endevent
  event 3 0x0045
    ssNpcDisable 0x8424
    end
  endevent
  event 3 0x0026
    ssNpcEnable #79
    end
  endevent
  event 3 0x0024
    ssNpcDisable #79
    end
  endevent
  event 3 0x0027
    ssNpcEnable #79
    end
  endevent
  event 3 0x0025
    ssNpcDisable #79
    end
  endevent
  event 3 0x006C
    ssNpcSetAwareness #79 0x0002
    ssNpcSetTarget #79 0x0067
    end
  endevent
  event 3 0x000B
    ssNpcEnable #8
    ssNpcEnable #9
    ssNpcEnable #10
    ssNpcEnable #11
    ssNpcEnable #84
    end
  endevent
  event 3 0x00BE
    ssNpcEnable #85
    ssNpcEnable #86
    end
  endevent
  event 3 0x00BD
    ssNpcDisable #85
    ssNpcDisable #86
    end
  endevent
  event 3 0x0077
    ssNpcCrouch #84 0x0000
    ssNpcEnable #84
    end
  endevent
  event 3 0x0076
    ssNpcDisable #84
    end
  endevent
  event 3 0x007B
    ssNpcEnable #87
    end
  endevent
  event 3 0x007A
    ssNpcDisable #87
    end
  endevent
  event 3 0x009D
    ssNpcDisable #90
    ssNpcDisable #91
    ssNpcDisable #92
    ssNpcDisable #94
    ssXAStop #0
    ssNpcEnable #13
    ssNpcEnable #22
    end
  endevent
  event 3 0x009E
    ssNpcDisable #13
    ssNpcDisable #22
    ssNpcEnable #87
    ssNpcEnable #90
    ssNpcEnable #91
    ssNpcEnable #92
    ssNpcEnable #94
    end
  endevent
  event 3 0x009F
    ssNpcDisable #13
    ssNpcDisable #22
    ssNpcEnable #87
    ssNpcEnable #90
    ssNpcEnable #91
    ssNpcEnable #92
    ssNpcEnable #94
    end
  endevent
  event 3 0x00A0
    ssNpcDisable #87
    ssNpcDisable #90
    ssNpcDisable #91
    ssNpcDisable #92
    ssNpcDisable #94
    ssXAStop #0
    ssNpcEnable #13
    ssNpcEnable #22
    end
  endevent
  event 3 0x00B2
    ssNpcEnable #88
    ssNpcEnable #89
    end
  endevent
  event 3 0x00B0
    ssNpcDisable #88
    ssNpcDisable #89
    end
  endevent
  event 3 0x00B3
    ssNpcEnable #88
    ssNpcEnable #89
    end
  endevent
  event 3 0x00B1
    ssNpcDisable #88
    ssNpcDisable #89
    end
  endevent
  event 6 0x0000
    ssNpcSetTarget THIS 0x0067
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot THIS #1
    endif
    ssNpcSetFireMode THIS #2
    ssNpcSetTargetHitProbability THIS #3
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0001
    ssNpcSetTarget THIS 0x0067
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot THIS #1
    endif
    ssNpcSetFireMode THIS #2
    ssNpcSetTargetHitProbability THIS #3
    ssNpcRun THIS #1
    end
  endevent
  event 3 0x00B8
    ssNpcDisable #87
    ssGobjSetDisableNever 0x820B #0
    ssNpcDisable 0x820B
    end
  endevent
  event 3 0x00B9
    ssNpcDisable #87
    ssGobjSetDisableNever 0x820B #1
    ssNpcEnable 0x820B
    end
  endevent
  event 3 0x00BA
    ssNpcDisable #87
    ssGobjSetDisableNever 0x820B #1
    ssNpcEnable 0x820B
    end
  endevent
  event 3 0x00BB
    ssNpcDisable #87
    ssGobjSetDisableNever 0x820B #0
    ssNpcDisable 0x820B
    end
  endevent
  event 3 0x00B5
    ssBoxDisable 0x00B5
    ssBoxEnable 0x00B6
    ssNpcSetAwareness #122 0x0002
    ssNpcSetAwareness #123 0x0002
    ssXAPlayGobj 0x0125 0x0066
    ssGobjDamage 0x008A 0x03E8
    ssGobjDamage 0x008B 0x03E8
    ssNpcSetTargetHitProbability #122 0x0003
    ssNpcStop #122
    ssNpcCrouch #122 0x0001
    ssNpcChangeWeapon #122 0x0016
    ssNpcThrowGrenade #122 0x0001
    ssNpcSetTargetHitProbability #123 0x0003
    ssNpcStop #123
    ssNpcCrouch #123 0x0001
    ssNpcChangeWeapon #123 0x0016
    ssNpcThrowGrenade #123 0x0001
    end
  endevent
  event 3 0x00B6
    ssNpcSetTargetHitProbability #122 0x0003
    ssNpcStop #122
    ssNpcCrouch #122 0x0001
    ssNpcChangeWeapon #122 0x0016
    ssNpcThrowGrenade #122 0x0001
    ssNpcSetTargetHitProbability #123 0x0003
    ssNpcStop #123
    ssNpcCrouch #123 0x0001
    ssNpcChangeWeapon #123 0x0016
    ssNpcThrowGrenade #123 0x0001
    end
  endevent
  event 3 0x00B7
    ssNpcSetTargetHitProbability #122 0x0003
    ssNpcStop #122
    ssNpcCrouch #122 0x0001
    ssNpcChangeWeapon #122 0x0016
    ssNpcThrowGrenade #122 0x0001
    ssNpcSetTargetHitProbability #123 0x0003
    ssNpcStop #123
    ssNpcCrouch #123 0x0001
    ssNpcChangeWeapon #123 0x0016
    ssNpcThrowGrenade #123 0x0001
    end
  endevent
  event 24 0x007A
    ssTimerSet #0 0x0005
    end
  endevent
  event 24 0x007B
    ssTimerSet #1 0x000A
    end
  endevent
  event 8 0x0000
    ssNpcThrowGrenade #122 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcThrowGrenade #123 0x0001
    end
  endevent
  event 3 0x0011
    ssNpcDisable #14
    ssNpcDisable #15
    ssNpcDisable #16
    ssNpcDisable #17
    ssNpcDisable #18
    ssNpcDisable #19
    ssNpcDisable #20
    ssNpcDisable #21
    end
  endevent
  event 3 0x0012
    ssNpcEnable #14
    ssNpcEnable #15
    end
  endevent
  event 3 0x0013
    ssNpcDisable #16
    ssNpcDisable #18
    end
  endevent
  event 3 0x0014
    ssNpcDisable #15
    ssNpcEnable #16
    ssNpcEnable #17
    ssNpcEnable #18
    end
  endevent
  event 3 0x0015
    ssNpcDisable #19
    ssNpcDisable #20
    ssNpcDisable #21
    ssNpcEnable #14
    ssNpcEnable #16
    ssNpcEnable #17
    ssNpcEnable #18
    end
  endevent
  event 3 0x0016
    ssNpcDisable #14
    ssNpcDisable #16
    ssNpcDisable #17
    ssNpcDisable #18
    ssNpcEnable #19
    ssNpcEnable #20
    ssNpcEnable #21
    end
  endevent
  event 3 0x0017
    ssNpcEnable #19
    ssNpcEnable #20
    ssNpcEnable #21
    ssNpcEnable #21
    end
  endevent
  event 3 0x0018
    ssNpcDisable #19
    ssNpcDisable #20
    ssNpcDisable #21
    end
  endevent
  event 3 0x00A9
    ssNpcDisable #117
    ssNpcDisable #118
    ssNpcDisable #119
    end
  endevent
  event 3 0x00AA
    ssGobjDamage #19 0x029A
    ssGobjDamage #20 0x029A
    ssGobjDamage #21 0x029A
    ssNpcEnable #117
    ssNpcEnable #118
    ssNpcEnable #119
    end
  endevent
  event 3 0x00AB
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcSetTarget #117 0x0067
    ssNpcSetTarget #118 0x0067
    ssNpcSetTarget #119 0x0067
    ssNpcSetAwareness #117 0x0002
    ssNpcSetAwareness #118 0x0002
    ssNpcSetAwareness #119 0x0002
    ssNpcSetTargetHitProbability #118 0x0003
    ssNpcForcePath #117 0x0012
    ssNpcForcePath #118 0x000F
    ssNpcForcePath #119 0x0007
    ssBoxDisable 0x00AB
    ssXAPlayGobj #78 0x0077
    end
  endevent
  event 13 0x0077
    ssXAStop #0
    end
  endevent
  event 17 0x0077
    ssXAStop #0
    end
  endevent
  event 9 0x0075
    ssNpcMoveNormal #117
    end
  endevent
  event 9 0x0076
    ssNpcMoveNormal #118
    end
  endevent
  event 9 0x0077
    ssNpcMoveNormal #119
    end
  endevent
  tail 0x0001
  leftover 0x000042D7
endscript

script DUCTS
  flags 0x00FF0001
  start events +0
  event 3 0x0028
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0028
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0029
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0029
    ssGobjMessage #103 0x002D
    ssScriptDisable #12
    end
  endevent
  event 3 0x002A
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x002A
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x002B
    ssGobjMessage #103 0x002C
    end
  endevent
  event 4 0x002B
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x002C
    ssGobjMessage #103 0x002C
    end
  endevent
  event 4 0x002C
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x002D
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x002D
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x002E
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x002E
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x002F
    ssGobjMessage #103 0x002C
    end
  endevent
  event 4 0x002F
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0030
    ssGobjMessage #103 0x002C
    end
  endevent
  event 4 0x0030
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0031
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0031
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0032
    ssGobjMessage #103 0x002C
    end
  endevent
  event 4 0x0032
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0033
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0033
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0034
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0034
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0035
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0035
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x0036
    ssGobjMessage #103 0x002C
    ssDo #0
    end
  endevent
  event 4 0x0036
    ssGobjMessage #103 0x002D
    end
  endevent
  event 3 0x00BF
    ssDo #0
    end
  endevent
  event 3 0x00C0
    ssDo #0
    end
  endevent
  event 3 0x0000
    ssDo #1
    end
  endevent
  event 3 0x0001
    ssDo #1
    end
  endevent
  event 3 0x0002
    ssDo #1
    end
  endevent
  event 3 0x0003
    ssDo #1
    end
  endevent
  event 3 0x0004
    ssDo #1
    end
  endevent
  event 3 0x0005
    ssDo #1
    end
  endevent
  event 3 0x0006
    ssDo #1
    end
  endevent
  event 3 0x0007
    ssDo #1
    end
  endevent
  event 3 0x0008
    ssDo #1
    end
  endevent
  event 3 0x0009
    ssDo #1
    end
  endevent
  event 11 0x0000
    ssGobjMessage #0 0x0011
    ssGobjMessage 0x008E #16
    end
  endevent
  event 11 0x0001
    ssGobjMessage 0x008E #17
    ssGobjMessage #0 0x0010
    end
  endevent
  leftover 0x00000000
endscript

script NIGHT_VISION
  flags 0x00FF0001
  start events +0
  event 3 0x0082
    ssNightVision #1
    end
  endevent
  event 4 0x0082
    ssNightVision #0
    end
  endevent
  event 3 0x0083
    ssNightVision #1
    end
  endevent
  event 4 0x0083
    ssNightVision #0
    end
  endevent
  event 3 0x0084
    ssNightVision #1
    end
  endevent
  event 4 0x0084
    ssNightVision #0
    end
  endevent
  event 3 0x0080
    ssGobjMessage #58 0x0011
    end
  endevent
  event 3 0x0081
    ssGobjMessage #58 0x0011
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssGobjEnable #24
    ssTimerSet #0 0x00C8
    end
  endevent
  event 18 0x0018
    ssXAStop #0
    end
  endevent
  event 8 0x0000
    ssScriptDisable #17
    end
  endevent
  leftover 0x0000C106
endscript

script LEVEL
  flags 0x01000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4649
  start event 4 +1
  event 1 0x0000
    ssSndSetReverb 0x1194 #1
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #14
    ssScriptEnable #13
    ssScriptEnable #16
    ssScriptEnable #15
    ssScriptEnable #2
    ssScriptEnable #4
    ssNpcEnable #71
    ssNpcEnable #72
    ssBoxDisable 0x0089
    ssBoxDisable #32
    ssBoxDisable #101
    ssBoxDisable #94
    ssBoxDisable #92
    ssBoxDisable #126
    ssBoxDisable #127
    ssBoxDisable #112
    ssBoxDisable #113
    ssBoxDisable #70
    ssBoxDisable #74
    ssBoxDisable 0x0086
    ssBoxDisable 0x00B6
    ssBoxDisable #66
    ssGobjMessage #116 0x0004
    ssGobjMessage 0x008E #16
    end
  endevent
  event 16 0x0000
    ssSndSetReverb 0x1194 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssGobjMessage #115 0x0010
      ssVarSet #4 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssScriptEnable #17
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 3 0x008A
    ssScriptEnable #12
    ssBoxDisable 0x008A
    end
  endevent
  event 3 0x0063
    ssScriptEnable #11
    ssBoxDisable #99
    end
  endevent
  event 3 0x008B
    ssScriptEnable #9
    ssBoxDisable 0x008B
    end
  endevent
  event 3 0x0043
    ssScriptEnable #8
    ssBoxDisable #67
    end
  endevent
  event 3 0x00AD
    ssScriptEnable #7
    ssBoxDisable 0x00AD
    end
  endevent
  event 3 0x001B
    ssScriptEnable #6
    ssBoxDisable #27
    end
  endevent
  event 3 0x0066
    ssScriptEnable #5
    ssBoxDisable #102
    end
  endevent
  event 3 0x00B4
    ssScriptEnable #3
    ssBoxDisable 0x00B4
    end
  endevent
  event 3 0x004E
    ssGobjMessage #58 0x0010
    ssBoxDisable #78
    ssScriptEnable #1
    end
  endevent
  event 3 0x004D
    ssBoxDisable #77
    ssGobjMessage #58 0x0011
    end
  endevent
  event 3 0x001E
    ssCheckpoint #0
    ssBoxDisable #30
    end
  endevent
  event 3 0x001F
    ssTimerSet #0 0x000F
    ssBoxDisable #31
    end
  endevent
  event 8 0x0000
    ssCheckpoint #0
    end
  endevent
  event 3 0x0093
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssNpcIsDown 0x005A
        cond ssVarIsEqual 0x0002 0x0000 /and
      then
        ssBoxDisable 0x0093
        ssVarSet #2 0x0001
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 3 0x0051
    ssNpcSetVisibilityDistances 0x00A0 0x0C80
    end
  endevent
  event 3 0x004F
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 3 0x0050
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 10 0x0037
    ssCheatEnable #15
    ssXAPlay 0x01F7
    end
  endevent
  event 3 0x0039
    if
      cond ssNpcIsDead 0x0075
      cond ssNpcIsDead 0x0076 /and
      cond ssNpcIsDead 0x0077 /and
    then
      ssXAPlay 0x00BD
      ssBoxDisable #57
    endif
    end
  endevent
  event 3 0x0061
    ssGobjForceSorting #4 0x0004
    ssGobjForceSorting #5 0x0004
    ssGobjForceSorting #6 0x0004
    end
  endevent
  event 4 0x0061
    ssGobjForceSorting #4 0x0000
    ssGobjForceSorting #5 0x0000
    ssGobjForceSorting #6 0x0000
    end
  endevent
  event 3 0x000E
    ssGobjForceSorting #11 0x0005
    end
  endevent
  event 4 0x000E
    ssGobjForceSorting #11 0x0000
    end
  endevent
  leftover 0x00000000
endscript
