; SCRIPT/GULAG2.SS: 9 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script RIOT
  flags 0x04131A01
  data 0x00B6 0x00B7 0x0030 0x0029 0x002F 0x0031 0x002A 0x002B 0x002C 0x0032 0x002D 0x002E 0x0033 0x00B5 0x00B4 0x0059 0x00B8 0x0057 0x0058 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 25
  event 1 0x0000
    ssNpcRun 0x8200 #1
    ssNpcForcePath 0x00B6 #5
    ssNpcForcePath 0x00B7 #5
    ssNpcFakeChangeWeapon 0x8302 #7
    ssNpcFakeChangeWeapon 0x8205 #7
    ssNpcFakeChangeWeapon 0x8107 #7
    ssNpcFakeChangeWeapon 0x8208 #7
    ssNpcFakeChangeWeapon 0x830A #7
    ssNpcFakeSetFireMode 0x8302 #1
    ssNpcFakeSetFireMode 0x8205 #1
    ssNpcFakeSetFireMode 0x8107 #1
    ssNpcFakeSetFireMode 0x8208 #1
    ssNpcFakeSetFireMode 0x830A #1
    ssGobjEnable 0x8302
    ssGobjEnable 0x8205
    ssGobjEnable 0x8107
    ssGeneratorEnable #3
    ssTimerSet #1 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcFakeSetFireMode 0x8302 #0
    ssNpcFakeSetFireMode 0x8205 #0
    ssNpcFakeSetFireMode 0x8107 #0
    ssNpcFakeSetFireMode 0x8208 #0
    ssNpcFakeSetFireMode 0x830A #0
    ssNpcFakeSetTarget 0x8302 0x00B6
    ssNpcFakeSetTarget 0x8205 0x00B7
    end
  endevent
  event 40 0x00B6
    if
      cond ssNpcIsDead 0x00B7
    then
      ssNpcFakeSetTargetNormal 0x8302
      ssNpcFakeSetTargetNormal 0x8205
    else
      ssNpcFakeSetTarget 0x8302 0x00B7
    endif
    end
  endevent
  event 40 0x00B7
    if
      cond ssNpcIsDead 0x00B6
    then
      ssNpcFakeSetTargetNormal 0x8302
      ssNpcFakeSetTargetNormal 0x8205
    else
      ssNpcFakeSetTarget 0x8205 0x00B6
    endif
    end
  endevent
  event 6 0x0003
    ssNpcCASAction THIS 0x005A
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0013 0x0001
    then
      ssNpcMakeRobber THIS
    else
      ssNpcMakeCop THIS
    endif
    end
  endevent
  event 6 0x0004
    ssNpcCASAction THIS 0x005A
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0013 0x0001
    then
      ssNpcMakeRobber THIS
    else
      ssNpcMakeCop THIS
    endif
    end
  endevent
  event 6 0x0005
    ssNpcCASAction THIS 0x005A
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0013 0x0001
    then
      ssNpcMakeRobber THIS
    else
      ssNpcMakeCop THIS
    endif
    end
  endevent
  event 6 0x0006
    ssNpcCASAction THIS 0x005A
    ssNpcRun THIS #1
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssXAPlayGobj 0x010F 0x004E
    ssBoxEnable #39
    ssNpcFakeSetTarget 0x8302 0x00B0
    ssNpcFakeSetTarget 0x8205 0x00B0
    ssNpcFakeSetTarget 0x8107 0x00B0
    ssNpcFakeSetTarget 0x8208 0x00B0
    ssNpcFakeSetTarget 0x830A 0x00B0
    end
  endevent
  event 3 0x0027
    ssNpcFakeSetTargetNormal 0x8302
    ssNpcFakeSetTargetNormal 0x8205
    ssNpcFakeSetTargetNormal 0x8107
    ssNpcFakeSetTargetNormal 0x8208
    ssNpcFakeSetTargetNormal 0x830A
    ssBoxDisable #39
    ssGobjEnable 0x00D4
    end
  endevent
  event 33 0x00D4
    ssNpcDisable 0x8200
    ssXAPlay #3
    ssGabeTeleport 0x010A #26
    ssNpcChangeWeapon #78 0x0017
    ssGobjLookAt #78 0x00B0
    end
  endevent
  event 18 0x00D4
    ssXAStop #0
    end
  endevent
  event 5 0x0003
    ssGobjDisable 0x00D4
    end
  endevent
  event 34 0x00D4
    ssNpcThrowGrenade #78 0x000C
    end
  endevent
  event 24 0x004E
    ssNpcChangeWeapon #78 0x0000
    ssXAPlay 0x01A1
    ssNpcForcePath #78 0x0017
    ssTimerSet #0 0x012C
    ssNpcFakeSetMissFire #41 0x0001
    ssNpcFakeSetMissFire #42 0x0001
    ssNpcFakeSetMissFire #43 0x0001
    ssNpcFakeSetMissFire #47 0x0001
    ssNpcFakeSetMissFire #48 0x0001
    ssNpcFakeSetMissFire #49 0x0001
    ssTimerSet #2 0x000A
    end
  endevent
  event 8 0x0002
    ssGobjMessage #55 0x0010
    ssTimerSet #3 0x000A
    end
  endevent
  event 8 0x0003
    ssGobjMessage #56 0x0010
    end
  endevent
  event 8 0x0000
    ssNpcFakeSetMissFire #41 0x0000
    ssNpcFakeSetMissFire #42 0x0000
    ssNpcFakeSetMissFire #43 0x0000
    ssNpcFakeSetMissFire #47 0x0000
    ssNpcFakeSetMissFire #48 0x0000
    ssNpcFakeSetMissFire #49 0x0000
    end
  endevent
  event 9 0x004E
    if
      cond ssDATAIsEqual 0x0017
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssNpcCrouch #78 0x0001
        ssVarSet #25 0x0001
      endif
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x004E 0x0008
      cond ssVarIsEqual 0x0018 0x0000 /and
    then
      if
        cond ssVarIsEqual 0x0019 0x0001
      then
        ssXAPlay #70
        ssVarSet #25 0x0000
      endif
    endif
    if
      cond ssGeneratorIsInactive 0x0003 /not
    then
      ssVarSet #20 0x0001
    endif
    if
      cond ssGeneratorIsInactive 0x0003
    then
      if
        cond ssVarIsEqual 0x0014 0x0001
      then
        ssVarSet #20 0x0000
        ssGeneratorDeactivate #3
      endif
    endif
    if
      cond ssGeneratorIsInactive 0x0004 /not
    then
      ssVarSet #21 0x0001
    else
      if
        cond ssVarIsEqual 0x0015 0x0001
      then
        ssVarSet #21 0x0000
        ssGeneratorDeactivate #4
      endif
    endif
    if
      cond ssGeneratorIsInactive 0x0005 /not
    then
      ssVarSet #22 0x0001
    else
      if
        cond ssVarIsEqual 0x0016 0x0001
      then
        ssVarSet #22 0x0000
        ssGeneratorDeactivate #5
      endif
    endif
    if
      cond ssGeneratorIsInactive 0x0006 /not
    then
      ssVarSet #23 0x0001
    else
      if
        cond ssVarIsEqual 0x0017 0x0001
      then
        ssVarSet #23 0x0000
        ssGeneratorDeactivate #6
      endif
    endif
    end
  endevent
  event 10 0x008B
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssVarSet #24 0x0001
      ssGobjMessage #57 0x0012
      ssXAStop #0
      ssXAPlayGobj 0x0123 0x004E
      ssNpcCrouch #78 0x0000
      ssNpcForcePath #78 0x001F
    endif
    end
  endevent
  event 5 0x0123
    end
  endevent
  event 3 0x0011
    ssGobjDisable 0x8302
    ssGobjEnable 0x8208
    ssGeneratorBegone #4
    ssGeneratorBegone #5
    ssGeneratorEnable #3
    end
  endevent
  event 3 0x0020
    ssGobjDisable 0x8208
    ssGobjEnable 0x8302
    ssGeneratorBegone #3
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    end
  endevent
  event 3 0x0024
    ssGobjDisable 0x8205
    ssGobjEnable 0x830A
    end
  endevent
  event 3 0x0023
    ssGobjDisable 0x830A
    ssGobjEnable 0x8205
    end
  endevent
  event 3 0x0028
    ssNpcDisable 0x00B5
    ssNpcDisable 0x00B4
    ssNpcDisable #87
    ssNpcDisable #88
    end
  endevent
  event 3 0x001D
    ssNpcEnable 0x00B5
    ssNpcEnable 0x00B4
    ssNpcEnable #87
    ssNpcEnable #88
    end
  endevent
  event 3 0x0033
    ssGeneratorBegone #6
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssNpcDisable #89
    end
  endevent
  event 3 0x0032
    ssGeneratorBegone #4
    ssGeneratorBegone #5
    ssGeneratorEnable #6
    ssNpcEnable #89
    ssNpcEnable 0x00B8
    ssNpcForcePath 0x00B8 #5
    end
  endevent
  leftover 0x00000000
endscript

script FIRST_PART
  flags 0x03121601
  data 0x0063 0x0064 0x0065 0x0066 0x005A 0x0062 0x0067 0x0068 0x0069 0x006A 0x006C 0x006D 0x005D 0x005E 0x005F 0x0060 0x006F 0x0070 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 27 +29
  event 1 0x0000
    ssNpcEnable 0x8400
    ssNpcSetTarget 0x8400 0x00B0
    ssNpcSetFireMode 0x8400 #3
    ssNpcSetFireMode #101 0x0001
    ssNpcSetFireMode #102 0x0002
    ssNpcStop #101
    ssNpcCrouch #101 0x0001
    ssNpcForcePath #100 0x0002
    ssNpcForcePath #99 0x0002
    ssTimerSet #0 0x008C
    end
  endevent
  event 8 0x0000
    end
  endevent
  event 9 0x0065
    ssNpcSetFireMode #101 0x0002
    end
  endevent
  event 3 0x0043
    ssBoxDisable #67
    ssNpcStop #101
    ssNpcMoveNormal #101
    ssNpcSetFireMode #101 0x0002
    end
  endevent
  event 3 0x0041
    ssNpcCrouch #99 0x0001
    ssNpcCrouch #100 0x0001
    end
  endevent
  event 4 0x0041
    ssNpcCrouch #99 0x0000
    ssNpcCrouch #100 0x0000
    end
  endevent
  event 3 0x0019
    ssNpcDisable 0x8400
    ssNpcEnable 0x8404
    ssNpcCrouch #98 0x0001
    ssNpcSetFireMode 0x8404 #2
    end
  endevent
  event 3 0x003F
    ssNpcDisable #98
    ssNpcEnable #99
    ssNpcEnable #100
    end
  endevent
  event 3 0x0002
    ssNpcDisable 0x8404
    ssNpcEnable 0x8408
    ssNpcForcePath #105 0x0005
    ssNpcForcePath #106 0x0005
    end
  endevent
  event 3 0x0040
    ssNpcDisable 0x8408
    ssNpcEnable 0x8404
    end
  endevent
  event 3 0x0004
    ssBoxDisable #4
    ssNpcEnable #107
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssNpcDisable 0x8408
    ssNpcEnable 0x820C
    end
  endevent
  event 3 0x0007
    ssBoxDisable #7
    ssNpcDisable #107
    ssNpcEnable 0x820E
    ssNpcStop #96
    ssNpcForcePath #95 0x0002
    end
  endevent
  event 9 0x005F
    ssNpcForcePath #96 0x0004
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssNpcDisable 0x820E
    ssNpcDisable 0x820C
    ssNpcEnable #110
    ssNpcSurrender #110 0x0001
    end
  endevent
  event 10 0x0019
    ssNpcSetAwareness #93 0x0002
    ssNpcSetAwareness #94 0x0002
    end
  endevent
  event 14 0x005D
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssVarSet #21 0x0001
      ssDo #0
    endif
    end
  endevent
  event 14 0x005E
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssVarSet #21 0x0001
      ssDo #0
    endif
    end
  endevent
  event 24 0x005D
    if
      cond ssNpcTargetIsLOS 0x005D
    then
      ssNpcChangeWeapon #93 0x0007
      ssNpcChangeWeapon #94 0x0007
      ssVarSet #19 0x0001
    else
      ssDo #0
    endif
    end
  endevent
  event 24 0x005E
    if
      cond ssNpcTargetIsLOS 0x005E
    then
      ssNpcChangeWeapon #94 0x0007
      ssNpcChangeWeapon #94 0x0007
      ssVarSet #19 0x0001
    else
      ssDo #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0060 0x0008
    then
      ssNpcStop #96
    endif
    if
      cond ssNpcTargetIsLOS 0x005D /not
      cond ssNpcIsAlive 0x005D /and
    then
      if
        cond ssVarIsEqual 0x0013 0x0001
      then
        ssDo #0
        ssVarSet #19 0x0000
      endif
    endif
    if
      cond ssNpcTargetIsLOS 0x005E /not
      cond ssNpcIsAlive 0x005E /and
    then
      if
        cond ssVarIsEqual 0x0013 0x0001
      then
        ssDo #0
        ssVarSet #19 0x0000
      endif
    endif
    if
      cond ssGabeIsNear 0x006E 0x0008
      cond ssVarIsEqual 0x0012 0x0000 /and
    then
      if
        cond ssNpcIsAlive 0x006E
      then
        ssXAPlayGobj 0x012C 0x006E
        subtitle_wait "Je vous en prie, ne me tuez pas.!" 18
        ssVarSet #18 0x0001
      endif
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssHARD 0x0000
    then
      ssTimerSet #2 0x0005
    else
      ssTimerSet #2 0x0064
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssBoxIsInUse 0x003C
    then
      ssNpcThrowGrenade #93 0x0002
      if
        cond ssNpcIsAlive 0x005D
      then
        ssTimerSet #1 0x0014
      else
        ssNpcThrowGrenade #94 0x0002
      endif
    endif
    if
      cond ssBoxIsInUse 0x003C /not
    then
      ssNpcChangeWeapon #93 0x0007
      ssNpcChangeWeapon #94 0x0007
      ssVarSet #19 0x0001
    endif
    end
  endevent
  event 8 0x0001
    ssNpcThrowGrenade #94 0x0002
    end
  endevent
  event 3 0x001A
    ssBoxDisable #26
    ssGobjEnable 0x00D0
    end
  endevent
  event 33 0x00D0
    ssXARadio #14 0x0001
    ssGabeTeleport 0x0105 #15
    end
  endevent
  event 18 0x00D0
    ssXAStop #0
    end
  endevent
  event 5 0x000E
    ssGobjDisable 0x00D0
    ssNpcEnable 0x8210
    ssXAPlayGobj 0x0082 0x0070
    subtitle_wait .words 0x6F4E 0x206E 0x2021 0x6C45 0x656C 0x6120 0x7420 0xE975 0x4520 0x6776 0x6E65 0x2079 0x7465 0x4B20 0x7269 0x6C69 0x2120 0x5420 0x6575 0x2D7A 0x616C 0x2120 0x5000
    end
  endevent
  event 5 0x0082
    ssNpcForcePath #111 0x0002
    ssNpcForcePath #112 0x0003
    end
  endevent
  event 9 0x006F
    ssNpcMoveNormal #111
    end
  endevent
  event 9 0x0070
    ssNpcMoveNormal #112
    end
  endevent
  leftover 0x00000000
endscript

script START_WITH_GREG
  flags 0x05171901
  data 0x0071 0x0050 0x0051 0x0052 0x0053 0x0054 0x0056 0x00B1 0x00B2 0x00B3 0x0061 0x0055 0x0061 0x0055 0x00B6 0x00B7 0x00B3 0x00B2 0x00B1 0x0017 0x0018 0x0035 0x0036 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start 0x394
  event 1 0x0000
    ssNpcStop 0x8507
    ssNpcSetFireMode 0x8507 #1
    ssNpcRun 0x8507 #1
    ssNpcInvulnerable 0x820C
    ssLevelDisableNPCs #0
    ssGobjHide 0x8413
    ssMoviePlay #9
    end
  endevent
  event 16 0x0000
    if
      cond ssNpcIsDown 0x0071 /not
    then
      ssNpcSetFireMode #113 0x0003
      ssTimerSet #4 0x0005
    endif
    end
  endevent
  event 8 0x0004
    ssXAPlayGobj 0x0122 0x004E
    end
  endevent
  event 30 0x0009
    ssObjectiveCompleted #0
    ssGabeTeleport 0x0106 #19
    ssNpcEnable #78
    ssNpcEnable #113
    ssNpcSetFireMode #113 0x0003
    ssXAPlayGobj 0x0122 0x004E
    ssNpcCrouch #78 0x0001
    ssNpcForcePath #78 0x0001
    end
  endevent
  event 40 0x0071
    ssNpcEnable #80
    ssNpcEnable #81
    end
  endevent
  event 40 0x0050
    if
      cond ssNpcIsDown 0x0051
    then
      ssDo #0
    endif
    end
  endevent
  event 40 0x0051
    if
      cond ssNpcIsDown 0x0050
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssGobjEnable 0x00D1
    end
  endevent
  event 33 0x00D1
    ssGobjLookAt #78 0x00B0
    ssGabeTeleport 0x0107 #19
    ssXAPlay #24
    end
  endevent
  event 18 0x00D1
    ssXAStop #0
    end
  endevent
  event 5 0x0018
    ssGobjDisable 0x00D1
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssNpcDisable 0x8300
    ssNpcEnable 0x8403
    if
      cond ssNpcIsDown 0x0071 /not
    then
      ssGobjDamage #78 0x03E8
    endif
    end
  endevent
  event 40 0x0052
    if
      cond ssNpcIsDown 0x0056
      cond ssNpcIsDown 0x0053 /and
    then
      ssDo #1
    endif
    end
  endevent
  event 40 0x0056
    if
      cond ssNpcIsDown 0x0052
      cond ssNpcIsDown 0x0053 /and
    then
      ssDo #1
    endif
    end
  endevent
  event 40 0x0053
    if
      cond ssNpcIsDown 0x0052
      cond ssNpcIsDown 0x0056 /and
    then
      ssDo #1
    endif
    end
  endevent
  event 11 0x0001
    ssXAPlay 0x00D9
    end
  endevent
  event 5 0x00D9
    ssNpcCrouch #78 0x0000
    ssNpcForcePath #78 0x0005
    end
  endevent
  event 9 0x004E
    if
      cond ssDATAIsEqual 0x0005
    then
      ssVarSet #23 0x0001
      ssNpcCrouch #78 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x004E 0x0008
    then
      if
        cond ssVarIsEqual 0x0017 0x0001
      then
        ssVarSet #23 0x0002
        ssXAPlayGobj 0x00E4 0x004E
      endif
    endif
    end
  endevent
  event 3 0x000D
    ssNpcDisable 0x8507
    ssNpcEnable #78
    ssGobjSetDisableNever #78 0x0001
    end
  endevent
  event 3 0x0022
    ssNpcDisable 0x8403
    ssNpcTeleportToPoint #78 0x0005
    ssGobjSetDisableNever #78 0x0000
    ssNpcDisable #78
    ssNpcEnable 0x8507
    end
  endevent
  event 3 0x001C
    ssBoxDisable #28
    ssNpcForcePath 0x00B1 #2
    ssNpcForcePath 0x00B2 #2
    ssNpcForcePath 0x00B3 #2
    ssTimerSet #0 0x0005
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget 0x820C 0x00B1
    ssNpcSetTargetHitProbability 0x820C #3
    ssNpcSetFireMode 0x820C #3
    ssTimerSet #1 0x0014
    end
  endevent
  event 8 0x0001
    ssNpcDeath 0x00B1 #16
    end
  endevent
  event 40 0x00B1
    ssTimerSet #2 0x0005
    end
  endevent
  event 8 0x0002
    ssNpcSetTarget 0x820C 0x00B2
    ssNpcDeath 0x00B2 0x0079
    end
  endevent
  event 40 0x00B2
    ssTimerSet #3 0x000A
    end
  endevent
  event 8 0x0003
    ssNpcSetTarget 0x820C 0x00B3
    ssNpcDeath 0x00B3 0x0059
    end
  endevent
  event 40 0x00B3
    ssXAPlay 0x015A
    ssNpcSetHitpoints 0x820C 0x012C
    ssNpcSetTargetHitProbability 0x820C #0
    ssNpcSetTargetNormal 0x820C
    ssNpcSetFireMode 0x820C #2
    end
  endevent
  event 40 0x0061
    ssDo #2
    end
  endevent
  event 40 0x0055
    ssDo #2
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssVarSet #24 0x0001
      ssGobjDamage 0x8310 0x03E8
    endif
    if
      cond ssNpcIsDown 0x0061
      cond ssNpcIsDown 0x0055 /and
    then
      ssGobjEnable 0x00D2
    endif
    end
  endevent
  event 33 0x00D2
    ssVarSet #23 0x0002
    ssGabeTeleport 0x0108 #26
    ssNpcDisable 0x820C
    ssNpcEnable 0x820E
    ssNpcStop 0x820E
    ssXAPlay #30
    ssBoxDisable #13
    ssBoxDisable #34
    ssNpcEnable #78
    ssNpcForcePath #78 0x0009
    ssNpcCrouch #78 0x0000
    end
  endevent
  event 18 0x00D2
    ssXAStop #0
    end
  endevent
  event 5 0x001E
    ssGobjDisable 0x00D2
    end
  endevent
  event 34 0x00D2
    ssNpcTeleportToPoint #78 0x0009
    ssNpcForcePath #78 0x000B
    ssCheckpoint #0
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssGobjEnable 0x00D3
    end
  endevent
  event 33 0x00D3
    ssGabeTeleport 0x0109 #29
    ssXAPlay #48
    end
  endevent
  event 18 0x00D3
    ssXAStop #0
    end
  endevent
  event 5 0x0030
    ssGobjDisable 0x00D3
    ssNpcDisable 0x8310
    ssScriptDisable #3
    end
  endevent
  leftover 0x00000000
endscript

script PRISONERS
  flags 0x00040701
  data 0x00B5 0x00B4 0x0057 0x0058 0x0000 0x0000 0x0000 0x0000
  start event 4 +44
  event 1 0x0000
    ssNpcEnable #88
    ssNpcEnable #87
    ssNpcSetTarget 0x00B5 0x0057
    ssNpcSetTarget 0x00B4 0x0058
    ssNpcSetTarget #87 0x00B5
    ssNpcSetTarget #88 0x00B4
    ssNpcSetFireMode 0x8200 #2
    ssNpcSetFireMode 0x8202 #3
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetMissFire 0x8202 #1
    ssNpcForcePath #78 0x0021
    end
  endevent
  event 3 0x0029
    ssNpcSetMissFire 0x8200 #0
    ssNpcSetTargetHitProbability 0x00B5 #3
    ssNpcSetTargetHitProbability 0x00B4 #3
    end
  endevent
  event 40 0x0057
    if
      cond ssNpcIsDown 0x0058
    then
      ssNpcForcePath #78 0x003E
      ssNpcSetTarget 0x8200 0x00B0
      ssNpcSetTargetHitProbability 0x00B5 #0
      ssNpcSetTargetHitProbability 0x00B4 #0
    endif
    end
  endevent
  event 40 0x0058
    if
      cond ssNpcIsDown 0x0057
    then
      ssNpcForcePath #78 0x003E
      ssNpcSetTarget 0x8200 0x00B0
      ssNpcSetTargetHitProbability 0x00B5 #0
      ssNpcSetTargetHitProbability 0x00B4 #0
    endif
    end
  endevent
  event 9 0x004E
    if
      cond ssDATAIsEqual 0x003E
    then
      if
        cond ssVarIsEqual 0x8001 0x0000
      then
        ssXAPlayGobj 0x012D 0x00B5
        subtitle_wait .words 0x6552 0x7563 0x656C 0x207A 0x2021 0x654E 0x7620 0x756F 0x2073 0x7061 0x7270 0x636F 0x6568 0x207A 0x6170 0x2073 0x0021 0x415F
        ssNpcForcePath #78 0x003F
        ssNpcSetTarget 0x8200 0x004E
      endif
    endif
    if
      cond ssDATAIsEqual 0x003F
    then
      ssNpcCrouch #78 0x0001
      ssNpcSetTarget 0x8200 0x00B0
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 5 0x012D
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0008
    then
      ssNpcSetTarget 0x8200 0x00B0
      ssNpcSetTargetHitProbability 0x8200 #3
      ssNpcSetMissFire 0x8200 #0
      ssNpcSetAwareness 0x8200 #2
    endif
    if
      cond ssGabeIsNear 0x004E 0x0020
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssObjectiveIsCompleted 0x0001 /not,and
    then
      if
        cond ssVarIsEqual 0x8001 0x0000
      then
        ssVarSet #4 0x0000
        ssGobjEnable 0x00D5
        ssNpcSetFireMode 0x8200 #3
        ssNpcSetTarget 0x8200 0x00EF
      endif
    endif
    end
  endevent
  event 33 0x00D5
    ssGobjLookAt #78 0x00B0
    ssXAPlay #6
    ssGabeTeleport 0x010B #39
    end
  endevent
  event 18 0x00D5
    ssXAStop #0
    end
  endevent
  event 5 0x0006
    ssGobjDisable 0x00D5
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTargetNormal 0x8200
    ssObjectiveAdd #1 0x0001
    if
      cond ssNpcIsDown 0x0059 /not
    then
      ssCheckpoint #0
    endif
    end
  endevent
  event 17 0x00B4
    if
      cond ssNpcIsDown 0x00B5
    then
      ssDo #0
    endif
    end
  endevent
  event 17 0x00B5
    if
      cond ssNpcIsDown 0x00B4
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssVarSet #5 0x0001
      ssXAPlayGobj 0x00D5 0x004E
    endif
    end
  endevent
  event 5 0x00D5
    ssNpcCrouch #78 0x0000
    ssNpcForcePath #78 0x0027
    ssBoxDisable #8
    ssObjectiveCompleted #1
    end
  endevent
  leftover 0xFF000001
endscript

script FIGHT_WITH_GREG
  flags 0x000F1301
  data 0x0073 0x0074 0x0075 0x0076 0x0077 0x0078 0x0079 0x007C 0x007E 0x0081 0x007F 0x0080 0x0082 0x007B 0x007D 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x2BC
  event 3 0x002A
    ssBoxDisable #42
    ssBoxDisable #45
    ssBoxDisable #22
    ssBoxDisable #31
    ssBoxDisable #30
    ssVarSet #15 0x0001
    ssNpcDisable 0x00B5
    ssNpcDisable 0x00B4
    ssNpcEnable 0x8400
    ssNpcSetFireMode 0x8400 #2
    ssNpcSetAwareness 0x8400 #2
    ssNpcSetTarget 0x8400 0x00B0
    ssNpcSetTarget 0x8304 0x00B0
    ssNpcSetTarget 0x8307 0x00B0
    ssNpcSetTarget 0x830A 0x00B0
    ssNpcSetTarget 0x820D 0x00B0
    ssNpcRun 0x8400 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x004E 0x0008
    then
      if
        cond ssNpcIsDown 0x8400 /all
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssVarSet #16 0x0001
        ssVarSet #15 0x0000
        ssDo #0
      endif
      if
        cond ssVarIsEqual 0x000F 0x0001
      then
        ssVarSet #15 0x0000
        ssDo #1
      endif
    endif
    if
      cond ssVarIsEqual 0x0012 0x0001
      cond ssGabeIsClimbing 0x0000 /not,and
    then
      ssVarSet #18 0x0002
      ssGobjEnable 0x00D6
    endif
    end
  endevent
  event 11 0x0001
    ssXAPlay 0x015B
    ssVarSet #17 0x0001
    end
  endevent
  event 11 0x0000
    ssXAPlay 0x015B
    ssVarSet #17 0x0002
    end
  endevent
  event 5 0x015B
    if
      cond ssVarIsEqual 0x0011 0x0001
    then
      ssXAPlay 0x0179
    endif
    if
      cond ssVarIsEqual 0x0011 0x0002
    then
      ssVarSet #18 0x0001
    endif
    end
  endevent
  event 33 0x00D6
    ssXAPlay #42
    ssGabeTeleport 0x010C #39
    ssGobjLookAt #78 0x00B0
    end
  endevent
  event 18 0x00D6
    ssXAStop #0
    end
  endevent
  event 5 0x002A
    ssGobjDisable 0x00D6
    ssNpcChangeWeapon #78 0x0003
    ssNpcSetTargetHitProbability #78 0x0003
    ssNpcSetFireMode #78 0x0002
    ssNpcRun #78 0x0001
    ssNpcFollowGabe #78 0x0000
    ssBoxDisable #21
    ssBoxDisable #43
    ssBoxDisable #44
    ssBoxEnable #45
    ssBoxEnable #22
    ssBoxEnable #31
    ssBoxEnable #30
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    if
      cond ssNpcIsDown 0x8400 /all
    then
      ssXAPlay 0x00DA
    else
      ssXAPlay 0x00E5
    endif
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssXAPlay 0x00DB
    end
  endevent
  event 3 0x002B
    ssBoxDisable #43
    ssGobjDamage #78 0x03E8
    ssXAPlay 0x00E6
    end
  endevent
  event 5 0x00E6
    ssParameterFailed #0
    end
  endevent
  event 3 0x002D
    ssBoxDisable #45
    ssNpcEnable 0x8304
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssNpcEnable 0x8307
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssNpcEnable 0x830A
    ssXAPlayGobj 0x0124 0x004E
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssNpcEnable 0x820D
    ssXAPlayGobj 0x017A 0x004E
    end
  endevent
  event 3 0x0034
    ssBoxDisable #52
    ssNpcForcePath #78 0x0038
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script OUTSIDE
  flags 0x05071001
  data 0x0085 0x0088 0x0085 0x0088 0x0086 0x0089 0x0087 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 14 +28
  event 1 0x0000
    ssNpcStop 0x8502
    ssBoxDisable #54
    ssBoxDisable #53
    ssBoxDisable #6
    ssGobjHide #29
    ssGobjHide #30
    end
  endevent
  event 16 0x0000
    ssGobjHide #29
    ssGobjHide #30
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
    endif
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssGobjEnable 0x00D7
    ssVarSet 0x8000 #1
    ssGobjShow 0x00EB
    end
  endevent
  event 33 0x00D7
    ssXAPlay #22
    ssGabeTeleport 0x010D #49
    ssNpcStop #79
    ssNpcCrouch #79 0x0000
    ssNpcDisable #78
    ssNpcEnable #79
    ssTimerSet #4 0x0091
    ssGobjSetDisableNever #79 0x0001
    ssTimerSet #2 0x0003
    end
  endevent
  event 8 0x0002
    ssGobjLookAt #79 0x00B0
    end
  endevent
  event 8 0x0004
    ssNpcCASAction 0x00B0 0x008B
    end
  endevent
  event 18 0x00D7
    ssXAStop #0
    end
  endevent
  event 5 0x0016
    ssTimerSet #4 0x0000
    ssGobjDisable 0x00D7
    end
  endevent
  event 34 0x00D7
    ssGobjMessage #28 0x0012
    ssLevelDisableNPCs #0
    ssNpcEnable #79
    ssGobjSetDisableNever #79 0x0001
    ssNpcEnable 0x0086
    ssNpcEnable 0x0089
    ssNpcEnable 0x8200
    ssVarSet #15 0x0001
    ssCheckpoint #0
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssNpcForcePath #79 0x0004
    end
  endevent
  event 3 0x0030
    ssNpcDisable 0x0086
    ssNpcEnable 0x0087
    end
  endevent
  event 3 0x002F
    ssNpcDisable 0x0087
    ssNpcEnable 0x0086
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
      cond ssVarIsEqual 0x0008 0x0000 /and
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      if
        cond ssGabeIsRunning 0x0000
        cond ssGabeIsCrouching 0x0000 /not,and
      then
        if
          cond ssVarIsEqual 0x000B 0x0001
        then
          ssVarSet #11 0x0000
          ssNpcCrouch #79 0x0000
        endif
      else
        if
          cond ssVarIsEqual 0x000B 0x0000
        then
          ssNpcCrouch #79 0x0001
          ssVarSet #11 0x0001
        endif
      endif
    endif
    if
      cond ssGabeIsNear 0x004F 0x0064 /not
      cond ssVarIsEqual 0x0008 0x0001 /and
    then
      ssGobjDamage #79 0x03E8
    endif
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssNpcSetFireMode 0x4007 #3
      ssNpcSetMissFire 0x4007 #1
      ssNpcSetTarget 0x4007 0x004F
      ssNpcSetTargetHitProbability 0x4007 #0
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssNpcSetFireMode 0x4007 #3
      ssNpcSetMissFire 0x4007 #0
      ssNpcSetTarget 0x4007 0x004F
      if
        cond ssHARD 0x0000
      then
        ssNpcSetTargetHitProbability 0x4007 #3
      endif
    endif
    if
      cond ssVarIsEqual 0x000C 0x0002
    then
      ssNpcSetFireMode 0x4007 #3
      ssNpcSetMissFire 0x4007 #0
      ssNpcSetTarget 0x4007 0x00B0
      ssNpcSetTargetHitProbability 0x4007 #0
    endif
    if
      cond ssGeneratorIsDead 0x0007
      cond ssVarIsEqual 0x000E 0x0000 /and
      cond ssNpcIsAlive 0x004F /and
    then
      ssVarSet #13 0x0001
      ssVarSet #14 0x0001
    endif
    end
  endevent
  event 3 0x003B
    ssBoxDisable #59
    ssNpcForcePath 0x0087 #2
    ssNpcCrouch #79 0x0000
    ssNpcMoveNormal #79
    ssNpcForcePath #79 0x000E
    end
  endevent
  event 9 0x004F
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcFollowGabe #79 0x0000
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcCrouch #79 0x0000
      ssVarSet #10 0x0001
      ssNpcMoveNormal #79
      ssNpcStop #79
      ssBoxEnable #55
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      if
        cond ssVarIsEqual 0x0008 0x0000
      then
        ssNpcCrouch #79 0x0001
      endif
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
      if
        cond ssVarIsEqual 0x0008 0x0000
      then
        ssGobjDisable 0x00DC
        ssNpcCrouch #79 0x0001
        ssNpcForcePath #79 0x0019
      endif
    endif
    if
      cond ssDATAIsEqual 0x0019
    then
      ssNpcForcePath #79 0x001B
      if
        cond ssVarIsEqual 0x0008 0x0000
      then
        ssGobjEnable 0x00D9
      endif
    endif
    end
  endevent
  event 10 0x010F
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssXARadio 0x00DA #1
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssNpcDisable 0x8200
      ssGobjEnable 0x00DA
    endif
    end
  endevent
  event 33 0x00DA
    ssGobjShow #29
    ssGobjShow #30
    ssGobjMessage #34 0x0010
    ssNpcTeleportToPoint #79 0x000F
    ssNpcStop #79
    ssGabeTeleport #33 0x0039
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcCrouch #79 0x0001
    endif
    end
  endevent
  event 34 0x00DA
    ssGobjHide #29
    ssGobjHide #30
    ssGobjMessage #34 0x0011
    ssGobjMessage #35 0x0010
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcCrouch #79 0x0001
      ssNpcForcePath #79 0x0011
      ssNpcForcePath 0x0089 #5
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssVarSet #15 0x0002
      ssNpcCrouch #79 0x0000
      ssNpcRun #79 0x0001
      ssNpcForcePath #79 0x0024
    endif
    end
  endevent
  event 10 0x0110
    ssXARadio 0x00DA #1
    end
  endevent
  event 3 0x002E
    ssBoxDisable #46
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssXAPlay #37
    endif
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcCrouch #79 0x0000
      ssNpcRun #79 0x0001
      ssNpcForcePath #79 0x0018
      ssGobjEnable 0x00DC
    endif
    end
  endevent
  event 33 0x00DC
    ssGabeTeleport #0 0x003D
    end
  endevent
  event 18 0x00DC
    end
  endevent
  event 34 0x00DC
    ssNpcTeleportToPoint #79 0x0018
    ssNpcCrouch #79 0x0001
    ssNpcForcePath #79 0x0019
    end
  endevent
  event 25 0x8502
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssXAPlay 0x00F4
      subtitle_wait .words 0x6E55 0x2065 0x7270 0x7369 0x6E6F 0x696E 0x72E8 0x2065 0x2773 0x63E9 0x6168 0x7070 0x2065 0x0021 0x0700
    endif
    end
  endevent
  event 5 0x00F4
    if
      cond ssNpcIsDown 0x004F /not
    then
      ssXAPlay 0x012F
    endif
    ssDo #0
    end
  endevent
  event 33 0x00D9
    ssNpcDisable 0x8502
    ssNpcEnable #92
    ssTimerSet #1 0x0003
    ssXAPlay 0x013D
    subtitle_wait .words 0xE04C 0x682D 0x7561 0x2074 0x2021 0x7553 0x2072 0x656C 0x6D20 0x7275 0x2120 0x8400
    end
  endevent
  event 8 0x0001
    ssGobjLookAt #92 0x004F
    ssGeneratorEnable #7
    ssVarSet #12 0x0000
    end
  endevent
  event 18 0x00D9
    ssXAStop #0
    end
  endevent
  event 5 0x013D
    ssGobjDisable 0x00D9
    end
  endevent
  event 34 0x00D9
    ssGabeTeleport #52 0x003D
    ssNpcTeleportToPoint #79 0x001B
    ssGobjLookAt #79 0x00B0
    ssNpcStop #79
    ssNpcCrouch #79 0x0001
    ssGobjEnable 0x00DB
    ssNpcDisable #92
    end
  endevent
  event 33 0x00DB
    ssNpcSetTarget #40 0x00EE
    ssNpcSetFireMode #40 0x0003
    ssNpcSetMissFire #40 0x0001
    ssXAPlay #53
    end
  endevent
  event 18 0x00DB
    ssXAStop #0
    end
  endevent
  event 5 0x0035
    ssGobjDisable 0x00DB
    end
  endevent
  event 34 0x00DB
    ssDo #1
    end
  endevent
  event 26 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssXAPlay 0x00F4
      subtitle_wait .words 0x6E55 0x2065 0x7270 0x7369 0x6E6F 0x696E 0x72E8 0x2065 0x7365 0x2074 0x6164 0x736E 0x6C20 0x2061 0x6F63 0x7275 0x2120 0x0100
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 11 0x0000
    ssBoxDisable #3
    ssBoxEnable #54
    ssBoxEnable #53
    ssBoxEnable #6
    ssNpcSetAwareness #79 0x0002
    ssNpcChangeWeapon #79 0x0003
    ssVarSet #12 0x0001
    if
      cond ssBoxIsInUse 0x0036
    then
      ssGeneratorEnable #1
    endif
    if
      cond ssBoxIsInUse 0x0035
    then
      ssGeneratorEnable #0
    endif
    if
      cond ssBoxIsInUse 0x0006
    then
      ssGeneratorEnable #2
    endif
    ssNpcSetAwareness 0x8502 #2
    ssNpcCrouch #79 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssNpcForcePath #79 0x000E
    else
      ssNpcForcePath #79 0x0024
    endif
    end
  endevent
  event 6 0x0000
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTarget THIS 0x004F
      ssNpcSetTargetHitProbability THIS #3
    endif
    end
  endevent
  event 6 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTarget THIS 0x004F
      ssNpcSetTargetHitProbability THIS #3
    endif
    end
  endevent
  event 6 0x0002
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcSetTarget THIS 0x00B0
    else
      if
        cond ssHARD 0x0000
      then
        ssNpcSetTarget THIS 0x004F
        ssNpcSetTargetHitProbability THIS #3
      endif
    endif
    end
  endevent
  event 3 0x0036
    ssGeneratorBegone #0
    ssGeneratorBegone #2
    ssGeneratorEnable #1
    end
  endevent
  event 3 0x0035
    ssGeneratorBegone #1
    ssGeneratorBegone #2
    ssGeneratorEnable #0
    end
  endevent
  event 3 0x0006
    ssGeneratorBegone #1
    ssGeneratorBegone #0
    ssGeneratorEnable #2
    end
  endevent
  event 11 0x0001
    ssNpcCrouch #79 0x0000
    ssNpcRun #79 0x0001
    ssNpcForcePath #79 0x0024
    ssTimerSet #3 0x00C8
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssVarSet #12 0x0002
    else
      ssVarSet #12 0x0001
    endif
    end
  endevent
  event 3 0x0018
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #12 0x0001
    else
      ssGeneratorEnable #2
    endif
    end
  endevent
  leftover 0x00DA2941
endscript

script LEVEL_START
  flags 0x000B0C01
  data 0x0029 0x002A 0x002B 0x002C 0x002D 0x002E 0x002F 0x0030 0x0031 0x0032 0x0033 0x0000
  start 0x1C8
  event 28 0x0000
    ssGobjDisable 0x8B00
    ssGobjEnable 0x00CF
    ssXARadio #21 0x0000
    ssGobjForceSorting 0x00B0 #4
    end
  endevent
  event 18 0x00CF
    ssXAStop #0
    end
  endevent
  event 5 0x0015
    ssGobjDisable 0x00CF
    ssNpcForcePath #101 0x0006
    ssGobjForceSorting 0x00B0 #0
    ssScriptDisable #7
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 1 +9
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #7
    ssScriptEnable #2
    ssBoxDisable #39
    ssBoxDisable #61
    ssBoxDisable #62
    ssGobjSetDisableNever #78 0x0001
    ssNpcCASAction 0x00B1 0x005A
    ssNpcCASAction 0x00B2 0x005A
    ssNpcCASAction 0x00B3 0x005A
    ssNpcCASAction 0x00B4 0x005A
    ssNpcCASAction 0x00B5 0x005A
    ssNpcCASAction 0x00B6 0x005A
    ssNpcCASAction 0x00B7 0x005A
    ssNpcCASAction #40 0x005A
    ssGobjHide 0x00EB
    end
  endevent
  event 16 0x0000
    ssNpcCASAction 0x00B1 0x005A
    ssNpcCASAction 0x00B2 0x005A
    ssNpcCASAction 0x00B3 0x005A
    ssNpcCASAction 0x00B4 0x005A
    ssNpcCASAction 0x00B5 0x005A
    ssNpcCASAction 0x00B6 0x005A
    ssNpcCASAction 0x00B7 0x005A
    ssNpcCASAction #40 0x005A
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssGobjHide 0x00EB
    endif
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssScriptEnable #3
    ssBoxEnable #61
    ssBoxEnable #62
    end
  endevent
  event 10 0x001B
    ssScriptEnable #1
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssScriptEnable #4
    end
  endevent
  event 3 0x0014
    if
      cond ssNpcIsDown 0x00B4
      cond ssNpcIsDown 0x00B5 /and
    then
      ssBoxDisable #20
      ssScriptEnable #5
    else
      ssNpcCrouch #78 0x0000
      ssNpcForcePath #78 0x0027
      ssNpcSetTarget 0x00B4 0x004E
      ssNpcSetTarget 0x00B5 0x004E
    endif
    end
  endevent
  event 10 0x001C
    ssScriptEnable #6
    end
  endevent
  event 17 0x004E
    ssParameterFailed #0
    end
  endevent
  event 17 0x004F
    ssParameterFailed #0
    end
  endevent
  event 3 0x003D
    ssBoxDisable #61
    ssXARadio 0x00DA #1
    end
  endevent
  event 3 0x003E
    ssBoxDisable #62
    ssGobjDamage #78 0x03E8
    ssXAPlay 0x00E6
    end
  endevent
  event 5 0x00E6
    ssParameterFailed #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      if
        cond ssParameterIsFailed 0x0000
        cond ssParameterIsFailed 0x0001 /or
      then
        ssScriptEnable #0
        ssVarSet #2 0x0001
      endif
    endif
    end
  endevent
  event 3 0x0031
    ssBoxDisable #49
    if
      cond ssHARD 0x0000
    then
      ssCheatEnable #20
      ssXAPlay 0x01EC
    else
      ssGobjEnable #36
    endif
    end
  endevent
  event 5 0x01EC
    ssGobjEnable #36
    end
  endevent
  event 3 0x0042
    ssBoxDisable #66
    ssVarSet #1 0x0001
    end
  endevent
  tail 0x3230
  leftover 0x00000000
endscript
