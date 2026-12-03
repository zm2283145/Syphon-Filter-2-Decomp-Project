; SCRIPT/LABS1.SS: 18 level scripts (format: docs/LEVEL_SCRIPTS.md)

script DAMNIT
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssVarSetRandom #0 0x0005
    ssVarInc #0
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXAPlay 0x01FE
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXAPlay 0x01E7
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXAPlay 0x01FF
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXAPlay 0x01B5
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXAPlay 0x01E8
    endif
    ssScriptDisable #0
    end
  endevent
  leftover 0x17000000
endscript

script BUSTED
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
      ssXAPlay 0x0105
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x010D
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x017F
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0162
    endif
    end
  endevent
  event 5 0x0141
    ssGobjMessage 0x0142 #18
    ssScriptDisable #1
    end
  endevent
  event 5 0x0105
    ssGobjMessage 0x0142 #18
    ssScriptDisable #1
    end
  endevent
  event 5 0x010D
    ssGobjMessage 0x0142 #18
    ssScriptDisable #1
    end
  endevent
  event 5 0x017F
    ssGobjMessage 0x0142 #18
    ssScriptDisable #1
    end
  endevent
  event 5 0x0162
    ssGobjMessage 0x0142 #18
    ssScriptDisable #1
    end
  endevent
  leftover 0x27520105
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00040501
  data 0x007C 0x007D 0x007F 0x0080 0x0000 0x0000
  start event 0 +78
  event 1 0x0000
    ssVarSetInfo #4 0x0000
    if
      cond ssWeaponIsEqual 0x0004 0x0000
    then
      ssNpcChangeWeapon 0x8400 #0
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0001
    then
      ssNpcChangeWeapon 0x8400 #1
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0002
    then
      ssNpcChangeWeapon 0x8400 #2
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0003
    then
      ssNpcChangeWeapon 0x8400 #3
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0004
    then
      ssNpcChangeWeapon 0x8400 #4
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0005
    then
      ssNpcChangeWeapon 0x8400 #5
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0006
    then
      ssNpcChangeWeapon 0x8400 #6
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0007
    then
      ssNpcChangeWeapon 0x8400 #7
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0008
    then
      ssNpcChangeWeapon 0x8400 #8
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0009
    then
      ssNpcChangeWeapon 0x8400 #9
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000A
    then
      ssNpcChangeWeapon 0x8400 #10
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000B
    then
      ssNpcChangeWeapon 0x8400 #11
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000C
    then
      ssNpcChangeWeapon 0x8400 #12
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000D
    then
      ssNpcChangeWeapon 0x8400 #13
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000E
    then
      ssNpcChangeWeapon 0x8400 #14
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x000F
    then
      ssNpcChangeWeapon 0x8400 #15
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0010
    then
      ssNpcChangeWeapon 0x8400 #16
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0011
    then
      ssNpcChangeWeapon 0x8400 #17
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0012
    then
      ssNpcChangeWeapon 0x8400 #18
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0013
    then
      ssNpcChangeWeapon 0x8400 #19
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0014
    then
      ssNpcChangeWeapon 0x8400 #20
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0015
    then
      ssNpcChangeWeapon 0x8400 #21
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0016
    then
      ssNpcChangeWeapon 0x8400 #22
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0017
    then
      ssNpcChangeWeapon 0x8400 #23
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0018
    then
      ssNpcChangeWeapon 0x8400 #24
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0019
    then
      ssNpcChangeWeapon 0x8400 #25
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x001A
    then
      ssNpcChangeWeapon 0x8400 #26
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x001B
    then
      ssNpcChangeWeapon 0x8400 #27
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x001C
    then
      ssNpcChangeWeapon 0x8400 #28
    endif
    if
      cond ssWeaponIsEqual 0x0004 0x0020
    then
      ssNpcChangeWeapon 0x8400 #32
    endif
    ssScriptDisable #2
    end
  endevent
  tail 0xFE07
  leftover 0xA4000005
endscript

script TRACKING_ELSA
  flags 0x03000101
  data 0x0000 0x0000
  timers 0 0 0
  timerpad 0x4F4F
  start events +16
  event 1 0x0000
    ssNpcTeleportToPoint #111 0x0016
    ssNpcTeleportToPoint 0x00DB #15
    ssNpcStop #111
    ssNpcStop 0x00DB
    ssGobjLookAt #111 0x00DB
    ssGobjLookAt 0x00DB 0x006F
    end
  endevent
  event 3 0x0028
    ssGobjEnable #113
    ssBoxDisable #40
    end
  endevent
  event 33 0x0071
    ssXAPlay #4
    ssTimerSet #0 0x00DC
    end
  endevent
  event 34 0x0071
    ssXAStop #0
    ssNpcTeleportToPoint #111 0x0026
    ssGobjHide 0x014E
    ssGobjShow 0x00EE
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0032
    end
  endevent
  event 8 0x0002
    ssNpcDestinationPoint 0x00DB #17
    end
  endevent
  event 8 0x0000
    ssNpcDestinationPoint #111 0x001C
    ssTimerSet #1 0x00FA
    end
  endevent
  event 8 0x0001
    ssNpcDestinationPoint #111 0x001F
    ssGobjLookAt #111 0x014E
    ssGobjLookAt 0x00DB #34
    end
  endevent
  event 9 0x006F
    if
      cond ssDATAIsEqual 0x001C
    then
      ssNpcStop #111
    endif
    if
      cond ssDATAIsEqual 0x001F
    then
      ssGobjMessage 0x014E #18
      ssNpcForcePath #111 0x0021
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssGobjMessage 0x014E #18
      ssNpcForcePath #111 0x0026
    endif
    if
      cond ssDATAIsEqual 0x0026
    then
      ssGobjLookAt #111 0x0072
      ssNpcStop #111
    endif
    end
  endevent
  event 3 0x0001
    if
      cond ssNpcIsDown 0x00DB /not
    then
      ssBoxDisable #1
      ssGobjLookAt 0x00DB 0x0108
      ssXAPlayGobj 0x01A9 0x00DB
      ssNpcRun 0x00DB #1
      ssNpcDestinationPoint 0x00DB #21
    endif
    end
  endevent
  event 13 0x00DB
    ssBoxEnable #64
    ssBoxDisable #1
    ssXAStop #0
    end
  endevent
  event 9 0x00DB
    if
      cond ssDATAIsEqual 0x0011
    then
      ssNpcStop 0x00DB
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssBoxDisable #64
      ssGobjMessage 0x00EE #18
      ssNpcForcePath 0x00DB #22
      ssGobjMessage 0x0142 #18
      ssNpcForcePath 0x00DB #23
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssGobjMessage 0x00EE #18
      ssVarSet #0 0x0001
      ssNpcSetAwareness #111 0x0002
      ssBoxDisable 0x00DA
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcSurrender 0x00DB #1
    endif
    end
  endevent
  event 3 0x00DA
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssNpcIsDown 0x00DB /and
    then
      ssGobjEnable #114
    else
      ssNpcDisable 0x00DB
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  tail 0xFF00
  leftover 0x00DBCD06
endscript

script SURGERY
  flags 0x04030501
  data 0x006F 0x00DB 0x014F 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 5 +20
  event 16 0x0000
    ssGobjEnable #53
    end
  endevent
  event 3 0x00D8
    ssNpcSetVisibilityDistances #32 0x0020
    ssNpcSetAwareness 0x8300 #0
    ssNpcEnable 0x00DB
    ssTimerSet #0 0x001E
    ssNpcForcePath #111 0x0001
    ssNpcForcePath 0x00DB #1
    ssNpcForcePath 0x014F #1
    ssBoxDisable 0x00D8
    end
  endevent
  event 8 0x0000
    ssGobjLookAt #111 0x00DB
    ssGobjLookAt 0x00DB 0x006F
    end
  endevent
  event 3 0x00D3
    ssGobjEnable #53
    ssBoxDisable 0x00D3
    end
  endevent
  event 33 0x0035
    ssGabeTeleport #54 0x0006
    ssVarSet #4 0x0001
    ssTimerSet #1 0x0014
    ssBoxDisable 0x00AE
    ssGobjHide 0x0089
    ssGobjHide 0x0095
    ssGobjShow 0x008F
    ssGobjShow 0x009B
    ssNpcTeleportToPoint #111 0x0000
    end
  endevent
  event 34 0x0035
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssGabeTeleport #54 0x0006
    endif
    ssXAStop #0
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssTimerSet #3 0x0000
    ssNpcTeleportToPoint #111 0x0016
    ssNpcTeleportToPoint 0x00DB #15
    ssNpcForcePath 0x014F #11
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcSetAwareness 0x8300 #3
    ssObjectiveAdd #7 0x0001
    ssParameterAdd #2
    ssObjectiveCompleted #6
    end
  endevent
  event 8 0x0001
    ssXAPlay #2
    ssTimerSet #2 0x026C
    end
  endevent
  event 8 0x0002
    ssNpcForcePath #111 0x0016
    ssTimerSet #3 0x001E
    end
  endevent
  event 8 0x0003
    ssNpcForcePath 0x00DB #15
    end
  endevent
  event 14 0x014F
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssGobjMessage 0x0142 #18
      ssNpcForcePath 0x014F #9
      ssNpcSetAwareness 0x014F #2
    endif
    end
  endevent
  event 3 0x005B
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssGobjMessage 0x0142 #18
      ssNpcForcePath 0x014F #9
      ssNpcSetAwareness 0x014F #2
    endif
    end
  endevent
  event 13 0x014F
    ssBoxDisable #91
    ssXARadio #50 0x0000
    end
  endevent
  event 5 0x0032
    ssScriptEnable #3
    ssScriptDisable #4
    end
  endevent
  event 14 0x006F
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssGobjMessage 0x0142 #18
      ssNpcRun #111 0x0001
      ssNpcForcePath #111 0x0016
    endif
    end
  endevent
  event 14 0x00DB
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssGobjMessage 0x0142 #18
      ssNpcRun 0x00DB #1
      ssNpcForcePath 0x00DB #15
    endif
    end
  endevent
  event 9 0x006F
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #111
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssNpcStop #111
    endif
    end
  endevent
  event 9 0x00DB
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x00DB
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcStop 0x00DB
    endif
    end
  endevent
  event 9 0x014F
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x014F
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcStop 0x014F
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssNpcSurrender 0x014F #1
    endif
    end
  endevent
  leftover 0xC806FF00
endscript

script CHANCES_CALL
  flags 0x02000101
  data 0x0000 0x0000
  timers 0 0
  start event 1 +5
  event 1 0x0000
    ssBoxDisable #76
    ssBoxEnable #23
    ssTimerSet #0 0x0014
    ssNpcCrouch #92 0x0000
    end
  endevent
  event 8 0x0000
    ssXAPlay 0x01B8
    ssTimerSet #1 0x0104
    ssGobjEnable #97
    end
  endevent
  event 33 0x0061
    ssGabeTeleport #103 0x000A
    ssNpcActivateImmediate 0x0080
    ssModelOp #4 0x0080
    ssScriptEnable #2
    ssXAPlay #15
    ssNpcForcePath 0x0080 #2
    ssNpcWalk 0x0080 #1
    ssNpcDestinationPoint #92 0x0004
    ssGobjLookAt #92 0x0080
    end
  endevent
  event 9 0x005C
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcStop #92
    endif
    end
  endevent
  event 9 0x0080
    ssNpcStop 0x0080
    end
  endevent
  event 8 0x0001
    ssVarSet #0 0x0001
    ssGobjMessage #89 0x0012
    end
  endevent
  event 18 0x0061
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssTimerSet #1 0x0000
      ssGobjMessage #89 0x0012
    endif
    end
  endevent
  event 34 0x0061
    ssXAStop #0
    ssParameterRemove #3
    ssBoxEnable #67
    ssGobjSetDisableNever #92 0x0000
    ssNpcDisable #92
    ssModelOp #5 0x007D
    ssModelOp #3 0x005C
    ssModelOp #2 0x006F
    ssVarSet 0x8000 #2
    ssObjectiveCompleted #5
    end
  endevent
  event 32 0x006F
    ssNpcEnable #111
    ssScriptDisable #5
    end
  endevent
  leftover 0x0080C905
endscript

script LAB_MASSACRE
  flags 0x01030601
  data 0x0126 0x0127 0x0128 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 8 +12
  event 1 0x0000
    ssNpcEnable 0x8300
    ssNpcStop 0x0126
    ssNpcEnable #92
    end
  endevent
  event 16 0x0000
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x002F
    ssBoxDisable #47
    ssDo #0
    end
  endevent
  event 13 0x0127
    if
      cond ssNpcIsAlive 0x0128
    then
      ssDo #0
    endif
    end
  endevent
  event 13 0x0128
    if
      cond ssNpcIsAlive 0x0127
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssVarSet #5 0x0063
      ssBoxDisable #47
      ssGobjLookAt 0x0127 0x0108
      ssGobjLookAt 0x0128 0x0108
      ssNpcSetAwareness 0x8300 #2
      ssTimerSet #0 0x04B0
      ssXAPlay 0x016D
      ssNpcForcePath 0x0126 #5
      ssNpcForcePath 0x0127 #11
      ssNpcForcePath 0x0128 #41
    endif
    end
  endevent
  event 8 0x0000
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 9 0x0126
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcStop 0x0126
      ssNpcCrouch 0x0126 #1
    endif
    end
  endevent
  event 9 0x0127
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x0127
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssVarSet #3 0x0001
      ssNpcStop 0x0127
      ssNpcSurrender 0x0127 #1
    endif
    end
  endevent
  event 9 0x0128
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcStop 0x0128
    endif
    if
      cond ssDATAIsEqual 0x0029
    then
      ssVarSet #4 0x0001
      ssNpcStop 0x0128
      ssNpcSurrender 0x0128 #1
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x0126 /not
      cond ssNpcIsAlive 0x0127 /not,and
      cond ssNpcIsAlive 0x0128 /not,and
    then
      ssTimerSet #0 0x0000
      ssScriptEnable #5
      ssScriptDisable #6
    endif
    end
  endevent
  leftover 0xFF002880
endscript

script MAIN_CELL_SCRIPT
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssBoxEnable 0x00A1
    ssBoxEnable 0x00A2
    ssBoxEnable 0x00A3
    ssBoxEnable 0x00A4
    ssNpcEnable 0x0123
    ssNpcStop 0x0123
    ssTimerSet #0 0x006E
    ssGobjEnable #51
    end
  endevent
  event 33 0x0033
    ssGabeTeleport #126 0x0011
    end
  endevent
  event 34 0x0033
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssTimerSet #0 0x0000
    ssXAStop #0
    ssParameterAdd #4
    end
  endevent
  event 8 0x0000
    ssXAPlay #70
    ssNpcCrouch 0x0109 #0
    ssNpcSetAwareness 0x0109 #0
    ssNpcForcePath 0x0109 #3
    ssNpcForcePath 0x010E #2
    end
  endevent
  event 5 0x0046
    ssNpcSetAwareness 0x0109 #0
    ssNpcMoveNormal 0x0123
    ssNpcMoveNormal 0x010E
    end
  endevent
  leftover 0x19430109
endscript

script DATA_FIGHT
  flags 0x05050901
  data 0x011B 0x0119 0x011D 0x011A 0x0118 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 11
  event 1 0x0000
    ssBoxEnable #9
    ssGobjMessage 0x0142 #17
    ssVarSet #8 0x0001
    ssGabeForceWalk #0
    ssBoxDisable #88
    ssBoxDisable #48
    ssGobjEnable #16
    end
  endevent
  event 33 0x0010
    ssNpcEnable 0x8300
    ssNpcStop 0x8300
    ssGabeTeleport #22 0x002F
    ssXARadio #23 0x0001
    ssTimerSet #2 0x00E9
    end
  endevent
  event 8 0x0002
    ssNpcSetVisibilityDistances 0x1900 0x1900
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetAwareness 0x8203 #2
    ssNpcEnable 0x8300
    ssNpcRun 0x8300 #1
    ssNpcRun 0x8203 #1
    ssNpcForcePath 0x0119 #10
    ssNpcForcePath 0x011B #6
    ssNpcForcePath 0x011D #13
    ssBoxEnable #35
    end
  endevent
  event 18 0x0010
    ssTimerSet #2 0x0000
    ssGobjDamage 0x00A7 0x03E8
    ssGobjDamage 0x00A7 0x03E8
    ssNpcTeleportToPoint 0x0119 #10
    ssNpcTeleportToPoint 0x011B #6
    ssNpcTeleportToPoint 0x011D #13
    ssNpcSetFireMode 0x011D #3
    ssNpcSetTarget 0x8300 0x0108
    ssNpcSetHeadShot 0x0119 #1
    ssNpcForcePath 0x011B #13
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x011D #1
    endif
    end
  endevent
  event 34 0x0010
    ssXAStop #0
    ssObjectiveAdd #6 0x0001
    ssObjectiveCompleted #4
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssGobjMessage 0x0142 #17
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssGobjMessage 0x0142 #16
    endif
    ssGabeForceWalk #0
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode 0x8300 #0
    ssNpcSetFireMode 0x8203 #0
    ssGobjLookAt 0x8300 0x0108
    end
  endevent
  event 13 0x011B
    ssVarInc #5
    ssTimerSet #4 0x0014
    end
  endevent
  event 8 0x0004
    ssNpcDisable 0x011B
    ssNpcEnable 0x0118
    ssNpcForcePath 0x0118 #17
    end
  endevent
  event 13 0x0119
    ssNpcEnable 0x011A
    ssNpcForcePath 0x011A #15
    ssVarInc #5
    end
  endevent
  event 13 0x011D
    ssVarInc #5
    end
  endevent
  event 13 0x0118
    ssVarInc #5
    end
  endevent
  event 13 0x011A
    ssVarInc #5
    end
  endevent
  event 9 0x0118
    ssNpcMoveNormal 0x0118
    ssNpcSetTarget 0x0118 0x0108
    end
  endevent
  event 9 0x0119
    ssNpcSetHeadShot 0x0119 #1
    ssNpcSetTarget 0x0119 0x0108
    end
  endevent
  event 9 0x011A
    ssNpcSetHeadShot 0x011A #1
    ssNpcMoveNormal 0x011A
    ssNpcSetTarget 0x011A 0x0108
    end
  endevent
  event 9 0x011B
    if
      cond ssDATAIsEqual 0x0006
    then
      if
        cond ssNpcIsAlive 0x00A7
      then
        ssNpcSetTarget 0x011B 0x00A7
        ssNpcSetHeadShot 0x011B #1
        ssNpcSetTargetHitProbability 0x011B #3
        ssNpcSetFireMode 0x011B #2
        ssTimerSet #3 0x0050
      endif
      if
        cond ssNpcIsAlive 0x00A7 /not
      then
        ssNpcForcePath 0x011B #13
      endif
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcMoveNormal 0x011B
      ssNpcSetTarget 0x011B 0x0108
    endif
    end
  endevent
  event 8 0x0003
    ssNpcForcePath 0x011B #13
    ssNpcSetTarget 0x011B 0x0108
    ssNpcSetHeadShot 0x011B #0
    ssNpcSetTargetHitProbability 0x011B #0
    ssNpcSetFireMode 0x011B #3
    end
  endevent
  event 9 0x011D
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x011D #1
    endif
    ssNpcSetFireMode 0x011D #3
    ssNpcMoveNormal 0x011D
    ssNpcSetTarget 0x011D 0x0108
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0005
    then
      ssDo #0
      ssGobjSetDisableNever 0x00A7 #0
      ssBoxEnable #45
      ssVarSet #5 0x0063
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjEnable #2
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssGobjEnable #3
    endif
    if
      cond ssVarIsEqual 0x0006 0x0003
    then
      ssGobjEnable #4
    endif
    if
      cond ssVarIsEqual 0x0006 0x0004
    then
      ssGobjEnable #5
    endif
    if
      cond ssVarIsEqual 0x0006 0x0005
    then
      ssGobjEnable #6
    endif
    if
      cond ssVarIsEqual 0x0006 0x0006
    then
      ssGobjEnable #7
    endif
    if
      cond ssVarIsEqual 0x0006 0x0007
    then
      ssGobjEnable #8
    endif
    end
  endevent
  event 33 0x0002
    ssGabeTeleport #117 0x002F
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0003
    ssGabeTeleport #118 0x002F
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0004
    ssGabeTeleport #119 0x002F
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0005
    ssGabeTeleport #120 0x002F
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0006
    ssGabeTeleport #121 0x002D
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0007
    ssGabeTeleport #122 0x002D
    ssXARadio #21 0x0000
    end
  endevent
  event 33 0x0008
    ssGabeTeleport #123 0x002D
    ssXARadio #21 0x0000
    end
  endevent
  event 34 0x0002
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0003
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0004
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0005
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0006
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0007
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 34 0x0008
    ssTimerSet #0 0x001E
    ssCheckpoint #0
    end
  endevent
  event 3 0x0013
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssGobjMessage 0x0142 #16
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  event 8 0x0000
    ssBoxDisable #19
    ssBoxDisable #19
    ssVarSet #8 0x0000
    ssVarSet #7 0x0001
    ssGobjMessage 0x0142 #16
    ssNpcSetVisibilityDistances #0 0x0000
    ssGabeForceWalk #1
    end
  endevent
  event 3 0x0023
    ssGobjSetDisableNever 0x8300 #0
    ssGobjSetDisableNever 0x8203 #0
    ssGobjSetDisableNever 0x00A7 #0
    ssNpcDisable 0x8300
    ssNpcDisable 0x8203
    ssNpcDisable 0x00A7
    ssScriptDisable #8
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssNpcSetTargetHitProbability 0x8300 #3
    ssNpcSetHeadShot 0x8300 #1
    ssNpcSetFireMode 0x8300 #2
    ssNpcSetTargetHitProbability 0x8203 #3
    ssNpcSetHeadShot 0x8203 #1
    ssNpcSetFireMode 0x8203 #2
    end
  endevent
  event 3 0x0002
    ssVarSet #6 0x0001
    end
  endevent
  event 3 0x0003
    ssVarSet #6 0x0002
    end
  endevent
  event 3 0x0004
    ssVarSet #6 0x0003
    end
  endevent
  event 3 0x0005
    ssVarSet #6 0x0004
    end
  endevent
  event 3 0x0006
    ssVarSet #6 0x0005
    end
  endevent
  event 3 0x0007
    ssVarSet #6 0x0006
    end
  endevent
  event 3 0x0008
    ssVarSet #6 0x0007
    end
  endevent
  tail 0x011D
  leftover 0x0004FE06
endscript

script GERSHON
  flags 0x02000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 2 +48
  event 1 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    ssBoxEnable 0x00BA
    ssBoxEnable 0x00BB
    ssBoxEnable 0x00BC
    ssVarSet #0 0x0004
    ssNpcWalk 0x00A7 #1
    ssNpcForcePath 0x00A7 #4
    ssNpcCrouch 0x00A7 #0
    end
  endevent
  event 16 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcCrouch 0x00A7 #0
    ssNpcWalk 0x00A7 #1
    ssNpcSetAwareness 0x00A7 #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssNpcTargetIsLOS 0x00A7 /not,and
      cond ssGabeIsNear 0x00A7 0x0026 /not,and
      cond ssNpcIsAlive 0x00A7 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssGobjSetDisableNever 0x00A7 #0
      ssNpcDisable 0x00A7
      ssObjectiveFailed #4
      ssXAPlay 0x00F2
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssNpcForcePath 0x00A7 #12
      ssVarSet 0x8004 0x0063
      ssVarSet #2 0x0063
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
      cond ssVarIsEqual 0x0002 0x0002 /and
    then
      ssNpcForcePath 0x00A7 #26
      ssVarSet 0x8004 0x0063
      ssVarSet #2 0x0063
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
      cond ssVarIsEqual 0x0002 0x0003 /and
    then
      ssNpcForcePath 0x00A7 #33
      ssVarSet 0x8004 0x0063
      ssVarSet #2 0x0063
    endif
    end
  endevent
  event 3 0x0041
    ssGobjMessage 0x00F4 #18
    ssBoxDisable #65
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssNpcRun 0x00A7 #1
    ssNpcForcePath 0x00A7 #12
    ssObjectiveFailed #4
    ssXAPlay 0x00F2
    end
  endevent
  event 4 0x000A
    ssBoxDisable #10
    ssNpcRun 0x00A7 #1
    ssNpcForcePath 0x00A7 #12
    ssObjectiveFailed #4
    ssXAPlay 0x00F2
    end
  endevent
  event 31 0x00A7
    ssNpcSetAwareness 0x00A7 #2
    ssNpcRun 0x00A7 #1
    end
  endevent
  event 9 0x00A7
    if
      cond ssDATAIsEqual 0x0021
    then
      ssVarSet #2 0x0004
      ssGobjLookAt 0x00A7 0x00A9
      ssNpcStop 0x00A7
      ssNpcSurrender 0x00A7 #1
    endif
    if
      cond ssDATAIsEqual 0x001A
    then
      ssVarSet #2 0x0003
      ssGobjEnable #18
      ssGobjMessage 0x00F0 #18
      ssNpcForcePath 0x00A7 #33
      ssVarSet #0 0x0026
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssVarSet #2 0x0002
      ssVarSet #1 0x0001
      ssNpcForcePath 0x00A7 #26
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssBoxEnable #10
      ssVarSet #2 0x0001
      ssGobjMessage 0x00F4 #18
      ssBoxEnable #65
      ssNpcForcePath 0x00A7 #12
    endif
    end
  endevent
  event 3 0x00BD
    if
      cond ssNpcIsAlive 0x0129
    then
      ssBoxDisable 0x00BD
      ssXAPlayGobj 0x00AE 0x0129
      ssNpcSetAwareness 0x0129 #2
      ssNpcRun 0x0129 #1
      ssNpcForcePath 0x0129 #2
      ssNpcStop 0x00A7
      ssNpcCrouch 0x00A7 #1
      ssVarSet 0x8004 #1
    endif
    end
  endevent
  event 9 0x0129
    if
      cond ssDATAIsEqual 0x0002
    then
      ssVarSet 0x8002 #1
      ssNpcForcePath 0x0129 #12
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssBoxDisable 0x00AA
      ssGobjMessage 0x0085 #18
      ssTimerSet #1 0x0050
      ssNpcForcePath 0x0129 #17
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      ssTimerSet #0 0x0014
    endif
    end
  endevent
  event 8 0x0001
    ssBoxEnable 0x00AA
    end
  endevent
  event 13 0x0129
    if
      cond ssVarIsEqual 0x8002 0x0001
      cond ssVarIsEqual 0x8003 0x0000 /and
    then
      ssGobjMessage 0x0142 #18
    else
      ssXAStop #0
      ssNpcCrouch 0x00A7 #0
      ssNpcSetAwareness 0x00A7 #0
      ssTimerSet #0 0x0000
    endif
    end
  endevent
  event 8 0x0000
    ssXAPlay 0x00E4
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00A7
    ssBoxDisable #88
    ssGobjLookAt #124 0x00A7
    ssNpcSetTargetNormal #124
    ssNpcSetFireMode #124 0x0001
    ssNpcSetAwareness #124 0x0000
    end
  endevent
  event 33 0x0012
    ssVarSet #4 0x0001
    ssParameterRemove #1
    ssGabeTeleport 0x00AB #45
    ssNpcActivateImmediate #124
    ssModelOp #4 0x007C
    ssScriptEnable #2
    ssXAPlay #95
    ssNpcSetAwareness 0x00A7 #0
    ssNpcSetAwareness #124 0x0000
    ssNpcSetFireMode #124 0x0001
    ssGobjLookAt #124 0x00A7
    ssNpcWalk 0x00A7 #1
    ssNpcWalk #124 0x0001
    ssNpcForcePath #124 0x0007
    ssNpcSetTarget #124 0x00A7
    ssNpcSetFireMode #124 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcChangeWeapon #124 0x0001
    endif
    end
  endevent
  event 5 0x005F
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssXAPlay #110
    endif
    end
  endevent
  event 9 0x007C
    ssNpcSetTarget #124 0x00A7
    if
      cond ssHARD 0x0000
    then
      ssNpcSetAwareness #124 0x0002
      ssNpcSetHeadShot #124 0x0001
      ssNpcSetTargetHitProbability #124 0x0003
      ssNpcSetFireMode #124 0x0002
    endif
    end
  endevent
  event 18 0x0012
    ssXAStop #0
    ssVarSet #3 0x0001
    ssXAStop #0
    end
  endevent
  event 34 0x0012
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssNpcIsAlive 0x00A7 /not
      cond ssHARD 0x0000 /and
    then
      ssGobjDamage 0x00A7 0x03E8
    endif
    ssXAStop #0
    ssModelOp #5 0x007C
    ssNpcTeleportToPoint 0x00A7 #33
    ssGobjLookAt 0x00A7 0x00A9
    ssNpcStop 0x00A7
    ssNpcSurrender 0x00A7 #1
    ssVarSet #4 0x0001
    end
  endevent
  event 10 0x005B
    ssScriptEnable #8
    ssScriptDisable #9
    end
  endevent
  tail 0x15FC
  leftover 0x000114FC
endscript

script GERSHON_INTRO
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable 0x00A8
    ssBoxEnable #48
    end
  endevent
  event 33 0x00A8
    ssGobjLookAt 0x00A7 0x0108
    ssGabeTeleport 0x00AA #49
    ssXAPlay #29
    end
  endevent
  event 34 0x00A8
    ssXAStop #0
    ssBoxEnable 0x00BD
    ssObjectiveCompleted #3
    ssScriptEnable #9
    ssScriptDisable #10
    end
  endevent
  leftover 0x00000000
endscript

script RAMIREZ_CALL
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x494D
  start event 1 +7
  event 1 0x0000
    ssNpcDisable 0x012C
    ssBoxEnable #25
    ssGobjEnable #55
    end
  endevent
  event 33 0x0037
    ssBoxDisable #89
    ssGabeTeleport 0x010A #16
    ssNpcActivateImmediate #127
    ssModelOp #4 0x007F
    ssScriptEnable #2
    ssNpcWalk #127 0x0001
    ssNpcSetAwareness #127 0x0000
    ssNpcForcePath #127 0x0004
    ssNpcSetAwareness 0x0109 #0
    ssGobjLookAt #127 0x0109
    ssGobjLookAt 0x0109 0x007F
    ssNpcSetFireMode #127 0x0001
    ssTimerSet #0 0x0032
    end
  endevent
  event 8 0x0000
    ssXAPlay #19
    end
  endevent
  event 34 0x0037
    ssTimerSet #0 0x0000
    ssXAStop #0
    ssModelOp #5 0x007F
    ssObjectiveAdd #5 0x0001
    ssParameterAdd #3
    ssVarSet 0x8005 #1
    ssCheckpoint #0
    ssScriptDisable #11
    end
  endevent
  leftover 0x01094240
endscript

script DECONTAMINATE
  flags 0x00101101
  data 0x0132 0x0133 0x0134 0x0135 0x0136 0x0137 0x0138 0x0139 0x013A 0x013B 0x013C 0x013D 0x013E 0x013F 0x0140 0x0141 0x0000 0x0000
  start 0x278
  event 1 0x0000
    ssGobjHide 0x9000
    end
  endevent
  event 3 0x0027
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssGobjEnable #108
    endif
    if
      cond ssVarIsEqual 0x0010 0x0001
    then
      ssXAPlay 0x00CB
    endif
    end
  endevent
  event 33 0x006C
    ssGabeTeleport #110 0x0014
    ssGobjShow 0x9000
    ssXAPlay #69
    end
  endevent
  event 5 0x0045
    ssGobjHide 0x9000
    end
  endevent
  event 34 0x006C
    ssXAStop #0
    ssVarSet #16 0x0001
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x01101901
  data 0x00F9 0x00FA 0x010E 0x010F 0x0110 0x0111 0x0112 0x0113 0x0114 0x011F 0x0120 0x0121 0x0122 0x0123 0x0124 0x015F 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start events +400
  event 1 0x0000
    ssNpcSetVisibilityDistances 0x0140 0x0C80
    end
  endevent
  event 14 0x9000
    ssNpcSetFireMode 0x9000 #3
    ssScriptEnable #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssNpcBlind 0x0121 #0
      ssVarSet #16 0x0003
    endif
    if
      cond ssVarIsEqual 0x0010 0x0001
    then
      ssNpcBlind 0x0121 #1
      ssVarSet #16 0x0003
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0018 0x0001
    then
      ssGobjLookAt 0x0114 0x0144
    endif
    end
  endevent
  event 3 0x0033
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssVarSet #21 0x0001
      ssNpcEnable 0x00A7
      ssNpcStop 0x00A7
      ssGobjSetActivationDist 0x00A7
      ssGobjSetDisableNever 0x00A7 #1
    endif
    if
      cond ssVarIsEqual 0x0015 0x0001
    then
      ssNpcEnable 0x00A7
      ssGobjSetActivationDist 0x00A7
      ssGobjSetDisableNever 0x00A7 #1
    endif
    end
  endevent
  event 3 0x0032
    ssGobjSetDisableNever 0x00A7 #0
    ssNpcDisable 0x00A7
    end
  endevent
  event 3 0x005F
    ssNpcEnable 0x0109
    ssNpcCrouch 0x0109 #0
    ssNpcSetAwareness 0x0109 #0
    end
  endevent
  event 3 0x005D
    ssNpcDisable 0x0109
    end
  endevent
  event 3 0x0060
    ssNpcEnable 0x0109
    ssNpcCrouch 0x0109 #0
    ssNpcSetAwareness 0x0109 #0
    end
  endevent
  event 3 0x005E
    ssNpcDisable 0x0109
    end
  endevent
  event 3 0x006E
    ssNpcEnable 0x010E
    ssBoxEnable #105
    ssBoxEnable #100
    end
  endevent
  event 3 0x0069
    ssNpcEnable 0x010E
    end
  endevent
  event 3 0x0064
    ssNpcDisable 0x010E
    end
  endevent
  event 3 0x006A
    ssNpcEnable 0x010E
    end
  endevent
  event 3 0x0065
    ssNpcDisable 0x010E
    end
  endevent
  event 3 0x006B
    ssNpcEnable 0x010E
    end
  endevent
  event 3 0x0066
    ssNpcDisable 0x010E
    end
  endevent
  event 3 0x006C
    ssNpcEnable 0x010E
    end
  endevent
  event 3 0x0067
    ssNpcDisable 0x010E
    end
  endevent
  event 3 0x006D
    ssNpcEnable 0x010E
    end
  endevent
  event 3 0x0068
    ssNpcDisable 0x010E
    end
  endevent
  event 3 0x00C9
    ssNpcEnable 0x012D
    ssNpcEnable 0x012E
    ssNpcEnable 0x012F
    end
  endevent
  event 3 0x00C7
    ssNpcDisable 0x012D
    ssNpcDisable 0x012E
    ssNpcDisable 0x012F
    end
  endevent
  event 3 0x00CA
    ssNpcEnable 0x012D
    ssNpcEnable 0x012E
    ssNpcEnable 0x012F
    end
  endevent
  event 3 0x00C8
    ssNpcDisable 0x012D
    ssNpcDisable 0x012E
    ssNpcDisable 0x012F
    end
  endevent
  event 3 0x0083
    ssNpcEnable 0x0114
    end
  endevent
  event 3 0x0080
    ssNpcDisable 0x0114
    end
  endevent
  event 3 0x0084
    ssNpcEnable 0x0114
    end
  endevent
  event 3 0x0081
    ssNpcDisable 0x0114
    end
  endevent
  event 3 0x0082
    ssNpcDisable 0x0114
    end
  endevent
  event 3 0x0054
    if
      cond ssVarIsEqual 0x0014 0x0000
    then
      ssNpcEnable 0x00F9
      ssNpcForcePath 0x00F9 #4
      ssVarSet #20 0x0001
    endif
    if
      cond ssVarIsEqual 0x0014 0x0001
    then
      ssNpcEnable 0x00F9
    endif
    end
  endevent
  event 3 0x0052
    ssNpcDisable 0x00F9
    end
  endevent
  event 3 0x0055
    ssNpcEnable 0x00F9
    end
  endevent
  event 3 0x0053
    ssNpcDisable 0x00F9
    end
  endevent
  event 13 0x00FA
    ssBoxEnable #81
    end
  endevent
  event 9 0x00F9
    if
      cond ssDATAIsEqual 0x0004
    then
      ssVarSet #19 0x0001
      ssNpcForcePath 0x00F9 #14
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssVarSet #19 0x0000
      ssNpcForcePath 0x00F9 #4
    endif
    end
  endevent
  event 13 0x00F9
    if
      cond ssVarIsEqual 0x0013 0x0001
      cond ssNpcIsAlive 0x00FA /and
    then
      ssNpcSetAwareness 0x00FA #2
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  event 3 0x0057
    ssNpcEnable 0x00FA
    end
  endevent
  event 3 0x0056
    ssNpcDisable 0x00FA
    end
  endevent
  event 3 0x00BA
    ssNpcEnable 0x0129
    ssBoxDisable 0x00BA
    end
  endevent
  event 3 0x00BB
    ssNpcEnable 0x0129
    end
  endevent
  event 3 0x00B8
    ssNpcDisable 0x0129
    end
  endevent
  event 3 0x00BC
    ssNpcEnable 0x0129
    end
  endevent
  event 3 0x00B9
    ssNpcDisable 0x0129
    end
  endevent
  event 3 0x0076
    ssNpcEnable 0x0111
    end
  endevent
  event 3 0x0074
    ssNpcDisable 0x0111
    end
  endevent
  event 3 0x0077
    ssNpcEnable 0x0111
    end
  endevent
  event 3 0x0075
    ssNpcDisable 0x0111
    end
  endevent
  event 3 0x007A
    ssNpcEnable 0x0112
    ssGobjSetDisableNever 0x0112 #1
    end
  endevent
  event 3 0x0078
    ssGobjSetDisableNever 0x0112 #0
    ssNpcDisable 0x0112
    end
  endevent
  event 3 0x007B
    ssNpcEnable 0x0112
    ssGobjSetDisableNever 0x0112 #1
    end
  endevent
  event 3 0x0079
    ssGobjSetDisableNever 0x0112 #0
    ssNpcDisable 0x0112
    end
  endevent
  event 3 0x00D6
    ssNpcEnable 0x014F
    end
  endevent
  event 3 0x00D4
    ssNpcDisable 0x014F
    end
  endevent
  event 3 0x00D7
    ssNpcEnable 0x014F
    end
  endevent
  event 3 0x00D5
    ssNpcDisable 0x014F
    end
  endevent
  event 3 0x00C2
    ssNpcEnable 0x012B
    ssNpcForcePath 0x012B #1
    ssBoxDisable 0x00C2
    end
  endevent
  event 3 0x00C1
    ssNpcEnable 0x012B
    end
  endevent
  event 3 0x00C0
    if
      cond ssNpcIsAlive 0x012B
    then
      ssNpcSetAwareness 0x012B #2
      ssNpcRun 0x012B #1
      ssNpcForcePath 0x012B #2
      ssBoxDisable 0x00C0
      ssGobjEnable #59
      ssGobjLookAt 0x012B 0x0108
    endif
    end
  endevent
  event 9 0x012B
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x012B
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssBoxDisable #72
      ssGobjMessage 0x00F1 #18
      ssNpcForcePath 0x012B #10
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssBoxEnable #72
      ssGobjMessage 0x00F1 #18
      ssNpcForcePath 0x012B #16
    endif
    if
      cond ssDATAIsEqual 0x0010
      cond ssNpcIsAlive 0x010E /and
      cond ssNpcIsAlive 0x0123 /or
    then
      ssXAPlayGobj 0x010B 0x012B
      ssNpcSetAwareness 0x010E #2
      ssNpcSetAwareness 0x0123 #2
      ssNpcSetTarget 0x010E 0x0108
      ssNpcSetTarget 0x0123 0x0108
      ssNpcSetFireMode 0x010E #2
      ssNpcSetFireMode 0x0123 #2
    endif
    if
      cond ssDATAIsEqual 0x0010
      cond ssNpcIsAlive 0x010E /not,and
      cond ssNpcIsAlive 0x0123 /not,and
    then
      ssNpcForcePath 0x012B #21
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcSurrender 0x012B #1
      ssVarSet #22 0x0001
      ssNpcSetAwareness 0x012B #0
    endif
    end
  endevent
  event 5 0x010B
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 3 0x00CC
    if
      cond ssVarIsEqual 0x0011 0x0001
    then
      ssNpcSurrender 0x012B #0
      ssNpcMoveNormal 0x012B
      ssNpcRun 0x012B #1
      ssNpcForcePath 0x012B #9
    endif
    end
  endevent
  event 33 0x003B
    ssBoxEnable #98
    ssGabeTeleport 0x015C #19
    ssNpcSurrender 0x012B #1
    ssVarSet #17 0x0001
    ssBoxEnable 0x00CC
    ssXAPlay #111
    ssVarSet #18 0x0001
    end
  endevent
  event 34 0x003B
    ssXAStop #0
    ssTimerSet #0 0x0064
    end
  endevent
  event 18 0x003B
    ssXAStop #0
    ssVarSet #18 0x0000
    end
  endevent
  event 8 0x0000
    ssVarSet #18 0x0000
    end
  endevent
  event 13 0x012B
    if
      cond ssVarIsEqual 0x0012 0x0000
    then
      ssVarSet #17 0x0000
      ssXAStop #0
    endif
    if
      cond ssVarIsEqual 0x0012 0x0001
    then
      ssXAPlay 0x014F
      ssVarSet #17 0x0000
    endif
    end
  endevent
  event 14 0x012B
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssVarSet #22 0x0063
      ssNpcCrouch 0x012B #0
      ssNpcRun 0x012B #1
      ssNpcSetAwareness 0x012B #2
      ssXAPlayGobj 0x018D 0x012B
    endif
    end
  endevent
  event 25 0x012B
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssVarSet #22 0x0063
      ssNpcCrouch 0x012B #0
      ssNpcRun 0x012B #1
      ssNpcSetAwareness 0x012B #2
      ssXAPlayGobj 0x018D 0x012B
    endif
    end
  endevent
  event 31 0x012B
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssVarSet #22 0x0063
      ssNpcCrouch 0x012B #0
      ssNpcRun 0x012B #1
      ssNpcSetAwareness 0x012B #2
      ssXAPlayGobj 0x018D 0x012B
    endif
    end
  endevent
  event 3 0x008A
    ssBoxDisable 0x008A
    ssBoxEnable 0x0088
    ssBoxEnable 0x0089
    ssNpcEnable 0x011F
    ssNpcStop 0x011F
    end
  endevent
  event 3 0x0085
    ssBoxDisable 0x0085
    ssNpcMoveNormal 0x011F
    end
  endevent
  event 3 0x0088
    ssNpcEnable 0x011F
    end
  endevent
  event 3 0x0086
    ssNpcDisable 0x011F
    end
  endevent
  event 3 0x0089
    ssNpcEnable 0x011F
    end
  endevent
  event 3 0x0087
    ssNpcDisable 0x011F
    end
  endevent
  event 3 0x00E4
    ssBoxDisable 0x00E4
    ssBoxEnable 0x00E2
    ssBoxEnable 0x00E3
    ssNpcEnable 0x0120
    ssNpcEnable 0x0121
    ssNpcStop 0x0120
    ssNpcStop 0x0121
    end
  endevent
  event 3 0x008B
    ssBoxDisable 0x008B
    ssNpcMoveNormal 0x0120
    end
  endevent
  event 3 0x008C
    ssBoxDisable 0x008C
    ssNpcMoveNormal 0x0121
    end
  endevent
  event 3 0x00E2
    ssNpcEnable 0x0120
    ssNpcEnable 0x0121
    end
  endevent
  event 3 0x00E0
    ssNpcDisable 0x0120
    ssNpcDisable 0x0121
    end
  endevent
  event 3 0x00E3
    ssNpcEnable 0x0120
    ssNpcEnable 0x0121
    end
  endevent
  event 3 0x00E1
    ssNpcDisable 0x0120
    ssNpcDisable 0x0121
    end
  endevent
  event 3 0x008D
    ssVarSet #16 0x0001
    end
  endevent
  event 4 0x008D
    ssVarSet #16 0x0000
    end
  endevent
  event 3 0x008E
    ssVarSet #16 0x0001
    end
  endevent
  event 4 0x008E
    ssVarSet #16 0x0000
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssGobjEnable 0x0115
    end
  endevent
  event 33 0x0115
    ssNpcActivateImmediate 0x0114
    ssNpcActivateImmediate 0x012A
    ssBoxEnable 0x0083
    ssBoxEnable 0x00BF
    ssGobjLookAt 0x012A 0x0114
    ssGobjLookAt 0x0114 0x0144
    ssVarSet #24 0x0001
    ssXAPlay 0x0086
    ssNpcForcePath 0x012A #15
    ssGabeTeleport 0x0117 #38
    ssBoxEnable 0x00B2
    end
  endevent
  event 34 0x0115
    ssXAStop #0
    end
  endevent
  event 9 0x012A
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcDisable 0x012A
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  event 14 0x012A
    if
      cond ssVarIsEqual 0x0017 0x0000
      cond ssNpcIsDown 0x012A /not,and
    then
      ssXAPlayGobj 0x0124 0x012A
      ssVarSet #23 0x0063
      ssNpcDestinationPoint 0x012A #19
    endif
    end
  endevent
  event 3 0x00BF
    ssNpcEnable 0x012A
    end
  endevent
  event 3 0x00BE
    ssNpcDisable 0x012A
    end
  endevent
  event 3 0x0094
    ssBoxEnable 0x0092
    ssNpcEnable 0x0122
    end
  endevent
  event 3 0x0092
    ssNpcEnable 0x0122
    end
  endevent
  event 3 0x008F
    ssNpcDisable 0x0122
    end
  endevent
  event 3 0x0090
    ssNpcDisable 0x0122
    end
  endevent
  event 3 0x0093
    ssNpcEnable 0x0122
    end
  endevent
  event 3 0x0091
    ssNpcDisable 0x0122
    end
  endevent
  event 3 0x00C5
    ssNpcStop 0x012C
    ssBoxDisable 0x00C5
    end
  endevent
  event 3 0x00C4
    ssNpcEnable 0x012C
    end
  endevent
  event 3 0x00C3
    ssNpcEnable 0x012C
    end
  endevent
  event 3 0x00C6
    if
      cond ssNpcIsAlive 0x012C
    then
      ssBoxDisable 0x00C6
      ssNpcSetAwareness 0x012C #2
      ssNpcRun 0x012C #1
      ssNpcForcePath 0x012C #6
      ssXAPlayGobj 0x010C 0x012C
    else
      ssBoxDisable 0x00C6
    endif
    end
  endevent
  event 9 0x012C
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x012C
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcSurrender 0x012C #1
    endif
    end
  endevent
  event 13 0x012C
    ssXAStop #0
    end
  endevent
  event 3 0x00A1
    ssNpcEnable 0x0123
    ssNpcStop 0x0123
    end
  endevent
  event 3 0x009D
    ssNpcEnable 0x0123
    ssNpcDisable 0x0124
    end
  endevent
  event 3 0x00A2
    ssNpcEnable 0x0123
    end
  endevent
  event 3 0x009E
    ssNpcEnable 0x0123
    ssNpcDisable 0x0124
    end
  endevent
  event 3 0x00A3
    ssNpcEnable 0x0123
    end
  endevent
  event 3 0x009F
    ssNpcDisable 0x0123
    end
  endevent
  event 3 0x00A4
    ssNpcEnable 0x0123
    end
  endevent
  event 3 0x00A0
    ssNpcDisable 0x0123
    ssNpcDisable 0x0124
    end
  endevent
  event 3 0x00A6
    ssNpcEnable 0x0124
    end
  endevent
  event 3 0x00A5
    ssNpcEnable 0x0124
    end
  endevent
  event 14 0x0123
    ssNpcSetAwareness 0x0123 #2
    ssNpcSetTarget 0x0123 0x0108
    ssNpcSetAwareness 0x010E #1
    ssNpcSetTarget 0x010E 0x0108
    end
  endevent
  event 14 0x010E
    ssNpcSetAwareness 0x0123 #1
    ssNpcSetTarget 0x0123 0x0108
    ssNpcSetAwareness 0x010E #2
    ssNpcSetTarget 0x010E 0x0108
    end
  endevent
  tail 0xFF00
  leftover 0x012BCE13
endscript

script DEATHCAM
  flags 0x01020601
  data 0x010F 0x0110 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 7 +3
  event 1 0x0000
    ssNpcForcePath 0x010F #2
    ssVarSet #2 0x0001
    ssNpcForcePath 0x0110 #1
    ssVarSet #3 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x010F
      cond ssNpcIsDead 0x0110 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssTimerSet #0 0x00C8
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssScriptDisable #14
    end
  endevent
  event 10 0x003E
    ssVarSet #4 0x0001
    end
  endevent
  event 9 0x010F
    if
      cond ssDATAIsEqual 0x0002
    then
      ssVarSet #2 0x0000
      ssNpcForcePath 0x010F #19
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssVarSet #2 0x0001
      ssNpcForcePath 0x010F #2
    endif
    end
  endevent
  event 9 0x0110
    if
      cond ssDATAIsEqual 0x0001
    then
      ssVarSet #3 0x0000
      ssNpcForcePath 0x0110 #13
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssVarSet #3 0x0001
      ssNpcForcePath 0x0110 #1
    endif
    end
  endevent
  event 13 0x010F
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcMoveNormal 0x0110
      ssNpcSetAwareness 0x0110 #2
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  event 13 0x0110
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcMoveNormal 0x010F
      ssNpcSetAwareness 0x010F #2
      ssGobjMessage 0x0142 #18
    endif
    end
  endevent
  event 3 0x0071
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x006F
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0072
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0070
    ssNpcDisable 0x8200
    end
  endevent
  tail 0x9540
  leftover 0x84400110
endscript

script VENT_BOXES
  flags 0x00FF0001
  start events +0
  event 3 0x001A
    ssGobjMessage 0x0108 #44
    end
  endevent
  event 4 0x001A
    ssGobjMessage 0x0108 #45
    end
  endevent
  event 3 0x0022
    ssGobjMessage 0x0108 #44
    end
  endevent
  event 4 0x0022
    ssGobjMessage 0x0108 #45
    end
  endevent
  event 3 0x001B
    ssGobjMessage 0x0108 #44
    end
  endevent
  event 4 0x001B
    ssGobjMessage 0x0108 #45
    end
  endevent
  event 3 0x001C
    ssGobjMessage 0x0108 #44
    end
  endevent
  event 4 0x001C
    ssGobjMessage 0x0108 #45
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #50
    ssXARadio #34 0x0001
    end
  endevent
  event 18 0x0032
    ssXAStop #0
    end
  endevent
  event 5 0x0022
    ssScriptDisable #16
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x01000901
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x5041
  start event 1 +45
  event 1 0x0000
    ssScriptEnable #15
    ssScriptEnable #12
    ssScriptEnable #13
    ssLevelDisableNPCs #0
    ssNpcCASAction #111 0x005A
    ssModelOp #0 0x0001
    ssModelOp #1 0x0109
    ssBoxDisable #105
    ssBoxDisable 0x009C
    ssBoxDisable #100
    ssBoxDisable #35
    ssBoxDisable 0x0092
    ssBoxDisable 0x0099
    ssBoxDisable 0x0095
    ssBoxDisable 0x00BA
    ssBoxDisable 0x00BB
    ssBoxDisable 0x00BC
    ssBoxDisable 0x00A1
    ssBoxDisable 0x00A2
    ssBoxDisable 0x00A3
    ssBoxDisable 0x00A4
    ssBoxDisable #68
    ssBoxDisable #81
    ssBoxDisable #25
    ssBoxDisable #45
    ssBoxDisable #48
    ssBoxDisable #70
    ssBoxDisable #67
    ssBoxDisable 0x00CC
    ssBoxDisable 0x00BD
    ssBoxDisable #88
    ssBoxDisable #0
    ssBoxDisable #98
    ssBoxDisable #89
    ssBoxDisable #65
    ssBoxDisable #23
    ssBoxDisable #97
    ssBoxDisable 0x0083
    ssBoxDisable 0x00BF
    ssBoxDisable 0x0088
    ssBoxDisable 0x0089
    ssBoxDisable 0x00E2
    ssBoxDisable 0x00E3
    ssBoxDisable 0x00CE
    ssBoxDisable #10
    ssBoxDisable #9
    ssBoxDisable 0x00B2
    ssGobjHide 0x008F
    ssGobjHide 0x009B
    ssGabeForceWalk #1
    ssGobjDisable #114
    ssGobjHide 0x00EE
    ssNpcCrouch 0x00A7 #0
    ssGobjRadarBlink #61 0x0001
    ssGobjRadarBlink #62 0x0001
    ssGobjRadarBlink #66 0x0001
    ssBoxDisable #57
    ssGobjHide 0x00B0
    ssNpcMakeRobber 0x0109
    ssNpcSetAwareness 0x0109 #0
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x010E /not
      cond ssNpcIsAlive 0x0123 /not,and
      cond ssNpcIsAlive 0x0124 /not,and
    then
      ssScriptEnable #11
    endif
    if
      cond ssObjectiveIsFailed 0x0004
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0001
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0002
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0003
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0004
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 10 0x0125
    ssGobjShow 0x00B0
    ssBoxEnable #57
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssVarSet #7 0x0001
      ssScriptEnable #16
    endif
    end
  endevent
  event 16 0x0000
    ssNpcCASAction #111 0x005A
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssModelOp #0 0x0001
      ssModelOp #1 0x0109
      ssGabeForceWalk #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssModelOp #0 0x0001
      ssModelOp #1 0x005C
      ssGabeForceWalk #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssModelOp #0 0x0001
      ssModelOp #1 0x006F
      ssGabeForceWalk #1
    endif
    end
  endevent
  event 3 0x005C
    ssModelOp #3 0x0109
    ssModelOp #2 0x005C
    ssVarSet #0 0x0001
    ssBoxDisable #92
    end
  endevent
  event 3 0x0051
    ssXAPlay 0x00B4
    ssBoxDisable #81
    end
  endevent
  event 3 0x0030
    ssGobjSetDisableNever 0x00A7 #0
    ssNpcDisable 0x00A7
    ssObjectiveFailed #4
    ssXAPlay 0x00F2
    end
  endevent
  event 3 0x00D2
    ssGobjEnable 0x0151
    ssBoxDisable 0x00D2
    end
  endevent
  event 33 0x0151
    ssGabeTeleport 0x0153 #40
    ssXAPlay #60
    end
  endevent
  event 34 0x0151
    ssXAStop #0
    end
  endevent
  event 13 0x0166
    ssBoxDisable 0x00E6
    end
  endevent
  event 3 0x00E6
    ssXAPlay 0x0134
    ssBoxDisable 0x00E6
    end
  endevent
  event 3 0x00E7
    ssBoxDisable 0x00E6
    ssBoxDisable 0x00E7
    end
  endevent
  event 3 0x00E8
    ssXAPlay 0x00CC
    ssBoxDisable 0x00E8
    end
  endevent
  event 3 0x001D
    ssXAPlay 0x00CC
    ssBoxDisable #29
    end
  endevent
  event 3 0x001E
    ssXAPlay 0x00CC
    ssBoxDisable #30
    end
  endevent
  event 3 0x001F
    ssXAPlay 0x00CC
    ssBoxDisable #31
    end
  endevent
  event 3 0x0020
    ssXAPlay 0x00CC
    ssBoxDisable #32
    end
  endevent
  event 3 0x0021
    ssXAPlay 0x00CC
    ssBoxDisable #33
    end
  endevent
  event 10 0x00DD
    ssXARadio 0x0118 #1
    ssBoxDisable #61
    end
  endevent
  event 3 0x003B
    ssObjectiveFailed #8
    ssBoxDisable #59
    end
  endevent
  event 3 0x002D
    ssLevelDisableNPCs #0
    ssBoxDisable #45
    end
  endevent
  event 13 0x0124
    ssNpcEnable 0x0109
    ssNpcSetAwareness 0x0109 #0
    ssNpcCrouch 0x0109 #0
    ssNpcEnable 0x010E
    ssBoxEnable #97
    end
  endevent
  event 3 0x0061
    ssScriptEnable #7
    ssBoxDisable #97
    end
  endevent
  event 3 0x0034
    ssScriptEnable #10
    ssBoxDisable #52
    end
  endevent
  event 3 0x00CD
    ssScriptEnable #6
    ssBoxDisable 0x00CD
    end
  endevent
  event 3 0x00D9
    ssScriptEnable #4
    ssBoxDisable 0x00D9
    end
  endevent
  event 3 0x0018
    ssCheckpoint #0
    ssBoxDisable #24
    end
  endevent
  event 3 0x0019
    ssCheckpoint #0
    ssBoxDisable #25
    end
  endevent
  event 3 0x0058
    ssNpcActivateImmediate 0x015F
    ssNpcForcePath 0x015F #3
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 3 0x0015
    ssGobjMessage #91 0x0019
    ssBoxDisable #21
    end
  endevent
  event 3 0x004D
    ssXAPlay 0x0087
    ssBoxDisable #77
    end
  endevent
  event 3 0x004E
    ssBoxDisable #77
    ssBoxDisable #78
    end
  endevent
  event 3 0x00CF
    ssXARadio 0x0096 #2
    ssBoxDisable 0x00CF
    end
  endevent
  event 3 0x00D0
    ssBoxDisable 0x00CF
    ssBoxDisable 0x00D0
    end
  endevent
  event 3 0x003E
    ssBoxEnable #68
    ssBoxDisable #62
    end
  endevent
  event 13 0x0109
    ssParameterFailed #4
    ssXAStop #0
    end
  endevent
  event 13 0x005C
    ssParameterFailed #3
    ssXAStop #0
    end
  endevent
  event 3 0x0016
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssParameterAdd #3
      ssVarSet #5 0x0002
      ssBoxDisable #22
    endif
    end
  endevent
  event 10 0x00AF
    ssGobjMessage 0x00A6 #16
    ssGobjDamage 0x0126 0x03E8
    end
  endevent
  event 13 0x006F
    ssParameterFailed #2
    end
  endevent
  event 10 0x00DC
    ssGobjEnable #0
    ssBoxEnable #0
    end
  endevent
  event 33 0x0000
    ssGabeTeleport 0x0130 #29
    ssXARadio #8 0x0001
    ssBoxEnable #70
    ssBoxDisable #41
    end
  endevent
  event 34 0x0000
    ssXAStop #0
    ssNpcTeleportToPoint 0x0122 #15
    ssTimerSet #0 0x000F
    ssObjectiveAdd #3 0x0001
    ssParameterAdd #1
    ssObjectiveCompleted #0
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal 0x0122
    end
  endevent
  event 13 0x0165
    ssObjectiveCompleted #2
    ssXAPlay 0x0152
    end
  endevent
  event 13 0x00DC
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00DD
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00DE
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00DF
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E0
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E1
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E2
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E3
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E4
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E5
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E6
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E7
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x00E8
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 3 0x004C
    ssXAPlayGobj 0x0123 0x0126
    ssGobjMessage 0x0142 #18
    ssBoxDisable #76
    end
  endevent
  event 3 0x0026
    ssScriptEnable #14
    ssBoxDisable #38
    end
  endevent
  event 13 0x010E
    ssXAStop #0
    end
  endevent
  event 10 0x003D
    ssBoxDisable #18
    ssVarSet #3 0x0001
    end
  endevent
  event 3 0x0050
    ssScriptDisable #7
    ssBoxDisable #80
    end
  endevent
  event 10 0x0042
    ssBoxDisable #15
    end
  endevent
  event 10 0x00F8
    ssNpcTeleportToPoint 0x0123 #10
    ssNpcStop 0x0123
    ssBoxDisable #71
    ssBoxDisable 0x00B2
    ssBoxEnable #89
    ssGobjEnable 0x00AD
    end
  endevent
  event 33 0x00AD
    ssXARadio #48 0x0001
    end
  endevent
  event 34 0x00AD
    ssXAStop #0
    ssObjectiveAdd #2 0x0001
    ssObjectiveCompleted #1
    end
  endevent
  event 3 0x00DF
    ssLevelDisableNPCs #0
    ssBoxDisable 0x00DF
    end
  endevent
  event 13 0x0123
    ssXAStop #0
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssXARadio 0x0091 #0
    end
  endevent
  event 3 0x000F
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x0042
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x003E
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 13 0x003D
    ssGobjMessage 0x0142 #18
    end
  endevent
  event 3 0x0063
    ssBoxDisable #99
    ssNpcSetAwareness 0x010E #2
    ssNpcSetFireMode 0x010E #3
    ssNpcSetTarget 0x010E 0x0108
    end
  endevent
  event 3 0x00D1
    ssGobjMessage 0x0142 #16
    end
  endevent
  event 25 0x003D
    ssVarSet #6 0x0001
    ssXAPlayGobj #94 0x003D
    end
  endevent
  event 25 0x003E
    ssVarSet #6 0x0001
    ssXAPlayGobj #94 0x003E
    end
  endevent
  event 25 0x0042
    ssVarSet #6 0x0001
    ssXAPlayGobj #94 0x0042
    end
  endevent
  leftover 0x00000000
endscript
