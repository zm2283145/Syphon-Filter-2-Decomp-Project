; SCRIPT/CHINBOSS.SS: 19 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x01B6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x0184
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0169
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01D4
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0185
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x0005
  leftover 0x00008400
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00020301
  data 0x0034 0x002F 0x0000 0x0000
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
      cond ssWeaponIsEqual 0x0002 0x000A
    then
      ssNpcChangeWeapon 0x8200 #10
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000E
    then
      ssNpcChangeWeapon 0x8200 #14
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0011
    then
      ssNpcChangeWeapon 0x8200 #17
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0013
    then
      ssNpcChangeWeapon 0x8200 #19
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
    ssScriptDisable #1
    end
  endevent
  leftover 0x2B460006
endscript

script ENDMOVIE
  flags 0x04000101
  data 0x0000 0x0000
  timers 0 0 0 0
  start events +16
  event 1 0x0000
    ssGobjEnable #44
    ssGobjSetDisableNever 0x0083 #1
    ssGobjSetDisableNever #52 0x0001
    ssGobjSetDisableNever 0x00BA #1
    ssGobjSetActivationDist 0x0083
    ssGobjSetActivationDist #52
    ssGobjSetActivationDist 0x00BA
    end
  endevent
  event 33 0x002C
    ssNpcActivateImmediate 0x0083
    ssNpcCASAction 0x0083 0x0078
    ssNpcDisable 0x0081
    ssNpcActivateImmediate #52
    ssModelOp #4 0x0034
    ssNpcStop #52
    ssScriptEnable #1
    ssNpcEnable 0x00BA
    ssNpcStop 0x00BA
    ssNpcSetAwareness 0x00BA #0
    ssNpcSetAwareness #52 0x0000
    ssGobjLookAt #52 0x0083
    ssGobjLookAt 0x00BA 0x0083
    ssTimerSet #0 0x0064
    ssTimerSet #1 0x00AA
    ssTimerSet #2 0x019A
    end
  endevent
  event 9 0x0034
    ssXAPlay #51
    ssTimerSet #3 0x0050
    end
  endevent
  event 8 0x0003
    ssNpcRadio #52 0x0002
    end
  endevent
  event 18 0x002C
    ssXAStop #0
    ssTimerSet #2 0x0001
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #52 0x0001
    ssNpcWalk #52 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcForcePath 0x00BA #2
    ssNpcWalk 0x00BA #1
    end
  endevent
  event 8 0x0002
    if
      cond ssHARD 0x0000
    then
      ssCheatEnable #19
      ssXAPlay 0x0192
    else
      ssGobjEnable #46
    endif
    end
  endevent
  event 5 0x0192
    ssGobjEnable #46
    end
  endevent
  tail 0x7100
  leftover 0x75000083
endscript

script PORKCHOP_EXPRESS
  flags 0x09090C01
  data 0x003E 0x003F 0x0040 0x0041 0x0079 0x007A 0x007B 0x007C 0x007D 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start events +192
  event 1 0x0000
    ssNpcCrouch 0x0081 #0
    ssGobjSetDisableNever 0x00B9 #0
    ssNpcDisable 0x00B9
    ssVarSet 0x8002 #1
    ssNpcDisable 0x8504
    ssGobjEnable #16
    end
  endevent
  event 33 0x0010
    ssGabeTeleport 0x00B7 #21
    ssXAPlay #39
    ssGobjSetDisableNever 0x0081 #1
    ssGobjShow 0x8400
    ssGobjMessage #62 0x0012
    ssGobjMessage #63 0x0012
    ssGobjMessage #64 0x0012
    ssGobjMessage #65 0x0012
    ssTimerSet #0 0x05DC
    ssBoxEnable #31
    ssParameterAdd #1
    end
  endevent
  event 34 0x0010
    ssNpcMoveNormal 0x0081
    ssNpcCrouch 0x0081 #0
    ssNpcForcePath 0x0081 #8
    ssNpcRun 0x0081 #1
    ssNpcSetAwareness 0x0081 #2
    ssXAStop #0
    ssTimerSet #1 0x00DC
    ssOnScreenTimerStart #75
    ssCheckpoint #0
    end
  endevent
  event 16 0x0000
    ssNpcCrouch 0x0081 #0
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssOnScreenTimerStart #75
      ssTimerSet #1 0x00DC
    endif
    end
  endevent
  event 9 0x0081
    ssNpcSetFireMode 0x0081 #2
    ssNpcMoveNormal 0x0081
    ssNpcRun 0x0081 #1
    ssNpcSetAggression 0x0081 0x0063
    ssNpcSetTargetHitProbability 0x0081 #3
    end
  endevent
  event 8 0x0001
    ssXAAttenuate 0x00A0
    ssXAPlayGobj 0x00E6 0x0081
    ssTimerSet #2 0x00C8
    end
  endevent
  event 8 0x0002
    ssXAAttenuate 0x00A0
    ssXAPlayGobj #103 0x0081
    ssTimerSet #3 0x00C8
    end
  endevent
  event 8 0x0003
    ssXAAttenuate 0x00A0
    ssXAPlayGobj 0x00BC 0x0081
    ssTimerSet #4 0x00C8
    end
  endevent
  event 8 0x0004
    ssXAAttenuate 0x00A0
    ssXAPlayGobj #64 0x0081
    ssTimerSet #5 0x00C8
    end
  endevent
  event 8 0x0005
    ssXAAttenuate 0x00A0
    ssXAPlayGobj #89 0x0081
    end
  endevent
  event 8 0x0000
    ssVarSet #11 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsClimbing 0x0000 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssVarSet #11 0x0002
      ssDo #0
    endif
    end
  endevent
  event 9 0x00B9
    ssNpcStop 0x00B9
    end
  endevent
  event 40 0x0081
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssXAStop #0
      ssTimerSet #1 0x0000
      ssTimerSet #2 0x0000
      ssTimerSet #3 0x0000
      ssTimerSet #4 0x0000
      ssTimerSet #5 0x0000
      ssScriptEnable #2
      ssVarSet #9 0x0002
    endif
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssXAStop #0
      ssTimerSet #1 0x0000
      ssTimerSet #2 0x0000
      ssTimerSet #3 0x0000
      ssTimerSet #4 0x0000
      ssTimerSet #5 0x0000
      ssGobjDamage #0 0x03E8
      ssParameterFailed #1
      ssVarSet #9 0x0002
    endif
    end
  endevent
  event 11 0x0000
    ssVarSet #10 0x0001
    ssNpcActivateImmediate 0x00B9
    ssGobjSetDisableNever 0x00B9 #1
    ssNpcSetFireMode 0x0081 #1
    ssNpcStop 0x0081
    ssGobjEnable #40
    end
  endevent
  event 33 0x0028
    ssGabeTeleport #42 0x0013
    ssNpcSetFireMode 0x00B9 #0
    ssNpcCrouch 0x00B9 #0
    ssNpcCASAction 0x00B9 0x0094
    ssNpcChangeWeapon 0x00B9 #1
    ssNpcForcePath 0x00B9 0x005D
    ssTimerSet #8 0x000F
    end
  endevent
  event 8 0x0008
    ssGobjMessage #6 0x0022
    ssGobjRadarBlink #6 0x0000
    end
  endevent
  event 34 0x0028
    ssXAStop #0
    ssGobjSetDisableNever 0x00B9 #0
    ssNpcDisable 0x00B9
    ssGabeTeleport #43 0x0001
    ssNpcTeleportToPoint 0x0081 #33
    ssNpcMoveNormal 0x0081
    ssTimerSet #7 0x0019
    ssVarSet #9 0x0001
    ssTimerSet #8 0x0001
    ssCheckpoint #0
    end
  endevent
  event 8 0x0007
    ssNpcSetFireMode 0x0081 #0
    end
  endevent
  tail 0x4154
  leftover 0x34304B4C
endscript

script XARELEVENCE
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4354
  start event 2 +4
  event 1 0x0000
    ssTimerSet #0 0x00C8
    end
  endevent
  event 8 0x0000
    ssVarSet #0 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00B8 0x0028
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssXAPlayGobj #105 0x00B8
      ssVarSet #0 0x0063
    endif
    if
      cond ssGabeIsNear 0x00B8 0x003C /not
    then
      ssVarSet 0x8008 #1
    endif
    if
      cond ssGabeIsNear 0x00B8 0x003B
    then
      ssVarSet 0x8008 #0
    endif
    end
  endevent
  leftover 0xFF000001
endscript

script BOMB01_SCENARIO
  flags 0x06FF0401
  data 0x0070 0x0071 0x0072 0x0074
  timers 0 0 0 0 0 0
  start event 3 +7
  event 1 0x0000
    if
      cond ssVarIsEqual 0x800A 0x0001
    then
      ssXAPlayGobj 0x00E7 0x00B9
      ssVarSet 0x800A #0
    endif
    ssVarSet 0x8005 #1
    ssTimerSet #0 0x0190
    ssGobjRadarBlink #1 0x0001
    ssGobjSetDisableNever 0x0082 #0
    ssNpcDisable 0x0082
    ssGobjSetDisableNever #111 0x0000
    ssBoxEnable #3
    ssBoxEnable #2
    ssNpcEnable 0x8400
    ssNpcStop #116
    ssNpcForcePath #112 0x0004
    ssNpcForcePath #113 0x0007
    ssNpcForcePath #114 0x000A
    ssTimerSet #1 0x00C8
    ssNpcSetTarget 0x8400 0x00B9
    ssNpcSetTarget #114 0x0084
    end
  endevent
  event 9 0x0072
    ssNpcCrouch #114 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #116 0x0005
    ssGobjLookAt #116 0x00B9
    end
  endevent
  event 9 0x0074
    ssNpcSetTarget #116 0x00B9
    ssNpcSetHeadShot #116 0x0001
    ssNpcSetTargetHitProbability #116 0x0003
    ssNpcCrouch #114 0x0000
    ssNpcMoveNormal #114
    end
  endevent
  event 8 0x0000
    ssBoxDisable #1
    ssNpcSetFireMode 0x00B9 #0
    ssNpcCrouch 0x00B9 #0
    ssNpcCASAction 0x00B9 0x0094
    ssNpcChangeWeapon 0x00B9 #1
    ssOnScreenTimerStop #0
    ssVarSet 0x8001 #1
    ssGobjMessage #1 0x0022
    ssGobjRadarBlink #1 0x0000
    ssTimerSet #4 0x001E
    ssVarSet 0x8005 #0
    if
      cond ssNpcIsDown 0x00B9 /not
    then
      ssXAPlayGobj 0x0188 0x00B9
    endif
    end
  endevent
  event 8 0x0004
    ssGobjEnable #21
    end
  endevent
  event 33 0x0015
    ssNpcSetAwareness 0x00B9 #2
    ssNpcRun 0x00B9 #1
    ssNpcForcePath 0x00B9 #6
    ssGabeTeleport 0x00AD #14
    ssNpcSetMissFire 0x8400 #1
    end
  endevent
  event 34 0x0015
    ssXAStop #0
    ssNpcTeleportToPoint 0x00B9 #10
    ssTimerSet #2 0x000A
    ssTimerSet #3 0x003C
    ssCheckpoint #0
    ssTimerSet #5 0x000F
    end
  endevent
  event 8 0x0005
    ssXAPlayGobj 0x008E 0x00B9
    end
  endevent
  event 8 0x0003
    ssNpcSetMissFire 0x8400 #0
    end
  endevent
  event 8 0x0002
    ssNpcForcePath 0x00B9 #18
    end
  endevent
  event 3 0x0003
    ssNpcEnable 0x8400
    end
  endevent
  event 3 0x0002
    ssGobjSetDisableNever 0x0082 #1
    ssNpcEnable 0x0082
    ssNpcDisable 0x8400
    end
  endevent
  event 3 0x0001
    if
      cond ssNpcIsAlive 0x0070
    then
      ssGobjDamage 0x00B9 0x03E8
    endif
    end
  endevent
  tail 0x00B9
  leftover 0x800A0140
endscript

script BOMB02_SCENARIO
  flags 0x06030601
  data 0x0075 0x0076 0x0077 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 5 +11
  event 1 0x0000
    ssVarSet 0x8005 #2
    ssNpcSetFireMode 0x00B9 #1
    ssBoxEnable #4
    ssBoxEnable #5
    ssBoxEnable #18
    ssBoxEnable #19
    ssNpcDisable #121
    ssNpcDisable #122
    ssTimerSet #0 0x0190
    ssTimerSet #5 0x0140
    ssGobjRadarBlink #2 0x0001
    ssNpcEnable 0x8300
    ssBoxEnable #29
    ssNpcSetTarget 0x8300 0x00B9
    ssNpcForcePath #117 0x0004
    ssNpcForcePath #118 0x0005
    ssNpcForcePath #119 0x0005
    ssBoxEnable #8
    ssBoxEnable #9
    ssBoxEnable #6
    ssBoxEnable #7
    ssNpcSetTarget #119 0x0084
    end
  endevent
  event 8 0x0005
    ssNpcSetTarget 0x8300 0x00B9
    ssNpcSetHeadShot 0x8300 #1
    ssNpcSetFireMode 0x8300 #2
    ssNpcSetTarget #120 0x0084
    ssNpcSetHeadShot #120 0x0001
    ssNpcSetFireMode #120 0x0002
    end
  endevent
  event 3 0x0004
    if
      cond ssNpcIsAlive 0x0077
      cond ssNpcIsAlive 0x0078 /or
    then
      ssGobjDamage 0x00B9 0x0064
    endif
    end
  endevent
  event 3 0x0005
    if
      cond ssNpcIsAlive 0x0075
      cond ssNpcIsAlive 0x0076 /or
    then
      ssGobjDamage 0x00B9 0x0064
    endif
    end
  endevent
  event 4 0x001D
    ssGobjDamage 0x00B9 0x03E8
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsAlive 0x00B9
    then
      ssOnScreenTimerStop #0
      ssVarSet 0x8001 #2
      ssNpcSetFireMode 0x00B9 #0
      ssNpcCrouch 0x00B9 #0
      ssNpcCASAction 0x00B9 0x0094
      ssNpcChangeWeapon 0x00B9 #1
      ssGobjMessage #2 0x0022
      ssGobjRadarBlink #2 0x0000
      ssXAPlayGobj 0x00CB 0x00B9
      ssTimerSet #5 0x0000
      ssBoxDisable #29
      ssBoxDisable #4
      ssBoxDisable #5
    endif
    end
  endevent
  event 5 0x00CB
    ssGobjEnable #22
    end
  endevent
  event 33 0x0016
    ssNpcRun 0x00B9 #1
    ssXAPlay 0x0098
    ssGabeTeleport 0x00AA #9
    ssNpcForcePath 0x00B9 #43
    ssNpcSetAwareness 0x00B9 #2
    ssNpcSetMissFire 0x8300 #1
    ssNpcSetMissFire #120 0x0001
    ssBoxEnable #34
    ssBoxEnable #35
    ssBoxEnable #44
    end
  endevent
  event 34 0x0016
    ssXAStop #0
    ssNpcTeleportToPoint 0x00B9 #43
    ssNpcSetFireMode 0x00B9 #2
    ssTimerSet #4 0x0032
    ssCheckpoint #0
    end
  endevent
  event 8 0x0004
    ssNpcSetMissFire 0x8300 #0
    ssNpcSetMissFire #120 0x0000
    end
  endevent
  event 3 0x0008
    ssNpcEnable 0x8300
    end
  endevent
  event 3 0x0006
    ssNpcDisable 0x8300
    end
  endevent
  event 3 0x0009
    ssNpcEnable 0x8300
    end
  endevent
  event 3 0x0007
    ssNpcDisable 0x8300
    end
  endevent
  event 40 0x0075
    ssVarSet #5 0x0007
    end
  endevent
  event 40 0x0076
    ssVarSet #5 0x0008
    end
  endevent
  event 40 0x0077
    ssVarSet #5 0x0009
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0007
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssTimerSet #1 0x003C
      ssVarSet #4 0x0001
    endif
    if
      cond ssVarIsEqual 0x0005 0x0008
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssTimerSet #2 0x003C
      ssVarSet #4 0x0001
    endif
    if
      cond ssVarIsEqual 0x0005 0x0009
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssTimerSet #3 0x003C
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 8 0x0001
    ssNpcDisable #117
    ssNpcEnable #120
    ssNpcForcePath #120 0x0008
    end
  endevent
  event 8 0x0002
    ssNpcDisable #118
    ssNpcEnable #120
    ssNpcForcePath #120 0x0008
    end
  endevent
  event 8 0x0003
    ssNpcDisable #119
    ssNpcEnable #120
    ssNpcForcePath #120 0x0008
    end
  endevent
  leftover 0x26000078
endscript

script BOMB03_SCENARIO
  flags 0x03FF0001
  timers 0 0 0
  start events +0
  event 1 0x0000
    ssVarSet 0x8005 #3
    ssNpcSetFireMode 0x00B9 #1
    ssGobjRadarBlink #6 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssTimerSet #0 0x0028
      ssVarSet 0x8006 #2
    endif
    end
  endevent
  event 8 0x0000
    ssGobjEnable #9
    end
  endevent
  event 33 0x0009
    ssNpcActivateImmediate #11
    ssModelOp #4 0x000B
    ssNpcForcePath #11 0x0004
    ssNpcSetFireMode 0x00B9 #1
    ssNpcSetFireMode #11 0x0001
    ssXAPlay #47
    ssOnScreenTimerStop #0
    ssVarSet 0x8009 #1
    ssBoxEnable #0
    end
  endevent
  event 34 0x0009
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssXAStop #0
    ssModelOp #5 0x000B
    ssGabeTeleport 0x00AB #18
    ssTimerSet #1 0x00C8
    ssTimerSet #2 0x03E8
    ssNpcEnable 0x0081
    ssGobjSetDisableNever 0x0081 #1
    ssNpcStop 0x0081
    ssNpcSetAwareness 0x0081 #0
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsAlive 0x00B9
      cond ssGabeIsNear 0x00B9 0x006E /and
    then
      ssXAPlay 0x00D2
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssGobjDamage #6 0x03E8
      ssObjectiveFailed #0
    endif
    end
  endevent
  leftover 0x0009E204
endscript

script SETTING_BOMBS01
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssOnScreenTimerStart #60
    ssTimerSet #1 0x0321
    ssScriptDisable #4
    end
  endevent
  event 8 0x0001
    ssVarSet 0x800A #1
    end
  endevent
  event 27 0x0000
    ssGobjDamage #1 0x03E8
    ssObjectiveFailed #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssTimerSet #1 0x0000
      ssOnScreenTimerStop #0
      ssVarSet 0x8001 #0
      ssVarSet 0x800A #0
    endif
    end
  endevent
  leftover 0x02816EBC
endscript

script SETTING_BOMBS02
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssOnScreenTimerStart #60
    end
  endevent
  event 27 0x0000
    ssGobjDamage #2 0x03E8
    ssObjectiveFailed #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0002
    then
      ssOnScreenTimerStop #0
      ssVarSet 0x8001 #0
    endif
    end
  endevent
  leftover 0x6567FC0C
endscript

script SETTING_BOMBS03
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssOnScreenTimerStart #60
    ssBoxDisable #44
    ssXAPlay 0x013D
    end
  endevent
  event 27 0x0000
    if
      cond ssVarIsEqual 0x8009 0x0000
    then
      ssGobjDamage #6 0x03E8
      ssObjectiveFailed #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0003
    then
      ssOnScreenTimerStop #0
      ssVarSet 0x8001 #0
    endif
    end
  endevent
  leftover 0x6567FC0C
endscript

script LIAN
  flags 0x08FF0201
  data 0x007E 0x007F
  timers 0 0 0 0 0 0 0 0
  start event 0 +30
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0001
      cond ssGabeIsNear 0x00B9 0x000F /and
    then
      ssNpcForcePath 0x00B9 #33
      ssNpcForcePath 0x0082 #34
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0002
      cond ssGabeIsNear 0x00B9 0x000F /and
    then
      ssNpcForcePath 0x00B9 #38
      ssTimerSet #3 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0009
      cond ssGabeIsNear 0x00B9 0x0028 /and
    then
      ssNpcCrouch 0x00B9 #0
      ssNpcForcePath 0x00B9 0x004D
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0003
    then
      ssNpcForcePath 0x00B9 0x0050
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0004
      cond ssGabeIsNear 0x00B9 0x000A /and
    then
      ssNpcForcePath 0x00B9 0x0041
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0006
      cond ssGabeIsNear 0x00B9 0x000A /and
    then
      ssNpcCrouch 0x00B9 #0
      ssNpcRun 0x00B9 #1
      ssNpcForcePath 0x00B9 #40
      ssTimerSet #7 0x0000
      ssVarSet 0x8003 #0
    endif
    end
  endevent
  event 9 0x00B9
    if
      cond ssDATAIsEqual 0x005D
    then
      ssNpcRadio 0x00B9 #2
      ssXAPlay 0x00CA
      ssNpcSetAggression 0x0081 #22
      ssParameterRemove #1
      ssOnScreenTimerStop #0
    endif
    if
      cond ssDATAIsEqual 0x0001
    then
      ssXAPlayGobj 0x00C8 0x00B9
      ssNpcForcePath 0x00B9 #4
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssScriptEnable #5
      ssNpcSetAwareness 0x00B9 #0
      ssNpcSetFireMode 0x00B9 #1
      ssGobjLookAt 0x00B9 #1
      ssNpcCrouch 0x00B9 #1
      ssNpcStop 0x00B9
      ssNpcChangeWeapon 0x00B9 #0
      ssNpcCASAction 0x00B9 0x0054
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssXAPlay 0x011A
      ssNpcForcePath 0x00B9 #10
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcForcePath 0x00B9 #18
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcStop 0x00B9
      ssNpcCrouch 0x00B9 #1
      ssVarSet 0x8003 #9
    endif
    if
      cond ssDATAIsEqual 0x001A
    then
      ssVarSet 0x8003 #1
      ssTimerSet #1 0x04B0
      ssNpcStop 0x00B9
      ssBoxDisable #20
      ssBoxDisable #21
      ssScriptDisable #5
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssTimerSet #3 0x0064
      ssNpcStop 0x00B9
      ssVarSet 0x8003 #2
    endif
    if
      cond ssDATAIsEqual 0x0026
    then
      ssNpcCrouch 0x00B9 #1
      ssScriptEnable #9
      ssNpcStop 0x00B9
      ssVarSet 0x8003 #6
      ssTimerSet #7 0x0064
    endif
    if
      cond ssDATAIsEqual 0x0028
    then
      ssScriptEnable #6
      ssTimerSet #2 0x00C8
      ssVarSet 0x8000 #1
      ssNpcSetAwareness 0x00B9 #0
      ssNpcSetFireMode 0x00B9 #1
      ssGobjLookAt 0x00B9 #2
      ssNpcCrouch 0x00B9 #1
      ssNpcStop 0x00B9
      ssNpcChangeWeapon 0x00B9 #0
      ssNpcCASAction 0x00B9 0x0054
    endif
    if
      cond ssDATAIsEqual 0x002B
    then
      ssNpcCrouch 0x00B9 #1
      ssNpcSetFireMode 0x00B9 #2
      ssNpcSetTarget 0x00B9 0x0082
      ssNpcSetFireMode 0x00B9 #2
      ssXAPlay 0x0128
    endif
    if
      cond ssDATAIsEqual 0x002D
    then
      ssNpcStop 0x00B9
    endif
    if
      cond ssDATAIsEqual 0x003D
    then
      ssNpcStop 0x00B9
      ssVarSet 0x8003 #4
    endif
    if
      cond ssDATAIsEqual 0x0041
    then
      ssScriptEnable #7
      ssNpcSetAwareness 0x00B9 #0
      ssNpcSetFireMode 0x00B9 #1
      ssGobjLookAt 0x00B9 #6
      ssNpcCrouch 0x00B9 #1
      ssNpcStop 0x00B9
      ssNpcChangeWeapon 0x00B9 #0
      ssNpcCASAction 0x00B9 0x0054
    endif
    if
      cond ssDATAIsEqual 0x0051
    then
      ssGobjMessage #66 0x0012
      ssTimerSet #4 0x0050
      ssNpcForcePath 0x00B9 #61
    endif
    if
      cond ssDATAIsEqual 0x004D
    then
      ssXAPlayGobj 0x019A 0x00B9
      ssGobjMessage #67 0x0012
      ssTimerSet #5 0x0050
      ssNpcForcePath 0x00B9 #26
    endif
    if
      cond ssDATAIsEqual 0x0050
    then
      ssGobjMessage #68 0x0012
      ssTimerSet #6 0x0050
      ssNpcForcePath 0x00B9 0x0051
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x8003 0x0002
    then
      ssXAPlayGobj 0x013E 0x00B9
    endif
    end
  endevent
  event 8 0x0007
    ssXAPlayGobj 0x0176 0x00B9
    end
  endevent
  event 8 0x0004
    ssGobjHide #66
    end
  endevent
  event 8 0x0005
    ssGobjHide #67
    end
  endevent
  event 8 0x0006
    ssGobjHide #68
    end
  endevent
  event 8 0x0002
    if
      cond ssGabeIsNear 0x00B9 0x0050
    then
      ssXAPlay 0x00AE
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssGabeIsNear 0x00B9 0x0032 /not
    then
      ssNpcEnable 0x8200
      ssNpcForcePath #126 0x0007
      ssNpcForcePath #127 0x0004
      ssNpcSetTarget 0x8200 0x00B9
      ssNpcSetTargetHitProbability 0x8200 #3
      ssNpcSetHeadShot 0x8200 #1
    endif
    end
  endevent
  event 3 0x000D
    ssTimerSet #1 0x0000
    ssNpcDisable 0x8200
    end
  endevent
  event 9 0x007E
    ssNpcMoveNormal #126
    end
  endevent
  event 9 0x007F
    ssNpcMoveNormal #127
    end
  endevent
  event 40 0x00B9
    ssParameterFailed #0
    end
  endevent
  event 40 0x00B8
    ssParameterFailed #0
    end
  endevent
  leftover 0x00B91300
endscript

script MORGAN
  flags 0x01000201
  data 0x0000 0x0000
  timers 0
  timerpad 0x4554
  start event 1 +25
  event 3 0x0023
    ssBoxDisable #35
    ssGobjEnable #25
    end
  endevent
  event 33 0x0019
    ssNpcEnable 0x0082
    ssNpcForcePath 0x0082 #43
    ssGabeTeleport 0x00B5 #7
    ssNpcActivateImmediate #47
    ssModelOp #4 0x002F
    ssScriptEnable #1
    ssNpcForcePath #47 0x0009
    ssNpcSetFireMode #47 0x0002
    ssNpcSetMissFire #47 0x0001
    ssNpcSetTarget #47 0x0082
    ssNpcCrouch 0x00B9 #0
    ssNpcSetFireMode 0x00B9 #0
    ssNpcRun 0x00B9 #1
    ssNpcForcePath 0x00B9 #45
    ssNpcSetTarget 0x00B9 0x0082
    end
  endevent
  event 34 0x0019
    ssGobjHide #60
    ssGobjShow #69
    ssGobjSetDisableNever 0x0082 #0
    ssNpcDisable 0x0082
    ssXAStop #0
    ssModelOp #5 0x002F
    ssNpcSetFireMode 0x00B9 #0
    ssNpcCrouch 0x00B9 #0
    ssNpcTeleportToPoint 0x00B9 #45
    ssXAPlay 0x0129
    ssNpcEnable #123
    end
  endevent
  event 5 0x0129
    ssScriptEnable #10
    ssNpcForcePath #123 0x0003
    ssVarSet 0x8003 #3
    end
  endevent
  event 9 0x0082
    if
      cond ssDATAIsEqual 0x000D
    then
      ssTimerSet #0 0x02BC
      ssBoxEnable #32
      ssBoxEnable #47
      ssNpcStop 0x0082
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssGobjMessage #61 0x0012
      ssVarSet 0x8007 #1
      ssNpcForcePath 0x0082 #20
    endif
    if
      cond ssDATAIsEqual 0x0014
    then
      ssGobjMessage #61 0x0012
      ssVarSet 0x8007 #0
      ssNpcForcePath 0x0082 #30
    endif
    if
      cond ssDATAIsEqual 0x001E
    then
      ssNpcStop 0x0082
    endif
    if
      cond ssDATAIsEqual 0x0022
    then
      ssNpcForcePath 0x0082 #41
    endif
    if
      cond ssDATAIsEqual 0x0029
    then
      ssNpcStop 0x0082
      ssGobjSetDisableNever 0x0082 #0
      ssNpcDisable 0x0082
    endif
    if
      cond ssDATAIsEqual 0x002B
    then
      ssGobjMessage #60 0x0012
      ssVarSet 0x8007 #1
      ssNpcForcePath 0x0082 #45
    endif
    if
      cond ssDATAIsEqual 0x002D
    then
      ssGobjMessage #60 0x0012
      ssVarSet 0x8007 #0
      ssNpcForcePath 0x0082 #51
    endif
    end
  endevent
  event 3 0x001C
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0000
      ssXARadio #56 0x0000
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x8008 0x0001 /and
    then
      ssXARadio #56 0x0002
      ssBoxDisable #28
      ssVarSet #0 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x8008 0x0000 /and
    then
      ssBoxDisable #28
      ssVarSet #0 0x0001
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsNonZero 0x8008 /and
    then
      ssXARadio #56 0x0000
      ssVarSet #1 0x0063
    endif
    end
  endevent
  event 5 0x0038
    ssScriptEnable #8
    end
  endevent
  tail 0xC81D
  leftover 0xFE0D0000
endscript

script FINDING_C4
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4349
  start event 1 +4
  event 3 0x000B
    ssBoxDisable #11
    ssNpcInvulnerable 0x0082
    ssNpcForcePath 0x0082 #19
    ssTimerSet #0 0x0008
    end
  endevent
  event 8 0x0000
    ssGobjEnable #19
    ssGobjMessage #0 0x0022
    ssGobjRadarBlink #0 0x0000
    end
  endevent
  event 33 0x0013
    ssXAPlay 0x010E
    ssGabeTeleport 0x00A9 #14
    ssNpcSetHitpoints 0x0082 0x0258
    ssGobjSetDisableNever 0x00B8 #0
    ssNpcDisable 0x00B8
    end
  endevent
  event 18 0x0013
    ssVarSet #0 0x0001
    end
  endevent
  event 5 0x010E
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXARadio 0x00C7 #0
    endif
    end
  endevent
  event 34 0x0013
    ssGobjHide #61
    ssGobjShow #70
    ssXAStop #0
    ssNpcEnable 0x00B9
    ssGobjSetDisableNever 0x00B9 #1
    ssNpcRun 0x00B9 #1
    ssNpcForcePath 0x00B9 #1
    ssNpcTeleportToPoint 0x0082 #30
    ssBoxEnable #1
    ssBoxDisable #11
    ssBoxEnable #12
    end
  endevent
  event 3 0x000C
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssXAPlay 0x010F
      ssBoxDisable #12
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssXAPlay 0x010F
      ssBoxDisable #12
    endif
    end
  endevent
  leftover 0x00B92D41
endscript

script DEFUSEBOXES
  flags 0x01FF0001
  timers 0
  start events +0
  event 3 0x0011
    ssBoxEnable #14
    ssBoxEnable #15
    ssBoxDisable #17
    ssBoxEnable #16
    end
  endevent
  event 3 0x000E
    ssNpcEnable #121
    ssNpcForcePath #121 0x0001
    ssBoxDisable #14
    end
  endevent
  event 3 0x000F
    ssNpcEnable #122
    ssNpcForcePath #122 0x0005
    ssBoxDisable #15
    end
  endevent
  event 3 0x0010
    ssNpcDisable #121
    ssNpcDisable #122
    ssBoxDisable #14
    ssBoxDisable #15
    ssBoxDisable #16
    end
  endevent
  event 9 0x0079
    ssNpcMoveNormal #121
    end
  endevent
  event 9 0x007A
    ssNpcMoveNormal #122
    end
  endevent
  event 9 0x007B
    ssNpcMoveNormal #123
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssNpcEnable #124
    ssNpcEnable #125
    ssNpcForcePath #125 0x0002
    ssNpcSetTarget #125 0x0084
    end
  endevent
  event 9 0x007D
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcSetFireMode #125 0x0002
      ssNpcForcePath #125 0x000A
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcMoveNormal #125
    endif
    end
  endevent
  event 14 0x007C
    ssNpcForcePath #124 0x0008
    ssNpcRun #124 0x0001
    ssNpcCrouch #124 0x0000
    end
  endevent
  event 9 0x007C
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcStop #124
      ssTimerSet #0 0x00A0
    endif
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcSetFireMode #124 0x0002
      ssNpcSetHeadShot #124 0x0001
      ssNpcSetTarget #124 0x00B9
    endif
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #124 0x0010
    end
  endevent
  event 3 0x000A
    if
      cond ssNpcIsAlive 0x007C
    then
      ssTimerSet #0 0x0001
      ssNpcSetHeadShot #124 0x0001
      ssNpcSetTargetHitProbability #124 0x0003
      ssNpcSetTarget #124 0x00B9
      ssGobjDamage 0x00B9 0x03E8
      ssBoxDisable #10
    endif
    end
  endevent
  event 40 0x007C
    ssBoxDisable #10
    ssVarSet 0x8006 #1
    end
  endevent
  tail 0x59FC
  leftover 0x13FC0003
endscript

script TERESA_HEALTH
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start 0xBC
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssNpcGetHitpointsFcn 0x00B8
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsLessThan 0x0000 0x00C8
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0001
    endif
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcGetHitpointsFcn 0x00B9
      ssVarSetPoint@97 #2
    endif
    if
      cond ssVarIsLessThan 0x0002 0x00C8
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssXAPlay 0x011B
    endif
    end
  endevent
  leftover 0x00000000
endscript

script GAME_START
  flags 0x02000101
  data 0x0000 0x0000
  timers 0 0
  start event 0 +14
  event 1 0x0000
    ssNpcEnable 0x00B8
    ssGobjSetDisableNever 0x00B8 #1
    ssNpcForcePath 0x00B8 #1
    ssNpcCrouch 0x00B8 #0
    ssNpcEnable 0x0082
    ssGobjSetDisableNever 0x0082 #1
    ssNpcStop 0x0082
    ssGobjEnable #37
    end
  endevent
  event 33 0x0025
    ssXAPlay #13
    ssNpcForcePath 0x00B8 #1
    end
  endevent
  event 34 0x0025
    ssVarSet #0 0x0001
    ssXAStop #0
    ssTimerSet #0 0x0000
    ssNpcSetAwareness 0x00B8 #0
    ssNpcRun 0x00B8 #1
    ssNpcForcePath 0x00B8 #8
    ssNpcTeleportToPoint 0x0082 #11
    ssTimerSet #1 0x0005
    ssNpcEnable #111
    ssNpcStop #111
    ssGobjSetDisableNever #111 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcForcePath 0x0082 #13
    end
  endevent
  event 5 0x000D
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssTimerSet #0 0x0014
      ssNpcForcePath 0x0082 #11
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcRun 0x0082 #1
      ssXAPlay 0x00FA
    endif
    end
  endevent
  event 9 0x00B8
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x00B8
      ssNpcSetAwareness 0x00B8 #0
      ssGobjLookAt 0x00B8 0x0084
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcSetFireMode 0x00B8 #1
      ssGobjLookAt 0x00B8 #0
      ssNpcCrouch 0x00B8 #1
      ssNpcStop 0x00B8
      ssNpcChangeWeapon 0x00B8 #0
      ssNpcSetAwareness 0x00B8 #0
      ssNpcCASAction 0x00B8 0x0054
      ssScriptEnable #4
    endif
    end
  endevent
  leftover 0xC80CFF00
endscript

script LONGDISTANCE
  flags 0x00FF1901
  data 0x0005 0x000B 0x002F 0x006F 0x0070 0x0071 0x0072 0x0073 0x0074 0x0075 0x0076 0x0077 0x0078 0x0079 0x007A 0x007B 0x007C 0x007D 0x007E 0x007F 0x0080 0x0081 0x0082 0x00B8 0x00B9 0x0000
  start 0x388
  event 1 0x0000
    ssGobjSetActivationDist 0x9500
    ssGobjSetActivationDist 0x8415
    end
  endevent
  event 16 0x0000
    ssGobjSetActivationDist 0x9500
    ssGobjSetActivationDist 0x8415
    end
  endevent
  leftover 0x424F4726
endscript

script LEVEL
  flags 0x04000E01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start 0x210
  event 1 0x0000
    ssNpcInvulnerable 0x0082
    ssSndSetReverb 0x1194 #1
    ssNpcCASAction 0x00B8 0x005A
    ssNpcCASAction 0x00B9 0x005A
    ssNpcCASAction 0x00BA 0x005A
    ssGobjRadarBlink #0 0x0001
    ssNpcInvulnerable 0x0082
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssBoxDisable #32
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #3
    ssBoxDisable #2
    ssBoxDisable #8
    ssBoxDisable #9
    ssBoxDisable #6
    ssBoxDisable #7
    ssBoxDisable #14
    ssBoxDisable #15
    ssBoxDisable #18
    ssBoxDisable #19
    ssBoxDisable #16
    ssBoxDisable #0
    ssBoxDisable #31
    ssBoxDisable #47
    ssBoxDisable #1
    ssBoxDisable #4
    ssBoxDisable #5
    ssBoxDisable #10
    ssBoxDisable #44
    ssGobjHide #62
    ssGobjHide #63
    ssGobjHide #64
    ssGobjHide #65
    ssGobjHide #69
    ssGobjHide #70
    ssScriptEnable #12
    ssScriptEnable #11
    ssScriptEnable #13
    ssScriptEnable #14
    ssScriptEnable #15
    ssScriptEnable #17
    end
  endevent
  event 0 0x0000
    if
      cond ssParameterIsFailed 0x0000
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssSndSetReverb 0x1194 #1
    ssNpcCASAction 0x00B8 0x005A
    ssNpcCASAction 0x00B9 0x005A
    ssNpcCASAction 0x00BA 0x005A
    ssNpcInvulnerable 0x0082
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssScriptEnable #16
      ssVarSet #12 0x0001
    endif
    end
  endevent
  event 3 0x0019
    ssVarSet #11 0x0001
    end
  endevent
  event 4 0x0019
    ssVarSet #11 0x0000
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssXAPlay #105
      ssBoxDisable #25
    endif
    end
  endevent
  event 3 0x001A
    ssTimerSet #3 0x0000
    ssBoxDisable #26
    ssBoxDisable #25
    end
  endevent
  event 3 0x001E
    ssNpcForcePath #111 0x0002
    ssNpcRun #111 0x0001
    ssTimerSet #1 0x0078
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #111 0x000F
    end
  endevent
  event 9 0x006F
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcSetTarget #111 0x00B8
      ssNpcSetFireMode #111 0x0002
      ssTimerSet #2 0x0014
    endif
    end
  endevent
  event 8 0x0002
    ssGobjDamage 0x00B8 0x03E8
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssNpcDisable #5
    ssNpcDisable #120
    ssNpcDisable #119
    ssGobjSetDisableNever 0x0080 #1
    ssNpcEnable 0x0080
    ssXAPlayGobj 0x011B 0x00B9
    end
  endevent
  event 5 0x011B
    ssNpcSetTarget 0x0080 0x00B9
    ssNpcSetFireMode 0x0080 #2
    ssNpcSetTargetHitProbability 0x0080 #3
    ssNpcSetHeadShot 0x0080 #1
    ssGobjDamage 0x00B9 0x03E8
    end
  endevent
  event 3 0x0014
    ssVarSet #4 0x0000
    end
  endevent
  event 3 0x0015
    ssVarSet #4 0x0001
    end
  endevent
  event 3 0x0016
    ssVarSet #4 0x0002
    end
  endevent
  event 3 0x0017
    ssVarSet #4 0x0003
    end
  endevent
  event 3 0x0018
    ssVarSet #4 0x0004
    end
  endevent
  event 3 0x0000
    ssScriptEnable #3
    ssScriptDisable #7
    ssBoxDisable #0
    end
  endevent
  leftover 0x00000000
endscript
