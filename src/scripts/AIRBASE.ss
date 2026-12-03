; SCRIPT/AIRBASE.SS: 9 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x0141
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x010F
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0159
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x0142
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0143
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script OPEN_SESAME
  flags 0x04FF0001
  timers 0 0 0 0
  start events +0
  event 16 0x0000
    end
  endevent
  event 1 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssGobjMessage #31 0x0012
      ssVarSet 0x8002 #1
    endif
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssGobjMessage #32 0x0012
      ssVarSet 0x8003 #1
    endif
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssTimerSet #0 0x003C
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      if
        cond ssHARD 0x0000
      then
        ssTimerSet #0 0x00FA
      else
        ssTimerSet #0 0x012C
      endif
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      if
        cond ssVarIsEqual 0x8002 0x0001
      then
        ssGobjMessage #31 0x0012
        ssVarSet 0x8002 #0
      endif
      if
        cond ssVarIsEqual 0x8003 0x0001
      then
        ssGobjMessage #32 0x0012
        ssVarSet 0x8003 #0
      endif
      ssTimerSet #3 0x000F
    else
      if
        cond ssVarIsEqual 0x8002 0x0001
      then
        ssGobjMessage #31 0x0012
        ssVarSet 0x8002 #0
        ssTimerSet #1 0x004B
      endif
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjMessage #32 0x0012
      ssVarSet 0x8003 #0
    endif
    ssTimerSet #3 0x000F
    end
  endevent
  event 8 0x0003
    ssVarSet 0x8001 #0
    ssScriptDisable #1
    end
  endevent
  leftover 0x012C0280
endscript

script FRONTGATE
  flags 0x02000101
  data 0x0000 0x0000
  timers 0 0
  start event 1 +4
  event 1 0x0000
    ssNpcDestinationPoint #17 0x0005
    ssBoxEnable #19
    ssNpcTeleportToPoint #15 0x0002
    ssNpcForcePath #15 0x0003
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcActivateImmediate #11
      ssGobjLookAt #11 0x0069
    endif
    end
  endevent
  event 9 0x0011
    if
      cond ssDATAIsEqual 0x0005
    then
      ssXAPlayGobj #23 0x0011
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssXAPlayGobj 0x0094 #17
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssTimerSet #1 0x0046
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcDisable #17
      ssBoxDisable #19
      ssScriptDisable #2
    endif
    end
  endevent
  event 5 0x0017
    ssBoxDisable #3
    ssNpcDestinationPoint #17 0x0006
    end
  endevent
  event 5 0x0094
    ssVarSet 0x8000 #0
    ssScriptEnable #1
    ssNpcDestinationPoint #17 0x000A
    ssGobjLookAt #11 0x0069
    ssVarSet #0 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcDestinationPoint #17 0x000E
    end
  endevent
  event 3 0x0003
    ssNpcStop #17
    ssGobjLookAt #17 0x0065
    end
  endevent
  event 3 0x0004
    ssGobjLookAt #11 0x0053
    end
  endevent
  event 3 0x0005
    ssGobjLookAt #11 0x0069
    end
  endevent
  event 3 0x0013
    ssXAStop #0
    end
  endevent
  leftover 0x0004FE12
endscript

script STRAGGLER
  flags 0x04FF0001
  timers 0 0 0 0
  start events +0
  event 1 0x0000
    ssNpcDisable #11
    ssNpcEnable #19
    ssNpcForcePath #19 0x0001
    end
  endevent
  event 9 0x0013
    if
      cond ssDATAIsEqual 0x0001
    then
      ssTimerSet #3 0x0032
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssXAPlayGobj #38 0x0013
    endif
    end
  endevent
  event 8 0x0003
    ssNpcDestinationPoint #19 0x0006
    end
  endevent
  event 5 0x0026
    if
      cond ssNpcIsDown 0x0013 /not
    then
      ssXAPlayGobj #76 0x0013
      ssParameterFailed #2
    endif
    end
  endevent
  event 17 0x0013
    ssScriptDisable #3
    end
  endevent
  leftover 0x00000047
endscript

script BOXTRAP
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4444
  start event 3 +1
  event 1 0x0000
    ssTimerSet #0 0x0078
    end
  endevent
  event 3 0x000F
    ssScriptDisable #4
    end
  endevent
  event 3 0x0006
    ssScriptDisable #4
    end
  endevent
  event 8 0x0000
    ssXAPlay 0x0143
    ssNpcEnable #19
    ssGobjSetDisableNever #19 0x0001
    ssNpcForcePath #19 0x0006
    end
  endevent
  event 9 0x0013
    if
      cond ssDATAIsEqual 0x0006
    then
      ssXAPlay #63
      ssParameterFailed #2
    endif
    end
  endevent
  leftover 0x00780280
endscript

script COME_WITH_ME_DOCTOR
  flags 0x04000201
  data 0x0000 0x0000
  timers 0 0 0 0
  start event 2 +1
  event 1 0x0000
    ssNpcEnable #84
    ssNpcEnable #85
    ssNpcForcePath #84 0x0003
    end
  endevent
  event 9 0x0054
    if
      cond ssDATAIsEqual 0x0003
    then
      ssXAPlayGobj 0x0110 0x0054
      ssNpcForcePath #85 0x0002
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssGobjMessage #30 0x0012
      ssTimerSet #1 0x000F
      ssVarSet #0 0x0002
    endif
    end
  endevent
  event 9 0x0055
    if
      cond ssDATAIsEqual 0x0002
    then
      ssXAPlayGobj #21 0x0054
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 5 0x0015
    ssNpcForcePath #84 0x0006
    ssTimerSet #3 0x000F
    end
  endevent
  event 8 0x0003
    ssNpcForcePath #85 0x0005
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #84 0x0007
    ssNpcForcePath #85 0x0006
    ssTimerSet #2 0x000F
    end
  endevent
  event 8 0x0002
    ssGobjMessage #30 0x0012
    ssNpcDisable #84
    ssNpcDisable #85
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x001B1C01
  data 0x0054 0x0055 0x0056 0x000B 0x000C 0x000D 0x000E 0x000F 0x0010 0x0011 0x0012 0x0013 0x0014 0x0015 0x000D 0x000E 0x0010 0x000C 0x000D 0x000E 0x000F 0x0010 0x0014 0x0011 0x000B 0x0054 0x0055 0x0000
  start 0x3E8
  event 1 0x0000
    ssNpcDisable 0x8E00
    if
      cond ssHARD 0x0000
    then
      ssGobjDamage #12 0x03E8
      ssNpcDisable #12
    else
      ssGobjDamage #20 0x03E8
      ssNpcDisable #20
    endif
    ssNpcEnable 0x830E
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x001B 0x0001
    then
      ssGobjSetDisableNever #31 0x0001
      ssGobjSetDisableNever #32 0x0001
    endif
    end
  endevent
  event 3 0x000A
    ssNpcDisable 0x8219
    ssNpcEnable #12
    ssNpcEnable #20
    ssNpcEnable #15
    end
  endevent
  event 3 0x0008
    ssNpcDisable 0x8611
    ssNpcEnable 0x8217
    ssGobjSetDisableNever #31 0x0001
    ssGobjSetDisableNever #32 0x0001
    ssVarSet #27 0x0001
    ssGobjDamage #14 0x03E8
    ssGobjDamage #16 0x03E8
    ssGobjSetDisableNever #17 0x0001
    ssGobjSetDisableNever #11 0x0001
    end
  endevent
  event 3 0x0009
    ssNpcEnable 0x8611
    ssGobjSetDisableNever #31 0x0000
    ssGobjSetDisableNever #32 0x0000
    ssVarSet #27 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script LOOKING_FOR_TROUBLE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    end
  endevent
  event 25 0x3FFF
    ssXAStop #0
    ssNpcSetFireMode NPCS #0
    if
      cond ssTHISIsEqual 0x0055
      cond ssTHISIsEqual 0x0054 /or
    then
      ssXAPlay #121
    else
      ssXAPlay #91
    endif
    ssParameterFailed #2
    ssGobjMessage #103 0x0012
    ssNpcStop NPCS
    ssNpcSetTarget NPCS 0x0065
    ssNpcSetTargetHitProbability NPCS #3
    ssNpcStop #85
    ssNpcCrouch #85 0x0000
    ssScriptDisable #7
    end
  endevent
  event 5 0x0079
    ssScriptEnable #0
    end
  endevent
  event 5 0x005B
    ssScriptEnable #0
    end
  endevent
  tail 0x6874
  leftover 0x6C612065
endscript

script LEVEL
  flags 0x01000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x5F4F
  start event 14 +1
  event 1 0x0000
    ssScriptEnable #6
    ssScriptEnable #7
    ssVarSet #5 0x0001
    ssNpcDisable #42
    ssNpcCASAction #85 0x005A
    ssVarSet #1 0x0001
    ssTimerSet #0 0x1068
    ssBoxDisable #19
    end
  endevent
  event 16 0x0000
    ssNpcCASAction #85 0x005A
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssModelOp #6 0x002A
    endif
    if
      cond ssObjectiveIsCompleted 0x0000
    then
      ssGobjHide #33
    endif
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssMoviePlay #3
    end
  endevent
  event 30 0x0003
    ssNpcDeath #13 0x0010
    ssNpcDisable #13
    ssGobjMessage #30 0x0012
    ssGabeTeleport #87 0x0011
    ssNpcEnable #86
    ssNpcSetAwareness #86 0x0000
    ssNpcForcePath #86 0x0001
    if
      cond ssObjectiveIsCompleted 0x0000
    then
      ssCheckpoint #0
    endif
    end
  endevent
  event 10 0x0068
    ssNpcDisable #86
    end
  endevent
  event 9 0x0056
    ssNpcDisable #86
    end
  endevent
  event 3 0x000C
    ssScriptEnable #2
    ssBoxDisable #12
    end
  endevent
  event 3 0x0010
    ssScriptEnable #3
    ssBoxDisable #16
    end
  endevent
  event 3 0x000D
    ssBoxDisable #13
    ssScriptEnable #5
    end
  endevent
  event 0 0x0000
    if
      cond ssParameterIsFailed 0x0002
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet #4 0x0001
      ssScriptDisable #6
      ssScriptDisable #2
      ssScriptDisable #3
      ssBoxDisable #12
      ssBoxDisable #6
    endif
    end
  endevent
  event 10 0x0069
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #0 0x0001
      ssScriptEnable #1
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 10 0x0000
    ssGobjEnable #24
    end
  endevent
  event 33 0x0018
    ssGabeTeleport #106 0x000F
    ssXAStop #0
    ssXAPlay #64
    end
  endevent
  event 18 0x0018
    ssXAStop #0
    end
  endevent
  event 5 0x0040
    ssGobjDisable #24
    ssNpcDisable #84
    ssNpcDisable #85
    ssGobjHide #33
    ssObjectiveCompleted #0
    end
  endevent
  event 3 0x000E
    ssScriptEnable #4
    end
  endevent
  event 10 0x0052
    ssMoviePlay #4
    end
  endevent
  event 30 0x0004
    ssModelOp #6 0x002A
    ssVarSet #6 0x0001
    ssGabeTeleport #88 0x0017
    ssGobjLookAt #11 0x0069
    ssObjectiveCompleted #1
    end
  endevent
  event 5 0x0079
    ssNpcSetFireMode NPCS #0
    end
  endevent
  event 5 0x005B
    ssNpcSetFireMode NPCS #0
    end
  endevent
  event 8 0x0000
    ssVarSet #7 0x0001
    end
  endevent
  event 3 0x0002
    if
      cond ssObjectiveIsCompleted 0x0001
      cond ssObjectiveIsCompleted 0x0000 /and
      cond ssParameterIsFailed 0x0001 /not,and
      cond ssParameterIsFailed 0x0002 /not,and
    then
      if
        cond ssVarIsEqual 0x0007 0x0000
      then
        ssCheatEnable #7
        ssXAPlay 0x012B
      else
        ssGobjEnable #34
      endif
    endif
    end
  endevent
  event 3 0x0012
    if
      cond ssHARD 0x0000 /not
    then
      ssNpcActivateImmediate #18
      ssNpcMoveNormal #18
    endif
    if
      cond ssHARD 0x0000
    then
      ssNpcActivateImmediate #21
      ssNpcMoveNormal #21
    endif
    ssBoxDisable #18
    end
  endevent
  event 3 0x0011
    ssXAStop #0
    end
  endevent
  event 5 0x012B
    ssGobjEnable #34
    end
  endevent
  leftover 0x00000000
endscript
