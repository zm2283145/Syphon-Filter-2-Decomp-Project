; SCRIPT/SLUMS.SS: 20 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x01F7
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01E6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x01F8
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01B4
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01E7
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x0005
  leftover 0x00008400
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00020301
  data 0x003C 0x003D 0x0000 0x0000
  start event 0 +46
  event 1 0x0000
    ssVarSetInfo #2 0x0000
    if
      cond ssWeaponIsEqual 0x0002 0x0000
    then
      ssNpcChangeWeapon 0x8200 #0
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0001
    then
      ssNpcChangeWeapon 0x8200 #1
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0002
    then
      ssNpcChangeWeapon 0x8200 #2
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0003
    then
      ssNpcChangeWeapon 0x8200 #3
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0004
    then
      ssNpcChangeWeapon 0x8200 #4
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0005
    then
      ssNpcChangeWeapon 0x8200 #5
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0006
    then
      ssNpcChangeWeapon 0x8200 #6
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0007
    then
      ssNpcChangeWeapon 0x8200 #7
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0008
    then
      ssNpcChangeWeapon 0x8200 #8
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0009
    then
      ssNpcChangeWeapon 0x8200 #9
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000A
    then
      ssNpcChangeWeapon 0x8200 #10
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000B
    then
      ssNpcChangeWeapon 0x8200 #11
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000C
    then
      ssNpcChangeWeapon 0x8200 #12
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000D
    then
      ssNpcChangeWeapon 0x8200 #13
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000E
    then
      ssNpcChangeWeapon 0x8200 #14
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000F
    then
      ssNpcChangeWeapon 0x8200 #15
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0010
    then
      ssNpcChangeWeapon 0x8200 #16
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0011
    then
      ssNpcChangeWeapon 0x8200 #17
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0012
    then
      ssNpcChangeWeapon 0x8200 #18
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0013
    then
      ssNpcChangeWeapon 0x8200 #19
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0014
    then
      ssNpcChangeWeapon 0x8200 #20
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0015
    then
      ssNpcChangeWeapon 0x8200 #21
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0016
    then
      ssNpcChangeWeapon 0x8200 #22
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0017
    then
      ssNpcChangeWeapon 0x8200 #23
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0018
    then
      ssNpcChangeWeapon 0x8200 #24
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0019
    then
      ssNpcChangeWeapon 0x8200 #25
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001A
    then
      ssNpcChangeWeapon 0x8200 #26
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001B
    then
      ssNpcChangeWeapon 0x8200 #27
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001C
    then
      ssNpcChangeWeapon 0x8200 #28
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0020
    then
      ssNpcChangeWeapon 0x8200 #32
    endif
    ssScriptDisable #1
    end
  endevent
  tail 0x0017
  leftover 0x82002B57
endscript

script FINAL_ACTIVATION02
  flags 0x03020701
  data 0x00B2 0x00B3 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 11 +9
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x0058 /not
      cond ssNpcIsAlive 0x0059 /not,and
      cond ssNpcIsAlive 0x00B2 /not,and
      cond ssNpcIsAlive 0x00B3 /not,and
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0063
      ssXARadio #42 0x0000
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssNpcChangeWeapon 0x00CC #10
    endif
    end
  endevent
  event 5 0x002A
    ssTimerSet #0 0x0014
    end
  endevent
  event 8 0x0000
    ssGobjEnable #54
    end
  endevent
  event 13 0x00B2
    ssVarInc #5
    end
  endevent
  event 13 0x00B3
    ssVarInc #5
    end
  endevent
  event 13 0x0058
    ssVarInc #5
    end
  endevent
  event 13 0x0059
    ssVarInc #5
    end
  endevent
  event 3 0x00D7
    ssBoxDisable 0x00D7
    ssNpcSetTargetNormal 0x8200
    ssNpcMoveNormal 0x8200
    ssNpcSetFireMode 0x8200 #0
    ssNpcSetAwareness 0x8200 #3
    ssNpcSetTargetHitProbability 0x8200 #0
    end
  endevent
  event 41 0x0058
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcCrouch #88 0x0000
      ssVarSet #3 0x0063
      ssNpcRun #88 0x0001
      ssNpcForcePath #88 0x0004
    endif
    end
  endevent
  event 3 0x0064
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssBoxDisable #100
      ssNpcCrouch #88 0x0001
      ssNpcForcePath #88 0x0004
    endif
    end
  endevent
  event 3 0x0065
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcCrouch #88 0x0000
      ssVarSet #3 0x0063
      ssNpcRun #88 0x0001
      ssNpcForcePath #88 0x0004
    endif
    end
  endevent
  event 31 0x0058
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcCrouch #88 0x0000
      ssVarSet #3 0x0063
      ssNpcRun #88 0x0001
      ssNpcForcePath #88 0x0004
    endif
    end
  endevent
  event 9 0x0058
    ssNpcSetFireMode #88 0x0000
    ssNpcStop #88
    ssNpcCrouch #88 0x0001
    ssNpcSetTarget #88 0x0083
    ssTimerSet #2 0x0064
    end
  endevent
  event 8 0x0002
    ssNpcSetHeadShot #88 0x0001
    end
  endevent
  event 41 0x0059
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssNpcCrouch #89 0x0000
      ssVarSet #4 0x0063
      ssNpcRun #89 0x0001
      ssNpcForcePath #89 0x0005
    endif
    end
  endevent
  event 3 0x006C
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0063
      ssBoxDisable #108
      ssNpcCrouch #89 0x0001
      ssNpcForcePath #89 0x0005
    endif
    end
  endevent
  event 3 0x006D
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0063
      ssNpcRun #89 0x0001
      ssNpcCrouch #89 0x0000
      ssNpcForcePath #89 0x0005
    endif
    end
  endevent
  event 31 0x0059
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssNpcCrouch #89 0x0000
      ssVarSet #4 0x0063
      ssNpcRun #89 0x0001
      ssNpcForcePath #89 0x0005
    endif
    end
  endevent
  event 9 0x0059
    ssNpcSetFireMode #89 0x0000
    ssNpcStop #89
    ssNpcCrouch #89 0x0001
    ssNpcSetTarget #89 0x0083
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot #89 0x0001
    end
  endevent
  event 3 0x00F5
    ssNpcEnable 0x00CC
    end
  endevent
  event 3 0x00F3
    ssGobjSetDisableNever 0x00CC #0
    ssNpcDisable 0x00CC
    end
  endevent
  event 3 0x00F6
    ssNpcEnable 0x00CC
    end
  endevent
  event 3 0x00F4
    ssGobjSetDisableNever 0x00CC #0
    ssNpcDisable 0x00CC
    ssNpcEnable #88
    ssNpcEnable #89
    end
  endevent
  event 3 0x00EF
    ssNpcDisable 0x00CC
    end
  endevent
  event 3 0x00F0
    ssNpcEnable 0x00CC
    end
  endevent
  event 3 0x00F1
    ssNpcEnable 0x00CC
    end
  endevent
  event 3 0x00F2
    ssGobjLookAt 0x00CC 0x0083
    ssNpcSetTarget 0x00CC 0x0083
    ssNpcSetHeadShot 0x00CC #1
    ssNpcSetFireMode 0x00CC #3
    end
  endevent
  event 4 0x00F2
    ssNpcSetFireMode 0x00CC #0
    end
  endevent
  event 3 0x00D3
    ssBoxDisable 0x00D3
    ssNpcSetHeadShot 0x8200 #0
    ssNpcTeleportToPoint 0x00B2 #2
    ssNpcTeleportToPoint 0x00B3 #2
    ssNpcMoveNormal 0x8200
    ssNpcSetTarget 0x8200 0x0083
    ssNpcCrouch 0x8200 #1
    ssNpcSetAwareness 0x8200 #2
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssNpcDisable #88
    ssNpcDisable #89
    ssNpcActivateImmediate #110
    ssNpcSetTarget #110 0x00CC
    ssNpcSetTargetHitProbability #110 0x0003
    ssNpcSetHeadShot #110 0x0001
    ssGobjSetDisableNever #110 0x0001
    ssGobjSetDisableNever 0x00CC #1
    end
  endevent
  tail 0x006C
  leftover 0x0005FE0C
endscript

script SWATCHICK03
  flags 0x07020501
  data 0x00B2 0x00B3 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0
  start event 2 +14
  event 1 0x0000
    ssTimerSet #5 0x001E
    ssNpcSetFireMode 0x00CC #3
    ssNpcSetTargetHitProbability 0x00CC #3
    ssNpcSetTarget 0x8200 0x0083
    ssNpcSetFireMode 0x8200 #1
    end
  endevent
  event 8 0x0005
    if
      cond ssNpcIsDown 0x00B2 /not
      cond ssNpcIsDown 0x00B3 /not,and
    then
      ssVarSet #4 0x0001
      ssNpcSetTarget 0x00CC 0x00B3
      ssGobjEnable #6
    endif
    if
      cond ssNpcIsDown 0x00B2 /not
      cond ssNpcIsDown 0x00B3 /and
    then
      ssVarSet #4 0x0002
      ssNpcSetTarget 0x00CC 0x00B2
      ssGobjEnable #6
    endif
    if
      cond ssNpcIsDown 0x00B3 /not
      cond ssNpcIsDown 0x00B2 /and
    then
      ssVarSet #4 0x0003
      ssNpcSetTarget 0x00CC 0x00B3
      ssGobjEnable #6
    endif
    if
      cond ssNpcIsDown 0x00B2
      cond ssNpcIsDown 0x00B3 /and
    then
      ssVarSet #4 0x0004
      ssNpcCrouch 0x00CC #1
      ssGobjEnable #6
    endif
    end
  endevent
  event 33 0x0006
    ssNpcActivateImmediate #60
    ssModelOp #4 0x003C
    ssScriptEnable #1
    ssNpcForcePath #60 0x000C
    ssNpcRun #60 0x0001
    ssNpcSetFireMode #60 0x0001
    ssGabeTeleport #59 0x001B
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssTimerSet #0 0x001C
    endif
    if
      cond ssVarIsEqual 0x0004 0x0002
    then
      ssNpcSetTarget 0x00CC 0x00B2
    endif
    if
      cond ssVarIsEqual 0x0004 0x0003
    then
      ssNpcSetTarget 0x00CC 0x00B3
    endif
    if
      cond ssVarIsEqual 0x0004 0x0004
    then
      ssNpcCrouch 0x00CC #1
      ssNpcSetCoverFire 0x00CC #1
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget 0x00CC 0x00B2
    ssTimerSet #1 0x003C
    end
  endevent
  event 8 0x0001
    ssNpcSetTarget 0x00CC 0x00B3
    ssTimerSet #0 0x003C
    end
  endevent
  event 9 0x003C
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssNpcSetTargetNormal 0x00CC
    ssNpcSetFireMode 0x00CC #1
    ssNpcCrouch 0x00CC #0
    ssNpcSetCoverFire 0x00CC #0
    ssNpcForcePath 0x00CC #9
    ssNpcRun 0x00CC #1
    ssNpcSetFireMode 0x8200 #0
    ssNpcSetTargetNormal 0x8200
    end
  endevent
  event 9 0x00CC
    ssTimerSet #2 0x0012
    ssTimerSet #6 0x0195
    ssTimerSet #4 0x0190
    ssTimerSet #3 0x01AE
    end
  endevent
  event 8 0x0002
    ssNpcStop 0x00CC
    ssNpcCrouch 0x00CC #1
    ssGobjLookAt 0x00CC 0x00BC
    ssNpcSetTargetNormal 0x00CC
    ssXAPlay #106
    end
  endevent
  event 5 0x006A
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssXAPlay 0x01B8
    endif
    end
  endevent
  event 5 0x01B8
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssXAPlay #29
      ssNpcCrouch 0x00CC #0
      ssNpcChangeWeapon 0x00CC #10
      ssGobjLookAt 0x00CC 0x0083
      ssNpcSetTarget 0x00CC 0x0083
    endif
    end
  endevent
  event 8 0x0006
    ssNpcSetMissFire 0x00CC #1
    ssNpcSetFireMode 0x00CC #3
    ssNpcSetTarget 0x00CC 0x0083
    end
  endevent
  event 8 0x0004
    ssNpcForcePath #60 0x0014
    end
  endevent
  event 34 0x0006
    ssVarSet #2 0x0001
    ssNpcSetMissFire 0x00CC #0
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssXAStop #0
    ssModelOp #5 0x003C
    ssNpcCrouch 0x00CC #1
    ssVarSet 0x8001 #1
    ssNpcChangeWeapon 0x00CC #10
    ssNpcSetTargetNormal 0x00CC
    ssNpcSetFireMode 0x00CC #0
    ssNpcSetTargetNormal 0x8200
    ssObjectiveCompleted #0
    ssNpcTeleportToPoint 0x00CC #9
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssTimerSet #3 0x0000
    ssBoxEnable 0x00F2
    ssNpcSetHitpoints 0x00B2 0x0190
    ssNpcSetHitpoints 0x00B3 0x0190
    ssNpcEnable #88
    ssNpcEnable #89
    ssNpcSetAwareness #88 0x0002
    ssNpcSetAwareness #89 0x0002
    ssNpcSetFireMode #88 0x0001
    ssNpcSetFireMode #89 0x0001
    ssNpcStop #88
    ssNpcStop #89
    ssNpcCrouch #88 0x0001
    ssNpcCrouch #89 0x0001
    ssBoxEnable #41
    ssObjectiveAdd #3 0x0001
    ssScriptDisable #3
    end
  endevent
  leftover 0xFE0800B2
endscript

script SWATCHICKALTERNATEEND
  flags 0x04020301
  data 0x00B2 0x00B3 0x0000 0x0000
  timers 0 0 0 0
  start event 2 +13
  event 1 0x0000
    ssGobjEnable #6
    ssBoxDisable #42
    ssNpcSetTargetHitProbability 0x00CC #3
    ssNpcSetTarget 0x8200 0x0083
    ssNpcSetFireMode 0x8200 #1
    ssNpcSetFireMode 0x00CC #1
    end
  endevent
  event 33 0x0006
    ssNpcTeleportToPoint 0x00CC #19
    ssNpcActivateImmediate #60
    ssModelOp #4 0x003C
    ssScriptEnable #1
    ssNpcForcePath #60 0x000C
    ssNpcRun #60 0x0001
    ssNpcSetFireMode #60 0x0001
    ssGabeTeleport #59 0x001B
    ssNpcForcePath 0x00CC #7
    end
  endevent
  event 9 0x003C
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcSetTargetNormal 0x00CC
      ssNpcSetFireMode 0x00CC #1
      ssNpcCrouch 0x00CC #0
      ssNpcSetCoverFire 0x00CC #0
      ssNpcForcePath 0x00CC #9
      ssNpcRun 0x00CC #1
      ssNpcSetFireMode 0x8200 #0
      ssNpcSetTargetNormal 0x8200
    endif
    end
  endevent
  event 9 0x00CC
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop 0x00CC
      ssNpcCrouch 0x00CC #1
      ssNpcSetCoverFire 0x00CC #1
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssTimerSet #0 0x0012
      ssTimerSet #3 0x0195
      ssTimerSet #2 0x0190
      ssTimerSet #1 0x01AE
    endif
    end
  endevent
  event 8 0x0000
    ssNpcStop 0x00CC
    ssNpcCrouch 0x00CC #1
    ssGobjLookAt 0x00CC 0x00BC
    ssNpcSetTargetNormal 0x00CC
    ssXAPlay #106
    end
  endevent
  event 5 0x006A
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssXAPlay 0x01B8
    endif
    end
  endevent
  event 5 0x01B8
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssXAPlay #29
      ssNpcCrouch 0x00CC #0
      ssNpcChangeWeapon 0x00CC #10
      ssGobjLookAt 0x00CC 0x0083
      ssNpcSetTarget 0x00CC 0x0083
    endif
    end
  endevent
  event 8 0x0003
    ssNpcSetMissFire 0x00CC #1
    ssNpcSetFireMode 0x00CC #3
    ssNpcSetTarget 0x00CC 0x0083
    end
  endevent
  event 8 0x0002
    ssNpcForcePath #60 0x0014
    end
  endevent
  event 34 0x0006
    ssNpcSetMissFire 0x00CC #0
    ssVarSet #2 0x0001
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssXAStop #0
    ssModelOp #5 0x003C
    ssNpcCrouch 0x00CC #1
    ssVarSet 0x8001 #1
    ssNpcChangeWeapon 0x00CC #10
    ssNpcSetTargetNormal 0x00CC
    ssNpcSetFireMode 0x00CC #0
    ssNpcSetTargetNormal 0x8200
    ssNpcTeleportToPoint 0x00CC #9
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssBoxEnable 0x00F2
    ssNpcEnable #88
    ssNpcEnable #89
    ssNpcSetAwareness #88 0x0002
    ssNpcSetAwareness #89 0x0002
    ssNpcSetFireMode #88 0x0001
    ssNpcSetFireMode #89 0x0001
    ssNpcStop #88
    ssNpcStop #89
    ssNpcCrouch #88 0x0001
    ssNpcCrouch #89 0x0001
    ssBoxEnable #41
    ssObjectiveAdd #3 0x0001
    ssObjectiveCompleted #0
    ssScriptDisable #3
    end
  endevent
  leftover 0x0004FE0C
endscript

script SWATCHICK02
  flags 0x06020401
  data 0x00B2 0x00B3 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 5 +13
  event 1 0x0000
    ssBoxEnable #42
    ssGobjEnable #17
    end
  endevent
  event 16 0x0000
    ssNpcForcePath 0x00CC #7
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x00B2 /not
      cond ssNpcIsAlive 0x00B3 /not,and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssBoxDisable #42
      ssScriptEnable #4
      ssVarSet #3 0x0063
      ssScriptDisable #5
    endif
    end
  endevent
  event 33 0x0011
    ssNpcActivateImmediate #61
    ssModelOp #4 0x003D
    ssScriptEnable #1
    ssNpcStop #61
    ssGabeTeleport 0x00D4 #25
    ssXAPlay #37
    end
  endevent
  event 5 0x0025
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcForcePath #61 0x0007
      ssXAPlay #107
    endif
    end
  endevent
  event 34 0x0011
    ssNpcCrouch 0x8200 #0
    ssVarSet #2 0x0001
    ssXAStop #0
    ssModelOp #5 0x003D
    ssTimerSet #1 0x00A0
    ssTimerSet #2 0x00A0
    ssNpcSetHitpoints 0x00CC 0x0258
    ssNpcMoveNormal 0x00CC
    ssNpcCrouch 0x00CC #0
    ssNpcRun 0x00CC #1
    ssNpcForcePath 0x00CC #7
    ssNpcSetTarget 0x00CC 0x00B3
    ssNpcSetFireMode 0x00CC #2
    ssCheckpoint #0
    end
  endevent
  event 3 0x002A
    if
      cond ssNpcIsAlive 0x00B2
      cond ssNpcIsAlive 0x00B3 /and
    then
      ssBoxDisable #42
      ssDo #0
    endif
    if
      cond ssNpcIsAlive 0x00B2
      cond ssNpcIsAlive 0x00B3 /not,and
    then
      ssBoxDisable #42
      ssDo #0
    endif
    if
      cond ssNpcIsAlive 0x00B3
      cond ssNpcIsAlive 0x00B2 /not,and
    then
      ssBoxDisable #42
      ssDo #0
    endif
    if
      cond ssNpcIsAlive 0x00B3 /not
      cond ssNpcIsAlive 0x00B2 /not,and
    then
      ssBoxDisable #42
    endif
    end
  endevent
  event 31 0x00B2
    ssNpcCrouch 0x00B2 #1
    ssTimerSet #1 0x00B4
    ssTimerSet #3 0x0000
    end
  endevent
  event 31 0x00B3
    ssNpcCrouch 0x00B3 #1
    ssTimerSet #2 0x00B4
    ssTimerSet #4 0x0000
    end
  endevent
  event 8 0x0001
    ssNpcCrouch 0x00B2 #0
    ssNpcSetFireMode 0x00B2 #2
    ssTimerSet #3 0x0005
    end
  endevent
  event 8 0x0002
    ssNpcCrouch 0x00B3 #0
    ssNpcSetFireMode 0x00B3 #2
    ssTimerSet #4 0x0005
    end
  endevent
  event 8 0x0003
    ssDo #0
    end
  endevent
  event 8 0x0004
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcSetTarget 0x8200 0x00CC
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTargetHitProbability 0x8200 #3
    end
  endevent
  event 9 0x00CC
    if
      cond ssDATAIsEqual 0x000E
    then
      ssXAPlay 0x017C
      ssNpcForcePath 0x00CC #7
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssTimerSet #1 0x0000
      ssTimerSet #2 0x0000
      ssTimerSet #3 0x0000
      ssTimerSet #4 0x0000
      ssBoxDisable #42
      ssTimerSet #5 0x0014
      ssXAPlay 0x00B6
    endif
    end
  endevent
  event 8 0x0005
    ssScriptEnable #3
    ssScriptDisable #5
    end
  endevent
  leftover 0x0011E10B
endscript

script SWAT_CHICK
  flags 0x03020301
  data 0x00B2 0x00B3 0x0000 0x0000
  timers 0 0 0
  start event 3 +14
  event 1 0x0000
    ssScriptEnable #2
    ssXAAttenuate #60
    ssXAPlayGobj 0x00B5 0x00CC
    ssNpcEnable 0x00CC
    ssNpcSetFireMode 0x00CC #1
    ssNpcStop 0x00CC
    ssNpcCrouch 0x00CC #1
    end
  endevent
  event 3 0x00F7
    ssTimerSet #2 0x0028
    ssNpcCrouch 0x00CC #1
    ssTimerSet #0 0x0078
    ssBoxDisable 0x00F7
    end
  endevent
  event 8 0x0002
    ssXAPlay 0x0142
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00CC 0x000C
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssTimerSet #0 0x0000
      ssVarSet #2 0x0063
      ssNpcActivateImmediate 0x8200
      ssNpcForcePath 0x00B2 #1
      ssNpcForcePath 0x00B3 #1
      ssNpcCrouch 0x8200 #1
      ssNpcSetFireMode 0x8200 #1
      ssNpcSetTarget 0x8200 0x00CC
      ssScriptEnable #5
      ssScriptDisable #6
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #2 0x0063
    ssXAPlay 0x0124
    ssNpcCrouch 0x00CC #0
    ssNpcSetTarget 0x00CC 0x00B2
    ssNpcSetFireMode 0x00CC #2
    ssNpcForcePath 0x00CC #7
    ssNpcEnable 0x8200
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTarget 0x8200 0x00CC
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTargetHitProbability 0x8200 #3
    ssTimerSet #1 0x0058
    end
  endevent
  event 8 0x0001
    ssGobjDamage 0x00CC 0x03E8
    end
  endevent
  leftover 0x4ABC0B82
endscript

script FINAL_ACTIVATION
  flags 0x02060901
  data 0x0067 0x006B 0x006C 0x0050 0x0054 0x0055 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 19
  event 1 0x0000
    ssBoxEnable #5
    ssBoxEnable #6
    ssBoxEnable 0x008F
    ssBoxEnable 0x0090
    ssBoxEnable #81
    end
  endevent
  event 3 0x0005
    ssNpcEnable 0x8300
    ssNpcCrouch #108 0x0001
    end
  endevent
  event 3 0x0006
    ssNpcEnable 0x8300
    end
  endevent
  event 3 0x0004
    ssNpcDisable 0x8300
    end
  endevent
  event 3 0x0051
    ssNpcForcePath #80 0x0002
    ssNpcSetAwareness #80 0x0002
    ssBoxDisable #81
    end
  endevent
  event 3 0x008F
    ssNpcEnable 0x8103
    end
  endevent
  event 3 0x008D
    ssNpcDisable 0x8103
    end
  endevent
  event 3 0x0090
    ssNpcEnable 0x8103
    end
  endevent
  event 3 0x008E
    ssNpcDisable 0x8103
    end
  endevent
  event 3 0x008C
    ssVarSet #6 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x0050
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
      ssNpcDisable 0x8103
      ssBoxDisable 0x008F
      ssBoxDisable 0x0090
      ssBoxEnable #98
      ssBoxEnable #99
      ssVarSet #6 0x0002
    endif
    end
  endevent
  event 3 0x0062
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcEnable #86
    endif
    end
  endevent
  event 3 0x0060
    ssNpcDisable #86
    end
  endevent
  event 3 0x0063
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcEnable #86
    endif
    end
  endevent
  event 3 0x0061
    ssNpcDisable #86
    end
  endevent
  event 3 0x00EC
    ssNpcSetFireMode 0x00CB #2
    ssNpcSetTargetHitProbability 0x00CB #3
    ssNpcSetHeadShot 0x00CB #1
    ssNpcSetTarget 0x00CB 0x0083
    end
  endevent
  event 3 0x00EE
    ssNpcEnable 0x00CB
    ssNpcStop 0x00CB
    end
  endevent
  event 3 0x00ED
    ssNpcDisable 0x00CB
    end
  endevent
  event 13 0x00CB
    ssTimerSet #1 0x003C
    ssVarSet #7 0x0001
    ssBoxDisable 0x00EE
    ssTimerSet #0 0x0064
    ssXAStop #0
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #84 0x0004
    ssNpcForcePath #85 0x0001
    ssNpcEnable #86
    end
  endevent
  event 8 0x0000
    ssNpcDisable 0x00CB
    end
  endevent
  event 9 0x0054
    ssNpcMoveNormal #84
    end
  endevent
  event 9 0x0055
    ssNpcMoveNormal #85
    end
  endevent
  event 3 0x0026
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcEnable 0x8204
      ssBoxEnable #39
      ssBoxDisable #38
    endif
    end
  endevent
  event 3 0x0027
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcEnable 0x8204
    endif
    end
  endevent
  event 3 0x0024
    ssNpcDisable 0x8204
    end
  endevent
  event 3 0x0028
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcEnable 0x8204
    endif
    end
  endevent
  event 3 0x0025
    ssNpcDisable 0x8204
    end
  endevent
  event 3 0x005E
    ssNpcEnable #83
    end
  endevent
  event 3 0x005C
    ssNpcDisable #83
    end
  endevent
  event 3 0x005F
    ssNpcEnable #83
    end
  endevent
  event 3 0x005D
    ssNpcDisable #83
    end
  endevent
  event 3 0x0059
    ssNpcForcePath #83 0x0001
    ssBoxDisable #89
    end
  endevent
  event 9 0x0053
    ssNpcStop #83
    ssNpcSetTarget #83 0x0083
    ssNpcCrouch #83 0x0001
    ssNpcSetFireMode #83 0x0001
    end
  endevent
  event 3 0x005A
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssNpcCrouch #83 0x0000
      ssNpcMoveNormal #83
      ssNpcSetFireMode #83 0x0002
      ssBoxDisable #90
      ssBoxDisable #91
    endif
    end
  endevent
  event 3 0x005B
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssNpcCrouch #83 0x0000
      ssNpcMoveNormal #83
      ssNpcSetFireMode #83 0x0002
      ssBoxDisable #90
      ssBoxDisable #91
    endif
    end
  endevent
  event 31 0x0053
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssNpcCrouch #83 0x0000
      ssNpcMoveNormal #83
      ssNpcSetFireMode #83 0x0002
      ssBoxDisable #90
      ssBoxDisable #91
    endif
    end
  endevent
  event 25 0x0053
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssNpcCrouch #83 0x0000
      ssNpcMoveNormal #83
      ssNpcSetFireMode #83 0x0002
      ssBoxDisable #90
      ssBoxDisable #91
    endif
    end
  endevent
  leftover 0x00CBCD0C
endscript

script VAN_CRASH
  flags 0x04FF0001
  timers 0 0 0 0
  start events +0
  event 14 0x00CB
    ssNpcEnable #84
    ssNpcEnable #85
    ssNpcStop #84
    ssNpcStop #85
    ssNpcCrouch 0x00CB #1
    ssGobjLookAt 0x00CB 0x0083
    ssNpcSetTarget 0x00CB 0x0083
    ssNpcSetHeadAimingTarget 0x00CB 0x0083
    ssNpcSetFireMode 0x00CB #1
    ssXAPlay #122
    ssTimerSet #3 0x0082
    ssTimerSet #0 0x0087
    ssTimerSet #1 0x0089
    ssTimerSet #2 0x008D
    ssGobjSetDisableNever 0x00CB #1
    end
  endevent
  event 5 0x007A
    ssNpcSetFireMode 0x00CB #2
    end
  endevent
  event 8 0x0003
    ssNpcTeleportToPoint 0x00CB #1
    end
  endevent
  event 8 0x0000
    ssGobjEnable #113
    end
  endevent
  event 8 0x0001
    ssGobjEnable #64
    end
  endevent
  event 8 0x0002
    ssGobjDamage 0x00CB 0x03E8
    end
  endevent
  event 21 0x0071
    ssGobjMessage #44 0x0010
    ssGobjSetDisableNever 0x00CB #0
    ssGobjDamage #113 0x03E8
    end
  endevent
  tail 0x00CB
  leftover 0x06D506D4
endscript

script COP_HOTEL_DEATH
  flags 0x04020301
  data 0x0061 0x0062 0x0000 0x0000
  timers 0 0 0 0
  start event 2 +7
  event 1 0x0000
    ssNpcEnable 0x00CA
    ssGobjSetDisableNever 0x00CA #1
    ssNpcStop 0x00CA
    ssNpcSetAwareness 0x00CA #3
    end
  endevent
  event 14 0x00CA
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssVarSet #2 0x0063
      ssBoxDisable 0x00EB
      ssGobjLookAt 0x00CA 0x0083
      ssNpcSetTarget 0x00CA 0x0083
      ssNpcSetFireMode 0x00CA #1
      ssTimerSet #3 0x0028
      ssXAAttenuate #90
      ssXAPlayGobj 0x00A1 0x00CA
      ssNpcRadio 0x00CA #2
    endif
    end
  endevent
  event 3 0x00EB
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssVarSet #2 0x0063
      ssBoxDisable 0x00EB
      ssGobjLookAt 0x00CA 0x0083
      ssNpcSetTarget 0x00CA 0x0083
      ssNpcSetFireMode 0x00CA #1
      ssTimerSet #3 0x0028
      ssXAAttenuate #90
      ssXAPlayGobj 0x00A1 0x00CA
      ssNpcRadio 0x00CA #2
    endif
    end
  endevent
  event 8 0x0003
    ssTimerSet #0 0x0019
    end
  endevent
  event 3 0x0101
    ssBoxDisable 0x0101
    ssTimerSet #3 0x0000
    ssNpcSetTarget 0x00CA 0x0083
    ssNpcSetFireMode 0x00CA #3
    ssNpcSetHeadShot 0x00CA #1
    ssNpcSetTargetHitProbability 0x00CA #3
    ssTimerSet #0 0x0000
    ssNpcEnable 0x8200
    ssNpcRun 0x8200 #1
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTarget 0x8200 0x00CA
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTargetHitProbability #98 0x0003
    ssNpcForcePath #97 0x0006
    ssNpcForcePath #98 0x0005
    end
  endevent
  event 8 0x0000
    ssBoxDisable 0x0101
    ssNpcEnable 0x8200
    ssNpcRun 0x8200 #1
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTarget 0x8200 0x00CA
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTargetHitProbability #98 0x0003
    ssNpcForcePath #97 0x0006
    ssNpcForcePath #98 0x0005
    ssNpcSetHeadShot 0x00CA #0
    ssNpcSetTarget 0x00CA 0x00EE
    ssNpcSetTargetHitProbability 0x00CA #0
    end
  endevent
  event 13 0x00CA
    ssNpcSetHeadShot 0x8200 #0
    ssNpcSetTarget 0x8200 0x0083
    ssNpcSetFireMode 0x8200 #2
    end
  endevent
  event 9 0x0062
    ssNpcCrouch #98 0x0001
    end
  endevent
  event 9 0x0061
    ssNpcMoveNormal #97
    end
  endevent
  leftover 0x00000002
endscript

script BURNING_DEBRIS
  flags 0x03000101
  data 0x0000 0x0000
  timers 0 0 0
  timerpad 0x494E
  start events +16
  event 13 0x005A
    ssVarInc #0
    end
  endevent
  event 13 0x0049
    ssVarInc #0
    ssVarSet 0x8000 #1
    end
  endevent
  event 3 0x000F
    ssScriptEnable #7
    ssBoxDisable #15
    end
  endevent
  event 8 0x0000
    ssTimerSet #1 0x0028
    end
  endevent
  event 8 0x0001
    ssNpcSetHitpoints #73 0x012C
    ssGobjDamage #73 0x03E8
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssGobjShow #52
    ssGobjShow #53
    ssTimerSet #2 0x0014
    end
  endevent
  event 8 0x0002
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssObjectiveFailed #1
    endif
    if
      cond ssObjectiveIsCompleted 0x0001
    then
      ssBoxDisable 0x008B
      ssBoxDisable 0x00D8
      ssScriptDisable #10
    endif
    end
  endevent
  tail 0x4C41
  leftover 0x0000004C
endscript

script LOWERING_INFERNO
  flags 0x00FF0601
  data 0x0045 0x0048 0x0049 0x0060 0x0063 0x0064
  start event 11 +3
  event 1 0x0000
    ssNpcEnable #90
    ssNpcStop #90
    ssBoxDisable #10
    ssBoxEnable #14
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssGobjMessage 0x0084 #4
    endif
    end
  endevent
  event 3 0x0076
    ssNpcEnable #90
    end
  endevent
  event 3 0x0075
    ssNpcDisable #90
    end
  endevent
  event 3 0x0074
    ssBoxDisable #116
    ssNpcSetAwareness #90 0x0002
    ssNpcRun #90 0x0001
    ssNpcForcePath #90 0x0008
    end
  endevent
  event 9 0x005A
    ssNpcMoveNormal #90
    ssNpcSetOnFire #90
    ssNpcRun #90 0x0001
    end
  endevent
  event 3 0x007F
    if
      cond ssHARD 0x0000
    then
      ssBoxDisable #127
      ssNpcEnable #109
      ssNpcForcePath #109 0x0007
      ssNpcSetAwareness #109 0x0002
      ssNpcSetFireMode #109 0x0003
    endif
    end
  endevent
  event 9 0x006D
    if
      cond ssHARD 0x0000
    then
      ssNpcMoveNormal #109
    endif
    end
  endevent
  event 3 0x0081
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #109
    endif
    end
  endevent
  event 3 0x0080
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable #109
    endif
    end
  endevent
  event 3 0x00C6
    ssNpcEnable 0x8200
    ssBoxDisable 0x00C6
    ssNpcStop #72
    ssNpcCrouch #69 0x0001
    end
  endevent
  event 25 0x0045
    ssNpcCrouch #69 0x0000
    ssNpcMoveNormal #69
    ssNpcSetFireMode #69 0x0000
    end
  endevent
  event 3 0x00C7
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x00C4
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x00C8
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x00C5
    ssNpcDisable 0x8200
    end
  endevent
  event 13 0x0045
    ssNpcSetFireMode #72 0x0003
    ssNpcForcePath #72 0x0008
    end
  endevent
  event 9 0x0048
    ssNpcMoveNormal #72
    end
  endevent
  event 3 0x003F
    ssBoxDisable #63
    ssNpcSetHeadShot #72 0x0001
    ssNpcSetTargetHitProbability #72 0x0003
    ssNpcSetFireMode #72 0x0002
    end
  endevent
  event 3 0x0040
    ssNpcSetTarget #73 0x0083
    ssNpcSetHeadShot #73 0x0001
    ssNpcSetFireMode #73 0x0000
    ssNpcMoveNormal #73
    end
  endevent
  event 3 0x007A
    ssNpcForcePath #99 0x0005
    ssBoxDisable #122
    end
  endevent
  event 3 0x007B
    ssNpcForcePath #100 0x0001
    ssBoxDisable #123
    end
  endevent
  event 9 0x0064
    ssNpcMoveNormal #100
    ssNpcSetTarget 0x8402 0x0083
    ssNpcSetAwareness 0x8402 #2
    end
  endevent
  event 9 0x0063
    ssNpcMoveNormal #99
    end
  endevent
  event 3 0x0009
    ssNpcDisable 0x8200
    ssNpcDisable 0x00CA
    ssNpcDisable #97
    ssNpcDisable #98
    ssNpcEnable 0x8402
    ssNpcStop 0x8402
    ssBoxEnable #7
    ssBoxEnable #10
    ssBoxDisable #9
    end
  endevent
  event 3 0x000A
    ssNpcDisable #97
    ssNpcDisable #98
    ssNpcEnable 0x8402
    end
  endevent
  event 3 0x0008
    ssNpcDisable 0x8402
    ssNpcEnable #97
    ssNpcEnable #98
    end
  endevent
  event 3 0x0007
    ssNpcDisable 0x8402
    ssBoxDisable #7
    ssScriptDisable #11
    end
  endevent
  tail 0x8200
  leftover 0xCD07FF00
endscript

script FIREY_GRAVE
  flags 0x00FF0401
  data 0x005B 0x005C 0x005E 0x005F
  start event 11 +1
  event 1 0x0000
    ssBoxDisable #31
    ssBoxDisable 0x00E2
    ssBoxDisable 0x00E3
    end
  endevent
  event 16 0x0000
    ssGobjMessage 0x0084 #17
    end
  endevent
  event 3 0x001D
    ssBoxEnable #30
    ssNpcEnable 0x8200
    ssNpcForcePath #91 0x0005
    ssNpcForcePath #92 0x0005
    ssBoxDisable #29
    end
  endevent
  event 3 0x001E
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001B
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x001F
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001C
    ssNpcDisable 0x8200
    end
  endevent
  event 9 0x005B
    ssNpcMoveNormal #91
    end
  endevent
  event 9 0x005C
    ssNpcMoveNormal #92
    end
  endevent
  event 3 0x0078
    ssNpcEnable #93
    end
  endevent
  event 3 0x00E2
    ssNpcEnable 0x8202
    end
  endevent
  event 3 0x00E0
    ssNpcDisable 0x8202
    end
  endevent
  event 3 0x00E3
    ssNpcEnable 0x8202
    end
  endevent
  event 3 0x00E1
    ssNpcDisable 0x8202
    end
  endevent
  event 3 0x0082
    ssXARadio #45 0x0000
    ssBoxDisable 0x0082
    end
  endevent
  event 5 0x002D
    ssObjectiveAdd #2 0x0001
    end
  endevent
  event 10 0x00BB
    ssBoxEnable 0x00DE
    ssBoxEnable 0x00DF
    ssBoxEnable 0x00E6
    ssBoxEnable 0x00E7
    ssBoxDisable #24
    ssBoxDisable #23
    ssXARadio #90 0x0001
    ssBoxDisable 0x0082
    ssScriptEnable #10
    ssBoxEnable 0x00E2
    ssBoxEnable 0x00E3
    ssGobjHide #25
    ssGobjHide #27
    ssVarSet 0x8002 #1
    ssGobjEnable 0x00B6
    end
  endevent
  event 5 0x005A
    ssNpcEnable 0x8202
    ssNpcForcePath #94 0x000A
    ssNpcForcePath #95 0x0008
    ssNpcSetTarget 0x8202 0x0083
    ssObjectiveCompleted #2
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
  event 3 0x000C
    ssBoxDisable #12
    ssLevelDisableNPCs #0
    ssScriptEnable #11
    ssScriptDisable #12
    ssBoxEnable #16
    end
  endevent
  leftover 0xC505FF00
endscript

script ACTIVATION02
  flags 0x02FF0401
  data 0x0057 0x0068 0x006A 0x0072
  timers 0 0
  start event 7 +2
  event 1 0x0000
    ssGobjSetDisableNever #73 0x0000
    ssNpcDisable #73
    ssTimerSet #0 0x012C
    ssNpcSetTarget 0x8400 0x0083
    ssNpcSetAwareness 0x8400 #2
    ssNpcEnable #106
    ssNpcForcePath #106 0x0003
    ssNpcEnable #104
    ssNpcForcePath #104 0x000C
    end
  endevent
  event 9 0x006A
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcMoveNormal #106
    endif
    end
  endevent
  event 9 0x0068
    ssNpcCrouch #104 0x0001
    ssNpcSetHeadShot #104 0x0001
    end
  endevent
  event 8 0x0000
    ssNpcDisable 0x00C8
    ssNpcEnable #87
    ssNpcForcePath #87 0x0001
    ssTimerSet #1 0x00C8
    end
  endevent
  event 8 0x0001
    ssNpcDisable 0x00C8
    ssNpcEnable #114
    end
  endevent
  event 9 0x0057
    ssNpcCrouch #87 0x0001
    end
  endevent
  event 3 0x00EA
    ssNpcEnable 0x8400
    end
  endevent
  event 3 0x00E9
    ssNpcDisable 0x8400
    end
  endevent
  leftover 0x00000000
endscript

script TWO_DYING_COPS
  flags 0x03FF0201
  data 0x00C8 0x00C9
  timers 0 0 0
  start event 0 +30
  event 1 0x0000
    ssGobjSetActivationDist #40
    ssGobjSetActivationDist 0x8200
    ssNpcEnable 0x8200
    ssNpcStop 0x00C9
    ssNpcEnable #73
    ssNpcInvulnerable #73
    ssGobjSetDisableNever 0x8200 #1
    ssGobjSetDisableNever #73 0x0001
    ssNpcForcePath 0x00C8 #5
    ssNpcSetTarget #73 0x00C9
    ssNpcSetMissFire #73 0x0001
    ssNpcSetFireMode #73 0x0003
    ssNpcSetTarget 0x8200 0x0049
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetFireMode 0x00C9 #3
    ssXAPlayGobj 0x00F7 0x00C8
    end
  endevent
  event 9 0x00C8
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcCrouch 0x00C8 #1
      ssNpcSetFireMode 0x00C9 #3
      ssNpcSetTarget 0x00C8 0x0049
      ssTimerSet #0 0x0078
      ssTimerSet #2 0x0075
    endif
    end
  endevent
  event 8 0x0002
    ssNpcTeleportToPoint 0x00C9 #2
    end
  endevent
  event 8 0x0000
    ssGobjDamage #40 0x03E8
    ssBoxDisable 0x00F9
    ssGobjDamage 0x00C9 0x03E8
    ssNpcSetOnFire 0x00C9
    ssTimerSet #1 0x0050
    end
  endevent
  event 13 0x0028
    ssXAPlayGobj 0x016E 0x00C8
    ssNpcForcePath 0x00C8 #7
    ssNpcSetTarget #73 0x00C8
    end
  endevent
  event 8 0x0001
    ssGobjDamage 0x00C8 0x03E8
    ssNpcForcePath #73 0x0004
    ssNpcSetMissFire #73 0x0000
    end
  endevent
  event 9 0x0049
    ssNpcCrouch #73 0x0001
    ssNpcSetTargetNormal #73
    ssGobjSetDisableNever 0x8200 #0
    ssGobjSetDisableNever #73 0x0000
    ssNpcDisable #73
    ssScriptEnable #13
    ssScriptDisable #14
    end
  endevent
  event 3 0x00F9
    ssNpcSetHitpoints 0x00C9 0x00FA
    ssGobjDamage #40 0x03E8
    ssGobjDamage 0x00C8 0x03E8
    ssNpcSetOnFire 0x00C9
    ssGobjDamage 0x00C9 0x03E8
    ssNpcSetMissFire #73 0x0000
    ssNpcSetTargetNormal #73
    ssNpcMoveNormal #73
    ssGobjSetDisableNever 0x8200 #0
    ssGobjSetDisableNever #73 0x0000
    ssNpcDisable #73
    ssNpcSetHitpoints #73 0x0190
    ssNpcDisable 0x8200
    ssScriptEnable #13
    ssScriptDisable #14
    ssBoxDisable 0x00F9
    end
  endevent
  leftover 0x26A80000
endscript

script VANS
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +2
  event 1 0x0000
    ssGobjDisable #111
    ssGobjDisable #112
    end
  endevent
  event 3 0x00FA
    ssGobjEnable #111
    ssGobjEnable #112
    ssBoxDisable 0x00FA
    end
  endevent
  event 21 0x006F
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXARadio 0x0096 #2
      ssVarSet #0 0x0063
    endif
    end
  endevent
  tail 0x0E00
  leftover 0xFF0000FA
endscript

script ACTIVATION
  flags 0x00000201
  data 0x0000 0x0000
  start event 2 +4
  event 1 0x0000
    ssBoxDisable #18
    ssBoxDisable #125
    ssBoxDisable #79
    ssBoxDisable #88
    ssBoxDisable #71
    ssBoxDisable 0x0086
    ssNpcCrouch #78 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsActive 0x0033
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssNpcForcePath #51 0x0001
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 13 0x0051
    ssXARadio #74 0x0000
    ssBoxDisable 0x008A
    end
  endevent
  event 5 0x004A
    ssObjectiveAdd #1 0x0001
    ssParameterAdd #0
    ssCheckpoint #0
    end
  endevent
  event 3 0x0011
    ssBoxEnable #18
    ssBoxDisable #17
    end
  endevent
  event 9 0x0033
    ssNpcCrouch #51 0x0001
    ssNpcMoveNormal #51
    end
  endevent
  event 24 0x0033
    ssNpcCrouch #51 0x0000
    ssGobjDamage #66 0x03E8
    ssNpcSetTarget #51 0x0083
    end
  endevent
  event 13 0x0042
    ssBoxEnable 0x00DB
    end
  endevent
  event 3 0x003A
    ssNpcCrouch #71 0x0001
    ssNpcSetTargetHitProbability #71 0x0003
    ssNpcMoveNormal #71
    ssNpcSetAwareness #71 0x0002
    ssBoxDisable #58
    end
  endevent
  event 3 0x0041
    ssNpcEnable #74
    ssNpcSetAwareness #74 0x0002
    ssNpcForcePath #74 0x0001
    ssNpcRun #74 0x0001
    ssBoxDisable #65
    end
  endevent
  event 3 0x0044
    ssBoxEnable #71
    ssNpcEnable #75
    ssNpcRun #75 0x0001
    ssNpcSetTarget #75 0x0083
    ssNpcForcePath #75 0x0008
    ssNpcSetAwareness #75 0x0002
    ssBoxDisable #68
    end
  endevent
  event 3 0x004D
    ssNpcSetAwareness #79 0x0002
    ssNpcForcePath #79 0x0002
    ssBoxDisable #77
    end
  endevent
  event 3 0x0050
    ssNpcEnable #79
    ssNpcStop #79
    ssBoxDisable #80
    ssBoxEnable #79
    end
  endevent
  event 3 0x0056
    ssNpcEnable #82
    ssBoxEnable #88
    ssNpcSetAwareness #82 0x0002
    ssNpcForcePath #82 0x0006
    ssBoxDisable #86
    end
  endevent
  event 3 0x007E
    ssNpcEnable #105
    ssNpcForcePath #105 0x0001
    ssNpcSetTarget #105 0x0083
    ssNpcSetFireMode #105 0x0003
    ssBoxEnable #125
    ssBoxDisable #126
    end
  endevent
  event 3 0x0083
    ssBoxEnable 0x0086
    ssNpcEnable #76
    ssNpcEnable #77
    ssNpcForcePath #76 0x0002
    ssNpcForcePath #77 0x0006
    ssNpcSetTarget #76 0x0083
    ssNpcSetTarget #77 0x0083
    ssNpcSetAwareness #76 0x0002
    ssNpcSetAwareness #77 0x0002
    ssNpcSetFireMode #76 0x0003
    ssNpcSetFireMode #77 0x0003
    ssBoxDisable 0x0083
    end
  endevent
  event 9 0x0047
    ssNpcMoveNormal #71
    end
  endevent
  event 9 0x004B
    ssNpcMoveNormal #75
    end
  endevent
  event 9 0x004C
    ssNpcMoveNormal #76
    end
  endevent
  event 9 0x004D
    ssNpcMoveNormal #77
    end
  endevent
  event 9 0x0043
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcMoveNormal #67
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcCrouch #67 0x0001
    endif
    end
  endevent
  event 9 0x004F
    ssNpcMoveNormal #79
    end
  endevent
  event 3 0x0034
    ssNpcEnable #67
    end
  endevent
  event 3 0x0033
    ssNpcDisable #67
    end
  endevent
  event 3 0x0035
    ssNpcSetFireMode #68 0x0001
    end
  endevent
  event 4 0x0035
    ssNpcSetFireMode #68 0x0000
    end
  endevent
  event 14 0x0044
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #1 0x0063
      ssNpcSetAwareness #68 0x0002
      ssNpcSetFireMode #68 0x0000
      ssNpcSetTarget #68 0x0083
    endif
    end
  endevent
  event 3 0x0038
    ssNpcEnable #68
    end
  endevent
  event 3 0x0036
    ssNpcDisable #68
    end
  endevent
  event 3 0x0039
    ssNpcEnable #68
    end
  endevent
  event 3 0x0037
    ssNpcDisable #68
    end
  endevent
  event 3 0x003D
    ssNpcEnable #71
    end
  endevent
  event 3 0x003B
    ssNpcDisable #71
    end
  endevent
  event 3 0x003E
    ssNpcEnable #71
    end
  endevent
  event 3 0x003C
    ssNpcDisable #71
    end
  endevent
  event 3 0x0043
    ssNpcEnable #74
    end
  endevent
  event 3 0x0042
    ssNpcDisable #74
    end
  endevent
  event 3 0x0047
    ssNpcEnable #75
    end
  endevent
  event 3 0x0045
    ssNpcDisable #75
    end
  endevent
  event 3 0x0048
    ssNpcEnable #75
    end
  endevent
  event 3 0x0046
    ssNpcDisable #75
    end
  endevent
  event 3 0x004B
    ssNpcEnable #78
    end
  endevent
  event 3 0x0049
    ssNpcDisable #78
    end
  endevent
  event 3 0x004C
    ssNpcEnable #78
    end
  endevent
  event 3 0x004A
    ssNpcDisable #78
    end
  endevent
  event 14 0x004E
    ssNpcCrouch #78 0x0000
    ssNpcMoveNormal #78
    ssNpcSetAwareness #78 0x0002
    end
  endevent
  event 3 0x004F
    ssNpcEnable #79
    end
  endevent
  event 3 0x004E
    ssNpcDisable #79
    end
  endevent
  event 3 0x0055
    ssNpcEnable #81
    end
  endevent
  event 3 0x0054
    ssNpcDisable #81
    end
  endevent
  event 3 0x0052
    ssNpcSetHeadShot #81 0x0001
    ssNpcSetTargetHitProbability #81 0x0003
    ssNpcSetFireMode #81 0x0002
    ssNpcSetTarget #81 0x0083
    end
  endevent
  event 3 0x0053
    ssBoxDisable #83
    ssNpcSetAwareness #81 0x0002
    ssNpcRun #81 0x0001
    ssNpcDestinationPoint #81 0x0008
    ssNpcSetTarget #81 0x0083
    end
  endevent
  event 9 0x0051
    ssNpcCrouch #81 0x0001
    ssNpcSetFireMode #81 0x0003
    end
  endevent
  event 3 0x0058
    ssNpcEnable #82
    end
  endevent
  event 3 0x0057
    ssNpcDisable #82
    end
  endevent
  event 3 0x007D
    ssNpcEnable #105
    end
  endevent
  event 3 0x007C
    ssNpcDisable #105
    end
  endevent
  event 3 0x0014
    ssNpcEnable #51
    end
  endevent
  event 3 0x0013
    ssNpcDisable #51
    end
  endevent
  event 3 0x0086
    ssNpcEnable #76
    ssNpcEnable #77
    end
  endevent
  event 3 0x0084
    ssNpcDisable #76
    ssNpcDisable #77
    end
  endevent
  event 3 0x0087
    ssNpcEnable #76
    ssNpcEnable #77
    end
  endevent
  event 3 0x0085
    ssNpcDisable #76
    ssNpcDisable #77
    end
  endevent
  event 3 0x00BD
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssBoxDisable 0x00BD
    ssScriptEnable #14
    ssGobjHide 0x00A5
    ssGobjHide 0x00A6
    ssGobjHide #63
    ssScriptDisable #16
    end
  endevent
  leftover 0xFF0006CD
endscript

script FIRESUPRESSION
  flags 0x00FF5001
  data 0x0019 0x001B 0x001C 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x008C 0x008D 0x008E 0x008F 0x0090 0x009D 0x009E 0x009F 0x00A0 0x00A1 0x00A2 0x00A3 0x00A4 0x00A7 0x00A8 0x00A9 0x00AA 0x001A 0x0097 0x0098 0x0099 0x009A 0x009B 0x009C 0x001F 0x0020 0x00A1 0x00A2 0x0021 0x009D 0x009E 0x009F 0x00A0 0x00A3 0x00A4 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x008C 0x008D 0x008E 0x008F 0x0090 0x009D 0x009E 0x009F 0x00A0 0x00A1 0x00A2 0x00A3 0x00A4 0x00A7 0x00A8 0x00A9 0x00AA 0x00B7 0x00B8 0x00B9 0x00BA 0x0018 0x0092 0x0093 0x0094 0x0095 0x00AB 0x00AC 0x00AD
  start 0xAD4
  event 1 0x0000
    ssGobjHide 0x9B00
    ssGobjHide 0x871B
    ssGobjHide #62
    ssBoxDisable 0x00DE
    ssBoxDisable 0x00DF
    ssBoxDisable 0x00E6
    ssBoxDisable 0x00E7
    end
  endevent
  event 3 0x00CE
    ssGobjSetActivationDist 0x00B1
    ssGobjSetActivationDist 0x0091
    ssGobjShow 0x00B1
    ssGobjShow 0x0091
    end
  endevent
  event 3 0x00CD
    ssGobjHide 0x00B1
    ssGobjHide 0x0091
    end
  endevent
  event 3 0x001A
    ssGobjShow #62
    end
  endevent
  event 3 0x0019
    ssGobjHide #62
    end
  endevent
  event 3 0x00E6
    ssGobjEnable 0x00B5
    ssGobjShow 0x00B5
    ssGobjShow 0x00B7
    ssGobjShow 0x00B8
    end
  endevent
  event 3 0x00E7
    ssGobjShow 0x00B5
    ssGobjShow 0x00B7
    ssGobjShow 0x00B8
    end
  endevent
  event 3 0x00E4
    ssGobjHide 0x00B5
    ssGobjHide 0x00B7
    ssGobjHide 0x00B8
    end
  endevent
  event 3 0x00E5
    ssGobjHide 0x00B5
    ssGobjHide 0x00B7
    ssGobjHide 0x00B8
    end
  endevent
  event 3 0x00DE
    ssGobjShow 0x00B6
    ssGobjShow 0x00B9
    ssGobjShow 0x00BA
    end
  endevent
  event 3 0x00DF
    ssGobjHide 0x00B5
    ssGobjShow 0x00B6
    ssGobjShow 0x00B9
    ssGobjShow 0x00BA
    end
  endevent
  event 3 0x00DD
    ssGobjHide 0x00B6
    ssGobjHide 0x00B9
    ssGobjHide 0x00BA
    end
  endevent
  event 3 0x0001
    ssGobjShow 0x9B00
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssGobjHide #25
      ssGobjHide #27
    endif
    end
  endevent
  event 3 0x0000
    ssGobjHide 0x9B00
    end
  endevent
  event 3 0x00D6
    ssGobjShow 0x871B
    end
  endevent
  event 3 0x00D4
    ssGobjHide 0x871B
    end
  endevent
  event 3 0x00D5
    ssGobjHide 0x871B
    end
  endevent
  event 3 0x0031
    ssGobjShow 0x8422
    end
  endevent
  event 3 0x002F
    ssGobjHide 0x8422
    end
  endevent
  event 3 0x0030
    ssGobjHide 0x8422
    end
  endevent
  event 3 0x0016
    ssGobjShow 0x8726
    end
  endevent
  event 3 0x0015
    ssGobjHide 0x8726
    end
  endevent
  event 3 0x002D
    ssGobjHide 0x9B2D
    end
  endevent
  event 3 0x00CC
    ssGobjHide 0x9B2D
    end
  endevent
  event 3 0x002B
    ssGobjHide 0x8848
    end
  endevent
  event 3 0x002C
    ssGobjHide 0x8848
    end
  endevent
  event 3 0x00C9
    ssGobjShow 0x8848
    end
  endevent
  event 3 0x00CA
    ssGobjShow 0x8848
    end
  endevent
  event 3 0x00CB
    ssGobjShow 0x8848
    end
  endevent
  event 3 0x00C2
    ssBoxDisable 0x00C2
    ssBoxEnable #3
    end
  endevent
  event 3 0x0003
    ssGobjShow #5
    end
  endevent
  event 3 0x0002
    ssGobjHide #5
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #12
    ssXARadio #1 0x0000
    end
  endevent
  event 34 0x000C
    ssXAStop #0
    ssNpcEnable #67
    ssNpcSetAwareness #67 0x0002
    ssNpcRun #67 0x0001
    ssNpcForcePath #67 0x0002
    ssScriptDisable #18
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x01000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x554F
  start events +96
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssGobjDisable #111
    ssGobjDisable #112
    ssGobjDisable #54
    ssBoxDisable 0x00F8
    ssBoxDisable #7
    ssBoxDisable #30
    ssBoxDisable #14
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable 0x008F
    ssBoxDisable 0x0090
    ssBoxDisable #98
    ssBoxDisable #99
    ssBoxDisable #98
    ssBoxDisable #99
    ssBoxDisable #39
    ssBoxDisable #81
    ssBoxDisable #42
    ssBoxDisable 0x00F2
    ssBoxDisable #41
    ssBoxDisable #16
    ssScriptEnable #16
    ssScriptEnable #15
    ssScriptEnable #17
    ssBoxDisable 0x00DB
    ssGobjHide 0x00B7
    ssGobjHide 0x00B8
    ssGobjDisable 0x00B5
    ssGobjHide #52
    ssGobjHide #53
    ssGobjHide #5
    ssBoxDisable #3
    ssGobjHide 0x00B4
    ssGobjHide 0x00B1
    ssGobjHide 0x0091
    ssNpcCASAction 0x00CC 0x005A
    ssGobjRadarBlink #73 0x0001
    ssGobjRadarBlink #90 0x0001
    ssGobjRadarBlink 0x00B2 #1
    ssGobjRadarBlink 0x00B3 #1
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 16 0x0000
    ssNpcCASAction 0x00CC 0x005A
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssNpcSetMissFire #78 0x0001
      ssTimerSet #0 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetMissFire #78 0x0000
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssScriptEnable #18
      ssVarSet #3 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsFailed 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0002
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0003
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0004
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 3 0x0017
    ssGobjDamage 0x0083 0x03E8
    ssGobjDamage 0x0083 0x03E8
    end
  endevent
  event 3 0x0018
    ssGobjDamage 0x0083 0x03E8
    ssGobjDamage 0x0083 0x03E8
    end
  endevent
  event 3 0x0102
    ssXARadio 0x00A0 #0
    ssBoxDisable 0x0102
    end
  endevent
  event 3 0x00C0
    ssScriptEnable #14
    ssBoxDisable 0x00C0
    end
  endevent
  event 3 0x00BC
    ssScriptDisable #13
    ssBoxDisable 0x00BC
    end
  endevent
  event 3 0x00BF
    ssScriptEnable #12
    ssBoxDisable 0x00BF
    end
  endevent
  event 3 0x00C1
    ssScriptEnable #8
    ssBoxDisable 0x00C1
    end
  endevent
  event 3 0x00BA
    ssScriptEnable #6
    ssBoxDisable 0x00BA
    end
  endevent
  event 3 0x00BE
    ssScriptEnable #9
    ssBoxDisable 0x00BE
    end
  endevent
  event 3 0x008A
    ssXARadio #74 0x0000
    ssObjectiveAdd #1 0x0001
    ssParameterAdd #0
    ssCheckpoint #0
    ssBoxDisable 0x008A
    ssNpcRadarBlink #1
    end
  endevent
  event 3 0x008B
    ssGobjEnable 0x00D8
    ssBoxDisable 0x008B
    end
  endevent
  event 33 0x00D8
    ssGabeTeleport 0x00DA #18
    ssXARadio #127 0x0000
    end
  endevent
  event 3 0x00D8
    ssXAPlay 0x00CC
    ssObjectiveFailed #1
    ssBoxDisable 0x00D8
    end
  endevent
  event 3 0x00A4
    ssXARadio #75 0x0000
    ssBoxDisable 0x00A4
    end
  endevent
  event 5 0x004B
    ssObjectiveAdd #0 0x0001
    ssCheckpoint #0
    end
  endevent
  event 13 0x004E
    ssBoxDisable 0x0088
    end
  endevent
  event 3 0x0089
    ssBoxDisable 0x0089
    ssVarSet #5 0x0001
    ssCheckpoint #0
    end
  endevent
  event 3 0x00C3
    ssBoxDisable 0x00C3
    ssCheckpoint #0
    end
  endevent
  event 21 0x0008
    ssGobjHide #8
    end
  endevent
  event 21 0x0009
    ssGobjHide #9
    end
  endevent
  event 21 0x000A
    ssGobjHide #10
    end
  endevent
  event 21 0x000B
    ssGobjHide #11
    end
  endevent
  event 40 0x00CC
    ssXAStop #0
    ssObjectiveFailed #0
    end
  endevent
  event 3 0x0020
    ssFogTerrain 0x1000 #2
    end
  endevent
  event 3 0x0021
    ssFogTerrain 0x0258 #2
    end
  endevent
  event 3 0x0022
    ssFogTerrain 0x0258 #2
    end
  endevent
  event 3 0x0023
    ssFogTerrain 0x1000 #2
    end
  endevent
  event 3 0x0032
    ssNpcSetHitpoints #73 0x015E
    ssBoxDisable #50
    end
  endevent
  event 3 0x0093
    ssGobjMessage #4 0x0011
    ssGobjMessage 0x0084 #5
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 3 0x0091
    ssGobjMessage #4 0x0010
    ssGobjMessage 0x0086 #17
    ssGobjMessage 0x0084 #4
    end
  endevent
  event 3 0x0094
    ssGobjMessage 0x0084 #5
    end
  endevent
  event 3 0x0092
    ssGobjMessage 0x0084 #4
    end
  endevent
  event 3 0x00A1
    ssGobjMessage #4 0x0011
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 3 0x00A0
    ssGobjMessage #4 0x0010
    ssGobjMessage 0x0086 #17
    end
  endevent
  event 3 0x009C
    ssGobjMessage 0x0086 #17
    end
  endevent
  event 4 0x009C
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 3 0x009D
    ssGobjMessage 0x0086 #17
    end
  endevent
  event 4 0x009D
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 3 0x009E
    ssGobjMessage 0x0086 #17
    end
  endevent
  event 4 0x009E
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 3 0x009F
    ssGobjMessage 0x0086 #17
    end
  endevent
  event 4 0x009F
    ssGobjMessage 0x0086 #16
    end
  endevent
  event 10 0x0032
    ssCheatEnable #12
    ssXAPlay 0x01F1
    end
  endevent
  event 3 0x00DB
    ssGobjShow 0x00B4
    end
  endevent
  event 3 0x00DC
    ssGobjShow 0x00B4
    end
  endevent
  event 3 0x00D9
    ssGobjHide 0x00B4
    end
  endevent
  event 3 0x00DA
    ssGobjHide 0x00B4
    end
  endevent
  event 3 0x0010
    ssGobjDamage 0x0083 0x03E8
    end
  endevent
  leftover 0x2D4D4143
endscript
