; SCRIPT/COLO.SS: 14 level scripts (format: docs/LEVEL_SCRIPTS.md)

script CHANGE_WEAPON_FAKE
  flags 0x00010201
  data 0x004B 0x0000
  start event 0 +30
  event 1 0x0000
    ssVarSetInfo #1 0x0000
    if
      cond ssWeaponIsEqual 0x0001 0x0000
    then
      ssNpcChangeWeapon 0x8100 #0
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0002
    then
      ssNpcChangeWeapon 0x8100 #2
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0004
    then
      ssNpcChangeWeapon 0x8100 #4
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0008
    then
      ssNpcChangeWeapon 0x8100 #8
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000D
    then
      ssNpcChangeWeapon 0x8100 #13
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0012
    then
      ssNpcChangeWeapon 0x8100 #18
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0014
    then
      ssNpcChangeWeapon 0x8100 #20
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0016
    then
      ssNpcChangeWeapon 0x8100 #22
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x8100
  leftover 0x0005FE07
endscript

script PRE_ATTACK_ACTIVATION
  flags 0x02FF1C01
  data 0x0005 0x0007 0x0008 0x0009 0x0005 0x0006 0x0007 0x0008 0x0009 0x000A 0x000B 0x000C 0x006D 0x006E 0x006F 0x0070 0x0071 0x0072 0x0073 0x0074 0x0075 0x0076 0x0077 0x0078 0x0079 0x007A 0x007B 0x007C
  timers 0 0
  start 0x3F8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssBoxDisable #64
    ssNpcEnable 0x8400
    ssGobjEnable #0
    ssGobjHide 0x900C
    ssNpcCASAction #5 0x0058
    ssNpcCrouch #9 0x0001
    ssTimerSet #0 0x0005
    ssNpcStop #8
    ssNpcStop #9
    ssNpcStop #10
    ssNpcStop #11
    ssNpcStop #12
    end
  endevent
  event 8 0x0000
    ssNpcRadio #9 0x0002
    end
  endevent
  event 3 0x0019
    ssTimerSet #1 0x000A
    end
  endevent
  event 3 0x0026
    ssNpcEnable 0x8304
    ssTimerSet #1 0x000A
    end
  endevent
  event 3 0x002D
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssNpcTeleportToPoint #8 0x0018
      ssNpcTeleportToPoint #9 0x0029
      ssNpcDisable 0x8207
    endif
    ssTimerSet #1 0x000A
    end
  endevent
  event 8 0x0001
    ssNpcCASAction #5 0x0058
    end
  endevent
  event 3 0x0025
    ssNpcDisable 0x8304
    ssNpcEnable 0x8207
    end
  endevent
  event 3 0x0027
    ssNpcDisable 0x8309
    end
  endevent
  event 3 0x0028
    ssNpcEnable 0x8309
    end
  endevent
  event 3 0x0038
    ssNpcEnable 0x008F
    ssNpcForcePath 0x008F #3
    ssNpcSetTarget 0x008F 0x0064
    ssNpcSetFireMode 0x008F #2
    ssBoxDisable #56
    end
  endevent
  leftover 0x00000000
endscript

script ATTACK_ACTIVATION
  flags 0x00FF1501
  data 0x0001 0x0004 0x0094 0x0095 0x0090 0x0091 0x0092 0x0097 0x008C 0x008D 0x008E 0x0088 0x0089 0x008A 0x008B 0x000A 0x000C 0x0098 0x0099 0x0002 0x0003 0x0000
  start 0x304
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcEnable 0x8400
    end
  endevent
  event 3 0x0026
    ssNpcDisable 0x8400
    ssGeneratorDisable #0
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssGeneratorEnable #1
      ssGeneratorEnable #2
    endif
    ssNpcEnable 0x8304
    end
  endevent
  event 3 0x0025
    ssNpcDisable 0x8304
    ssNpcEnable 0x8400
    ssGeneratorDisable #1
    ssGeneratorDisable #2
    ssGeneratorEnable #0
    end
  endevent
  event 3 0x0027
    ssNpcDisable 0x820F
    ssNpcDisable 0x840B
    ssGeneratorEnable #0
    ssNpcEnable 0x8400
    end
  endevent
  event 3 0x0028
    ssNpcDisable 0x8400
    ssGeneratorBegone #0
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssNpcEnable 0x840B
    endif
    ssNpcEnable 0x820F
    end
  endevent
  event 3 0x002C
    ssNpcDisable 0x8407
    ssNpcEnable 0x8400
    ssGeneratorEnable #0
    end
  endevent
  event 3 0x002B
    ssNpcDisable 0x8400
    ssGeneratorDisable #0
    ssNpcDisable 0x840B
    ssNpcEnable 0x8407
    end
  endevent
  event 3 0x002A
    ssNpcDisable 0x8411
    ssNpcEnable 0x840B
    end
  endevent
  event 3 0x0029
    ssNpcDisable 0x840B
    ssNpcEnable 0x8411
    end
  endevent
  event 3 0x0013
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssGeneratorEnable #1
    endif
    end
  endevent
  event 4 0x0013
    ssGeneratorDisable #1
    end
  endevent
  event 3 0x0014
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssGeneratorEnable #2
    endif
    end
  endevent
  event 4 0x0014
    ssGeneratorDisable #2
    end
  endevent
  event 3 0x001D
    ssGeneratorDeactivate #2
    end
  endevent
  event 6 0x0000
    ssNpcFollowGabe THIS #0
    ssNpcSetFireMode THIS #2
    end
  endevent
  event 6 0x0001
    ssNpcFollowGabe THIS #0
    ssNpcSetFireMode THIS #2
    end
  endevent
  event 6 0x0002
    ssNpcFollowGabe THIS #0
    ssNpcSetFireMode THIS #2
    end
  endevent
  leftover 0x00000000
endscript

script LANDING_ZONE
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +1
  event 23 0x0064
    ssGobjHide #0
    ssVarSet 0x8000 #1
    end
  endevent
  event 23 0x0006
    ssXAPlayGobjLow 0x0087 #6
    ssNpcForcePath #6 0x0010
    end
  endevent
  event 23 0x0007
    ssNpcForcePath #7 0x0012
    end
  endevent
  event 9 0x0006
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcCrouch #6 0x0001
      ssNpcStop #6
    endif
    end
  endevent
  event 9 0x0007
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcCrouch #7 0x0001
      ssNpcStop #7
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      if
        cond ssGabeIsNear 0x0005 0x0008
        cond ssVarIsEqual 0x0000 0x0000 /and
        cond ssGabeIsClimbing 0x0000 /not,and
      then
        ssGobjEnable #14
        ssVarSet #0 0x0001
      endif
    endif
    end
  endevent
  event 33 0x000E
    ssGabeTeleport 0x00A3 #13
    ssXAPlay #17
    ssGobjLookAt #100 0x0005
    end
  endevent
  event 18 0x000E
    ssXAStop #0
    end
  endevent
  event 5 0x0011
    ssGobjDisable #14
    end
  endevent
  leftover 0x604D000E
endscript

script SNIPERS
  flags 0x05040B01
  data 0x0002 0x0003 0x0098 0x0099 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start events +176
  event 1 0x0000
    ssNpcStop 0x8200
    ssNpcStop 0x8202
    ssNpcRun 0x8200 #1
    ssNpcCrouch 0x8200 #1
    ssNpcDestinationPoint 0x0099 #1
    ssNpcSetTarget 0x0098 #2
    ssNpcSetTarget 0x0099 #3
    ssNpcInvulnerable 0x8202
    ssNpcSetAwareness 0x8200 #0
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetMissFire 0x8202 #1
    ssNpcSetFireMode 0x8200 #1
    ssNpcSetFireMode 0x8202 #3
    ssBoxDisable #63
    ssBoxDisable #70
    ssBoxDisable #61
    ssBoxDisable #57
    ssNpcInvulnerable 0x8202
    ssNpcSetAwareness 0x8202 #2
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssXAPlayGobj 0x00AB #2
    ssBoxEnable #63
    ssNpcSetMissFire 0x8202 #0
    ssNpcSetHeadShot 0x8202 #1
    ssNpcSetTarget 0x8202 0x0064
    end
  endevent
  event 3 0x0047
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x0045
    ssNpcSetHitpoints 0x8202 0x0096
    ssBoxDisable #69
    ssNpcSetMissFire 0x8202 #1
    ssNpcSetHeadShot 0x8202 #0
    ssNpcSetFireMode 0x8202 #1
    ssNpcSetTarget 0x0098 #3
    ssNpcCrouch 0x8202 #1
    ssGobjEnable #19
    ssNpcForcePath 0x0099 #2
    ssNpcDestinationPoint 0x0098 #1
    ssNpcSetFireMode 0x8202 #1
    end
  endevent
  event 33 0x0013
    ssGabeTeleport 0x009E #28
    ssNpcCrouch #3 0x0001
    ssXAPlay #15
    ssGobjHide 0x8202
    end
  endevent
  event 18 0x0013
    ssXAStop #0
    end
  endevent
  event 5 0x000F
    ssGobjDisable #19
    ssGobjShow 0x8202
    ssBoxEnable #87
    ssGobjShow 0x00A7
    ssBoxEnable #87
    ssVarSet 0x8002 #1
    ssObjectiveAdd #4 0x0001
    ssXAPlayGobj 0x00A0 #2
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget #2 0x0098
    ssNpcSetTarget #3 0x0099
    ssNpcCrouch 0x8200 #0
    ssNpcCrouch 0x8202 #0
    ssNpcDestinationPoint #2 0x0001
    ssNpcDestinationPoint #3 0x0003
    ssNpcDestinationPoint 0x0099 #23
    ssTimerSet #0 0x008C
    ssNpcSetTarget 0x0098 #3
    ssNpcSetTarget 0x0099 #2
    ssNpcSetMissFire 0x8202 #1
    ssNpcSetFireMode 0x8202 #3
    end
  endevent
  event 8 0x0000
    ssXAPlayGobj 0x0115 #2
    ssNpcDestinationPoint #2 0x0000
    ssNpcDestinationPoint #3 0x0000
    ssNpcSetFireMode 0x8200 #1
    ssNpcSetTargetNormal 0x8200
    ssNpcSetTarget 0x8202 0x0064
    ssNpcSetHeadShot 0x8202 #1
    ssNpcSetFireMode 0x8202 #2
    ssTimerSet #4 0x0005
    end
  endevent
  event 8 0x0004
    ssNpcSetMissFire 0x8202 #0
    end
  endevent
  event 9 0x0002
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcCrouch #2 0x0001
      ssNpcSetAwareness #2 0x0000
    endif
    end
  endevent
  event 9 0x0003
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcCrouch #3 0x0001
      ssNpcSetAwareness #3 0x0000
    endif
    end
  endevent
  event 3 0x003F
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssXAPlayGobj 0x00A1 #2
    endif
    ssVarSet #6 0x0001
    ssTimerSet #3 0x012C
    ssVarSet #10 0x0001
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjDamage #2 0x03E8
      ssGobjDamage #3 0x03E8
      ssParameterFailed #1
    endif
    end
  endevent
  event 3 0x003C
    ssBoxDisable #60
    ssNpcSetAwareness 0x0099 #0
    ssNpcCrouch 0x0099 #0
    ssNpcForcePath 0x0099 #16
    ssNpcSetHeadShot 0x0099 #0
    if
      cond ssNpcIsAlive 0x0099
      cond ssNpcIsAlive 0x0098 /and
    then
      ssXAPlayGobj 0x0083 0x0099
    endif
    end
  endevent
  event 9 0x0099
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcSetAwareness 0x0099 #2
      ssNpcSetHeadShot 0x0099 #1
    endif
    end
  endevent
  event 40 0x0099
    if
      cond ssNpcIsDown 0x0098
    then
      ssDo #0
    endif
    end
  endevent
  event 40 0x0098
    if
      cond ssNpcIsDown 0x0099
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssXAPlay #66
    ssNpcCrouch 0x8200 #0
    ssNpcForcePath #2 0x0002
    ssNpcDestinationPoint #3 0x0004
    ssBoxDisable #63
    ssBoxEnable #70
    ssObjectiveCompleted #4
    end
  endevent
  event 3 0x0046
    ssBoxDisable #70
    ssXAAttenuate #127
    ssXAPlay #72
    if
      cond ssHARD 0x0000 /not
    then
      ssTimerSet #1 0x0320
    endif
    if
      cond ssHARD 0x0000
    then
      ssTimerSet #1 0x01CC
    endif
    ssBoxEnable #61
    ssBoxEnable #57
    ssNpcCrouch 0x8200 #0
    ssNpcForcePath #2 0x0022
    ssNpcForcePath #3 0x001C
    ssGeneratorEnable #3
    end
  endevent
  event 5 0x0048
    ssBoxEnable #63
    ssObjectiveAdd #5 0x0001
    end
  endevent
  event 8 0x0001
    if
      cond ssGeneratorIsDead 0x0003 /not
    then
      ssVarSet #4 0x0001
      ssXAPlayGobj 0x00DD #3
    endif
    end
  endevent
  event 3 0x0039
    ssDo #1
    end
  endevent
  event 3 0x003D
    ssDo #1
    end
  endevent
  event 11 0x0001
    ssVarSet #7 0x0001
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssXAPlay 0x00A2
      ssVarSet #9 0x0001
      ssBoxDisable #57
      ssBoxDisable #61
    endif
    end
  endevent
  event 4 0x003D
    ssVarSet #7 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x8200 /any
    then
      ssParameterFailed #1
      ssVarSet #7 0x0001
    endif
    if
      cond ssGeneratorIsInactive 0x0003 /not
    then
      if
        cond ssVarIsEqual 0x0007 0x0000
      then
        ssNpcSetTarget 0x4003 #2
        ssNpcSetFireMode 0x4003 #3
      else
        ssNpcSetTarget 0x4003 0x0064
        ssVarSet #4 0x0001
        ssNpcSetFireMode 0x4003 #3
      endif
      if
        cond ssVarIsEqual 0x0004 0x0000
      then
        ssNpcSetMissFire 0x4003 #1
      else
        ssNpcSetMissFire 0x4003 #0
      endif
    endif
    if
      cond ssGeneratorIsDead 0x0003
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssNpcCrouch 0x8200 #0
      ssNpcStop 0x8200
      ssDo #2
      ssBoxDisable #63
    endif
    if
      cond ssObjectiveIsEnabled 0x0005
    then
      if
        cond ssGabeIsNear 0x0002 0x0008
        cond ssVarIsEqual 0x0005 0x0000 /and
        cond ssVarIsEqual 0x0008 0x0000 /and
      then
        ssXAPlay 0x00DE
        ssNpcStop #2
        ssNpcCrouch #2 0x0001
        ssVarSet #5 0x0001
        ssTimerSet #2 0x00C8
      endif
      if
        cond ssGabeIsNear 0x0003 0x0008
        cond ssVarIsEqual 0x0005 0x0000 /and
        cond ssVarIsEqual 0x0008 0x0000 /and
      then
        ssXAPlay 0x00DE
        ssNpcStop #3
        ssNpcCrouch #3 0x0001
        ssVarSet #5 0x0001
        ssTimerSet #2 0x00C8
      endif
    endif
    end
  endevent
  event 11 0x0002
    ssGobjEnable #28
    end
  endevent
  event 33 0x001C
    ssGabeTeleport 0x00A0 #29
    ssNpcTeleportToPoint #2 0x0022
    ssNpcTeleportToPoint #3 0x001C
    ssGobjLookAt #2 0x0064
    ssGobjLookAt #3 0x0064
    ssXAPlay #29
    end
  endevent
  event 18 0x001C
    ssXAStop #0
    end
  endevent
  event 5 0x001D
    ssGobjDisable #28
    ssObjectiveCompleted #5
    ssBoxDisable #57
    ssBoxDisable #61
    end
  endevent
  event 8 0x0002
    ssVarSet #5 0x0000
    ssNpcCrouch 0x8200 #0
    ssNpcForcePath #2 0x0022
    ssNpcForcePath #3 0x001C
    end
  endevent
  tail 0x0099
  leftover 0xC90BFF00
endscript

script CAVE_IN
  flags 0x05121501
  data 0x000A 0x000C 0x006D 0x006E 0x006F 0x0070 0x0071 0x0072 0x0073 0x0074 0x0075 0x0076 0x0077 0x0078 0x0079 0x007A 0x007B 0x007C 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start 0x304
  event 1 0x0000
    ssNpcEnable 0x0093
    ssNpcInvulnerable 0x0093
    ssNpcStop 0x0093
    ssNpcSetTarget 0x0093 0x007D
    ssNpcSetTarget #10 0x0093
    ssNpcSetMissFire #10 0x0001
    ssNpcSetFireMode 0x0093 #3
    ssNpcSetFireMode #10 0x0003
    ssTimerSet #0 0x001E
    ssGobjShow 0x9002
    ssNpcDisable 0x008F
    ssXAPlay 0x008E
    end
  endevent
  event 13 0x0064
    ssXAStop #0
    ssScriptDisable #5
    end
  endevent
  event 8 0x0000
    end
  endevent
  event 5 0x008E
    ssXAPlay #122
    ssGobjEnable #109
    ssTimerSet #2 0x001E
    ssTimerSet #3 0x0078
    end
  endevent
  event 5 0x007A
    ssNpcDestinationPoint #12 0x0014
    end
  endevent
  event 8 0x0002
    ssGobjDamage #10 0x03E8
    end
  endevent
  event 8 0x0003
    end
  endevent
  event 9 0x000C
    if
      cond ssDATAIsEqual 0x0014
    then
      if
        cond ssVarIsEqual 0x0014 0x0000
      then
        ssVarSet #20 0x0001
        ssNpcSetFireMode 0x0093 #1
        ssGobjEnable #20
      endif
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
    endif
    end
  endevent
  event 3 0x0043
    if
      cond ssVarIsEqual 0x0014 0x0000
    then
      ssVarSet #20 0x0001
      ssBoxDisable #67
      ssNpcSetFireMode 0x0093 #1
      ssGobjEnable #20
    endif
    end
  endevent
  event 33 0x0014
    ssGabeTeleport 0x009B #16
    ssGobjLookAt #12 0x007A
    ssXAPlay #20
    ssNpcDestinationPoint #12 0x0003
    end
  endevent
  event 18 0x0014
    ssXAStop #0
    end
  endevent
  event 5 0x0014
    ssGobjDisable #20
    ssObjectiveAdd #2 0x0001
    ssObjectiveAdd #3 0x0001
    ssVarSet #18 0x0001
    ssBoxEnable #18
    ssNpcSetHitpoints 0x0093 #1
    ssGobjDamage 0x0093 0x0064
    ssNpcDisable 0x0093
    ssCheckpoint #0
    end
  endevent
  event 3 0x0040
    if
      cond ssVarIsEqual 0x0013 0x0000
    then
      ssVarSet #19 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x000C 0x0008
      cond ssVarIsEqual 0x0013 0x0001 /and
      cond ssNpcIsDown 0x000C /not,and
    then
      ssXAPlayGobj #123 0x000C
      ssVarSet #19 0x0002
    endif
    if
      cond ssGabeIsNear 0x0093 0x0016
    then
      ssNpcSetTarget 0x0093 0x0064
    endif
    end
  endevent
  event 10 0x0049
    ssXAPlay 0x00D5
    ssNpcDestinationPoint #12 0x0017
    ssTimerSet #4 0x008C
    ssBoxEnable #23
    end
  endevent
  event 8 0x0004
    ssXAPlay 0x0114
    ssNpcDestinationPoint #12 0x0013
    ssBoxEnable #62
    end
  endevent
  leftover 0x00000000
endscript

script THE_TOWER
  flags 0x02040501
  data 0x008C 0x008D 0x008E 0x0097 0x0000 0x0000
  timers 0 0
  start event 4 +2
  event 1 0x0000
    ssNpcStop 0x008D
    ssGobjLookAt 0x008D 0x0097
    ssXAPlayGobj #33 0x008E
    ssNpcRadio 0x0097 #1
    ssNpcStop 0x8400
    ssNpcMoveNormal 0x008E
    end
  endevent
  event 5 0x0021
    ssNpcRadio 0x0097 #0
    end
  endevent
  event 40 0x0097
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0001
      ssXAStop #0
      ssNpcSetAwareness 0x8400 #2
      ssNpcDestinationPoint 0x008E #11
      ssNpcForcePath 0x008D #11
      ssNpcForcePath 0x008C #7
      ssNpcMoveNormal 0x0097
    endif
    end
  endevent
  event 25 0x8400
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0001
      ssXAStop #0
      if
        cond ssNpcIsDown 0x008E /not
      then
        ssXAPlayGobj 0x009F 0x008E
      else
        ssXAPlayGobj 0x009F 0x0097
      endif
      ssNpcSetAwareness 0x8400 #2
      ssNpcDestinationPoint 0x008E #11
      ssNpcForcePath 0x008D #11
      ssNpcForcePath 0x008C #7
      ssNpcRadio 0x0097 #0
      ssNpcMoveNormal 0x0097
    endif
    end
  endevent
  event 10 0x00A4
    ssGobjEnable #23
    ssXARadio #2 0x0001
    end
  endevent
  event 9 0x008D
    ssNpcMoveNormal 0x008D
    end
  endevent
  event 9 0x008E
    ssNpcMoveNormal 0x008E
    end
  endevent
  event 9 0x008C
    ssNpcMoveNormal 0x008C
    end
  endevent
  event 3 0x0042
    ssBoxDisable #66
    if
      cond ssNpcIsAlive 0x0097
    then
      ssTimerSet #0 0x00F0
    endif
    end
  endevent
  event 8 0x0000
    end
  endevent
  event 3 0x0016
    if
      cond ssNpcIsAlive 0x0097
    then
      ssNpcDestinationPoint 0x0097 #12
    endif
    end
  endevent
  event 9 0x0097
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcThrowGrenade 0x0097 #14
      ssTimerSet #1 0x0041
    endif
    end
  endevent
  event 8 0x0001
    ssNpcChangeWeapon 0x0097 #4
    ssNpcMoveNormal 0x0097
    ssNpcSetFireMode 0x0097 #2
    end
  endevent
  event 5 0x0002
    ssObjectiveCompleted #1
    ssObjectiveAdd #6 0x0001
    end
  endevent
  leftover 0x194B008E
endscript

script CANYON_GRENADES
  flags 0x03040501
  data 0x0088 0x0089 0x008A 0x008B 0x0000 0x0000
  timers 0 0 0
  start 0xE8
  event 1 0x0000
    ssVarSet 0x8003 #1
    ssGobjEnable #25
    ssTimerSet #2 0x017C
    ssTimerSet #0 0x01BD
    ssBoxEnable #2
    end
  endevent
  event 33 0x0019
    ssGabeTeleport 0x009F #19
    ssNpcTeleportToPoint #12 0x0013
    ssNpcSetAwareness #12 0x0000
    ssNpcCrouch #12 0x0000
    ssGobjLookAt #12 0x0081
    ssXAPlay #5
    end
  endevent
  event 18 0x0019
    ssXAStop #0
    end
  endevent
  event 8 0x0002
    ssNpcEnable 0x8400
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #12 0x002B
    end
  endevent
  event 5 0x0005
    ssNpcEnable 0x8400
    end
  endevent
  event 34 0x0019
    ssGobjDamage #12 0x03E8
    ssNpcDisable #12
    end
  endevent
  leftover 0x00000000
endscript

script GOIN_FOR_THE_C4
  flags 0x02FF0601
  data 0x004C 0x004D 0x0048 0x0090 0x0091 0x0092
  timers 0 0
  start event 11 +5
  event 1 0x0000
    ssXAPlay #82
    ssGobjShow 0x8300
    ssBoxEnable #93
    ssBoxEnable #94
    ssNpcSetTarget 0x8303 0x0048
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 3 0x001C
    ssTimerSet #0 0x00B4
    end
  endevent
  event 8 0x0000
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetTarget 0x8303 0x0064
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 25 0x8303
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetTarget 0x8303 0x0064
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 40 0x0090
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetTarget 0x8303 0x0064
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 40 0x0091
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetTarget 0x8303 0x0064
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 40 0x0092
    ssNpcSetAwareness 0x8303 #2
    ssNpcSetTarget 0x8303 0x0064
    ssNpcSetFireMode 0x8303 #2
    end
  endevent
  event 3 0x005F
    ssGobjEnable #21
    ssTimerSet #1 0x00C8
    end
  endevent
  event 8 0x0001
    ssGeneratorEnable #2
    end
  endevent
  event 33 0x0015
    ssGabeTeleport 0x009C #13
    ssXARadio #23 0x0000
    end
  endevent
  event 18 0x0015
    ssXAStop #0
    end
  endevent
  event 5 0x0017
    ssGobjDisable #21
    ssGabeAddAmmo #24 0x0001
    ssObjectiveCompleted #2
    ssParameterRemove #0
    ssParameterAdd #1
    ssBoxEnable #24
    ssGeneratorEnable #2
    ssTimerSet #1 0x0000
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssGobjHide 0x8300
    ssScriptDisable #8
    end
  endevent
  leftover 0x00000000
endscript

script ATTACK
  flags 0x01FF0401
  data 0x0095 0x0094 0x0001 0x0004
  timers 0
  timerpad 0x424F
  start event 2 +4
  event 1 0x0000
    ssBoxEnable #19
    ssBoxEnable #20
    ssNpcInvulnerable 0x0095
    ssXAAttenuate #100
    ssXAPlayGobj 0x00D3 #1
    ssNpcEnable 0x8202
    ssNpcEnable 0x8200
    ssGeneratorEnable #0
    ssNpcForcePath #1 0x0008
    ssNpcForcePath #4 0x0009
    ssNpcSetTarget 0x8202 0x0094
    ssNpcSetTarget 0x8200 #1
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetMissFire 0x8202 #1
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetFireMode 0x8202 #3
    ssNpcSetHeadShot 0x8202 #1
    ssNpcSetAwareness 0x8202 #2
    ssNpcSetAwareness 0x8200 #2
    end
  endevent
  event 9 0x0001
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcCrouch 0x8202 #1
      ssGobjDamage 0x0094 0x03E8
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcMoveNormal 0x8202
      ssNpcSetMissFire 0x8202 #0
    endif
    end
  endevent
  event 40 0x0094
    ssNpcSetTarget 0x8202 0x0095
    ssNpcThrowGrenade 0x0095 #2
    ssTimerSet #0 0x004B
    end
  endevent
  event 12 0x0095
    ssNpcSetHitpoints 0x0095 0x0064
    end
  endevent
  event 8 0x0000
    ssNpcDestinationPoint #1 0x000B
    ssNpcDestinationPoint #4 0x0004
    ssNpcCrouch 0x8202 #0
    ssXAAttenuate #127
    ssXAPlayGobj 0x00D4 #1
    ssNpcChangeWeapon 0x0095 #4
    ssNpcSetTargetNormal 0x8200
    ssNpcSetTargetNormal 0x8202
    ssNpcSetFireMode 0x8200 #2
    ssNpcSetFireMode 0x8202 #0
    end
  endevent
  event 24 0x0095
    ssGobjDamage #1 0x03E8
    ssGobjDamage #4 0x03E8
    end
  endevent
  event 3 0x0041
    ssBoxDisable #65
    ssScriptEnable #6
    end
  endevent
  event 3 0x0010
    ssBoxDisable #16
    ssScriptEnable #8
    end
  endevent
  leftover 0x42428202
endscript

script LOOKING_FOR_CHANCE_IN_ALL_THE_WRONG_PLACES
  flags 0x03000401
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  timerpad 0x0047
  start event 1 +56
  event 3 0x0037
    ssXAPlayGobjLow #58 0x0009
    ssBoxDisable #55
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x8000 0x0001 /and
    then
      if
        cond ssGabeIsNear 0x0009 0x0008
        cond ssVarIsEqual 0x0001 0x0000 /and
        cond ssVarIsEqual 0x0002 0x0000 /and
        cond ssGabeIsClimbing 0x0000 /not,and
      then
        ssDo #0
      endif
      if
        cond ssGabeIsNear 0x0008 0x0010
        cond ssVarIsEqual 0x0002 0x0000 /and
      then
        if
          cond ssVarIsEqual 0x0001 0x0000
        then
          ssDo #1
        else
          ssDo #2
        endif
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      if
        cond ssGabeIsNear 0x0008 0x0014
      then
        ssDo #3
      endif
    endif
    if
      cond ssGabeIsNear 0x000A 0x000A
    then
      if
        cond ssVarIsEqual 0x0003 0x0000
      then
        ssDo #4
      endif
      if
        cond ssVarIsEqual 0x0003 0x0002
      then
        ssVarSet #3 0x0001
        ssScriptEnable #5
      endif
    endif
    if
      cond ssGabeIsNear 0x000B 0x0008
      cond ssVarIsEqual 0x0003 0x0001 /and
      cond ssGabeIsClimbing 0x0000 /not,and
    then
      ssDo #5
    endif
    end
  endevent
  event 11 0x0000
    ssVarSet #1 0x0001
    ssGobjEnable #15
    end
  endevent
  event 33 0x000F
    ssNpcRadio #9 0x0003
    ssGabeTeleport 0x009A #12
    ssGobjLookAt #100 0x0009
    ssTimerSet #0 0x00F5
    ssXAStop #0
    ssXAPlayGobj #3 0x0009
    end
  endevent
  event 8 0x0000
    ssNpcRadio #9 0x0001
    end
  endevent
  event 18 0x000F
    ssXAStop #0
    end
  endevent
  event 5 0x0003
    ssTimerSet #0 0x0000
    ssGobjDisable #15
    ssNpcRadio #9 0x0000
    ssNpcForcePath #9 0x000D
    ssNpcDestinationPoint #8 0x0001
    end
  endevent
  event 34 0x000F
    ssGobjLookAt #100 0x0066
    end
  endevent
  event 11 0x0001
    ssVarSet #2 0x0001
    ssGobjEnable #16
    end
  endevent
  event 33 0x0010
    ssGabeTeleport #79 0x0002
    ssGobjLookAt #100 0x0008
    ssGobjLookAt #8 0x0064
    ssXAPlay #39
    end
  endevent
  event 18 0x0010
    ssXAStop #0
    end
  endevent
  event 5 0x0027
    ssGobjDisable #16
    ssNpcRadio #9 0x0003
    ssNpcCrouch #9 0x0000
    ssNpcRun #9 0x0001
    ssNpcForcePath #8 0x0018
    ssNpcForcePath #9 0x0029
    end
  endevent
  event 11 0x0002
    ssVarSet #2 0x0001
    ssXAPlayGobj #113 0x0008
    ssNpcForcePath #8 0x0018
    ssNpcForcePath #9 0x0029
    end
  endevent
  event 5 0x0071
    end
  endevent
  event 11 0x0003
    ssGobjEnable #17
    ssVarSet #0 0x0002
    end
  endevent
  event 33 0x0011
    ssGabeTeleport #78 0x0000
    ssGobjLookAt #8 0x0064
    ssGobjLookAt #100 0x0008
    ssXAPlay #48
    end
  endevent
  event 18 0x0011
    ssXAStop #0
    end
  endevent
  event 5 0x0030
    ssGobjDisable #17
    ssNpcChangeWeapon #8 0x0002
    ssNpcChangeWeapon #9 0x0002
    end
  endevent
  event 34 0x0011
    ssGobjLookAt #100 0x006A
    end
  endevent
  event 11 0x0004
    ssVarSet #3 0x0001
    ssGobjEnable #18
    end
  endevent
  event 33 0x0012
    ssGobjLookAt #10 0x0064
    ssGobjLookAt #100 0x000A
    ssXAPlay #44
    end
  endevent
  event 18 0x0012
    ssXAStop #0
    end
  endevent
  event 5 0x002C
    ssGobjDisable #18
    end
  endevent
  event 11 0x0005
    ssGobjEnable #24
    ssVarSet #3 0x0002
    end
  endevent
  event 33 0x0018
    ssNpcSetAwareness #75 0x0000
    ssNpcActivateImmediate #75
    ssModelOp #4 0x004B
    ssScriptEnable #0
    ssNpcForcePath #75 0x0002
    ssGabeTeleport 0x009D #17
    ssGobjLookAt #11 0x004B
    ssXAPlay #0
    ssTimerSet #2 0x0177
    end
  endevent
  event 8 0x0002
    ssNpcRun #11 0x0001
    ssNpcDestinationPoint #11 0x0008
    ssNpcRadio #75 0x0001
    end
  endevent
  event 18 0x0018
    ssTimerSet #2 0x0000
    ssXAStop #0
    end
  endevent
  event 5 0x0000
    ssNpcRadio #75 0x0000
    ssGobjDisable #24
    end
  endevent
  event 34 0x0018
    ssNpcDisable #11
    ssNpcDisable #8
    ssNpcDisable #9
    ssModelOp #5 0x004B
    ssNpcDisable #75
    ssObjectiveAdd #1 0x0001
    ssNpcEnable 0x008F
    ssNpcForcePath 0x008F #3
    ssNpcSetTarget 0x008F 0x0064
    ssNpcSetFireMode 0x008F #2
    ssBoxDisable #56
    ssBoxEnable #64
    ssGabeAddAmmo #25 0x0001
    ssObjectiveCompleted #0
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0018
    then
      ssVarSet #0 0x0001
      ssVarSet 0x8004 #1
    endif
    end
  endevent
  event 9 0x0009
    if
      cond ssDATAIsEqual 0x0029
    then
      ssVarSet 0x8004 #1
    endif
    end
  endevent
  event 3 0x0040
    ssBoxDisable #64
    ssScriptDisable #3
    ssScriptDisable #10
    ssScriptDisable #1
    ssScriptEnable #2
    ssScriptEnable #9
    end
  endevent
  tail 0x69E4
  leftover 0x17AC000A
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssGobjEnable #13
    ssXAPlay #11
    end
  endevent
  event 18 0x000D
    ssXAStop #0
    end
  endevent
  event 18 0x0016
    ssXAStop #0
    end
  endevent
  event 5 0x000B
    ssGobjDisable #13
    ssGobjDisable #22
    ssNpcEnable #6
    ssGobjClearState #0 0x0000
    ssGobjHide #0
    ssGobjDisable #0
    end
  endevent
  event 34 0x000D
    ssGobjChangeData #52 0x0000
    ssScriptDisable #11
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x02000B01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 17 +3
  event 1 0x0000
    ssBoxDisable #19
    ssBoxDisable #20
    ssBoxDisable #93
    ssBoxDisable #94
    ssBoxDisable #18
    ssBoxDisable #56
    ssBoxDisable #24
    ssBoxDisable #62
    ssBoxDisable #23
    ssBoxDisable #2
    ssGeneratorSetMaxActive #0 0x0004
    ssGobjHide #76
    ssGobjHide #77
    ssGobjHide #72
    ssGobjHide #125
    ssScriptEnable #1
    ssScriptEnable #3
    ssVarSet #1 0x0005
    ssGobjEnable 0x00AE
    ssSndSetReverb #0 0x0001
    ssScriptEnable #11
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssBoxDisable #87
      ssGobjHide 0x00A7
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjEnable 0x00A5
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssGobjDisable 0x00AF
      ssGobjEnable 0x00AE
      ssSndSetReverb #0 0x0001
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssGobjMessage 0x0087 #4
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssBoxDisable #87
      ssGobjHide 0x00A7
    endif
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssCheckpoint #0
    end
  endevent
  event 23 0x0064
    ssScriptEnable #10
    ssGobjHide #0
    ssBoxDisable #3
    ssBoxDisable #4
    ssBoxDisable #5
    ssVarSet #9 0x0001
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssScriptEnable #7
    end
  endevent
  event 40 0x000B
    ssObjectiveFailed #0
    end
  endevent
  event 3 0x003E
    ssBoxDisable #62
    ssScriptEnable #4
    end
  endevent
  event 3 0x0003
    ssDo #0
    end
  endevent
  event 3 0x0004
    ssDo #0
    end
  endevent
  event 3 0x0005
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssTimerSet #0 0x0001
    end
  endevent
  event 8 0x0000
    ssVarSet #9 0x0002
    ssObjectiveFailed #0
    end
  endevent
  event 3 0x004F
    ssGobjEnable 0x00A5
    ssVarSet #6 0x0001
    end
  endevent
  event 4 0x004F
    ssGobjDisable 0x00A5
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x0050
    ssGobjDisable 0x00AE
    ssGobjEnable 0x00AF
    ssSndSetReverb 0x1999 #1
    ssVarSet #5 0x0000
    end
  endevent
  event 4 0x0050
    ssGobjDisable 0x00AF
    ssGobjEnable 0x00AE
    ssSndSetReverb #0 0x0001
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x0051
    ssGobjDisable 0x00AE
    ssGobjEnable 0x00AF
    ssSndSetReverb 0x1999 #1
    ssVarSet #5 0x0000
    end
  endevent
  event 4 0x0051
    ssGobjDisable 0x00AF
    ssGobjEnable 0x00AE
    ssSndSetReverb #0 0x0001
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x0052
    ssGobjDisable 0x00AE
    ssGobjEnable 0x00AF
    ssSndSetReverb 0x1999 #1
    ssVarSet #5 0x0000
    end
  endevent
  event 4 0x0052
    ssGobjDisable 0x00AF
    ssGobjEnable 0x00AE
    ssSndSetReverb #0 0x0001
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x004D
    ssGobjMessage 0x0087 #5
    ssVarSet #7 0x0000
    end
  endevent
  event 3 0x004B
    ssGobjMessage 0x0087 #4
    ssVarSet #7 0x0001
    end
  endevent
  event 3 0x004E
    ssGobjMessage 0x0087 #5
    ssVarSet #7 0x0000
    end
  endevent
  event 3 0x004C
    ssGobjMessage 0x0087 #4
    ssVarSet #7 0x0001
    end
  endevent
  event 10 0x0033
    if
      cond ssCheatIsEnabled 0x0009 /not
    then
      ssCheatEnable #9
      ssXAPlay 0x00F6
    endif
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssGobjEnable #31
    ssGabeTeleport 0x00A2 #17
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsFailed 0x0000
      cond ssObjectiveIsFailed 0x0005 /or
      cond ssParameterIsFailed 0x0001 /or
      cond ssParameterIsFailed 0x0000 /or
    then
      if
        cond ssVarIsEqual 0x0008 0x0000
      then
        ssXAStop #0
        ssVarSetRandom #8 0x0005
        ssVarInc #8
        if
          cond ssVarIsEqual 0x0008 0x0001
        then
          ssXAPlay 0x0112
        endif
        if
          cond ssVarIsEqual 0x0008 0x0002
        then
          ssXAPlay 0x00E9
        endif
        if
          cond ssVarIsEqual 0x0008 0x0003
        then
          ssXAPlay 0x00D2
        endif
        if
          cond ssVarIsEqual 0x0008 0x0004
        then
          ssXAPlay 0x012E
        endif
        if
          cond ssVarIsEqual 0x0008 0x0005
        then
          ssXAPlay 0x00EA
        endif
      endif
    endif
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarSetInfo #10 0x0001
      if
        cond ssVarIsGreaterThan 0x000A 0x0145
      then
        ssDo #0
      endif
    endif
    end
  endevent
  leftover 0x44445542
endscript

script ASDF
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #0
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #11
    ssScriptEnable #2
    ssGeneratorSetMaxActive #0 0x0001
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssScriptEnable #7
    end
  endevent
  event 3 0x003E
    ssBoxDisable #62
    ssScriptEnable #4
    end
  endevent
  leftover 0x00000000
endscript
