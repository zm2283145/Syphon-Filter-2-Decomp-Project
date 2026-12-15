; SCRIPT/AIRBASEX.SS: 16 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x012F
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x0155
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0113
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x00EB
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0130
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script INTRUDER_ALERT
  flags 0x00FF0901
  data 0x0090 0x0091 0x00CD 0x00A5 0x00A8 0x00A6 0x0096 0x00A7 0x00A9 0x0000
  start 0x168
  event 1 0x0000
    ssXAStop #0
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssXAPlay 0x0095
    endif
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssXAPlay #105
    endif
    if
      cond ssVarIsEqual 0x8002 0x0002
    then
      ssXAPlay 0x00AF
    endif
    if
      cond ssVarIsEqual 0x8002 0x0003
    then
      ssXAPlay #89
    endif
    ssGobjMessage 0x00E5 #18
    ssNpcStop NPCS
    ssNpcChangeWeapon 0x8300 #3
    ssNpcChangeWeapon 0x8603 #5
    ssNpcSetTarget NPCS 0x00CE
    ssNpcSetFireMode NPCS #0
    ssNpcSetFireMode 0x8603 #0
    end
  endevent
  event 5 0x0095
    ssScriptEnable #0
    end
  endevent
  event 40 0x0096
    if
      cond ssVarIsEqual 0x8002 0x0003
    then
      ssXAStop #0
    endif
    end
  endevent
  event 5 0x0069
    ssScriptEnable #0
    end
  endevent
  event 5 0x00AF
    ssScriptEnable #0
    end
  endevent
  event 5 0x0059
    ssScriptEnable #0
    end
  endevent
  leftover 0x00000000
endscript

script NPCS_LOOKING_AROUND
  flags 0x00FF0A01
  data 0x007C 0x0090 0x0091 0x00A5 0x00A8 0x00A6 0x00CD 0x00A9 0x0096 0x00A7
  start 0x18C
  event 3 0x003C
    if
      cond ssObjectiveIsCompleted 0x0002
      cond ssObjectiveIsCompleted 0x0003 /and
      cond ssNpcIsIncapacitated 0x007C /not,and
    then
      ssVarSet 0x8002 #1
      ssScriptEnable #1
    endif
    end
  endevent
  event 25 0x3FFF
    ssScriptEnable #1
    end
  endevent
  event 0 0x3FFF
    if
      cond ssParameterIsFailed 0x0001
    then
      ssScriptEnable #1
    endif
    end
  endevent
  leftover 0x00000000
endscript

script CHANGE_WEAPON_FAKE_LIAN
  flags 0x00030401
  data 0x0075 0x0076 0x0077 0x0000
  start event 0 +62
  event 1 0x0000
    ssVarSetInfo #3 0x0000
    if
      cond ssWeaponIsEqual 0x0003 0x0000
    then
      ssNpcChangeWeapon 0x8300 #0
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0001
    then
      ssNpcChangeWeapon 0x8300 #1
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0002
    then
      ssNpcChangeWeapon 0x8300 #2
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0003
    then
      ssNpcChangeWeapon 0x8300 #3
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0004
    then
      ssNpcChangeWeapon 0x8300 #4
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0005
    then
      ssNpcChangeWeapon 0x8300 #5
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0006
    then
      ssNpcChangeWeapon 0x8300 #6
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0007
    then
      ssNpcChangeWeapon 0x8300 #7
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0008
    then
      ssNpcChangeWeapon 0x8300 #8
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0009
    then
      ssNpcChangeWeapon 0x8300 #9
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000A
    then
      ssNpcChangeWeapon 0x8300 #10
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000B
    then
      ssNpcChangeWeapon 0x8300 #11
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000C
    then
      ssNpcChangeWeapon 0x8300 #12
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000D
    then
      ssNpcChangeWeapon 0x8300 #13
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000E
    then
      ssNpcChangeWeapon 0x8300 #14
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000F
    then
      ssNpcChangeWeapon 0x8300 #15
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0010
    then
      ssNpcChangeWeapon 0x8300 #16
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0011
    then
      ssNpcChangeWeapon 0x8300 #17
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0012
    then
      ssNpcChangeWeapon 0x8300 #18
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0013
    then
      ssNpcChangeWeapon 0x8300 #19
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0014
    then
      ssNpcChangeWeapon 0x8300 #20
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0015
    then
      ssNpcChangeWeapon 0x8300 #21
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0016
    then
      ssNpcChangeWeapon 0x8300 #22
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0017
    then
      ssNpcChangeWeapon 0x8300 #23
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0018
    then
      ssNpcChangeWeapon 0x8300 #24
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0019
    then
      ssNpcChangeWeapon 0x8300 #25
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001A
    then
      ssNpcChangeWeapon 0x8300 #26
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001B
    then
      ssNpcChangeWeapon 0x8300 #27
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001C
    then
      ssNpcChangeWeapon 0x8300 #28
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0020
    then
      ssNpcChangeWeapon 0x8300 #32
    endif
    ssScriptDisable #3
    end
  endevent
  tail 0xA400
  leftover 0x00150003
endscript

script FIRST_ZONE
  flags 0x01080C01
  data 0x0001 0x0002 0x0097 0x0098 0x007D 0x007E 0x0094 0x0095 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 10 +11
  event 1 0x0000
    ssGobjHide 0x8400
    ssNpcForcePath #123 0x0006
    ssNpcSetTarget 0x0094 0x0095
    ssNpcSetTarget 0x0095 0x0094
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssVarSet 0x8004 #2
      ssNpcTeleportToPoint #123 0x0006
      ssNpcTeleportToPoint #122 0x0000
      ssNpcStop #122
      ssNpcForcePath #123 0x0008
    endif
    if
      cond ssNpcTargetIsLOS 0x0094
    then
      if
        cond ssVarIsEqual 0x000A 0x0000
        cond ssNpcIsDown 0x0095 /and
      then
        ssNpcSetAwareness 0x0094 #2
        ssNpcSetTarget 0x0094 0x00CE
      endif
    endif
    if
      cond ssNpcTargetIsLOS 0x0095
    then
      if
        cond ssVarIsEqual 0x000A 0x0000
        cond ssNpcIsDown 0x0094 /and
      then
        ssNpcSetAwareness 0x0095 #2
        ssNpcSetTarget 0x0095 0x00CE
      endif
    endif
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssVarSet #10 0x0001
      ssNpcSetTarget 0x0094 0x00CE
      ssNpcSetTarget 0x0095 0x00CE
    else
      ssVarSet #10 0x0000
      ssNpcSetTarget 0x0094 0x0095
      ssNpcSetTarget 0x0095 0x0094
    endif
    end
  endevent
  event 9 0x007B
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcStop #122
      ssGobjLookAt #122 0x007B
      if
        cond ssVarIsEqual 0x000B 0x0000
      then
        ssXAPlayGobj #28 0x007B
        ssVarSet #11 0x0001
      endif
    endif
    end
  endevent
  event 5 0x001C
    ssNpcRun #122 0x0001
    ssNpcMoveNormal #123
    ssNpcDestinationPoint #122 0x000B
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    ssNpcForcePath #122 0x0018
    ssVarSet #9 0x0001
    end
  endevent
  event 3 0x0035
    ssBoxDisable #53
    if
      cond ssNpcIsIncapacitated 0x007A /not
    then
      ssGobjEnable #60
    else
      ssNpcTeleportToPoint 0x00A5 #0
      ssNpcDisable 0x00A5
      ssGobjShow 0x8400
      ssTimerSet #0 0x003C
      ssGobjEnable 0x8404
      ssVarSet 0x8003 #1
    endif
    end
  endevent
  event 33 0x003C
    ssGabeTeleport 0x00EB #2
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcTeleportToPoint #122 0x0018
      ssNpcForcePath #122 0x0019
    else
      ssGobjLookAt #122 0x00A5
    endif
    ssXAPlay #34
    end
  endevent
  event 18 0x003C
    ssXAStop #0
    end
  endevent
  event 5 0x0022
    ssGobjDisable #60
    ssXARadio #18 0x0000
    end
  endevent
  event 5 0x0012
    ssObjectiveAdd #4 0x0001
    ssParameterAdd #2
    ssNpcDestinationPoint #122 0x001D
    ssNpcDestinationPoint 0x00A5 #1
    end
  endevent
  event 9 0x007A
    if
      cond ssDATAIsEqual 0x000B
    then
      if
        cond ssVarIsEqual 0x0009 0x0001
      then
        ssNpcForcePath #122 0x0018
      endif
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
      ssNpcForcePath #122 0x0019
    endif
    if
      cond ssDATAIsEqual 0x0019
    then
      ssVarSet #8 0x0001
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      ssNpcDisable #122
      ssNpcTeleportToPoint 0x00A5 #0
      ssNpcDisable 0x00A5
      ssGobjShow 0x8400
      ssTimerSet #0 0x003C
      ssGobjEnable 0x8404
      ssVarSet 0x8003 #1
    endif
    end
  endevent
  event 8 0x0000
    ssGobjEnable 0x00FB
    end
  endevent
  event 21 0x00FB
    ssGobjDamage 0x00A5 0x03E8
    end
  endevent
  leftover 0x19FB21FA
endscript

script 1ST_TUNNEL
  flags 0x03FF0001
  timers 0 0 0
  start events +0
  event 3 0x002D
    ssXAPlayGobj #77 0x0080
    ssBoxDisable #45
    end
  endevent
  event 5 0x004D
    ssNpcDestinationPoint 0x0080 #1
    ssNpcDestinationPoint #127 0x0001
    ssVarSet 0x8007 #1
    end
  endevent
  event 9 0x0080
    ssNpcMoveNormal 0x0080
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssXAPlayGobj #4 0x00A8
    ssTimerSet #1 0x0014
    ssTimerSet #2 0x017C
    end
  endevent
  event 8 0x0001
    ssNpcDestinationPoint 0x0081 #2
    end
  endevent
  event 8 0x0002
    ssNpcRun 0x0081 #0
    ssNpcForcePath 0x0081 #10
    end
  endevent
  event 5 0x0004
    ssNpcDestinationPoint 0x00A8 #6
    ssNpcDestinationPoint 0x00A6 #6
    end
  endevent
  event 9 0x00A8
    ssNpcDisable 0x00A8
    ssNpcDisable 0x00A6
    ssVarSet 0x8001 #1
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssXARadio #19 0x0000
    end
  endevent
  event 5 0x0013
    ssObjectiveAdd #2 0x0001
    ssObjectiveAdd #3 0x0001
    ssCheckpoint #0
    end
  endevent
  tail 0x0EAD
  leftover 0xC509FF00
endscript

script MOVE_GUYS_IN_SYNC
  flags 0x03FF0001
  timers 0 0 0
  start events +0
  event 1 0x0000
    ssNpcForcePath 0x0083 #1
    ssTimerSet #0 0x0005
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x0082 #1
    end
  endevent
  event 9 0x0083
    ssNpcForcePath 0x0083 #5
    ssTimerSet #1 0x0005
    end
  endevent
  event 8 0x0001
    ssNpcForcePath 0x0082 #4
    end
  endevent
  event 9 0x0083
    ssNpcForcePath 0x0083 #7
    ssTimerSet #2 0x0005
    end
  endevent
  event 8 0x0002
    ssNpcForcePath 0x0082 #7
    end
  endevent
  event 9 0x0083
    ssNpcForcePath 0x0083 #1
    ssTimerSet #0 0x0005
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x0082 #1
    end
  endevent
  leftover 0x00831941
endscript

script HANGAR
  flags 0x04000201
  data 0x0000 0x0000
  timers 0 0 0 0
  start events +32
  event 16 0x0000
    if
      cond ssNpcIsDown 0x00CD
      cond ssVarIsEqual 0x8005 0x0000 /and
    then
      ssNpcActivateImmediate #102
      ssGobjDamage #102 0x03E8
      if
        cond ssObjectiveIsCompleted 0x0003
      then
        ssNpcActivateImmediate #124
        ssGobjLookAt #124 0x00A4
        ssNpcTeleportToPoint #124 0x0014
        ssNpcForcePath #124 0x0002
      endif
    endif
    end
  endevent
  event 3 0x0033
    ssBoxDisable #51
    ssXAPlayGobj #25 0x00CD
    ssNpcRadio 0x00CD #1
    end
  endevent
  event 5 0x0019
    ssNpcRadio 0x00CD #0
    end
  endevent
  event 3 0x004C
    if
      cond ssNpcIsDown 0x00CD /not
    then
      ssNpcSetAwareness 0x00CD #2
      ssScriptEnable #1
    endif
    end
  endevent
  event 40 0x00CD
    ssTimerSet #3 0x000A
    end
  endevent
  event 8 0x0003
    ssObjectiveCompleted #2
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0002
      cond ssObjectiveIsCompleted 0x0003 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssGobjEnable #68
      ssScriptEnable #3
    endif
    end
  endevent
  event 33 0x0044
    ssNpcSetAwareness #118 0x0000
    ssNpcMakeCop #118
    ssNpcBlind #118 0x0001
    ssNpcActivateImmediate #118
    ssScriptEnable #3
    ssModelOp #4 0x0076
    ssNpcRun #118 0x0000
    ssNpcCrouch #118 0x0000
    ssNpcForcePath #118 0x0002
    ssGabeTeleport 0x00AB #21
    ssXAPlay #9
    ssTimerSet #1 0x0122
    end
  endevent
  event 18 0x0044
    ssXAStop #0
    ssTimerSet #1 0x0001
    end
  endevent
  event 5 0x0009
    ssGobjDisable #68
    ssNpcTeleportToPoint #124 0x0014
    ssNpcForcePath #124 0x0002
    ssModelOp #5 0x0076
    ssScriptEnable #6
    ssCheckpoint #0
    end
  endevent
  event 34 0x0044
    end
  endevent
  event 8 0x0001
    ssNpcEnable #124
    ssNpcForcePath #124 0x0014
    end
  endevent
  event 9 0x007C
    if
      cond ssDATAIsEqual 0x0002
    then
      ssTimerSet #0 0x003C
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcRun #124 0x0001
      ssNpcForcePath #124 0x000B
      ssScriptDisable #2
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssXAPlayGobj #105 0x007C
      ssGobjMessage 0x00E5 #18
    endif
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #124 0x0008
    end
  endevent
  leftover 0xFF0000CD
endscript

script TRAILING_MIBS
  flags 0x07050801
  data 0x00A9 0x0096 0x0078 0x0073 0x0075 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0
  start events +128
  event 1 0x0000
    ssNpcForcePath 0x00A9 #5
    ssNpcForcePath 0x0096 #22
    end
  endevent
  event 3 0x0030
    ssBoxDisable #48
    ssNpcForcePath 0x008A #2
    ssNpcBlind 0x008A #1
    end
  endevent
  event 8 0x0002
    ssNpcBlind 0x008A #0
    ssTimerSet #1 0x005A
    end
  endevent
  event 8 0x0001
    ssNpcForcePath 0x008A #6
    end
  endevent
  event 3 0x0031
    ssBoxDisable #49
    ssVarSet 0x8000 #1
    ssNpcSetAwareness 0x00A9 #0
    ssNpcSetAwareness 0x0096 #0
    ssNpcSetAwareness 0x008A #0
    ssNpcSetAwareness #120 0x0000
    ssNpcSetAwareness #117 0x0000
    ssGobjEnable #67
    end
  endevent
  event 33 0x0043
    ssNpcTeleportToPoint 0x00A9 #5
    ssNpcTeleportToPoint 0x0096 #22
    ssNpcForcePath 0x00A9 #7
    ssNpcForcePath 0x0096 #5
    ssNpcDisable 0x008E
    ssNpcDisable 0x008A
    ssModelOp #3 0x008E
    ssModelOp #2 0x0073
    ssGabeTeleport 0x00AA #39
    ssNpcSetAwareness #115 0x0000
    end
  endevent
  event 32 0x0073
    ssNpcEnable #115
    ssNpcActivateImmediate #117
    ssScriptEnable #3
    ssNpcEnable #120
    ssNpcStop #117
    ssNpcCrouch #117 0x0001
    ssNpcStop #120
    ssNpcStop #115
    ssGobjLookAt 0x00A9 0x0078
    ssGobjLookAt 0x0096 0x0073
    ssXAPlay #1
    ssTimerSet #4 0x026C
    ssNpcForcePath #117 0x0003
    ssModelOp #4 0x0075
    ssNpcBlind 0x0096 #1
    ssNpcSetAwareness 0x8500 #0
    end
  endevent
  event 8 0x0004
    ssNpcForcePath 0x0096 #10
    ssNpcRadio #117 0x0002
    end
  endevent
  event 18 0x0043
    ssXAStop #0
    end
  endevent
  event 5 0x0001
    ssGobjDisable #67
    end
  endevent
  event 34 0x0043
    ssNpcDisable #115
    ssNpcDisable #120
    ssNpcDisable 0x00A9
    ssNpcTeleportToPoint 0x0096 #7
    ssNpcStop 0x0096
    ssModelOp #3 0x0073
    ssModelOp #2 0x008E
    ssModelOp #5 0x0075
    end
  endevent
  event 32 0x008E
    ssNpcEnable 0x008E
    ssNpcEnable 0x008A
    ssNpcTeleportToPoint 0x008A #15
    ssNpcStop 0x008A
    ssTimerSet #3 0x0014
    ssNpcSetAwareness 0x8500 #3
    ssVarSet 0x8005 #1
    ssVarSet #7 0x0001
    ssVarSet 0x8008 #1
    if
      cond ssObjectiveIsEnabled 0x0004 /not
    then
      ssObjectiveAdd #4 0x0001
    endif
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssVarSet #6 0x0001
      if
        cond ssParameterIsFailed 0x0001 /not
      then
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 8 0x0003
    ssNpcBlind 0x0096 #0
    ssNpcSetAwareness 0x0096 #3
    ssNpcSetAwareness 0x008A #3
    ssNpcForcePath 0x0096 #10
    ssNpcForcePath 0x008A #9
    end
  endevent
  event 9 0x0096
    if
      cond ssDATAIsEqual 0x0011
    then
      ssNpcForcePath 0x0096 #19
      if
        cond ssGabeIsCrouching 0x0000
      then
        ssXARadio #53 0x0000
      else
        ssXARadio #53 0x0001
      endif
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssXAPlayGobj #116 0x0096
      ssNpcDisable 0x0096
      ssObjectiveFailed #4
    endif
    end
  endevent
  event 5 0x0074
    ssGobjEnable 0x00FF
    end
  endevent
  event 9 0x008A
    if
      cond ssDATAIsEqual 0x0002
    then
      ssTimerSet #2 0x0032
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssXAPlayGobj #95 0x0096
    endif
    end
  endevent
  event 5 0x005F
    ssNpcForcePath 0x008A #11
    ssNpcForcePath 0x0096 #17
    ssTimerSet #5 0x003C
    end
  endevent
  event 8 0x0005
    ssVarSet #5 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0096 0x0008
      cond ssParameterIsFailed 0x0001 /not,and
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0005 0x0001
      then
        ssNpcStop 0x0096
        if
          cond ssParameterIsFailed 0x0001 /not
          cond ssNpcIsDown 0x0096 /not,and
        then
          ssMoviePlay #10
          ssVarSet #5 0x0003
        endif
      endif
      if
        cond ssVarIsEqual 0x0005 0x0000
      then
        ssVarSet 0x8002 #3
        ssScriptEnable #1
        ssVarSet #5 0x0003
      endif
    endif
    end
  endevent
  event 30 0x000A
    ssGabeAddAmmo #5 0x0001
    ssNpcSetAwareness 0x0096 #0
    ssGobjDamage 0x0096 0x029A
    ssNpcDisable 0x0096
    ssNpcActivateImmediate 0x0096
    ssVarSet 0x8006 #1
    ssNpcMoveNormal 0x008E
    ssTimerSet #6 0x000F
    if
      cond ssNpcIsDown 0x008A /not
    then
      ssNpcTeleportToPoint 0x008A #24
      ssNpcForcePath 0x008A #11
    endif
    end
  endevent
  event 3 0x0034
    if
      cond ssObjectiveIsCompleted 0x0004 /not
    then
      ssObjectiveFailed #4
    endif
    end
  endevent
  event 8 0x0006
    if
      cond ssParameterIsFailed 0x0001 /not
    then
      ssObjectiveCompleted #4
    endif
    ssScriptDisable #8
    end
  endevent
  leftover 0x19F5026C
endscript

script DISTRACTION
  flags 0x01FF0401
  data 0x0008 0x0009 0x009D 0x009E
  timers 0
  timerpad 0x424F
  start event 5 +7
  event 1 0x0000
    ssGobjShow 0x8400
    ssTimerSet #0 0x0028
    end
  endevent
  event 16 0x0000
    ssNpcRun 0x008D #1
    ssNpcRun 0x008F #1
    ssNpcRun 0x0093 #1
    ssNpcDestinationPoint 0x008D #6
    ssNpcDestinationPoint 0x008F #8
    end
  endevent
  event 8 0x0000
    ssGobjEnable 0x00FE
    ssXAPlayGobj 0x00BA 0x008D
    end
  endevent
  event 5 0x00BA
    ssXAPlayGobj 0x00D8 0x008D
    ssNpcRun 0x008D #1
    ssNpcRun 0x008F #1
    ssNpcRun 0x0093 #1
    ssNpcDestinationPoint 0x008D #6
    ssNpcDestinationPoint 0x008F #8
    ssNpcForcePath 0x0093 #12
    end
  endevent
  event 9 0x0093
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcForcePath 0x0093 #12
    endif
    end
  endevent
  event 21 0x00FE
    ssGobjDamage 0x00FE 0x0BB8
    ssGobjHide #8
    ssGobjHide #9
    ssGobjMessage #101 0x0010
    end
  endevent
  event 9 0x008F
    if
      cond ssDATAIsEqual 0x0008
    then
    endif
    end
  endevent
  event 3 0x004F
    ssBoxDisable #79
    ssObjectiveCompleted #5
    end
  endevent
  leftover 0x00000000
endscript

script TARMAC
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssBoxDisable #31
    if
      cond ssHARD 0x0000
    then
      ssNpcRun 0x00A7 #1
    else
      ssNpcRun 0x00A7 #0
    endif
    ssGobjEnable #71
    end
  endevent
  event 33 0x0047
    ssXAPlayGobj #35 0x00A7
    end
  endevent
  event 18 0x0047
    ssXAStop #0
    end
  endevent
  event 5 0x0023
    ssGobjDisable #71
    if
      cond ssHARD 0x0000
    then
      ssNpcDestinationPoint 0x00A7 #6
    else
      ssNpcDestinationPoint 0x00A7 #1
    endif
    ssNpcDestinationPoint 0x0092 #1
    end
  endevent
  event 9 0x00A7
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcCrouch 0x00A7 #1
      ssNpcForcePath 0x00A7 #6
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcDisable 0x00A7
      ssGobjEnable #99
      ssObjectiveFailed #7
    endif
    end
  endevent
  event 40 0x00A7
    ssBoxEnable #31
    end
  endevent
  event 3 0x001F
    ssGobjEnable #61
    end
  endevent
  event 33 0x003D
    ssGabeTeleport 0x00EA #50
    ssXAPlay #10
    ssTimerSet #0 0x0078
    end
  endevent
  event 18 0x003D
    ssXAStop #0
    end
  endevent
  event 8 0x0000
    ssGobjEnable #99
    ssGobjMessage #10 0x0012
    ssGobjSetActivationDist #99
    ssGobjSetActivationDist #121
    ssGobjSetActivationDist #10
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00A7
    then
      if
        cond ssNpcIsDown 0x0092 /not
      then
        ssScriptEnable #1
      endif
    endif
    end
  endevent
  event 5 0x000A
    if
      cond ssHARD 0x0000
    then
      ssCheatEnable #18
      ssXAPlay 0x010B
    else
      ssGobjEnable #116
    endif
    end
  endevent
  event 5 0x010B
    ssGobjEnable #116
    end
  endevent
  tail 0xFF00
  leftover 0x003DE108
endscript

script ACTIVATION
  flags 0x01FF2F01
  data 0x0075 0x0073 0x0078 0x007C 0x007D 0x007E 0x007F 0x0080 0x0081 0x0082 0x0083 0x0084 0x0085 0x0086 0x0087 0x0088 0x0089 0x008A 0x008B 0x008C 0x008D 0x008E 0x008F 0x0090 0x0091 0x0092 0x0093 0x00A5 0x00A8 0x00A6 0x00CD 0x00A9 0x0096 0x00A7 0x0006 0x0007 0x009B 0x009C 0x00FF 0x0008 0x0009 0x009D 0x009E 0x0003 0x0004 0x009A 0x0099 0x0000
  timers 0
  timerpad 0x424F
  start 0x674
  event 1 0x0000
    ssGobjHide 0x8427
    ssNpcStop 0x008E
    ssNpcStop 0x008A
    ssNpcStop 0x00A9
    ssNpcStop 0x0096
    ssNpcStop 0x0083
    ssNpcStop 0x0082
    ssNpcStop 0x0090
    ssNpcDisable 0x9B00
    ssNpcDisable 0x871B
    ssNpcDisable #102
    ssNpcDisable #118
    ssNpcDisable #119
    ssNpcDisable 0x0095
    ssNpcDisable 0x0094
    ssGobjSetActivationDist #3
    ssGobjSetActivationDist #4
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjDamage 0x0094 0x03E8
      ssGobjDamage 0x0095 0x03E8
      ssGobjDamage 0x0089 0x03E8
    else
      ssGobjDamage #125 0x03E8
      ssGobjDamage #126 0x03E8
      ssGobjDamage 0x0089 0x03E8
    endif
    ssGobjHide 0x8522
    end
  endevent
  event 16 0x0000
    ssGobjSetActivationDist #3
    ssGobjSetActivationDist #4
    ssGobjHide 0x8522
    if
      cond ssObjectiveIsCompleted 0x0000
    then
      ssNpcTeleportToPoint #125 0x0004
      ssNpcTeleportToPoint #126 0x000D
    endif
    ssTimerSet #0 0x0014
    ssNpcSetAwareness #125 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssGobjChangeData 0x00FC #3
      ssGobjShow 0x8522
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetAwareness #125 0x0003
    end
  endevent
  event 3 0x0000
    ssNpcDisable #125
    ssNpcDisable #126
    ssNpcDisable 0x0094
    ssNpcDisable 0x0095
    ssNpcDisable 0x00A5
    ssNpcEnable #123
    end
  endevent
  event 3 0x0001
    ssNpcDisable #123
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssNpcEnable 0x0094
      ssNpcEnable 0x0095
      ssNpcEnable #125
      ssNpcEnable #126
      ssGobjDamage 0x00A5 0x03E8
    endif
    ssNpcEnable 0x00A5
    end
  endevent
  event 3 0x0002
    ssNpcEnable 0x0094
    ssNpcEnable 0x0095
    ssNpcEnable #125
    ssNpcEnable #126
    end
  endevent
  event 3 0x0003
    ssNpcEnable 0x0094
    ssNpcEnable 0x0095
    ssNpcDisable #125
    ssNpcDisable #126
    end
  endevent
  event 3 0x0004
    ssNpcDisable 0x0082
    ssNpcDisable 0x0083
    if
      cond ssObjectiveIsCompleted 0x0002
      cond ssObjectiveIsCompleted 0x0003 /and
    then
      ssNpcEnable #124
    endif
    end
  endevent
  event 3 0x0005
    ssNpcDisable 0x0081
    ssGobjDamage 0x0081 0x03E8
    ssNpcDisable #124
    ssNpcDisable #102
    ssNpcDisable 0x00A8
    ssNpcDisable 0x00A6
    ssNpcEnable 0x0082
    ssNpcEnable 0x0083
    end
  endevent
  event 3 0x0006
    ssNpcEnable 0x0082
    ssNpcEnable 0x0083
    end
  endevent
  event 3 0x0007
    ssNpcDisable #127
    ssNpcDisable 0x0080
    if
      cond ssVarIsEqual 0x8001 0x0000
    then
      ssNpcEnable 0x00A8
      ssNpcEnable 0x00A6
    else
      ssNpcEnable 0x0082
      ssNpcEnable 0x0083
    endif
    ssNpcEnable 0x0081
    end
  endevent
  event 3 0x001A
    ssNpcDisable 0x00A8
    ssNpcDisable 0x00A6
    ssNpcEnable #127
    ssNpcEnable 0x0080
    end
  endevent
  event 3 0x0008
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcEnable 0x0084
    endif
    ssNpcEnable 0x0085
    ssNpcEnable 0x0086
    end
  endevent
  event 3 0x0009
    ssNpcDisable 0x00A8
    ssNpcDisable 0x00A6
    ssNpcDisable 0x0081
    ssGobjDamage 0x0081 0x03E8
    ssNpcDisable 0x0084
    ssNpcDisable 0x0085
    ssNpcDisable 0x0086
    end
  endevent
  event 3 0x000A
    ssNpcDisable 0x0082
    ssNpcDisable 0x0083
    ssNpcEnable 0x0087
    ssNpcEnable 0x0088
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssNpcEnable 0x008B
      ssNpcEnable 0x008C
    endif
    end
  endevent
  event 3 0x000B
    ssNpcDisable 0x008B
    ssNpcDisable 0x008C
    ssNpcDisable 0x0087
    ssNpcDisable 0x0088
    ssNpcDisable 0x0089
    ssNpcEnable 0x0082
    ssNpcEnable 0x0083
    end
  endevent
  event 3 0x0050
    ssGobjEnable 0x00FC
    ssGobjChangeData 0x00FC #5
    ssGobjShow 0x842B
    ssGobjRadarBlink 0x00FC #1
    end
  endevent
  event 3 0x000C
    ssNpcDisable 0x0084
    ssNpcDisable 0x0085
    ssNpcDisable 0x0086
    ssNpcDisable 0x0087
    ssNpcDisable 0x0088
    ssNpcDisable 0x008B
    ssNpcDisable 0x008C
    ssNpcEnable 0x008A
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcEnable 0x00A9
      ssNpcEnable 0x0096
    endif
    end
  endevent
  event 3 0x000D
    ssNpcDisable 0x008A
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcDisable 0x0096
      ssNpcEnable 0x0084
    endif
    ssNpcEnable 0x0087
    ssNpcEnable 0x0088
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssNpcEnable 0x008B
      ssNpcEnable 0x008C
    endif
    ssGobjChangeData 0x00FC #3
    if
      cond ssVarIsEqual 0x8008 0x0001
    then
      ssGobjShow 0x8522
    endif
    end
  endevent
  event 3 0x000E
    ssNpcDisable 0x0090
    ssNpcDisable 0x0091
    ssNpcEnable 0x008D
    ssNpcEnable 0x0093
    ssNpcEnable 0x008F
    ssGobjShow 0x00FF
    ssGobjShow 0x00FE
    end
  endevent
  event 3 0x000F
    ssNpcDisable 0x0093
    ssNpcDisable 0x008D
    ssNpcDisable 0x008F
    ssNpcEnable 0x0090
    ssNpcEnable 0x0091
    ssGobjHide 0x00FA
    ssGobjHide 0x00FB
    ssGobjHide 0x00FC
    ssGobjHide 0x00FD
    ssGobjHide 0x00FF
    end
  endevent
  event 3 0x0010
    ssNpcDisable 0x0093
    ssNpcDisable 0x008D
    ssNpcDisable 0x008F
    end
  endevent
  event 3 0x0011
    ssNpcDisable 0x00A9
    ssNpcDisable 0x0096
    ssNpcDisable 0x0089
    ssNpcDisable 0x008A
    ssNpcEnable 0x0093
    ssNpcEnable 0x008D
    ssNpcEnable 0x008F
    end
  endevent
  event 3 0x0012
    ssNpcEnable #127
    ssNpcEnable 0x0080
    if
      cond ssVarIsEqual 0x8007 0x0001
    then
      ssGobjLookAt #127 0x00FD
    endif
    end
  endevent
  event 3 0x0013
    ssNpcDisable #127
    ssNpcDisable 0x0080
    end
  endevent
  event 3 0x0014
    ssNpcDisable 0x0089
    ssNpcEnable 0x008E
    end
  endevent
  event 3 0x0015
    ssNpcDisable 0x008E
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcEnable 0x0089
    endif
    end
  endevent
  event 3 0x0016
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcDisable 0x0086
      ssNpcEnable 0x0089
    endif
    end
  endevent
  event 3 0x0017
    ssNpcDisable 0x0089
    ssNpcEnable 0x0086
    end
  endevent
  event 3 0x0018
    ssNpcEnable 0x0092
    ssNpcEnable 0x00A7
    ssGobjHide 0x00FA
    ssGobjHide 0x00FB
    ssGobjHide 0x00FC
    ssGobjHide 0x00FD
    ssGobjHide 0x00FE
    ssGobjHide 0x00FF
    end
  endevent
  event 3 0x0019
    ssNpcDisable 0x0092
    ssNpcDisable 0x00A7
    ssGobjShow 0x00FE
    end
  endevent
  leftover 0x00000000
endscript

script TOWER
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4543
  start events +16
  event 1 0x0000
    ssNpcForcePath 0x0090 #7
    ssBoxDisable #36
    end
  endevent
  event 17 0x0090
    if
      cond ssNpcIsIncapacitated 0x0091 /not
    then
      ssXAPlayGobj #36 0x0091
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsIncapacitated 0x0090
      cond ssNpcIsIncapacitated 0x0091 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssBoxEnable #36
    endif
    end
  endevent
  event 5 0x0024
    ssNpcDestinationPoint 0x0091 #1
    end
  endevent
  event 3 0x0037
    if
      cond ssNpcIsIncapacitated 0x0090
      cond ssNpcIsIncapacitated 0x0091 /not,and
    then
      ssVarSet 0x8002 #1
      ssScriptEnable #1
    endif
    end
  endevent
  event 10 0x00A1
    ssBoxDisable #36
    ssGobjEnable #69
    end
  endevent
  event 33 0x0045
    ssNpcSetAwareness #119 0x0000
    ssNpcActivateImmediate #119
    ssScriptEnable #3
    ssModelOp #4 0x0077
    ssNpcRun #119 0x0000
    ssNpcCrouch #119 0x0000
    ssNpcForcePath #119 0x0002
    ssGabeTeleport 0x00AC #10
    ssXAPlay #16
    ssTimerSet #0 0x0140
    end
  endevent
  event 18 0x0045
    ssXAStop #0
    end
  endevent
  event 5 0x0010
    ssGobjDisable #69
    ssTimerSet #0 0x0000
    end
  endevent
  event 34 0x0045
    ssModelOp #5 0x0076
    ssObjectiveCompleted #6
    end
  endevent
  event 8 0x0000
    ssNpcCASAction #119 0x008B
    end
  endevent
  leftover 0xCA05FF00
endscript

script SWAPPING_NPCS
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +1
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssModelOp #1 0x00A8
    else
      ssModelOp #1 0x00CD
    endif
    end
  endevent
  event 3 0x0004
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssModelOp #3 0x00A8
      ssModelOp #2 0x00CD
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 32 0x00CD
    ssNpcEnable 0x00CD
    end
  endevent
  event 3 0x0005
    ssNpcDisable 0x00CD
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssModelOp #3 0x00CD
      ssModelOp #2 0x00A8
      ssVarSet #0 0x0000
    endif
    end
  endevent
  event 32 0x00A8
    end
  endevent
  leftover 0x0005FE0B
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssXARadio #8 0x0001
    end
  endevent
  event 18 0x003B
    ssXAStop #0
    end
  endevent
  event 5 0x0008
    ssGobjDisable #59
    ssVarSet 0x8004 #1
    ssGabeAddAmmo #19 0x0001
    ssScriptDisable #14
    end
  endevent
  tail 0x6E6F
  leftover 0x20796D20
endscript

script LEVEL
  flags 0x01000F01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4542
  start event 23 +24
  event 1 0x0000
    ssModelOp #0 0x0002
    ssModelOp #1 0x00A8
    ssModelOp #1 0x008E
    ssGobjDisable #99
    ssScriptEnable #11
    ssScriptEnable #4
    ssScriptEnable #2
    ssGobjEnable #59
    ssScriptEnable #14
    ssScriptEnable #13
    ssGobjSetActivationDist 0x00E2
    ssGobjSetActivationDist #5
    ssGobjRadarBlink 0x00FC #1
    ssVarSet #4 0x0001
    ssVarSet #11 0x0001
    ssNpcCASAction #117 0x005A
    ssNpcCASAction #118 0x005A
    ssNpcCASAction #119 0x005A
    ssNpcCASAction #115 0x005A
    ssGobjEnable 0x0102
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0002
    ssModelOp #1 0x008E
    ssGobjRadarBlink 0x00FC #1
    ssNpcCASAction #117 0x005A
    ssNpcCASAction #118 0x005A
    ssNpcCASAction #119 0x005A
    ssNpcCASAction #115 0x005A
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssNpcSetAwareness 0x0096 #0
      ssNpcCASAction 0x0096 0x0078
    endif
    end
  endevent
  event 21 0x0071
    ssGobjMessage 0x0102 #16
    end
  endevent
  event 21 0x0072
    ssGobjMessage #0 0x0010
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssXAPlayGobj #6 0x0091
      ssVarSet #12 0x0001
    endif
    end
  endevent
  event 10 0x0068
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssVarSet #11 0x0001
    else
      ssVarSet #11 0x0000
      ssGobjMessage 0x0102 #17
      ssGobjMessage #0 0x0011
    endif
    end
  endevent
  event 3 0x0020
    ssGobjMessage 0x0102 #17
    end
  endevent
  event 3 0x0021
    ssGobjMessage 0x0102 #16
    end
  endevent
  event 37 0x0011
    ssGobjUseTerrainModel #99 0x0011
    ssGobjShow #99
    end
  endevent
  event 38 0x0011
    ssGobjHide #99
    ssGobjDisable #99
    ssGobjMessage #99 0x001B
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssScriptEnable #5
    end
  endevent
  event 3 0x002E
    ssBoxDisable #46
    ssScriptEnable #7
    end
  endevent
  event 3 0x002F
    ssBoxDisable #47
    ssScriptEnable #8
    end
  endevent
  event 10 0x00A0
    ssScriptEnable #9
    end
  endevent
  event 3 0x0037
    ssBoxDisable #55
    ssScriptEnable #12
    end
  endevent
  event 3 0x0032
    if
      cond ssObjectiveIsCompleted 0x0002
      cond ssObjectiveIsCompleted 0x0003 /and
      cond ssObjectiveIsCompleted 0x0004 /and
      cond ssObjectiveIsCompleted 0x0006 /and
    then
      ssVarSet #9 0x0001
      ssScriptEnable #10
      ssBoxDisable #50
    endif
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarSet #9 0x0001
      ssGobjEnable #70
    endif
    end
  endevent
  event 33 0x0046
    ssXAPlayGobj #37 0x00A7
    ssNpcRadio 0x00A7 #1
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssNpcRadio 0x00A7 #0
    end
  endevent
  event 18 0x0046
    ssXAStop #0
    end
  endevent
  event 5 0x0025
    ssTimerSet #0 0x0001
    ssGobjDisable #70
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssXAPlay #84
    end
  endevent
  event 3 0x0038
    ssBoxDisable #56
    ssXAPlay #84
    end
  endevent
  event 3 0x0039
    ssBoxDisable #57
    ssXAPlay #84
    end
  endevent
  event 3 0x004A
    ssParameterFailed #1
    ssScriptEnable #1
    end
  endevent
  event 3 0x003B
    if
      cond ssObjectiveIsCompleted 0x0003 /not
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssXARadio #40 0x0002
      ssVarSet #10 0x0001
    endif
    if
      cond ssObjectiveIsCompleted 0x0002 /not
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssVarSet #10 0x0001
      if
        cond ssObjectiveIsCompleted 0x0000
      then
        ssXARadio #47 0x0002
      else
        ssXARadio #32 0x0002
      endif
    endif
    if
      cond ssObjectiveIsCompleted 0x0002
      cond ssObjectiveIsCompleted 0x0000 /and
      cond ssObjectiveIsCompleted 0x0003 /and
    then
      ssBoxDisable #59
      ssScriptDisable #7
      ssCheckpoint #0
    endif
    end
  endevent
  event 3 0x001D
    ssXAStop #0
    end
  endevent
  event 3 0x000F
    ssXAStop #0
    end
  endevent
  event 40 0x00A6
    ssScriptEnable #1
    end
  endevent
  event 40 0x00A8
    ssScriptEnable #1
    end
  endevent
  leftover 0x52544E4F
endscript
