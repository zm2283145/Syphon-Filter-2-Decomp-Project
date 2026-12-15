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
      ssXAPlay 0x019C
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x0170
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x019D
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01CE
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x019E
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script EGUARDS
  flags 0x0B0B1C01
  data 0x0022 0x0023 0x0022 0x0023 0x0029 0x0023 0x002B 0x0023 0x003D 0x003E 0x0055 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0
  start event 15 +10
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
      subtitle_wait "Ca fait plaisir de te revoir, Gregori./65/Tu n'as pas perdu ton sens de l'humour, Katya./40/Tu peux me filer des clopes ?/40/Ca fera 6 paquets que tu me dois ! A demain." 86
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
      ssXAPlayGobj #27 0x0022
      subtitle_wait .words 0x7551 0x696F 0x6420 0x2065 0x656E 0x6675 0x202C 0x7950 0x746F 0x2072 0x2F3F 0x3034 0x412F 0x2075 0x7573 0x656A 0x2074 0x6564 0x6C20 0x6527 0xE978 0x7563 0x6974 0x6E6F 0x3F20 0x4320 0x6527 0x7473 0x7020 0x756F 0x2072 0x6962 0x6E65 0xF474 0x2E74 0x352F 0x2F30 0x7551 0x2069 0x2763 0x7365 0x2074 0x2F3F 0x3036 0x472F 0x6572 0x6F67 0x6F72 0x2E76 0x5520 0x206E 0x7865 0x6420 0x2075 0x474B 0x2C42 0x6A20 0x2065 0x7263 0x696F 0x2E73 0x352F 0x2F30 0x6F43 0x6D6D 0x2065 0x656C 0x2073 0x7561 0x7274 0x7365 0x2E2E 0x2F2E 0x3033 0x412F 0x7020 0x756C 0x2073 0x6174 0x6472 0x002E 0x4452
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
      ssXAPlayGobj #120 0x002A
      subtitle_wait "Katya ?  Katya ? O\xF9 es-tu pass\xE9e ?"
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
  event 5 0x0078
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
  leftover 0x0007FE09
endscript

script CGUARDS
  flags 0x0C0B1D01
  data 0x001B 0x001C 0x001D 0x000E 0x001E 0x0082 0x001F 0x0020 0x0021 0x0020 0x0021 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0
  start event 23 +33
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
      ssXAPlayGobj #71 0x001B
      subtitle_wait "Envoyez des techniciens au bloc 5. Tout de suite !"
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
      ssXAPlayGobj #72 0x0024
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
      ssXAPlayGobj 0x00CD #36
      subtitle_wait "C'est Valery. Tout est calme.\x09"
    endif
    end
  endevent
  event 5 0x00CD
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
      ssXAPlayGobj #59 0x0034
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
      subtitle_wait .words 0x654A 0x7620 0x6961 0x2073 0x74EA 0x6572 0x6D20 0x7475 0x20E9 0x7574 0x7320 0x6961 0x2E73 0x332F 0x2F30 0xE947 0x696E 0x6C61 0x2120 0x4A20 0x2065 0x6176 0x7369 0x7320 0x72FB 0x6D65 0x6E65 0x2074 0x6572 0x7473 0x7265 0x6920 0x6963 0x6A20 0x7375 0x7571 0xE027 0x6C20 0x2061 0x6572 0x7274 0x6961 0x6574 0x2F2E 0x3035 0x532F 0x7561 0x2066 0x6973 0x6A20 0x2065 0xE870 0x6574 0x6C20 0x7365 0x7020 0x6F6C 0x626D 0x2073 0x7661 0x6E61 0x2E74 0x2E2E 0x4600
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
        ssXAPlayGobj 0x01B5 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobj 0x01B6 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobj 0x01B7 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0003
      then
        ssXAPlayGobj 0x01B8 0x0082
      endif
      if
        cond ssVarIsEqual 0x0018 0x0004
      then
        ssXAPlayGobj 0x0202 0x0082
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
      ssXAPlayGobj 0x010E #30
      subtitle_wait "Reviens ici, vermine !"
      ssGobjShow #40
    endif
    end
  endevent
  event 5 0x010E
    ssXAPlayGobj 0x0121 #30
    subtitle_wait "Je vais te tuer !" 10
    ssObjectiveAdd #3 0x0001
    end
  endevent
  event 5 0x0121
    if
      cond ssNpcIsActive 0x001B
      cond ssNpcIsDown 0x001B /not,and
    then
      ssXAPlayGobj 0x00A4 #27
      subtitle_wait .words 0x6E45 0x6966 0x2C6E 0x7520 0x206E 0x6570 0x2075 0x2764 0x6361 0x6974 0x6E6F 0x002E 0x4C41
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
      ssXAPlayGobj #72 0x001F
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
  event 5 0x0047
    ssNpcRadio #27 0x0000
    ssXAPlayGobj 0x008F #27
    subtitle_wait .words 0x6F50 0x7473 0x7A65 0x7120 0x6575 0x716C 0x2775 0x6E75 0x6920 0x6963 0x2120 0x332F 0x2F30 0x7445 0xE920 0x6976 0x6574 0x207A 0x6564 0x6620 0x6961 0x6572 0x6320 0x6D6F 0x656D 0x7620 0x746F 0x6572 0x6120 0x696D 0x4420 0x6D69 0x7469 0x6972 0x002E 0xC208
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
    ssXAPlayGobj 0x009E #29
    subtitle_wait .words 0x7554 0x7320 0x6961 0x2C73 0x6320 0x6527 0x7473 0x6C20 0x20E0 0x7571 0x2065 0x6944 0x696D 0x7274 0x2069 0x7365 0x2074 0x6F74 0x626D 0x2EE9 0x342F 0x2F30 0x2743 0x7365 0x2074 0x6574 0x7272 0x6269 0x656C 0x002E 0x9400
    end
  endevent
  event 5 0x009E
    ssNpcMoveNormal #14
    ssTimerSet #8 0x0032
    end
  endevent
  event 8 0x0008
    ssNpcForcePath #29 0x0005
    end
  endevent
  event 9 0x001D
    ssXAPlayGobj 0x00B1 #29
    subtitle_wait "Pourquoi c'est toujours moi qui fais le sale boulot ?" 28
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
  leftover 0x800087A0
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
      ssXAPlayGobj #66 0x000B
    endif
    if
      cond ssGabeIsNear 0x0032 0x001E
      cond ssVarIsZero 0x0009 /and
    then
      ssVarSet #9 0x0001
      ssXAPlayGobj #90 0x0032
      subtitle_wait "Garde ! De l'eau, je vous en prie !" 19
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
          ssXAPlayGobj 0x00D4 #12
          subtitle_wait "Bizhinko ! T'as un probl\xE8me ?" 16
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
      ssXAPlayGobj #114 0x0002
      subtitle_wait "Mischa ! Viens voir par ici !/57/Ok. J'arrive."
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
      subtitle_wait .words 0x7554 0x7320 0x6961 0x2073 0x7571 0x6C65 0x7571 0x2065 0x6863 0x736F 0x2065 0x7561 0x7320 0x6A75 0x7465 0x6420 0x2065 0x276C 0x7865 0x63E9 0x7475 0x6F69 0x206E 0x6564 0x6320 0x2065 0x6F73 0x7269 0x3F20 0x362F 0x2F30 0x6F4E 0x2C6E 0x7020 0x756F 0x7172 0x6F75 0x2069 0x2F3F 0x3531 0x432F 0x6527 0x7473 0x7520 0x206E 0x6F68 0x6D6D 0x2E65 0x342F 0x2F30 0x6550 0x7475 0xEA2D 0x7274 0x2065 0x7571 0x6527 0x6C6C 0x2065 0x6572 0x7373 0x6D65 0x6C62 0x2065 0x756A 0x7473 0x2065 0x20E0 0x6E75 0x6820 0x6D6F 0x656D 0x3F20 0x342F 0x2F30 0x7254 0x73E8 0x6420 0xF472 0x656C 0x202C 0x694D 0x6373 0x6168 0x2E2E 0x2F2E 0x3034 0x4700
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
          ssXAPlayGobj 0x0086 #2
          subtitle_wait .words 0x694D 0x6373 0x6168 0x3F20 0x5420 0x6527 0x2073 0x6E65 0x6F63 0x6572 0x6220 0x756F 0x7272 0x20E9 0x2F3F 0x3033 0x542F 0x6127 0x7275 0x6961 0x2073 0x7570 0x6620 0x6961 0x6572 0x7020 0x7361 0x6573 0x2072 0x616C 0x6220 0x756F 0x6574 0x6C69 0x656C 0x2120 0x4700
        endif
      endif
    endif
    end
  endevent
  event 5 0x0086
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
      ssXAPlayGobj #109 0x0000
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
            ssXAPlayGobj 0x00E2 #4
            subtitle_wait .words 0x6150 0x6976 0x3F6C 0x2020 0x6150 0x6976 0x3F6C 0x5900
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
        ssXAPlayGobjLow 0x01B5 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0001
      then
        ssXAPlayGobjLow 0x01B6 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0002
      then
        ssXAPlayGobjLow 0x01B7 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0003
      then
        ssXAPlayGobjLow 0x01B8 #0
      endif
      if
        cond ssVarIsEqual 0x0019 0x0004
      then
        ssXAPlayGobjLow 0x0202 #0
      endif
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCASAction #4 0x0001
    ssTimerSet #1 0x001B
    end
  endevent
  event 5 0x006D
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
  event 5 0x013C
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
      ssXAPlayGobj 0x013C #4
      subtitle_wait "Pavil ! Debout !"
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
      ssXAPlay #111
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
  leftover 0x2E2E6168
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
        ssXAPlayGobj #94 0x0001
      endif
      if
        cond ssVarIsEqual 0x8001 0x0005
      then
        ssVarSet #55 0x0001
        ssXAPlayGobj #115 0x0005
      endif
      if
        cond ssVarIsZero 0x0037
      then
        ssVarSet #55 0x0001
        ssXAPlayGobj 0x00B0 0xA001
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
        ssXAPlayGobj 0x0120 0xA001
      endif
      if
        cond ssTHISIsEqual 0x0059
      then
        ssXAAttenuate 0x0096
        ssXAPlayGobj 0x00B7 0xA001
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
      ssXAPlay 0x01EC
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
