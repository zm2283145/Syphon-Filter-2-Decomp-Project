; SCRIPT/GULAG.SS: 7 level scripts (format: docs/LEVEL_SCRIPTS.md)

script DAMNIT
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssGobjMessage #6 0x0010
    ssVarSet 0x8005 #1
    ssVarSetRandom #0 0x0005
    ssVarInc #0
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlay 0x01E9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01B6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0200
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01EA
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01EB
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script EGUARDS
  flags 0x0B0B1C01
  data 0x0022 0x0023 0x0022 0x0023 0x0029 0x0023 0x002B 0x0023 0x003D 0x003E 0x0055 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0
  start event 15 +8
  event 1 0x0000
    ssNpcDisable #28
    ssNpcEnable 0x8200
    ssNpcStop #34
    ssVarSet #11 0x0000
    ssVarSet #15 0x0001
    ssGobjSetDisableNever #35 0x0001
    ssGobjDisable #58
    ssGobjHide #58
    ssTimerSet #7 0x00DC
    end
  endevent
  event 8 0x0007
    ssNpcActivateImmediate #35
    ssNpcForcePath #35 0x000B
    ssTimerSet #4 0x0014
    ssNpcReport #35 0x0001
    end
  endevent
  event 3 0x0013
    ssNpcEnable #53
    end
  endevent
  event 31 0x0025
    ssTimerSet #5 0x0046
    end
  endevent
  event 8 0x0005
    if
      cond ssVarIsNonZero 0x0011 /not
    then
      ssGobjMessage #54 0x0012
      ssGobjMessage #56 0x0012
      ssVarSet #17 0x0001
      ssNpcForcePath #34 0x0006
      ssNpcReport #34 0x0001
    endif
    end
  endevent
  event 31 0x0023
    ssGobjSetDisableNever #35 0x0000
    ssVarSet #19 0x0000
    ssNpcDisable #31
    ssNpcEnable #37
    ssGobjSetDisableNever #37 0x0001
    ssNpcActivateImmediate #37
    ssNpcForcePath #37 0x000B
    end
  endevent
  event 8 0x0004
    ssTimerSet #4 0x012C
    if
      cond ssVarIsZero 0x000E
    then
      ssVarSet #14 0x0001
      ssGobjEnable #58
      ssGobjShow #58
    else
      ssVarSet #14 0x0000
      ssGobjHide #58
      ssGobjDisable #58
    endif
    end
  endevent
  event 3 0x0010
    ssNpcBlind #41 0x0001
    if
      cond ssVarIsZero 0x000E
    then
      ssNpcTeleportToPoint #41 0x0000
    endif
    end
  endevent
  event 4 0x0010
    ssNpcBlind #41 0x0000
    end
  endevent
  event 3 0x0016
    end
  endevent
  event 4 0x0015
    end
  endevent
  event 3 0x0017
    if
      cond ssNpcIsActive 0x002B /not
    then
      ssNpcEnable #43
      ssNpcTeleportToPoint #43 0x0002
    endif
    ssNpcMoveNormal #43
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0022
    then
      if
        cond ssVarIsZero 0x0017
      then
        ssVarSet #23 0x0001
        if
          cond ssBoxIsInUse 0x0035
        then
          ssTimerSet #7 0x0000
          ssMonitorOn 0x0095 #0
          ssMonitorLink 0x0095 #21
          ssMonitorOn 0x0095 #1
          ssNpcDisable 0x8204
          ssNpcDisable 0x8206
          ssNpcDisable #35
          ssNpcDisable #37
          ssNpcDisable #41
          ssNpcDisable #1
          ssGobjSetDisableNever 0x8206 #0
          ssGobjSetDisableNever 0x8204 #0
          ssGobjEnable 0x008C
        endif
        if
          cond ssBoxIsInUse 0x0035 /not
        then
          ssNpcEnable #42
          ssNpcRun #42 0x0001
          ssNpcForcePath #42 0x0001
          ssNpcChangeWeapon #42 0x0003
          ssNpcSetAwareness #42 0x0003
          ssVarSet #12 0x0001
        endif
      endif
    endif
    if
      cond ssVarIsZero 0x8002 /not
    then
      ssTimerSet #7 0x0000
      ssTimerSet #9 0x0000
      ssTimerSet #6 0x0000
      ssTimerSet #5 0x0000
    endif
    if
      cond ssVarIsZero 0x0014 /not
    then
      if
        cond ssBoxIsInUse 0x0012
      then
        if
          cond ssVarIsZero 0x0016
        then
          ssVarSet #22 0x0001
          ssVarSet 0x8001 #43
        endif
      endif
      ssVarInc #21
      if
        cond ssVarIsEqual 0x0015 0x0014
      then
        ssNpcSetHeadAimingTarget #43 0x0047
      endif
      if
        cond ssVarIsEqual 0x0015 0x0028
      then
        ssNpcSetHeadAimingTarget #43 0x0015
        ssVarSet #21 0x0000
      endif
    endif
    if
      cond ssNpcIsDown 0x0023
      cond ssVarIsEqual 0x8001 0x029A /and
    then
      ssGobjDistanceFcn #37 0x0023
      ssVarSetPoint@97 #27
      if
        cond ssNpcIsActive 0x0025
        cond ssVarIsLessThan 0x001B 0x0010 /and
      then
        ssVarSet 0x8001 #37
      endif
    endif
    if
      cond ssBoxIsInUse 0x0009
      cond ssVarIsNonZero 0x0013 /and
    then
      ssVarSet #19 0x0000
      ssNpcMoveNormal #35
      ssNpcTeleportToPoint #35 0x0000
      ssNpcForcePath #35 0x000B
    endif
    if
      cond ssVarIsZero 0x000E /not
      cond ssBoxIsInUse 0x000A /and
      cond ssVarIsNonZero 0x000F /and
    then
      if
        cond ssVarIsEqual 0x8001 0x029A
      then
        ssVarSet 0x8001 #34
      endif
      if
        cond ssVarIsZero 0x0011
        cond ssBoxIsInUse 0x0010 /not,and
      then
        ssGobjMessage #54 0x0012
        ssGobjMessage #56 0x0012
        ssVarSet #17 0x0001
      endif
    endif
    end
  endevent
  event 9 0x0023
    if
      cond ssDATAIsEqual 0x0002
      cond ssNpcIsAlive 0x0022 /and
      cond ssVarIsZero 0x0011 /and
    then
      ssGobjMessage #54 0x0012
      ssGobjMessage #56 0x0012
      ssHumanSetDirection #34 0x0089
      ssVarSet #17 0x0001
      ssNpcForcePath #35 0x000A
      ssTimerSet #2 0x00DC
    endif
    if
      cond ssDATAIsEqual 0x000B
      cond ssNpcIsAlive 0x0022 /and
      cond ssVarIsZero 0x0010 /and
    then
      ssGobjMessage #55 0x0012
      ssGobjMessage #57 0x0012
      ssHumanSetDirection #34 0x0016
      ssVarSet #16 0x0001
      ssNpcForcePath #35 0x0002
      ssTimerSet #1 0x00DC
      ssTimerSet #6 0x0032
    endif
    if
      cond ssDATAIsEqual 0x0008
      cond ssBoxIsInUse 0x0010 /and
    then
      ssVarSet #19 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssVarSet #19 0x0001
    endif
    end
  endevent
  event 8 0x0006
    if
      cond ssVarIsZero 0x0019
      cond ssNpcIsAlive 0x0022 /and
    then
      ssVarSet #25 0x0001
      ssXAPlayGobj #43 0x0022
      subtitle_wait "Good to see you again, Gregori./65/You haven't lost your sense of humor, Katya./40/Get me some smokes, would you?/40/Then you'll owe me for six packs? I'll see you tomorrow." 88
      end
    endif
    end
  endevent
  event 9 0x0025
    if
      cond ssDATAIsEqual 0x0002
      cond ssNpcIsAlive 0x0022 /and
      cond ssVarIsZero 0x0011 /and
    then
      ssGobjMessage #54 0x0012
      ssGobjMessage #56 0x0012
      ssHumanSetDirection #34 0x0089
      ssVarSet #17 0x0001
      ssNpcForcePath #37 0x000A
      ssTimerSet #2 0x00DC
    endif
    if
      cond ssDATAIsEqual 0x000B
      cond ssNpcIsAlive 0x0022 /and
      cond ssVarIsZero 0x0010 /and
    then
      ssGobjMessage #55 0x0012
      ssGobjMessage #57 0x0012
      ssHumanSetDirection #34 0x0016
      ssVarSet #16 0x0001
      ssNpcForcePath #37 0x0002
      ssTimerSet #1 0x00DC
      ssXAPlayGobj #28 0x0022
      subtitle_wait .words 0x6857 0x7461 0x6420 0x206F 0x6F79 0x2075 0x6568 0x7261 0x202C 0x7950 0x746F 0x3F72 0x342F 0x2F30 0x6241 0x756F 0x2074 0x6874 0x2065 0x7865 0x6365 0x7475 0x6F69 0x3F6E 0x5320 0x6F6F 0x2E6E 0x352F 0x2F30 0x6857 0x206F 0x7369 0x6820 0x3F65 0x362F 0x2F30 0x7247 0x6765 0x726F 0x766F 0x202E 0x6F46 0x6D72 0x7265 0x4B20 0x4247 0x202C 0x2049 0x6874 0x6E69 0x2E6B 0x352F 0x2F30 0x7241 0x6E65 0x7427 0x7420 0x6568 0x2079 0x6C61 0x3F6C 0x332F 0x2F30 0x7942 0x2E65 0x4100
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
    endif
    end
  endevent
  event 2 0x0000
    ssMonitorOn 0x0095 #0
    end
  endevent
  event 10 0x0056
    ssGobjMessage #86 0x002F
    ssNpcDisable #41
    ssNpcDisable #85
    ssNpcEnable #42
    ssNpcRun #42 0x0001
    ssNpcForcePath #42 0x0001
    ssNpcChangeWeapon #42 0x0003
    ssNpcSetAwareness #42 0x0003
    end
  endevent
  event 9 0x002A
    if
      cond ssDATAIsEqual 0x0001
    then
      ssXAPlayGobj #123 0x002A
      subtitle_wait "Katya?  Katya?  Where have you gone?"
      ssNpcCrouch #42 0x0000
      ssNpcRun #42 0x0001
      if
        cond ssVarIsEqual 0x000C 0x0000
      then
        ssNpcForcePath #42 0x0003
      endif
      if
        cond ssVarIsEqual 0x000C 0x0001
      then
        ssNpcDestinationPoint #42 0x0005
      endif
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      if
        cond ssHARD 0x0000
      then
        ssTimerSet #10 0x0032
      endif
      if
        cond ssHARD 0x0000 /not
      then
        ssTimerSet #10 0x0064
      endif
    endif
    end
  endevent
  event 5 0x007B
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssObjectiveFailed #1
    endif
    end
  endevent
  event 8 0x000A
    if
      cond ssNpcIsDown 0x002A /not
    then
      ssGobjLookAt #42 0x0081
      ssObjectiveFailed #1
    endif
    end
  endevent
  event 40 0x002A
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssObjectiveFailed #1
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsZero 0x8002
      cond ssBoxIsInUse 0x001B /not,and
    then
      ssGobjMessage #54 0x0012
      ssGobjMessage #56 0x0012
      ssVarSet #17 0x0000
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsZero 0x8002
      cond ssBoxIsInUse 0x001C /not,and
    then
      ssGobjMessage #55 0x0012
      ssGobjMessage #57 0x0012
      ssVarSet #16 0x0000
    endif
    end
  endevent
  event 3 0x000F
    if
      cond ssVarIsZero 0x000D
    then
      ssGobjMessage 0x0097 #18
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 3 0x0035
    ssMonitorOn 0x0095 #1
    end
  endevent
  event 33 0x008C
    ssNpcEnable 0x8308
    ssNpcWalk 0x8308 #1
    ssNpcDisable #34
    ssNpcDisable #41
    ssGabeTeleport #91 0x001C
    ssXAPlay #41
    end
  endevent
  event 34 0x008C
    if
      cond ssHARD 0x0000
    then
      ssOnScreenTimerStart #60
    else
      ssOnScreenTimerStart #90
    endif
    ssVarSet #24 0x0001
    ssNpcDisable 0x8308
    ssCheckpoint #0
    if
      cond ssNpcIsAlive 0x0029
    then
      ssNpcEnable #41
      ssNpcTeleportToPoint #41 0x0000
      ssNpcWalk #41 0x0001
    endif
    end
  endevent
  event 4 0x0035
    ssMonitorOn 0x0095 #0
    end
  endevent
  event 10 0x005D
    ssVarInc #11
    ssMonitorOn 0x0095 #0
    if
      cond ssVarIsGreaterThan 0x000B 0x0002
    then
      ssVarSet #11 0x0000
    endif
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssGobjSetDisableNever 0x8206 #0
      ssNpcDisable 0x8308
      ssNpcDisable 0x8206
      ssNpcEnable 0x8204
      ssMonitorLink 0x0095 0x0089
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssNpcDisable 0x8308
      ssNpcDisable 0x8204
      ssGobjSetDisableNever 0x8206 #1
      ssNpcEnable 0x8206
      ssNpcActivateImmediate 0x8206
      ssMonitorLink 0x0095 #21
    endif
    if
      cond ssVarIsEqual 0x000B 0x0002
    then
      ssNpcDisable 0x8308
      ssNpcDisable 0x8206
      ssGobjSetDisableNever 0x8206 #0
      ssNpcEnable 0x8204
      ssMonitorLink 0x0095 #22
    endif
    ssMonitorOn 0x0095 #1
    end
  endevent
  event 13 0x0096
    if
      cond ssNpcIsAlive 0x0095
    then
      ssGobjDamage 0x0095 0x0BB8
    endif
    end
  endevent
  event 13 0x0095
    if
      cond ssNpcIsAlive 0x0096
    then
      ssGobjDamage 0x0096 0x0BB8
    endif
    end
  endevent
  tail 0x0015
  leftover 0x00000195
endscript

script CGUARDS
  flags 0x0C0B1D01
  data 0x001B 0x001C 0x001D 0x000E 0x001E 0x0082 0x001F 0x0020 0x0021 0x0020 0x0021 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0
  start events +464
  event 1 0x0000
    if
      cond ssVarIsZero 0x000D
    then
      ssNpcDisable #88
      ssNpcDisable #89
      ssGobjSetDisableNever #27 0x0001
      ssGobjSetDisableNever #28 0x0001
      ssVarSet #13 0x0001
      ssNpcEnable 0x8400
      ssNpcStop 0x8400
      ssXAPlayGobj #72 0x001B
      subtitle_wait "Get some mechanics to block 5.  Now!"
      ssNpcRadio #27 0x0001
    endif
    ssVarSet #12 0x0000
    ssNpcSetVisibilityDistances 0x07D0 0x1194
    end
  endevent
  event 2 0x0000
    ssNpcDisable 0x8400
    ssNpcSetVisibilityDistances 0x0C80 0x1194
    end
  endevent
  event 21 0x0097
    if
      cond ssBoxIsInUse 0x0019
    then
      ssVarSet #21 0x0001
    else
      ssNpcStop 0x8209
      ssNpcForcePath #32 0x0003
      ssNpcForcePath #33 0x0003
    endif
    end
  endevent
  event 3 0x0014
    if
      cond ssVarIsZero 0x0016
    then
      ssGobjMessage 0x0097 #33
      ssGobjSetDisableNever 0x8209 #0
      ssNpcDisable 0x8209
      ssNpcDisable #32
      ssNpcEnable #36
      ssXAPlayGobj #73 0x0024
      ssNpcReport #36 0x0001
      ssNpcEnable #38
      ssVarSet #22 0x0001
    endif
    end
  endevent
  event 9 0x0024
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcRadio #36 0x0001
      ssXAPlayGobj 0x00DD #36
      subtitle_wait "It's Valery. Everything's quiet.\x09" 18
    endif
    end
  endevent
  event 5 0x00DD
    ssNpcRadio #36 0x0000
    ssNpcForcePath #36 0x000A
    end
  endevent
  event 9 0x0020
    if
      cond ssDATAIsEqual 0x0002
    then
      ssVarSet #15 0x0001
      ssNpcStop #32
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssVarSet #15 0x0000
      ssNpcMoveNormal #32
    endif
    end
  endevent
  event 31 0x8400
    ssVarSet #19 0x0001
    end
  endevent
  event 8 0x000A
    if
      cond ssNpcIsDown 0x8209 /any
      cond ssVarIsZero 0x8000 /not,or
    then
      end
    endif
    ssGobjDisable 0x008B
    end
  endevent
  event 9 0x0021
    if
      cond ssDATAIsEqual 0x0003
    then
      ssTimerSet #10 0x003C
      ssVarSet #16 0x0000
      ssNpcMoveNormal #33
    endif
    if
      cond ssDATAIsEqual 0x0002
    then
      ssVarSet #16 0x0001
      ssNpcStop #33
      ssTimerSet #11 0x0014
    endif
    end
  endevent
  event 8 0x000B
    ssGobjLookAt #32 0x000A
    ssGobjLookAt #33 0x000A
    end
  endevent
  event 3 0x001F
    ssNpcBlind 0x8400 #1
    end
  endevent
  event 4 0x001F
    if
      cond ssBoxIsInUse 0x0021 /not
    then
      ssNpcBlind 0x8400 #0
    endif
    end
  endevent
  event 3 0x0021
    ssNpcBlind 0x8400 #1
    if
      cond ssVarIsZero 0x001B
    then
      ssVarSet #27 0x0001
      ssXAPlayGobj #58 0x0034
    endif
    end
  endevent
  event 4 0x0021
    if
      cond ssBoxIsInUse 0x001F /not
    then
      ssNpcBlind 0x8400 #0
    endif
    end
  endevent
  event 8 0x0006
    if
      cond ssNpcIsAlive 0x0020
      cond ssNpcIsAlive 0x0021 /and
      cond ssParameterIsFailed 0x0000 /not,and
    then
      ssVarSet #26 0x0001
      ssXAPlayGobj #55 0x0020
      subtitle_wait "I've been transferred, you know./30/Great! I'll probably stay until I retire./50/Or go crazy." 48
    endif
    end
  endevent
  event 33 0x008B
    ssGabeTeleport #92 0x0015
    end
  endevent
  event 5 0x0037
    ssVarSet #26 0x0000
    end
  endevent
  event 40 0x8209
    if
      cond ssVarIsZero 0x0010 /not
      cond ssVarIsZero 0x000F /not,or
    then
      ssVarSet 0x8001 #33
      ssGobjMessage 0x0097 #47
    endif
    ssGobjDistanceFcn #32 0x0021
    ssVarSetPoint@97 #23
    if
      cond ssVarIsLessThan 0x0017 0x0014
    then
      ssVarSet 0x8001 #32
    endif
    ssNpcStop 0x8209
    if
      cond ssVarIsZero 0x001A /not
    then
      ssXAStop #0
    endif
    end
  endevent
  event 3 0x000F
    if
      cond ssObjectiveIsCompleted 0x0003 /not
    then
      ssGobjDamage 0x0082 0x03E8
      ssXAStop #0
      ssObjectiveFailed #3
    endif
    if
      cond ssObjectiveIsCompleted 0x0003
    then
      ssGobjSetDisableNever 0x8204 #0
      ssNpcDisable 0x8204
      ssNpcEnable 0x8306
      if
        cond ssVarIsZero 0x0014
      then
        ssGobjShow #40
        ssGobjSetDisableNever 0x8209 #1
        ssNpcActivateImmediate 0x8209
        ssNpcTeleportToPoint #32 0x0001
        ssNpcTeleportToPoint #33 0x0001
        ssNpcForcePath #32 0x0002
        ssNpcForcePath #33 0x0002
        ssGobjMessage 0x0097 #33
        ssVarSet #20 0x0001
        ssTimerSet #6 0x0050
        ssGobjEnable 0x008B
      endif
    endif
    end
  endevent
  event 3 0x0011
    ssGobjSetDisableNever 0x8204 #1
    ssNpcDisable #31
    ssNpcEnable 0x8204
    end
  endevent
  event 9 0x001E
    ssNpcSurrender 0x0082 #1
    ssNpcCASAction #30 0x0001
    ssNpcStop 0x8204
    ssTimerSet #9 0x001B
    end
  endevent
  event 29 0x001E
    if
      cond ssDATAIsEqual@32 0x0001
    then
      ssTimerSet #5 0x003C
    endif
    end
  endevent
  event 8 0x0009
    if
      cond ssNpcIsIncapacitated 0x001E /not
    then
      ssVarSetRandom #24 0x0005
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobj 0x0204 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobj 0x0205 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobj 0x0206 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0003
      then
        ssXAPlayGobj 0x0207 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0004
      then
        ssXAPlayGobj 0x01ED 0x0082
      endif
    endif
    end
  endevent
  event 8 0x0005
    ssNpcCASAction #30 0x0001
    ssTimerSet #9 0x001B
    end
  endevent
  event 3 0x000B
    if
      cond ssVarIsZero 0x0019
    then
      ssVarSet #25 0x0001
      ssNpcDisable #29
      ssNpcDisable #14
      ssGobjSetDisableNever 0x8204 #1
      ssNpcEnable 0x8204
      ssNpcRun 0x8204 #1
      ssNpcForcePath 0x0082 #8
      ssNpcForcePath #30 0x0008
      ssTimerSet #3 0x0960
      ssXAPlayGobj 0x0120 #30
      subtitle_wait "Come back here, you devil!"
      ssGobjShow #40
    endif
    end
  endevent
  event 5 0x0120
    ssXAPlayGobj 0x0132 #30
    subtitle_wait "I'm going to kill you!"
    ssObjectiveAdd #3 0x0001
    end
  endevent
  event 5 0x0132
    if
      cond ssNpcIsActive 0x001B
      cond ssNpcIsDown 0x001B /not,and
    then
      ssXAPlayGobj 0x00A7 #27
      subtitle_wait "At last, some entertainment."
      ssNpcForcePath #27 0x0005
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x001F 0x0019
      cond ssVarIsZero 0x001C /and
    then
      ssVarSet #28 0x0001
      ssXAPlayGobj #73 0x001F
    endif
    if
      cond ssNpcIsDown 0x0024 /not
      cond ssNpcIsDown 0x0026 /and
    then
      ssGobjDistanceFcn #36 0x0026
      ssVarSetPoint@97 #23
      if
        cond ssVarIsLessThan 0x0017 0x0010
      then
        ssVarSet 0x8001 #36
      endif
    endif
    if
      cond ssNpcIsDown 0x0026 /not
      cond ssNpcIsDown 0x0024 /and
    then
      ssGobjDistanceFcn #36 0x0026
      ssVarSetPoint@97 #23
      if
        cond ssVarIsLessThan 0x0017 0x0010
      then
        ssVarSet 0x8001 #38
      endif
    endif
    if
      cond ssVarIsZero 0x8002 /not
    then
      ssTimerSet #7 0x0000
      ssTimerSet #8 0x0000
      ssTimerSet #6 0x0000
      ssTimerSet #1 0x0000
    endif
    if
      cond ssVarIsZero 0x000F /not
      cond ssNpcIsActive 0x0020 /and
    then
      ssNpcTrackElevator #32 0x0097
    endif
    if
      cond ssVarIsZero 0x0010 /not
      cond ssNpcIsActive 0x0021 /and
    then
      ssNpcTrackElevator #33 0x0097
    endif
    if
      cond ssNpcIsDown 0x001E
      cond ssVarIsEqual 0x8001 0x029A /and
      cond ssVarIsZero 0x8000 /and
      cond ssVarIsZero 0x8002 /and
      cond ssVarIsZero 0x8004 /and
    then
      ssVarSet #14 0x0001
      ssVarSet 0x8004 #1
      ssObjectiveCompleted #3
      ssTimerSet #4 0x0000
      ssGobjSetDisableNever 0x8400 #0
    endif
    end
  endevent
  event 8 0x0004
    ssObjectiveFailed #3
    end
  endevent
  event 5 0x0048
    ssNpcRadio #27 0x0000
    ssXAPlayGobj 0x008F #27
    subtitle_wait .words 0x654B 0x7065 0x7320 0x6D6F 0x6F65 0x656E 0x7020 0x736F 0x6574 0x2064 0x6568 0x6572 0x2F21 0x3033 0x412F 0x646E 0x7420 0x7972 0x6E20 0x746F 0x7420 0x206F 0x6F66 0x6C6C 0x776F 0x7920 0x756F 0x2072 0x7266 0x6569 0x646E 0x4420 0x696D 0x7274 0x2E69 0x6200
    end
  endevent
  event 5 0x008F
    ssNpcForcePath #27 0x0002
    ssNpcForcePath #28 0x0015
    ssNpcWalk #27 0x0001
    ssNpcWalk #28 0x0001
    ssTimerSet #7 0x0078
    end
  endevent
  event 8 0x0007
    ssXAPlayGobj 0x00A0 #29
    subtitle_wait "It's here, you know, that Dmitri fell./40/It's a disgrace."
    end
  endevent
  event 5 0x00A0
    ssNpcMoveNormal #14
    ssTimerSet #8 0x0032
    end
  endevent
  event 8 0x0008
    ssNpcForcePath #29 0x0005
    end
  endevent
  event 9 0x001D
    ssXAPlayGobj 0x00B2 #29
    subtitle_wait .words 0x6857 0x2079 0x6F64 0x4920 0x6120 0x776C 0x7961 0x2073 0x6567 0x2074 0x6874 0x2065 0x6F77 0x7372 0x2074 0x6F6A 0x7362 0x003F 0x00DD
    end
  endevent
  event 9 0x001C
    ssGobjDamage #28 0x03E8
    ssNpcDisable #28
    end
  endevent
  event 16 0x0000
    ssVarSet #12 0x0000
    end
  endevent
  tail 0x21A0
  leftover 0x0004FE07
endscript

script BGUARDS
  flags 0x00050D01
  data 0x000B 0x000C 0x000D 0x0058 0x0059 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x1E8
  event 1 0x0000
    ssGobjSetDisableNever #0 0x0000
    ssNpcDisable #0
    ssNpcEnable 0x8500
    ssVarSet #6 0x0000
    if
      cond ssVarIsZero 0x8003
    then
      ssObjectiveFailed #2
    endif
    end
  endevent
  event 2 0x0000
    ssNpcDisable #12
    ssNpcDisable #13
    ssNpcDisable #88
    ssNpcDisable #89
    end
  endevent
  event 16 0x0000
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x0029
    if
      cond ssVarIsZero 0x000C
    then
      ssGobjShow #39
      ssVarSet #12 0x0001
    endif
    end
  endevent
  event 9 0x000C
    ssVarSet 0x8001 #12
    ssNpcSetAwareness #12 0x0002
    ssNpcStop #12
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x000B 0x001E
      cond ssVarIsZero 0x000B /and
    then
      ssVarSet #11 0x0001
      ssXAPlayGobj #67 0x000B
    endif
    if
      cond ssGabeIsNear 0x0032 0x001E
      cond ssVarIsZero 0x0009 /and
    then
      ssVarSet #9 0x0001
      ssXAPlayGobj #90 0x0032
      subtitle_wait "Guard! Some water, I beg you!" 16
    endif
    if
      cond ssGabeIsNear 0x0033 0x001E
      cond ssVarIsZero 0x000A /and
    then
      ssVarSet #10 0x0001
    endif
    if
      cond ssNpcIsAlive 0x000C
      cond ssNpcIsDown 0x000D /and
    then
      ssGobjDistanceFcn #13 0x000C
      ssVarSetPoint@97 #5
      if
        cond ssVarIsZero 0x0006 /not
        cond ssVarIsLessThan 0x0005 0x2006 /and
        cond ssVarIsLessThan 0x0005 0x0026 /and
        cond ssVarIsZero 0x0007 /and
      then
        ssGobjDistanceFcn #13 0x008D
        ssVarSetPoint@97 #8
        if
          cond ssVarIsGreaterThan 0x0008 0x0008
        then
          ssVarSet #7 0x0001
          ssNpcForcePath #12 0x0002
          ssNpcRun #12 0x0001
          ssXAPlayGobj 0x00E3 #12
          subtitle_wait "Bizhinko! What's wrong with you?"
        endif
      endif
      ssVarSet #6 0x2005
    endif
    end
  endevent
  leftover 0x00000000
endscript

script AGUARDS
  flags 0x030E1D01
  data 0x0001 0x0002 0x0003 0x0004 0x0005 0x0001 0x0002 0x0004 0x0005 0x0001 0x0002 0x0003 0x0004 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start events +464
  event 1 0x0000
    ssNpcEnable 0x8209
    ssNpcEnable #3
    ssNpcReport #3 0x0001
    ssNpcStop #5
    ssNpcStop #4
    ssNpcStop 0x8209
    ssGobjSetDisableNever #1 0x0001
    end
  endevent
  event 16 0x0000
    ssVarSet #18 0x0000
    end
  endevent
  event 3 0x0005
    if
      cond ssNpcIsDown 0x0003 /not
      cond ssVarIsNonZero 0x0016 /not,and
    then
      ssNpcForcePath #1 0x0003
      ssNpcForcePath #2 0x0002
      ssXAPlayGobj #119 0x0002
      subtitle_wait "Mischa! A word with you!/57/Ok. I'm coming." 23
      ssNpcRadarVisible #2 0x0001
      ssVarSet #22 0x0001
    endif
    end
  endevent
  event 3 0x0006
    ssVarSet #26 0x0001
    ssNpcTeleportToPoint #3 0x0009
    if
      cond ssNpcIsDown 0x0005 /not
    then
      ssNpcActivateImmediate #5
      ssNpcTeleportToPoint #5 0x0000
    endif
    if
      cond ssNpcIsDown 0x0003 /not
    then
      ssNpcRadarVisible #3 0x0001
    endif
    end
  endevent
  event 9 0x8209
    ssNpcStop THIS
    ssVarInc #14
    if
      cond ssVarIsEqual 0x000E 0x0002
      cond ssParameterIsFailed 0x0000 /not,and
    then
      ssXAAttenuate #120
      ssGobjLookAt #2 0x0001
      ssXAPlayGobj #47 0x0001
      subtitle_wait "What have you heard about the execution tonight?/60/What do you care?/15/It's a man./40/Maybe she just looks like a man./40/You're an ass, Mischa./40" 76
      ssVarSet #21 0x0001
    endif
    end
  endevent
  event 9 0x0003
    if
      cond ssDATAIsEqual 0x0003
      cond ssBoxIsInUse 0x0004 /and
    then
      ssNpcBlind #3 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcBlind #3 0x0000
    endif
    if
      cond ssDATAIsEqual 0x0005
      cond ssVarIsZero 0x001A /and
    then
      ssNpcStop #3
    endif
    if
      cond ssDATAIsEqual 0x0005
      cond ssVarIsZero 0x001A /and
    then
      ssNpcStop #3
    endif
    end
  endevent
  event 40 0x0001
    if
      cond ssNpcIsDown 0x0002 /not
    then
      ssNpcSetTarget #2 0x0001
      if
        cond ssNpcTargetIsLOS 0x0002
      then
        ssParameterFailed #0
        ssVarSet #28 0x0001
      else
        if
          cond ssVarIsEqual 0x001C 0x0000
        then
          ssXAStop #0
          ssXAPlayGobj 0x0088 #2
          subtitle_wait .words 0x694D 0x6373 0x6168 0x203F 0x7241 0x2065 0x6F79 0x2075 0x7264 0x6E75 0x206B 0x6761 0x6961 0x3F6E 0x332F 0x2F30 0x7441 0x6C20 0x6165 0x7473 0x7920 0x756F 0x6320 0x756F 0x646C 0x6820 0x7661 0x2065 0x6170 0x7373 0x6465 0x7420 0x6568 0x6220 0x746F 0x6C74 0x2165 0x5400
        endif
      endif
    endif
    end
  endevent
  event 5 0x0088
    ssNpcDestinationPoint #2 0x0006
    end
  endevent
  event 40 0x0002
    if
      cond ssNpcIsDown 0x0001 /not
    then
      ssParameterFailed #0
    endif
    end
  endevent
  event 11 0x0001
    ssGobjSetDisableNever 0x820C #0
    ssNpcDisable #3
    ssNpcEnable #2
    if
      cond ssNpcIsDown 0x0004 /not
    then
      ssNpcDisable 0x820C
    endif
    ssNpcReport #3 0x0001
    end
  endevent
  event 11 0x0000
    ssNpcDisable #2
    ssNpcEnable #3
    ssGobjSetDisableNever 0x820C #1
    ssGobjLookAt #3 0x0000
    if
      cond ssNpcIsDown 0x0004 /not
    then
      ssNpcEnable 0x820C
      ssNpcActivateImmediate #4
      ssNpcStop #4
      ssNpcSurrender #0 0x0001
    endif
    if
      cond ssNpcIsDown 0x0004 /not
      cond ssNpcIsDown 0x0000 /not,and
    then
      ssNpcCASAction #4 0x0001
    endif
    if
      cond ssVarIsZero 0x0014
    then
      ssXAStop #0
      ssXAPlayGobj #114 0x0000
      ssVarSet #20 0x0001
    endif
    end
  endevent
  event 29 0x0004
    if
      cond ssDATAIsEqual@32 0x0001
    then
      if
        cond ssVarIsZero 0x0017
      then
        ssTimerSet #0 0x0032
      else
        if
          cond ssNpcIsDown 0x0004 /not
        then
          ssNpcForcePath #4 0x0002
          if
            cond ssVarIsEqual 0x001B 0x0000
          then
            ssXAPlayGobj 0x00F6 #4
            subtitle_wait "Pavil?  Pavil?"
            ssVarSet #27 0x0001
          endif
        endif
      endif
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsIncapacitated 0x0004 /not
    then
      ssVarSetRandom #25 0x0005
      if
        cond ssVarIsEqual 0x0019 0x0000
      then
        ssXAPlayGobjLow 0x0204 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0001
      then
        ssXAPlayGobjLow 0x0205 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0002
      then
        ssXAPlayGobjLow 0x0206 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0003
      then
        ssXAPlayGobjLow 0x0207 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0004
      then
        ssXAPlayGobjLow 0x01ED #0
      endif
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCASAction #4 0x0001
    ssTimerSet #1 0x001B
    end
  endevent
  event 5 0x0072
    ssObjectiveAdd #2 0x0001
    if
      cond ssVarIsZero 0x0018
      cond ssVarIsZero 0x8000 /and
    then
      ssVarSet #24 0x0001
    endif
    end
  endevent
  event 3 0x0000
    ssDo #0
    if
      cond ssNpcIsAlive 0x0005
    then
      ssNpcTeleportToPoint #5 0x0000
    endif
    ssNpcStop #5
    end
  endevent
  event 3 0x0001
    ssDo #0
    if
      cond ssNpcIsAlive 0x0005
    then
    endif
    ssNpcStop #5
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
    if
      cond ssNpcIsDown 0x0001 /not
    then
      ssNpcBlind #2 0x0001
    endif
    end
  endevent
  event 4 0x0004
    ssNpcBlind #2 0x0000
    end
  endevent
  event 40 0x0005
    ssGobjSetState #5 0x0007
    ssTimerSet #2 0x0014
    if
      cond ssBoxIsInUse 0x0026
    then
      ssNpcBlind #4 0x0001
    endif
    end
  endevent
  event 40 0x0004
    if
      cond ssNpcIsDown 0x0003 /not
    then
      ssParameterFailed #0
    endif
    end
  endevent
  event 40 0x0000
    if
      cond ssNpcIsDown 0x0003 /not
      cond ssNpcIsDown 0x0004 /not,and
      cond ssNpcIsDown 0x0005 /not,and
    then
      ssParameterFailed #0
    endif
    end
  endevent
  event 8 0x0002
    ssNpcBlind #4 0x0000
    end
  endevent
  event 4 0x0026
    ssNpcBlind #4 0x0000
    end
  endevent
  event 31 0x8209
    ssVarSet #14 0x0000
    end
  endevent
  event 31 0x0003
    end
  endevent
  event 31 0x0005
    ssNpcSetTarget #1 0x0081
    ssVarSet #18 0x0000
    if
      cond ssNpcIsAlive 0x0004
    then
      ssVarSet #23 0x0001
    endif
    end
  endevent
  event 31 0x0004
    if
      cond ssNpcIsDown 0x0005 /not
    then
      ssNpcForcePath #5 0x0001
      ssNpcSetAwareness #5 0x0002
      ssVarSet 0x8001 #5
    endif
    end
  endevent
  event 5 0x014D
    if
      cond ssNpcIsDown 0x0004 /not
      cond ssVarIsZero 0x8003 /and
    then
      ssNpcSetAwareness #4 0x0003
      ssVarSet 0x8001 #4
    endif
    end
  endevent
  event 9 0x0004
    if
      cond ssNpcIsIncapacitated 0x0004 /not
    then
      ssNpcCrouch THIS #1
      ssXAPlayGobj 0x014D #4
      subtitle_wait .words 0x6150 0x6976 0x216C 0x2020 0x6547 0x2074 0x7075 0x0021 0x7383
    endif
    end
  endevent
  event 5 0x002F
    ssVarSet #21 0x0000
    ssNpcMoveNormal 0x8209
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsZero 0x0012 /not
      cond ssNpcTargetIsLOS 0x0001 /and
    then
      ssNpcSetTarget #1 0x0081
      ssVarSet 0x8001 #1
      ssNpcDestinationPoint #1 0x000A
      ssNpcRun #1 0x0001
    endif
    if
      cond ssNpcIsActive 0x0000
      cond ssVarIsZero 0x8003 /not,and
      cond ssGabeIsNear 0x0000 0x0008 /and
      cond ssVarIsZero 0x0013 /and
    then
      ssVarSet #19 0x0001
      ssXAPlay #103
    endif
    if
      cond ssNpcIsDown 0x0004
      cond ssNpcIsDown 0x0005 /and
      cond ssVarIsZero 0x8003 /and
    then
      if
        cond ssNpcIsDown 0x0003
      then
        ssVarSet 0x8001 0x029A
        ssVarSet 0x8000 #0
        ssVarSet #17 0x0001
        ssVarSet 0x8003 #1
        ssObjectiveCompleted #2
        if
          cond ssVarIsZero 0x0018
          cond ssVarIsZero 0x8000 /and
        then
          ssVarSet #24 0x0001
        endif
      endif
    endif
    if
      cond ssNpcIsAlive 0x0002
      cond ssNpcIsDown 0x0001 /and
      cond ssVarIsZero 0x0010 /and
      cond ssVarIsEqual 0x8001 0x029A /and
    then
      ssGobjDistanceFcn #1 0x0002
      ssVarSetPoint@97 #15
      if
        cond ssVarIsLessThan 0x000F 0x003C
      then
        ssVarSet #16 0x0001
        ssNpcMoveNormal #2
      endif
    endif
    end
  endevent
  leftover 0x342F2E61
endscript

script WATCHER
  flags 0x02373B01
  data 0x0001 0x0002 0x0003 0x0004 0x0005 0x000B 0x000C 0x000D 0x000E 0x0058 0x0059 0x001B 0x001C 0x001D 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0029 0x002A 0x002B 0x0024 0x0025 0x0026 0x0035 0x0000 0x0001 0x0002 0x0003 0x0004 0x0005 0x000B 0x000C 0x000D 0x000E 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0024 0x0026 0x0032 0x0033 0x0058 0x0059 0x005A 0x0082 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x808
  event 1 0x0000
    ssVarSet 0x8001 0x029A
    end
  endevent
  event 16 0x0000
    ssVarSet 0x8001 0x029A
    ssTimerSet #0 0x0000
    end
  endevent
  event 8 0x0000
    ssNpcChangeWeapon 0x9E00 #3
    if
      cond ssVarIsEqual 0x8001 0x029A /not
    then
      ssNpcSetAwareness 0xA001 #2
      ssNpcSetFireMode 0xA001 #3
    endif
    ssParameterFailed #0
    end
  endevent
  event 3 0x0007
    ssScriptEnable #3
    ssScriptDisable #4
    ssGobjSetDisableNever #1 0x0000
    ssGobjSetDisableNever #4 0x0000
    ssGobjSetDisableNever #5 0x0000
    ssGobjSetDisableNever #0 0x0000
    ssNpcDisable #1
    end
  endevent
  event 4 0x0008
    ssScriptDisable #3
    ssScriptEnable #4
    end
  endevent
  event 3 0x000C
    ssScriptDisable #3
    ssScriptEnable #2
    end
  endevent
  event 3 0x001A
    ssNpcDisable #38
    ssNpcDisable #36
    if
      cond ssVarIsZero 0x003A
    then
      ssCheckpoint #0
      ssVarSet #58 0x0001
    endif
    end
  endevent
  event 3 0x0018
    if
      cond ssVarIsNonZero 0x0038 /not
    then
      ssVarSet #56 0x0001
      ssGobjEnable 0x008A
    endif
    end
  endevent
  event 33 0x008A
    ssGabeTeleport #114 0x001B
    ssNpcEnable #34
    ssNpcStop #34
    ssNpcCrouch #34 0x0000
    ssGobjDamage 0x931E 0x03E8
    ssGobjDamage 0x8631 0x03E8
    ssNpcDisable 0x931E
    ssNpcDisable 0x8631
    ssXAPlay #12
    ssTimerSet #1 0x0064
    end
  endevent
  event 18 0x0064
    ssXAStop #0
    end
  endevent
  event 5 0x000C
    ssGobjDisable 0x008A
    end
  endevent
  event 34 0x008A
    ssScriptEnable #1
    end
  endevent
  event 8 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsZero 0x0039 /and
    then
      ssNpcChangeWeapon 0x9E00 #3
      ssNpcSetFireMode 0x9E00 #3
      ssNpcStop 0x9E00
      ssVarSet 0x8002 #1
      ssVarSet #57 0x0001
      end
    endif
    if
      cond ssVarIsEqual 0x8001 0x029A /not
      cond ssNpcIsDown 0xA001 /and
    then
      ssVarSet 0x8001 0x029A
      ssVarSet 0x8000 #0
      ssVarSet #55 0x0000
    endif
    if
      cond ssVarIsEqual 0x8001 0x029A /not
      cond ssVarIsZero 0x8000 /and
    then
      ssXAStop #0
      ssVarSet #55 0x0000
      ssVarSet 0x8000 #1
      ssTimerSet #0 0x0001
      ssXAAttenuate #120
      if
        cond ssVarIsEqual 0x8001 0x0001
      then
        ssVarSet #55 0x0001
        ssXAPlayGobj #99 0x0001
      endif
      if
        cond ssVarIsEqual 0x8001 0x0005
      then
        ssVarSet #55 0x0001
        ssXAPlayGobj #120 0x0005
      endif
      if
        cond ssVarIsZero 0x0037
      then
        ssVarSet #55 0x0001
        ssXAPlayGobj 0x00B1 0xA001
      endif
      if
        cond ssVarIsZero 0x0037 /not
      then
        ssVarSet 0x8000 #1
      endif
    endif
    end
  endevent
  event 25 0x9E00
    if
      cond ssDATAIsEqual@28 0x0003 /not
      cond ssVarIsZero 0x0039 /and
    then
      ssXAStop #0
      ssVarSet 0x8000 #1
      ssVarSet 0x8001 THIS
      ssTimerSet #0 0x0001
      ssNpcStop 0xA001
      ssNpcSetAwareness 0xA001 #2
      ssNpcSetAggression 0xA001 0x0063
      if
        cond ssTHISIsEqual 0x0058
      then
        ssXAAttenuate 0x0096
        ssXAPlayGobj 0x0131 0xA001
      endif
      if
        cond ssTHISIsEqual 0x0059
      then
        ssXAAttenuate 0x0096
        ssXAPlayGobj 0x00BF 0xA001
      endif
    endif
    end
  endevent
  event 15 0x9E00
    ssGobjMessage #6 0x0010
    ssParameterFailed #0
    end
  endevent
  event 22 0x0081
    ssVarSet 0x8001 0x029A
    ssTimerSet #0 0x0001
    end
  endevent
  leftover 0x424F4726
endscript

script LEVEL
  flags 0x00000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 6 +16
  event 18 0x3FFF
    ssXAStop #0
    end
  endevent
  event 1 0x3FFF
    ssOnScreenTimerStart 0x0E10
    ssLevelDisableNPCs #0
    ssNpcChangeWeapon NPCS #0
    ssScriptEnable #5
    ssScriptEnable #4
    ssNpcSetAwareness #0 0x0000
    ssNpcSetAwareness 0x0082 #0
    ssGobjHide #39
    ssGobjHide #40
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssNpcGetAmmoCountFcn 0x0081 #17
    ssVarSetPoint@97 #6
    if
      cond ssVarIsEqual 0x0006 0x0005
    then
      ssCheatEnable #13
      ssXAPlay 0x01D3
    endif
    end
  endevent
  event 10 0x0097
    ssGobjLookAt 0x0081 #9
    end
  endevent
  event 11 0x0000
    ssNpcCASAction #0 0x005A
    ssNpcCASAction 0x0082 0x005A
    ssNpcCASAction #2 0x005A
    ssNpcCASAction #4 0x005A
    ssNpcCASAction #28 0x005A
    ssNpcCASAction #30 0x005A
    ssNpcCASAction #34 0x005A
    ssNpcCASAction #88 0x005A
    ssNpcCASAction #89 0x005A
    ssNpcCASAction #90 0x005A
    ssNpcBlind #88 0x0001
    ssMonitorLink 0x0095 0x0089
    ssCameraObjectOn 0x0089 #41
    ssCameraObjectOn 0x0089 #35
    ssCameraObjectOn 0x0089 #37
    ssCameraSector 0x0089 #29
    ssCameraLens 0x0089 0x00C8
    ssMonitorLink 0x0095 #22
    ssCameraSector #22 0x001B
    ssCameraObjectOn 0x0089 #35
    ssCameraObjectOn 0x0089 #37
    ssCameraLens #22 0x00C8
    ssMonitorLink 0x0095 #21
    ssCameraObjectOn #21 0x003D
    ssCameraObjectOn #21 0x003E
    ssCameraObjectOn #21 0x0055
    ssCameraSector #21 0x001D
    ssCameraLens #21 0x01F4
    ssMonitorLink 0x0095 0x0089
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsFailed 0x0001
      cond ssObjectiveIsFailed 0x0002 /or
      cond ssObjectiveIsFailed 0x0003 /or
      cond ssParameterIsFailed 0x0000 /or
      cond ssParameterIsFailed 0x0002 /or
    then
      if
        cond ssVarIsEqual 0x0007 0x0000
      then
        ssVarSet #7 0x0001
        ssXAStop #0
        ssScriptEnable #0
      endif
    endif
    if
      cond ssVarIsEqual 0x0005 0x0003
    then
      ssScriptDisable #1
      ssScriptDisable #5
      ssScriptDisable #4
      ssScriptDisable #3
      ssScriptDisable #2
      ssVarSet #5 0x0002
    endif
    end
  endevent
  tail 0x4F53
  leftover 0x0052454E
endscript
