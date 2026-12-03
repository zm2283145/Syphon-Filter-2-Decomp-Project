; SCRIPT/SLUMS2.SS: 18 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script FAKEGABECHANGEWEAPON
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssVarSetInfo #0 0x0000
    if
      cond ssWeaponIsEqual 0x0000 0x0000
    then
      ssNpcChangeWeapon #53 0x0000
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0001
    then
      ssNpcChangeWeapon #53 0x0001
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0002
    then
      ssNpcChangeWeapon #53 0x0002
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0003
    then
      ssNpcChangeWeapon #53 0x0003
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0005
    then
      ssNpcChangeWeapon #53 0x0005
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0006
    then
      ssNpcChangeWeapon #53 0x0006
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0007
    then
      ssNpcChangeWeapon #53 0x0007
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0008
    then
      ssNpcChangeWeapon #53 0x0008
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0009
    then
      ssNpcChangeWeapon #53 0x0009
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000A
    then
      ssNpcChangeWeapon #53 0x000A
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000B
    then
      ssNpcChangeWeapon #53 0x000B
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000C
    then
      ssNpcChangeWeapon #53 0x000C
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000D
    then
      ssNpcChangeWeapon #53 0x000D
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000E
    then
      ssNpcChangeWeapon #53 0x000E
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x000F
    then
      ssNpcChangeWeapon #53 0x000F
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0010
    then
      ssNpcChangeWeapon #53 0x0010
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0011
    then
      ssNpcChangeWeapon #53 0x0011
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0012
    then
      ssNpcChangeWeapon #53 0x0012
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0013
    then
      ssNpcChangeWeapon #53 0x0013
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0014
    then
      ssNpcChangeWeapon #53 0x0014
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0015
    then
      ssVarSet 0x8002 #1
      ssNpcChangeWeapon #53 0x0015
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0016
    then
      ssNpcChangeWeapon #53 0x0016
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0017
    then
      ssNpcChangeWeapon #53 0x0017
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0018
    then
      ssNpcChangeWeapon #53 0x0018
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0019
    then
      ssNpcChangeWeapon #53 0x0019
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x001A
    then
      ssNpcChangeWeapon #53 0x001A
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x001B
    then
      ssNpcChangeWeapon #53 0x001B
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x001C
    then
      ssNpcChangeWeapon #53 0x001C
    endif
    if
      cond ssWeaponIsEqual 0x0000 0x0020
    then
      ssNpcChangeWeapon #53 0x0020
    endif
    ssScriptDisable #1
    end
  endevent
  leftover 0xA4000005
endscript

script HIGHLANDER
  flags 0x03000101
  data 0x0000 0x0000
  timers 0 0 0
  start event 0 +14
  event 1 0x0000
    ssVarSetRandom #0 0x0003
    ssNpcSetMissFire 0x0136 #0
    ssNpcSetMissFire 0x0129 #0
    ssNpcSetHeadShot 0x0136 #1
    ssNpcSetTargetHitProbability 0x0136 #3
    ssNpcSetHeadShot 0x0129 #1
    ssNpcSetTargetHitProbability 0x0129 #3
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSurrender 0x0129 #0
      ssNpcForcePath 0x0129 #21
      ssNpcChangeWeapon 0x0129 #3
      ssNpcSetTarget 0x0129 0x0136
      ssNpcSetFireMode 0x0129 #3
      ssTimerSet #1 0x0014
      ssXAPlayGobj 0x0165 0x0129
      ssVarSet #0 0x0003
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcForcePath 0x0136 #21
      ssNpcSetTarget 0x0136 0x0129
      ssNpcSetFireMode 0x0136 #3
      ssNpcSetHeadShot 0x0136 #1
      ssVarSet #0 0x0004
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssNpcSurrender 0x0129 #0
      ssNpcForcePath 0x0136 #21
      ssNpcChangeWeapon 0x0129 #3
      ssNpcSetTarget 0x0129 0x00E0
      ssNpcSetFireMode 0x0129 #3
      ssNpcSetTargetHitProbability 0x0129 #3
      ssTimerSet #2 0x0028
      ssNpcSetTarget 0x0136 0x0129
      ssVarSet #0 0x0005
    endif
    end
  endevent
  event 13 0x0129
    if
      cond ssVarIsEqual 0x0000 0x0003
      cond ssNpcIsAlive 0x0136 /not,and
    then
      ssTimerSet #0 0x0000
      ssObjectiveFailed #2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
      cond ssNpcIsAlive 0x0136 /and
    then
      ssXAPlay 0x0127
      ssTimerSet #0 0x0000
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssTimerSet #0 0x0000
      ssXAPlayGobj 0x00E7 0x0136
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssTimerSet #0 0x0000
      ssXAPlayGobj 0x00E6 0x0136
    endif
    end
  endevent
  event 5 0x0127
    ssGobjEnable #43
    end
  endevent
  event 5 0x00E6
    ssGobjEnable #43
    end
  endevent
  event 5 0x00E7
    ssGobjEnable #43
    end
  endevent
  event 8 0x0002
    ssNpcSetHitpoints 0x0129 #2
    ssNpcSetMissFire 0x0136 #0
    ssNpcSetFireMode 0x0136 #2
    ssNpcSetHeadShot 0x0136 #1
    ssNpcSetTargetHitProbability 0x0136 #3
    end
  endevent
  event 13 0x0136
    ssNpcSetTarget 0x0129 0x00E0
    ssNpcSetHeadShot 0x0129 #0
    ssNpcSetTargetHitProbability 0x0129 #0
    ssTimerSet #0 0x001E
    ssObjectiveFailed #2
    end
  endevent
  event 8 0x0001
    ssNpcSetHitpoints 0x0136 #2
    ssNpcSetMissFire 0x0129 #0
    ssNpcSetTargetHitProbability 0x0129 #3
    ssNpcSetHeadShot 0x0129 #1
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadShot 0x0129 #1
    ssNpcSetTargetHitProbability 0x0129 #3
    end
  endevent
  tail 0x0005
  leftover 0x00000280
endscript

script ROOFTOP
  flags 0x05000101
  data 0x0000 0x0000
  timers 0 0 0 0 0
  timerpad 0x4550
  start event 1
  event 1 0x0000
    ssGobjSetDisableNever 0x0136 #1
    ssGobjSetDisableNever 0x0129 #1
    ssNpcActivateImmediate 0x0136
    ssNpcStop 0x0136
    ssGobjSetActivationDist 0x0136
    ssGobjEnable #47
    end
  endevent
  event 33 0x002F
    ssGabeTeleport #54 0x0030
    ssNpcDisable 0x00C6
    ssNpcDisable 0x00C7
    ssNpcDisable 0x00C8
    ssNpcDisable 0x00D4
    ssNpcActivateImmediate #53
    ssModelOp #4 0x0035
    ssGobjSetDisableNever #53 0x0001
    ssScriptEnable #1
    ssNpcStop #53
    ssTimerSet #1 0x0046
    ssNpcSetFireMode #53 0x0001
    ssNpcActivateImmediate 0x0129
    ssGobjSetActivationDist 0x0129
    ssTimerSet #0 0x0014
    ssNpcRun 0x0136 #1
    ssNpcRun 0x0129 #1
    ssNpcSetTarget 0x0136 0x0129
    ssNpcSetFireMode 0x0136 #2
    ssNpcSetMissFire 0x0136 #1
    ssNpcForcePath 0x0129 #17
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x0136 #16
    end
  endevent
  event 8 0x0001
    ssNpcRun #53 0x0001
    ssNpcForcePath #53 0x0003
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssNpcSetFireMode #53 0x0001
      ssNpcSetTarget #53 0x0129
      ssNpcSetMissFire #53 0x0001
      ssNpcForcePath #53 0x0007
    endif
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssNpcSetFireMode #53 0x0002
      ssNpcSetTarget #53 0x0129
      ssNpcSetMissFire #53 0x0001
      ssNpcForcePath #53 0x0007
    endif
    end
  endevent
  event 9 0x0035
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #53
      ssGobjLookAt #53 0x0129
      ssTimerSet #2 0x000A
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop #53
    endif
    end
  endevent
  event 9 0x0129
    ssNpcSetFireMode 0x0136 #1
    ssNpcSetHitpoints 0x0129 0x0190
    ssNpcSurrender 0x0129 #1
    ssNpcSetFireMode 0x0136 #1
    ssXAPlay 0x0128
    ssNpcSetFireMode #53 0x0001
    end
  endevent
  event 9 0x0136
    ssNpcStop 0x0136
    end
  endevent
  event 18 0x002F
    ssNpcTeleportToPoint 0x0136 #16
    ssNpcTeleportToPoint 0x0129 #17
    ssNpcSurrender 0x0129 #1
    end
  endevent
  event 34 0x002F
    ssGobjSetDisableNever #53 0x0000
    ssXAStop #0
    ssModelOp #5 0x0035
    ssGobjLookAt 0x0136 0x0129
    ssGobjLookAt 0x0129 0x00E0
    ssTimerSet #3 0x001E
    ssBoxEnable #30
    end
  endevent
  event 8 0x0003
    ssXAPlay #32
    end
  endevent
  event 5 0x0020
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssTimerSet #4 0x0050
    endif
    end
  endevent
  event 3 0x001E
    if
      cond ssNpcIsAlive 0x0129
    then
      ssXAStop #0
      ssBoxDisable #30
      ssNpcSetMissFire 0x0129 #0
      ssNpcSurrender 0x0129 #0
      ssNpcChangeWeapon 0x0129 #3
      ssNpcSetTarget 0x0129 0x0136
      ssNpcSetFireMode 0x0129 #2
      ssNpcSetHeadShot 0x0129 #1
      ssNpcSetTargetHitProbability 0x0129 #3
      ssXAPlay 0x0165
      ssVarSet #0 0x0001
      ssTimerSet #4 0x0000
      ssTimerSet #3 0x0000
    endif
    end
  endevent
  event 13 0x0129
    ssBoxDisable #30
    ssVarSet #0 0x0001
    ssXAStop #0
    ssTimerSet #4 0x0000
    ssTimerSet #3 0x0000
    ssGobjEnable #43
    end
  endevent
  event 8 0x0004
    ssScriptEnable #2
    ssScriptDisable #3
    end
  endevent
  leftover 0xC905FF00
endscript

script FLOOR_FOUR
  flags 0x06070A01
  data 0x00C9 0x00CA 0x00CB 0x00C6 0x00C7 0x00C8 0x00D4 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 12 +15
  event 13 0x00DB
    ssGobjEnable 0x0126
    end
  endevent
  event 1 0x0000
    ssNpcInvulnerable 0x00DC
    ssNpcInvulnerable 0x00D8
    ssNpcEnable 0x8403
    ssNpcStop 0x8403
    ssVarSet #7 0x0001
    ssNpcSetFireMode 0x00C7 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8403 /all
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssBoxEnable #19
      ssBoxDisable #100
      ssBoxDisable #99
      ssTimerSet #0 0x000A
      ssVarSet #7 0x0002
    endif
    end
  endevent
  event 3 0x0064
    ssNpcDisable 0x8403
    ssNpcEnable 0x8300
    ssNpcCrouch 0x8300 #1
    end
  endevent
  event 3 0x0063
    ssNpcDisable 0x8300
    ssNpcEnable 0x8403
    ssNpcCrouch 0x8403 #1
    end
  endevent
  event 3 0x0040
    ssNpcForcePath 0x00C6 #8
    ssBoxDisable #64
    ssNpcRun 0x00C6 #1
    end
  endevent
  event 9 0x00C6
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcStop 0x00C6
      ssNpcSetFireMode 0x00C6 #2
      ssTimerSet #5 0x0050
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssNpcCrouch 0x00C6 #1
      ssNpcSetHeadShot 0x00C6 #1
    endif
    end
  endevent
  event 8 0x0005
    ssNpcSetFireMode 0x00C6 #0
    ssNpcForcePath 0x00C6 #19
    end
  endevent
  event 3 0x0041
    ssNpcRun 0x00C7 #1
    ssNpcForcePath 0x00C7 #1
    ssBoxDisable #65
    end
  endevent
  event 3 0x0042
    ssNpcForcePath 0x00C7 #15
    ssBoxDisable #66
    end
  endevent
  event 9 0x00C7
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcSetFireMode 0x00C7 #2
      ssNpcSetTargetHitProbability 0x00C7 #3
      ssTimerSet #4 0x0050
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop 0x00C7
      ssNpcSetFireMode 0x00C7 #0
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcCrouch 0x00C7 #1
      ssNpcSetHeadShot 0x00C7 #1
    endif
    end
  endevent
  event 8 0x0004
    ssNpcSetTargetHitProbability 0x00C7 #0
    ssNpcSetFireMode 0x00C7 #1
    ssNpcForcePath 0x00C7 #7
    end
  endevent
  event 25 0x00C8
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0063
      ssNpcCrouch 0x00C8 #0
      ssNpcRun 0x00C8 #1
      ssNpcMoveNormal 0x00C8
      if
        cond ssVarIsEqual 0x0009 0x0000
      then
        ssNpcForcePath 0x00C8 #17
      endif
    endif
    end
  endevent
  event 9 0x00C8
    if
      cond ssDATAIsEqual 0x0003
    then
      ssTimerSet #2 0x0050
      ssNpcCrouch 0x00C8 #1
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      ssVarSet #9 0x0063
      ssNpcCrouch 0x00C8 #1
      ssTimerSet #3 0x005A
    endif
    end
  endevent
  event 8 0x0002
    ssNpcCrouch 0x00C8 #0
    ssNpcRun 0x00C8 #1
    ssNpcForcePath 0x00C8 #17
    end
  endevent
  event 8 0x0003
    ssNpcSetHeadShot 0x00C8 #1
    end
  endevent
  event 3 0x0043
    ssNpcRun 0x00D4 #1
    ssNpcForcePath 0x00D4 #7
    ssBoxDisable #67
    end
  endevent
  event 9 0x00D4
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcCrouch 0x00D4 #1
      ssNpcSetTarget 0x00D4 0x00E0
      ssTimerSet #1 0x0064
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot 0x00D4 #1
    end
  endevent
  event 3 0x0047
    ssGobjEnable 0x00DC
    ssNpcForcePath 0x00C8 #3
    ssNpcCrouch 0x00C8 #1
    ssBoxDisable #71
    end
  endevent
  event 21 0x00DC
    ssNpcSetHitpoints 0x00DC 0x0384
    end
  endevent
  event 8 0x0000
    ssNpcDisable 0x8300
    ssScriptEnable #3
    ssScriptDisable #4
    end
  endevent
  leftover 0x00000000
endscript

script THERESA_TRAPPED
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssGobjEnable 0x0124
    ssBoxEnable #25
    end
  endevent
  event 33 0x0124
    ssGabeTeleport 0x0125 #41
    ssGobjSetDisableNever 0x0135 #0
    ssNpcDisable 0x0135
    ssNpcEnable 0x0137
    ssNpcStop 0x0137
    ssGobjLookAt 0x0137 0x00E0
    ssXAPlay #112
    ssTimerSet #0 0x002D
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x0137 #15
    end
  endevent
  event 34 0x0124
    ssNpcDisable 0x0137
    ssTimerSet #0 0x0000
    ssScriptDisable #5
    ssCheckpoint #0
    end
  endevent
  leftover 0xC805FF00
endscript

script PUNISHERS
  flags 0x01FF0401
  data 0x00BB 0x00BC 0x00BD 0x00BE
  timers 0
  timerpad 0x424F
  start 0xBC
  event 1 0x0000
    ssNpcEnable 0x8400
    ssNpcSetAwareness 0x8400 #2
    ssNpcRun 0x8400 #1
    ssNpcSetFireMode 0x8400 #2
    ssNpcSetHeadShot 0x8400 #1
    ssNpcSetTarget 0x8400 0x0135
    ssNpcSetTargetHitProbability 0x8400 #3
    ssNpcSetFireMode 0x8400 #3
    ssNpcForcePath 0x00BB #3
    ssNpcForcePath 0x00BC #3
    ssNpcForcePath 0x00BD #4
    ssNpcForcePath 0x00BE #5
    ssTimerSet #0 0x0050
    ssNpcMoveNormal 0x0135
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsAlive 0x00BB /not
      cond ssNpcIsAlive 0x00BC /not,and
      cond ssNpcIsAlive 0x00BD /not,and
      cond ssNpcIsAlive 0x00BE /not,and
    then
      ssGobjDamage 0x0135 0x03E8
      ssGobjDamage 0x0135 0x03E8
    endif
    end
  endevent
  leftover 0x00000000
endscript

script FLOOR01_MOVING_ON
  flags 0x05080C01
  data 0x00B8 0x00B9 0x00BA 0x0037 0x00BB 0x00BC 0x00BD 0x00BE 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 15 +8
  event 1 0x0000
    ssGobjEnable #44
    ssVarSet #8 0x0001
    ssVarSet #9 0x0001
    end
  endevent
  event 33 0x002C
    ssTimerSet #4 0x0014
    ssGabeTeleport 0x00DF #42
    ssNpcChangeWeapon 0x0135 #23
    end
  endevent
  event 8 0x0004
    ssXAPlay #88
    end
  endevent
  event 34 0x002C
    ssTimerSet #4 0x0000
    ssXAStop #0
    ssNpcDisable 0x8300
    ssNpcEnable 0x8404
    ssNpcSetHeadShot 0x8404 #1
    ssNpcSetTargetHitProbability 0x8404 #3
    ssNpcSetTarget 0x8404 0x00E0
    ssNpcStop 0x8404
    ssNpcCrouch 0x0135 #0
    ssNpcRun 0x0135 #1
    ssNpcForcePath 0x0135 #34
    end
  endevent
  event 9 0x0135
    if
      cond ssDATAIsEqual 0x0022
    then
      ssNpcCrouch 0x0135 #1
      ssVarSet #11 0x0001
      ssTimerSet #3 0x0064
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssGabeIsNear 0x0135 0x0010 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssXAPlayGobj 0x015F 0x0135
      ssTimerSet #0 0x0096
    endif
    end
  endevent
  event 8 0x0000
    ssScriptEnable #6
    ssVarSet #11 0x0063
    ssScriptDisable #7
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8404 /all
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssVarSet #10 0x0001
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
      cond ssGabeIsNear 0x0135 0x0010 /and
    then
      ssNpcThrowGrenade 0x0135 #35
      ssTimerSet #0 0x0000
      ssTimerSet #3 0x0000
      ssVarSet #11 0x0063
    endif
    end
  endevent
  event 24 0x0135
    ssNpcChangeWeapon 0x0135 #9
    ssGobjMessage 0x8103 #16
    ssNpcSetFireMode 0x8404 #1
    ssNpcForcePath 0x00BB #3
    ssNpcForcePath 0x00BC #3
    ssNpcForcePath 0x00BD #4
    ssNpcForcePath 0x00BE #5
    ssTimerSet #1 0x0096
    ssNpcCrouch 0x0135 #0
    ssNpcRun 0x0135 #1
    ssNpcForcePath 0x0135 #43
    ssVarSet #8 0x0002
    ssBoxEnable #111
    end
  endevent
  event 9 0x00BB
    ssNpcCASAction 0x00BB 0x008B
    end
  endevent
  event 9 0x00BC
    ssNpcCASAction 0x00BC 0x008B
    end
  endevent
  event 9 0x00BD
    ssNpcCASAction 0x00BD 0x008B
    end
  endevent
  event 9 0x00BE
    ssNpcCASAction 0x00BE 0x008B
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode 0x8404 #0
    ssNpcSetAwareness 0x8404 #2
    ssNpcMoveNormal 0x8404
    ssNpcForcePath 0x00BB #11
    end
  endevent
  event 9 0x00BB
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcMoveNormal 0x00BB
    endif
    end
  endevent
  event 3 0x006F
    if
      cond ssNpcIsAlive 0x00BB /not
      cond ssNpcIsAlive 0x00BC /not,and
      cond ssNpcIsAlive 0x00BD /not,and
      cond ssNpcIsAlive 0x00BE /not,and
    then
      ssBoxDisable #111
      ssTimerSet #2 0x0000
      ssTimerSet #0 0x0000
      ssScriptEnable #5
      ssScriptDisable #7
    else
      ssTimerSet #0 0x0000
      ssScriptEnable #6
    endif
    end
  endevent
  leftover 0x4B4F4D53
endscript

script FLOOR01_SCRIPT
  flags 0x02020301
  data 0x00B9 0x00BA 0x0000 0x0000
  timers 0 0
  start event 2 +16
  event 1 0x0000
    ssGobjSetActivationDist 0x8200
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetFireMode 0x0135 #2
    ssNpcForcePath 0x00B9 #1
    ssNpcForcePath 0x0135 #26
    ssNpcForcePath 0x00BA #7
    ssNpcRun 0x00BA #1
    ssBoxDisable #20
    ssNpcSetTarget 0x0135 0x00B9
    end
  endevent
  event 9 0x00B9
    if
      cond ssNpcIsDead 0x0135
    then
      ssNpcMoveNormal 0x00B9
    endif
    end
  endevent
  event 13 0x00B9
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssGobjSetDisableNever 0x00B9 #0
      ssNpcSetHeadShot 0x0135 #0
      ssNpcSetTargetHitProbability 0x0135 #0
      ssNpcForcePath 0x0135 #31
      ssNpcSetTarget 0x0135 0x00BA
      ssTimerSet #1 0x0028
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssGobjSetDisableNever 0x00B9 #0
      ssNpcSetHeadShot 0x0135 #0
      ssNpcSetTargetHitProbability 0x0135 #0
      ssNpcSetTarget 0x0135 0x00BA
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode 0x0135 #0
    end
  endevent
  event 9 0x00BA
    ssNpcStop 0x00BA
    ssNpcCrouch 0x00BA #1
    end
  endevent
  event 9 0x0135
    if
      cond ssDATAIsEqual 0x001A
    then
      ssNpcSetTarget 0x0135 0x00B9
      ssNpcSetHeadShot 0x0135 #1
      ssNpcSetTargetHitProbability 0x0135 #3
    endif
    if
      cond ssDATAIsEqual 0x001F
    then
      ssVarSet #2 0x0001
      ssNpcStop 0x0135
      ssNpcCrouch 0x0135 #1
      ssNpcSetAwareness 0x00B8 #2
      ssNpcRun 0x00B8 #1
      ssBoxDisable #63
      ssNpcSetTarget 0x00B8 0x0135
      ssNpcForcePath 0x00B8 #7
      ssNpcSetHitpoints 0x0135 0x012C
    endif
    end
  endevent
  event 9 0x00B8
    ssNpcSetTargetHitProbability 0x00B8 #3
    ssNpcSetHeadShot 0x00B8 #1
    ssNpcSetFireMode 0x00B8 #2
    end
  endevent
  event 13 0x00B8
    if
      cond ssNpcIsAlive 0x0135
    then
      ssTimerSet #0 0x000A
      ssGobjSetDisableNever 0x00B8 #0
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsAlive 0x0135
    then
      ssXAPlay 0x011B
    endif
    end
  endevent
  event 5 0x011B
    ssGobjSetDisableNever 0x00B8 #0
    ssGobjSetDisableNever 0x00B9 #0
    ssGobjSetDisableNever 0x00BA #0
    ssScriptEnable #7
    ssScriptDisable #8
    end
  endevent
  tail 0x00BA
  leftover 0xC925FF00
endscript

script BASEMENT_FRACAS
  flags 0x00030601
  data 0x00B5 0x00B6 0x00B7 0x0000 0x0000 0x0000
  start 0x100
  event 1 0x0000
    ssXAPlay 0x00E5
    ssVarSet #5 0x0001
    ssVarSet #4 0x0001
    ssVarSet #3 0x0001
    ssNpcMoveNormal 0x0135
    ssNpcRun 0x0135 #1
    ssNpcForcePath 0x0135 #25
    end
  endevent
  event 3 0x0070
    ssVarSet #4 0x0002
    ssBoxDisable #112
    end
  endevent
  event 9 0x0135
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssNpcRun 0x0135 #0
      ssNpcStop 0x0135
      ssXAPlay 0x00F3
      ssScriptDisable #9
    endif
    if
      cond ssVarIsEqual 0x0004 0x0002
    then
      ssNpcRun 0x0135 #0
      ssNpcStop 0x0135
      ssScriptDisable #9
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      ssBoxEnable #7
      ssVarSet #5 0x0002
    endif
    end
  endevent
  leftover 0x00000000
endscript

script BASEMENTMEETING
  flags 0x02030601
  data 0x00B5 0x00B6 0x00B7 0x0000 0x0000 0x0000
  timers 0 0
  start event 3 +17
  event 1 0x0000
    ssXAPlay 0x011A
    ssGobjEnable #2
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0063
    then
      ssGobjSetDisableNever 0x0128 #0
      ssNpcDisable 0x0128
    endif
    end
  endevent
  event 33 0x0002
    ssBoxDisable #3
    ssGobjForceSorting 0x0128 #1
    ssGabeTeleport #16 0x0021
    ssTimerSet #0 0x0064
    ssNpcActivateImmediate 0x8300
    ssNpcActivateImmediate 0x0128
    ssNpcTeleportToPoint 0x0128 #0
    ssNpcTeleportToPoint 0x00B5 #0
    ssNpcTeleportToPoint 0x00B6 #0
    ssNpcTeleportToPoint 0x00B7 #0
    ssNpcTeleportToPoint 0x0135 #1
    ssNpcStop 0x0135
    ssNpcStop 0x0128
    ssNpcStop 0x8300
    ssNpcCrouch 0x0135 #1
    ssGobjSetDisableNever 0x0135 #1
    ssNpcSetAwareness 0x0128 #0
    ssNpcSetAwareness 0x00B5 #0
    ssNpcSetAwareness 0x00B6 #0
    ssNpcSetAwareness 0x00B7 #0
    ssNpcSetAwareness 0x0135 #0
    ssGobjLookAt 0x00B5 0x00B6
    ssGobjLookAt 0x00B6 0x00B5
    ssGobjLookAt 0x00B7 0x0128
    ssGobjLookAt 0x0128 0x00B7
    ssGobjLookAt 0x0135 0x0128
    end
  endevent
  event 34 0x0002
    ssVarSet #5 0x0063
    ssDo #0
    ssTimerSet #0 0x0000
    ssVarSet #3 0x0001
    ssXAStop #0
    ssNpcTeleportToPoint 0x0135 #6
    ssNpcCrouch 0x0135 #0
    ssNpcRun 0x0135 #1
    ssTimerSet #1 0x0014
    ssCheckpoint #0
    end
  endevent
  event 8 0x0001
    ssDo #1
    end
  endevent
  event 8 0x0000
    ssXAPlay #121
    end
  endevent
  event 5 0x0079
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssXAPlay 0x0182
      ssDo #0
    endif
    end
  endevent
  event 5 0x0182
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssXAPlay #9
    endif
    end
  endevent
  event 9 0x00B5
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop 0x00B5
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcMoveNormal 0x00B5
      ssNpcSetTarget 0x00B5 0x00E0
    endif
    end
  endevent
  event 9 0x00B6
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop 0x00B6
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcMoveNormal 0x00B6
      ssNpcSetTarget 0x00B6 0x00E0
    endif
    end
  endevent
  event 9 0x00B7
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop 0x00B7
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcMoveNormal 0x00B7
      ssNpcSetTarget 0x00B7 0x00E0
    endif
    end
  endevent
  event 9 0x0128
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop 0x00B7
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcStop 0x0128
      ssNpcCrouch 0x0128 #1
      ssGobjLookAt 0x0128 0x006D
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0063
      ssNpcSetAwareness 0x8300 #2
      ssNpcRun 0x0128 #1
      ssNpcSetFireMode 0x8300 #1
      ssNpcSetFireMode 0x0135 #1
      ssNpcSetFireMode 0x0128 #1
      ssNpcForcePath 0x00B5 #7
      ssNpcForcePath 0x00B6 #6
      ssNpcForcePath 0x00B7 #6
      ssNpcForcePath 0x0128 #13
    endif
    end
  endevent
  event 11 0x0001
    ssNpcDisable 0x0128
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetTarget 0x8300 0x00E0
    ssNpcSetAwareness 0x0135 #2
    ssNpcSetFireMode 0x0135 #0
    ssNpcSetFireMode 0x00B5 #2
    ssNpcSetFireMode 0x00B6 #0
    ssNpcSetFireMode 0x00B7 #3
    ssNpcSetHeadShot 0x00B6 #1
    ssNpcDisable 0x0128
    ssGobjForceSorting 0x0128 #0
    ssScriptEnable #9
    end
  endevent
  tail 0xFE06
  leftover 0x94000004
endscript

script ACTIVATION
  flags 0x01030601
  data 0x00AF 0x00B0 0x00B1 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 6 +15
  event 1 0x0000
    ssNpcSetTargetHitProbability 0x00BB #3
    ssNpcSetTargetHitProbability 0x00BC #3
    ssNpcSetTargetHitProbability 0x00BD #3
    ssNpcSetTargetHitProbability 0x00BE #3
    end
  endevent
  event 3 0x001C
    ssVarSet #5 0x0001
    end
  endevent
  event 4 0x001C
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x001D
    ssBoxDisable #28
    ssBoxDisable #29
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x00B0 /not
      cond ssNpcIsAlive 0x00B1 /not,and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssTimerSet #0 0x0001
      ssVarSet #4 0x0063
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssNpcSetAwareness 0x8300 #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcSetAwareness 0x8300 #3
    endif
    end
  endevent
  event 25 0x8300
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0063
      ssBoxDisable #11
      ssNpcSetAwareness 0x8300 #2
      ssNpcDestinationPoint 0x00B0 #5
      ssNpcDestinationPoint 0x00B1 #6
      ssNpcStop 0x00AF
      ssNpcSetFireMode 0x00AF #1
      ssTimerSet #0 0x00C8
    endif
    end
  endevent
  event 3 0x000B
    ssVarSet #3 0x0063
    ssBoxDisable #11
    ssNpcSetAwareness 0x8300 #2
    ssNpcDestinationPoint 0x00B0 #5
    ssNpcDestinationPoint 0x00B1 #6
    ssNpcStop 0x00AF
    ssNpcSetFireMode 0x00AF #1
    ssTimerSet #0 0x00C8
    end
  endevent
  event 8 0x0000
    ssVarSet #4 0x0063
    ssNpcSetFireMode 0x00AF #0
    ssNpcDestinationPoint 0x00AF #7
    end
  endevent
  event 9 0x00AF
    ssNpcMoveNormal 0x00AF
    end
  endevent
  event 9 0x00B0
    ssNpcMoveNormal 0x00B0
    end
  endevent
  event 9 0x00B1
    ssNpcMoveNormal 0x00B1
    end
  endevent
  event 3 0x000D
    ssNpcEnable 0x8300
    end
  endevent
  event 3 0x000C
    ssNpcDisable 0x8300
    end
  endevent
  event 3 0x0048
    ssBoxDisable #72
    ssNpcSetHeadShot 0x8300 #1
    ssNpcSetTargetHitProbability 0x8300 #3
    ssNpcSetFireMode 0x8300 #2
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssScriptEnable #3
    end
  endevent
  event 3 0x005C
    ssNpcEnable 0x00BF
    ssNpcEnable 0x00C2
    ssNpcEnable 0x00C4
    end
  endevent
  event 3 0x005D
    ssNpcEnable 0x00C0
    end
  endevent
  event 3 0x005E
    ssNpcDisable 0x00BF
    ssNpcDisable 0x00C2
    ssNpcDisable 0x00C4
    ssNpcEnable 0x00C1
    ssNpcEnable 0x00C3
    ssNpcEnable 0x00C5
    end
  endevent
  event 3 0x005F
    ssNpcDisable 0x00C0
    end
  endevent
  event 3 0x0060
    ssNpcDisable 0x00C1
    ssNpcDisable 0x00C3
    ssNpcDisable 0x00C5
    end
  endevent
  event 3 0x0061
    ssNpcEnable 0x00C1
    ssNpcEnable 0x00C3
    ssNpcEnable 0x00C5
    end
  endevent
  event 3 0x0062
    ssBoxDisable #97
    ssBoxDisable #98
    end
  endevent
  event 3 0x0053
    ssGobjSetDisableNever 0x0133 #0
    ssNpcDisable 0x0133
    ssScriptEnable #4
    ssBoxDisable #83
    end
  endevent
  event 3 0x0005
    ssNpcEnable 0x00B5
    ssNpcEnable 0x00B6
    ssNpcEnable 0x00B7
    end
  endevent
  event 3 0x0004
    ssNpcDisable 0x00B5
    ssNpcDisable 0x00B6
    ssNpcDisable 0x00B7
    end
  endevent
  event 3 0x0017
    ssNpcEnable 0x00B8
    ssGobjSetDisableNever 0x00B8 #1
    ssNpcEnable 0x00B9
    ssGobjSetDisableNever 0x00B9 #1
    ssNpcEnable 0x00BA
    ssGobjSetDisableNever 0x00BA #1
    ssNpcSetAwareness 0x00B8 #0
    ssNpcSetAwareness 0x00B9 #0
    ssNpcSetAwareness 0x00BA #0
    ssBoxEnable #22
    ssBoxDisable #23
    end
  endevent
  event 3 0x0016
    ssNpcEnable 0x00B8
    ssNpcEnable 0x00B9
    ssNpcEnable 0x00BA
    end
  endevent
  event 3 0x0015
    ssNpcDisable 0x00B8
    ssNpcDisable 0x00B9
    ssNpcDisable 0x00BA
    end
  endevent
  event 3 0x006B
    ssBoxDisable #107
    ssNpcActivateImmediate #37
    ssNpcActivateImmediate #38
    ssGobjDamage #37 0x029A
    ssGobjDamage #38 0x029A
    ssGobjForceSorting #37 0x0001
    ssGobjForceSorting #38 0x0001
    end
  endevent
  leftover 0xC305FF00
endscript

script CONTROL_ROOM
  flags 0x05030801
  data 0x00B2 0x00B3 0x00B4 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start events +128
  event 3 0x000F
    ssGobjSetDisableNever 0x0133 #0
    ssLevelDisableNPCs #0
    ssNpcDisable 0x0133
    ssBoxDisable #15
    ssBoxEnable #10
    ssNpcEnable 0x8300
    ssNpcStop 0x8300
    ssNpcEnable 0x0134
    ssNpcStop 0x0134
    ssNpcSetTarget 0x8300 0x00E0
    ssNpcSetFireMode 0x8300 #1
    ssNpcRun 0x8300 #1
    ssNpcCrouch 0x8300 #0
    ssNpcForcePath 0x00B4 #6
    ssTimerSet #0 0x0028
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x00B2 #5
    ssTimerSet #2 0x0050
    ssTimerSet #3 0x0055
    end
  endevent
  event 8 0x0002
    ssNpcForcePath 0x00B3 #2
    end
  endevent
  event 8 0x0003
    ssNpcRun 0x0134 #1
    ssNpcForcePath 0x0134 #9
    end
  endevent
  event 9 0x0134
    if
      cond ssDATAIsEqual 0x0009
    then
      ssXAPlayGobj 0x0144 0x0134
      ssNpcSetTargetHitProbability 0x0134 #3
      ssTimerSet #4 0x000A
      ssNpcSetFireMode 0x0134 #2
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcDisable 0x0134
    endif
    end
  endevent
  event 8 0x0004
    ssNpcSetHeadShot 0x0134 #1
    end
  endevent
  event 11 0x0000
    if
      cond ssNpcIsAlive 0x00B2
    then
      ssNpcSetTarget 0x0134 0x00B2
    endif
    if
      cond ssNpcIsAlive 0x00B2 /not
    then
      ssNpcSetTarget 0x0134 0x00B3
    endif
    if
      cond ssNpcIsAlive 0x00B3 /not
    then
      ssNpcSetTarget 0x0134 0x00B4
    endif
    end
  endevent
  event 13 0x00B2
    if
      cond ssNpcIsAlive 0x00B2
    then
      ssNpcSetTarget 0x0134 0x00B2
    endif
    if
      cond ssNpcIsAlive 0x00B2 /not
    then
      ssNpcSetTarget 0x0134 0x00B3
    endif
    if
      cond ssNpcIsAlive 0x00B3 /not
    then
      ssNpcSetTarget 0x0134 0x00B4
    endif
    end
  endevent
  event 13 0x00B3
    if
      cond ssNpcIsAlive 0x00B2
    then
      ssNpcSetTarget 0x0134 0x00B2
    endif
    if
      cond ssNpcIsAlive 0x00B2 /not
    then
      ssNpcSetTarget 0x0134 0x00B3
    endif
    if
      cond ssNpcIsAlive 0x00B3 /not
    then
      ssNpcSetTarget 0x0134 0x00B4
    endif
    end
  endevent
  event 13 0x00B4
    if
      cond ssNpcIsAlive 0x00B2
    then
      ssNpcSetTarget 0x0134 0x00B2
    endif
    if
      cond ssNpcIsAlive 0x00B2 /not
    then
      ssNpcSetTarget 0x0134 0x00B3
    endif
    if
      cond ssNpcIsAlive 0x00B3 /not
    then
      ssNpcSetTarget 0x0134 0x00B4
    endif
    end
  endevent
  event 9 0x00B2
    ssNpcSetFireMode 0x00B2 #0
    end
  endevent
  event 9 0x00B3
    ssNpcSetFireMode 0x00B3 #2
    end
  endevent
  event 9 0x00B4
    ssNpcSetFireMode 0x00B4 #0
    end
  endevent
  event 3 0x0009
    ssNpcSetMissFire 0x8300 #0
    ssNpcSetHeadShot 0x8300 #1
    ssNpcSetTargetHitProbability 0x8300 #3
    end
  endevent
  event 3 0x000A
    ssNpcSetMissFire 0x8300 #0
    ssNpcSetHeadShot 0x8300 #1
    ssNpcSetTargetHitProbability 0x8300 #3
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssGobjEnable #23
      ssVarSet #3 0x0001
    endif
    end
  endevent
  event 33 0x0017
    ssGobjLookAt 0x0134 0x00E0
    ssXAPlayGobj 0x00B8 0x0134
    end
  endevent
  event 34 0x0017
    ssXAStop #0
    end
  endevent
  event 5 0x00B8
    ssNpcForcePath 0x0134 #2
    end
  endevent
  event 3 0x000E
    ssNpcDisable 0x8300
    end
  endevent
  leftover 0xFF000055
endscript

script SEWERSPLIT
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable 0x00E6
    ssBoxEnable #17
    end
  endevent
  event 33 0x00E6
    ssXAPlay #125
    end
  endevent
  event 34 0x00E6
    ssXAStop #0
    ssNpcSetFireMode 0x0133 #0
    ssBoxDisable #17
    ssObjectiveAdd #0 0x0001
    ssCheckpoint #0
    ssScriptDisable #13
    end
  endevent
  leftover 0x00000000
endscript

script SEWERS
  flags 0x01000301
  data 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x5245
  start event 1 +35
  event 1 0x0000
    ssVarSet #2 0x0001
    ssVarSet #0 0x0001
    ssNpcCrouch 0x0133 #0
    ssNpcForcePath 0x0133 #8
    end
  endevent
  event 9 0x0133
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcStop 0x0133
      ssVarSet #0 0x0007
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssNpcStop 0x0133
      ssVarSet #0 0x0011
      ssXAPlayGobj 0x0137 0x0133
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      ssNpcStop 0x0133
      ssVarSet #0 0x001B
    endif
    if
      cond ssDATAIsEqual 0x0022
    then
      ssNpcStop 0x0133
      ssVarSet #0 0x0020
    endif
    if
      cond ssDATAIsEqual 0x0026
    then
      ssNpcStop 0x0133
      ssVarSet #0 0x0024
      ssVarSet #2 0x0002
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0133 0x000A
      cond ssVarIsEqual 0x0000 0x0007 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcForcePath 0x0133 #19
      ssXAPlayGobj 0x008E 0x0133
      ssVarSet #1 0x0001
    endif
    if
      cond ssGabeIsNear 0x0133 0x0028
      cond ssVarIsEqual 0x0000 0x0011 /and
    then
      ssNpcForcePath 0x0133 #29
    endif
    if
      cond ssVarIsEqual 0x0000 0x001B
    then
      ssNpcForcePath 0x0133 #34
    endif
    if
      cond ssVarIsEqual 0x0000 0x0020
    then
      ssNpcForcePath 0x0133 #38
    endif
    if
      cond ssGabeIsNear 0x0133 0x0028
      cond ssVarIsEqual 0x0002 0x0002 /and
    then
      ssVarSet #2 0x0003
      ssNpcSetFireMode 0x0133 #1
    endif
    end
  endevent
  event 3 0x006E
    ssScriptEnable #13
    ssBoxDisable #110
    end
  endevent
  event 3 0x0057
    ssNpcEnable 0x00CF
    ssNpcEnable 0x00D0
    end
  endevent
  event 3 0x0058
    ssNpcDisable 0x00CF
    ssNpcDisable 0x00D0
    end
  endevent
  event 3 0x0059
    ssNpcEnable 0x00D1
    ssNpcEnable 0x00D2
    end
  endevent
  event 3 0x005A
    ssNpcDisable 0x00D1
    ssNpcDisable 0x00D2
    end
  endevent
  event 10 0x012A
    ssXARadio #63 0x0001
    ssBoxEnable #85
    end
  endevent
  event 5 0x003F
    ssVarSet #2 0x0003
    ssGobjHide 0x00E3
    ssGobjSetDisableNever 0x0133 #0
    ssNpcDisable 0x0133
    ssNpcEnable 0x00D1
    ssNpcEnable 0x00D2
    ssBoxEnable #6
    ssNpcForcePath 0x00D1 #2
    ssNpcForcePath 0x00D2 #4
    ssNpcCrouch 0x00D2 #1
    ssNpcCrouch 0x00D1 #1
    ssNpcSetTarget 0x00D1 0x00E0
    ssNpcSetTarget 0x00D2 0x00E0
    ssBoxDisable #110
    ssBoxEnable #89
    ssVarSet 0x8000 #2
    ssBoxEnable #76
    ssBoxEnable #77
    ssObjectiveCompleted #0
    end
  endevent
  event 9 0x00D1
    ssNpcMoveNormal 0x00D1
    end
  endevent
  event 9 0x00D2
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcCrouch 0x00D2 #1
      ssTimerSet #0 0x0050
      ssNpcMoveNormal 0x00D2
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcThrowGrenade 0x00D2 #8
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCrouch 0x00D2 #0
    ssNpcRun 0x00D2 #1
    ssNpcForcePath 0x00D2 #7
    end
  endevent
  event 24 0x00D2
    ssNpcChangeWeapon 0x00D2 #6
    ssNpcMoveNormal 0x00D2
    end
  endevent
  event 3 0x0021
    ssGeneratorEnable #0
    end
  endevent
  event 4 0x0021
    ssGeneratorDisable #0
    end
  endevent
  event 3 0x0022
    ssGeneratorEnable #1
    end
  endevent
  event 4 0x0022
    ssGeneratorDisable #1
    end
  endevent
  event 3 0x0023
    ssGeneratorEnable #2
    end
  endevent
  event 4 0x0023
    ssGeneratorDisable #2
    end
  endevent
  event 3 0x0024
    ssGeneratorEnable #3
    end
  endevent
  event 4 0x0024
    ssGeneratorDisable #3
    end
  endevent
  event 3 0x0025
    ssGeneratorEnable #4
    end
  endevent
  event 4 0x0025
    ssGeneratorDisable #4
    end
  endevent
  event 3 0x0026
    ssGeneratorEnable #5
    end
  endevent
  event 4 0x0026
    ssGeneratorDisable #5
    end
  endevent
  event 3 0x0027
    ssGeneratorEnable #6
    end
  endevent
  event 4 0x0027
    ssGeneratorDisable #6
    end
  endevent
  event 3 0x0028
    ssGeneratorEnable #7
    end
  endevent
  event 4 0x0028
    ssGeneratorDisable #7
    end
  endevent
  event 3 0x0029
    ssGeneratorEnable #8
    end
  endevent
  event 4 0x0029
    ssGeneratorDisable #8
    end
  endevent
  event 3 0x002A
    ssGeneratorEnable #9
    end
  endevent
  event 4 0x002A
    ssGeneratorDisable #9
    end
  endevent
  event 3 0x002B
    ssGeneratorEnable #10
    end
  endevent
  event 4 0x002B
    ssGeneratorDisable #10
    end
  endevent
  event 3 0x002C
    ssGeneratorEnable #11
    end
  endevent
  event 4 0x002C
    ssGeneratorDisable #11
    end
  endevent
  event 3 0x002D
    ssGeneratorEnable #12
    end
  endevent
  event 4 0x002D
    ssGeneratorDisable #12
    end
  endevent
  event 3 0x002E
    ssGeneratorEnable #13
    end
  endevent
  event 4 0x002E
    ssGeneratorDisable #13
    end
  endevent
  event 3 0x002F
    ssGeneratorEnable #14
    end
  endevent
  event 4 0x002F
    ssGeneratorDisable #14
    end
  endevent
  event 3 0x0030
    ssGeneratorEnable #15
    end
  endevent
  event 4 0x0030
    ssGeneratorDisable #15
    end
  endevent
  event 3 0x0031
    ssGeneratorEnable #16
    end
  endevent
  event 4 0x0031
    ssGeneratorDisable #16
    end
  endevent
  event 3 0x0032
    ssGeneratorEnable #17
    end
  endevent
  event 4 0x0032
    ssGeneratorDisable #17
    end
  endevent
  event 3 0x0033
    ssGeneratorEnable #18
    end
  endevent
  event 4 0x0033
    ssGeneratorDisable #18
    end
  endevent
  event 3 0x0034
    ssGeneratorEnable #19
    end
  endevent
  event 4 0x0034
    ssGeneratorDisable #19
    end
  endevent
  event 3 0x0035
    ssGeneratorEnable #20
    end
  endevent
  event 4 0x0035
    ssGeneratorDisable #20
    end
  endevent
  event 3 0x0036
    ssGeneratorEnable #21
    end
  endevent
  event 4 0x0036
    ssGeneratorDisable #21
    end
  endevent
  event 3 0x0037
    ssGeneratorEnable #22
    end
  endevent
  event 4 0x0037
    ssGeneratorDisable #22
    end
  endevent
  event 3 0x0038
    ssGeneratorEnable #23
    end
  endevent
  event 4 0x0038
    ssGeneratorDisable #23
    end
  endevent
  event 3 0x0039
    ssGeneratorEnable #24
    end
  endevent
  event 4 0x0039
    ssGeneratorDisable #24
    end
  endevent
  event 3 0x003A
    ssGeneratorEnable #25
    end
  endevent
  event 4 0x003A
    ssGeneratorDisable #25
    end
  endevent
  event 3 0x003B
    ssGeneratorEnable #26
    end
  endevent
  event 4 0x003B
    ssGeneratorDisable #26
    end
  endevent
  event 6 0x0000
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0001
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0002
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0003
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0004
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0005
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0006
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0007
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0008
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0009
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x000A
    ssNpcSetFireMode THIS #3
    end
  endevent
  event 6 0x000B
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x000C
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x000D
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x000E
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x000F
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0010
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0011
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0012
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0013
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0014
    ssNpcSetFireMode THIS #2
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0015
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0017
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0018
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0019
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x001A
    ssNpcCrouch THIS #1
    end
  endevent
  tail 0xFF00
  leftover 0x000EC605
endscript

script GEN_CONTROL
  flags 0x00FF0001
  start events +0
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0004
    then
      ssGeneratorSetMaxActive #0 0x0004
      ssGeneratorSetMaxActive #1 0x0004
      ssGeneratorSetMaxActive #2 0x0004
      ssGeneratorSetMaxActive #3 0x0004
      ssGeneratorSetMaxActive #4 0x0004
      ssGeneratorSetMaxActive #5 0x0004
      ssGeneratorSetMaxActive #6 0x0004
      ssGeneratorSetMaxActive #7 0x0004
      ssGeneratorSetMaxActive #8 0x0004
      ssGeneratorSetMaxActive #9 0x0004
      ssGeneratorSetMaxActive #10 0x0004
      ssGeneratorSetMaxActive #11 0x0004
      ssGeneratorSetMaxActive #12 0x0004
      ssGeneratorSetMaxActive #13 0x0004
      ssGeneratorSetMaxActive #14 0x0004
      ssGeneratorSetMaxActive #15 0x0004
      ssGeneratorSetMaxActive #16 0x0004
      ssGeneratorSetMaxActive #17 0x0004
      ssGeneratorSetMaxActive #18 0x0004
      ssGeneratorSetMaxActive #19 0x0004
      ssGeneratorSetMaxActive #20 0x0004
      ssGeneratorSetMaxActive #21 0x0004
      ssGeneratorSetMaxActive #22 0x0004
      ssGeneratorSetMaxActive #23 0x0004
      ssGeneratorSetMaxActive #24 0x0004
      ssGeneratorSetMaxActive #25 0x0004
      ssGeneratorSetMaxActive #26 0x0004
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0003
    then
      ssGeneratorSetMaxActive #0 0x0003
      ssGeneratorSetMaxActive #1 0x0003
      ssGeneratorSetMaxActive #2 0x0003
      ssGeneratorSetMaxActive #3 0x0003
      ssGeneratorSetMaxActive #4 0x0003
      ssGeneratorSetMaxActive #5 0x0003
      ssGeneratorSetMaxActive #6 0x0003
      ssGeneratorSetMaxActive #7 0x0003
      ssGeneratorSetMaxActive #8 0x0003
      ssGeneratorSetMaxActive #9 0x0003
      ssGeneratorSetMaxActive #10 0x0003
      ssGeneratorSetMaxActive #11 0x0003
      ssGeneratorSetMaxActive #12 0x0003
      ssGeneratorSetMaxActive #13 0x0003
      ssGeneratorSetMaxActive #14 0x0003
      ssGeneratorSetMaxActive #15 0x0003
      ssGeneratorSetMaxActive #16 0x0003
      ssGeneratorSetMaxActive #17 0x0003
      ssGeneratorSetMaxActive #18 0x0003
      ssGeneratorSetMaxActive #19 0x0003
      ssGeneratorSetMaxActive #20 0x0003
      ssGeneratorSetMaxActive #21 0x0003
      ssGeneratorSetMaxActive #22 0x0003
      ssGeneratorSetMaxActive #23 0x0003
      ssGeneratorSetMaxActive #24 0x0003
      ssGeneratorSetMaxActive #25 0x0003
      ssGeneratorSetMaxActive #26 0x0003
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0002
    then
      ssGeneratorSetMaxActive #0 0x0002
      ssGeneratorSetMaxActive #1 0x0002
      ssGeneratorSetMaxActive #2 0x0002
      ssGeneratorSetMaxActive #3 0x0002
      ssGeneratorSetMaxActive #4 0x0002
      ssGeneratorSetMaxActive #5 0x0002
      ssGeneratorSetMaxActive #6 0x0002
      ssGeneratorSetMaxActive #7 0x0002
      ssGeneratorSetMaxActive #8 0x0002
      ssGeneratorSetMaxActive #9 0x0002
      ssGeneratorSetMaxActive #10 0x0002
      ssGeneratorSetMaxActive #11 0x0002
      ssGeneratorSetMaxActive #12 0x0002
      ssGeneratorSetMaxActive #13 0x0002
      ssGeneratorSetMaxActive #14 0x0002
      ssGeneratorSetMaxActive #15 0x0002
      ssGeneratorSetMaxActive #16 0x0002
      ssGeneratorSetMaxActive #17 0x0002
      ssGeneratorSetMaxActive #18 0x0002
      ssGeneratorSetMaxActive #19 0x0002
      ssGeneratorSetMaxActive #20 0x0002
      ssGeneratorSetMaxActive #21 0x0002
      ssGeneratorSetMaxActive #22 0x0002
      ssGeneratorSetMaxActive #23 0x0002
      ssGeneratorSetMaxActive #24 0x0002
      ssGeneratorSetMaxActive #25 0x0002
      ssGeneratorSetMaxActive #26 0x0002
      ssVarSet 0x8000 #0
    endif
    end
  endevent
  leftover 0x00000000
endscript

script OPEN_CAM
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4E41
  start event 1 +1
  event 1 0x0000
    ssGobjForceSorting 0x0133 #4
    ssNpcEnable 0x0133
    ssNpcStop 0x0133
    ssGobjSetDisableNever 0x0133 #1
    ssGobjEnable #0
    ssBoxDisable #6
    end
  endevent
  event 33 0x0000
    ssNpcForcePath 0x0133 #50
    ssXAPlay #7
    ssTimerSet #0 0x012C
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcForcePath 0x0133 #1
      ssGobjForceSorting 0x0133 #0
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 34 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssGabeAddAmmo #3 0x0002
      ssVarSet #0 0x0001
    endif
    ssTimerSet #0 0x0000
    ssXAStop #0
    ssScriptEnable #14
    ssScriptDisable #16
    end
  endevent
  tail 0xC80E
  leftover 0xFE0B0000
endscript

script LEVEL
  flags 0x00000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 2 +33
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #16
    ssSndSetReverb 0x186A #1
    ssVarSet #0 0x0004
    ssBoxDisable #22
    ssBoxDisable #111
    ssBoxDisable #19
    ssScriptEnable #11
    ssScriptEnable #15
    ssBoxDisable #7
    ssBoxDisable #89
    ssBoxDisable #25
    ssBoxDisable #10
    ssBoxDisable #30
    ssNpcCASAction 0x0133 0x005A
    ssNpcCASAction 0x0134 0x005A
    ssNpcCASAction 0x0135 0x005A
    ssNpcCASAction 0x0136 0x005A
    ssNpcCASAction 0x0137 0x005A
    ssBoxDisable #85
    ssGobjDisable 0x0126
    ssBoxDisable #76
    ssBoxDisable #77
    ssBoxDisable #105
    end
  endevent
  event 16 0x0000
    ssNpcCASAction 0x0133 0x005A
    ssNpcCASAction 0x0134 0x005A
    ssNpcCASAction 0x0135 0x005A
    ssNpcCASAction 0x0136 0x005A
    ssNpcCASAction 0x0137 0x005A
    ssSndSetReverb 0x186A #1
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsFailed 0x0001
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #5 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0002
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #5 0x0001
    endif
    if
      cond ssObjectiveIsFailed 0x0000
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #5 0x0001
    endif
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 3 0x003D
    ssVarSet #0 0x0003
    end
  endevent
  event 3 0x006C
    ssGobjMessage 0x00E1 #17
    end
  endevent
  event 3 0x006D
    ssGobjMessage 0x00E1 #17
    end
  endevent
  event 13 0x00D8
    ssVarSet #3 0x0063
    ssBoxDisable #70
    end
  endevent
  event 3 0x0054
    ssScriptEnable #12
    ssBoxDisable #84
    end
  endevent
  event 3 0x0046
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcSetHitpoints 0x00D8 0x0258
      ssGobjEnable 0x00D8
      ssBoxDisable #70
      ssXAPlayGobj 0x0155 0x0135
    endif
    end
  endevent
  event 21 0x00D8
    ssGobjDamage 0x00D8 0x03E8
    ssGobjMessage #36 0x0010
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssScriptEnable #8
    end
  endevent
  event 3 0x0008
    if
      cond ssNpcIsAlive 0x00AF /not
      cond ssNpcIsAlive 0x00B0 /not,and
      cond ssNpcIsAlive 0x00B1 /not,and
    then
      ssCheckpoint #0
      ssBoxDisable #8
    endif
    end
  endevent
  event 3 0x0006
    ssCheckpoint #0
    ssBoxDisable #6
    end
  endevent
  event 3 0x004E
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssGobjSetDisableNever 0x0128 #0
      ssNpcDisable 0x0128
      ssBoxDisable #78
    endif
    end
  endevent
  event 3 0x0010
    ssGobjDamage 0x00E0 0x03E8
    ssGobjDamage 0x00E0 0x03E8
    end
  endevent
  event 3 0x001B
    ssFogTerrain 0x05A0 #3
    end
  endevent
  event 3 0x001A
    ssFogTerrain 0x0708 #3
    ssNpcSetVisibilityDistances 0x0320 0x0FA0
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    ssGobjSetDisableNever 0x0133 #0
    ssNpcDisable 0x0133
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    end
  endevent
  event 3 0x0003
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssNpcActivateImmediate 0x0135
      ssNpcStop 0x0135
      ssNpcCrouch 0x0135 #1
      ssVarSet #4 0x0001
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssNpcActivateImmediate 0x0135
    endif
    end
  endevent
  event 3 0x0002
    ssScriptEnable #10
    ssBoxDisable #2
    end
  endevent
  event 3 0x003E
    ssGobjHide #117
    end
  endevent
  event 3 0x005B
    ssGobjShow #117
    end
  endevent
  event 10 0x0146
    ssCheatEnable #6
    ssXAPlay 0x01F7
    end
  endevent
  event 3 0x006A
    ssNpcEnable 0x00D5
    ssNpcEnable 0x00D6
    ssNpcStop 0x00D5
    ssNpcStop 0x00D6
    ssBoxDisable #106
    ssBoxEnable #105
    end
  endevent
  event 3 0x0069
    ssNpcEnable 0x00D5
    ssNpcEnable 0x00D6
    end
  endevent
  event 3 0x0068
    ssNpcDisable 0x00D5
    ssNpcDisable 0x00D6
    end
  endevent
  event 3 0x0045
    ssBoxDisable #69
    ssNpcThrowGrenade 0x00D6 #6
    end
  endevent
  event 24 0x00D6
    ssNpcChangeWeapon 0x00D6 #6
    ssNpcRun 0x00D6 #1
    ssNpcForcePath 0x00D6 #5
    end
  endevent
  event 9 0x00D6
    ssNpcSetTarget 0x00D6 0x00E0
    ssNpcSetFireMode 0x00D6 #2
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x00D6 #1
    endif
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssNpcForcePath 0x00D5 #6
    end
  endevent
  event 9 0x00D5
    ssNpcCrouch 0x00D5 #1
    ssNpcSetFireMode 0x00D5 #2
    ssNpcSetTarget 0x00D5 0x00E0
    end
  endevent
  leftover 0x544D4143
endscript
