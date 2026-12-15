; SCRIPT/DISCO.SS: 9 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script 1ST_ROOM
  flags 0x03000401
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  timerpad 0x4157
  start event 3 +8
  event 1 0x0000
    ssNpcEnable #84
    ssNpcSetAwareness #84 0x0000
    ssNpcSetFireMode #84 0x0001
    ssNpcSetTarget #84 0x0043
    ssNpcSetCluelessAiming #84 0x0001
    ssGobjEnable #19
    ssNpcInvulnerable #6
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssXARadio #35 0x0000
      subtitle_wait .words 0x312F 0x3538 0x512F 0x6975 0x7120 0x6575 0x7620 0x756F 0x2073 0x6F73 0x6579 0x2C7A 0x6A20 0x2065 0x6176 0x7369 0x7620 0x756F 0x2073 0x7574 0x7265 0x2120 0x5200
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 18 0x0013
    ssXAStop #0
    end
  endevent
  event 5 0x0023
    ssGobjDisable #19
    ssNpcForcePath #84 0x0003
    ssNpcSetAwareness #84 0x0002
    ssTimerSet #0 0x012C
    ssTimerSet #1 0x0028
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode #84 0x0003
    end
  endevent
  event 9 0x0054
    ssNpcCrouch #84 0x0001
    end
  endevent
  event 40 0x0054
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssVarSet #0 0x0001
    ssNpcEnable #85
    ssNpcEnable #86
    ssNpcEnable #87
    ssNpcForcePath #85 0x0003
    ssNpcForcePath #86 0x0004
    ssNpcForcePath #87 0x0006
    ssNpcSetTarget #85 0x008F
    ssNpcSetFireMode #85 0x0002
    ssNpcSetFireMode #86 0x0001
    ssNpcSetFireMode #87 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHitpoints #85 0x00FA
      ssNpcSetHitpoints #85 0x00FA
      ssNpcSetHitpoints #85 0x00FA
    endif
    end
  endevent
  event 13 0x008F
    ssNpcSetTargetNormal #85
    ssNpcSetFireMode #85 0x0000
    ssNpcSetFireMode #86 0x0000
    ssNpcSetFireMode #87 0x0000
    end
  endevent
  event 9 0x0055
    ssNpcCrouch #85 0x0001
    ssVarSet #2 0x0001
    end
  endevent
  event 9 0x0056
    ssNpcCrouch #86 0x0001
    ssVarSet #2 0x0001
    end
  endevent
  event 9 0x0057
    ssNpcCrouch #87 0x0001
    ssVarSet #2 0x0001
    end
  endevent
  event 40 0x0055
    if
      cond ssNpcIsDown 0x0056
      cond ssNpcIsDown 0x0057 /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0000
      then
        ssCheatEnable #14
        ssXAPlay 0x01EC
      endif
    endif
    end
  endevent
  event 40 0x0056
    if
      cond ssNpcIsDown 0x0055
      cond ssNpcIsDown 0x0057 /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0000
      then
        ssCheatEnable #14
        ssXAPlay 0x01EC
      endif
    endif
    end
  endevent
  event 40 0x0057
    if
      cond ssNpcIsDown 0x0055
      cond ssNpcIsDown 0x0056 /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0000
      then
        ssCheatEnable #14
        ssXAPlay 0x01EC
      endif
    endif
    end
  endevent
  event 3 0x0032
    ssBoxDisable #50
    ssNpcSetHitpoints #6 0x01F4
    ssNpcEnable #113
    ssNpcChangeWeapon #113 0x0016
    ssTimerSet #2 0x0004
    end
  endevent
  event 8 0x0002
    ssNpcThrowGrenade #113 0x0001
    end
  endevent
  event 24 0x0071
    ssGobjDamage #5 0x03E8
    if
      cond ssNpcIsDead 0x0006
    then
      ssNpcChangeWeapon #113 0x0003
    else
      ssNpcThrowGrenade #113 0x0001
    endif
    end
  endevent
  event 21 0x0006
    ssGobjDamage #31 0x03E8
    ssGobjShow #26
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssNpcEnable #114
    ssNpcEnable #115
    ssNpcForcePath #114 0x0004
    ssNpcForcePath #115 0x0004
    ssNpcSetFireMode #114 0x0003
    ssNpcSetFireMode #115 0x0003
    end
  endevent
  tail 0x00FA
  leftover 0x00FA22D5
endscript

script 1ST_CORRIDOR
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcEnable #116
    ssNpcSetHeadShot #116 0x0001
    end
  endevent
  event 3 0x000D
    ssNpcEnable #78
    ssNpcEnable #79
    ssNpcForcePath #78 0x0002
    ssNpcForcePath #79 0x0002
    end
  endevent
  event 9 0x004E
    ssNpcMoveNormal #78
    end
  endevent
  event 9 0x004F
    ssNpcMoveNormal #79
    end
  endevent
  event 3 0x0009
    ssNpcEnable #89
    ssNpcForcePath #89 0x0001
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssNpcEnable #117
    ssNpcForcePath #117 0x0004
    end
  endevent
  event 9 0x0075
    ssNpcDisable #117
    end
  endevent
  leftover 0x00000000
endscript

script 2ND_CORRIDOR
  flags 0x03000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  timerpad 0x0059
  start event 2 +68
  event 1 0x0000
    ssNpcEnable #93
    end
  endevent
  event 3 0x002A
    ssBoxDisable #42
    ssNpcEnable #94
    ssNpcEnable #95
    end
  endevent
  event 3 0x0012
    ssBoxDisable #18
    if
      cond ssNpcIsDown 0x005E /not
      cond ssNpcIsDown 0x005F /not,and
    then
      ssXAAttenuate #100
      ssXAPlayGobj #83 0x005E
      subtitle_wait .words 0x7551 0x6527 0x7473 0x632D 0x2065 0x7571 0x6F27 0x206E 0x6166 0x7469 0x6C20 0x20E0 0x203F 0x6E4F 0x7320 0x2065 0x6162 0x2074 0x6F63 0x746E 0x6572 0x7120 0x6975 0x3F20 0x382F 0x2F30 0x7551 0x6527 0x7473 0x632D 0x2065 0x7571 0x2065 0x276A 0x6E65 0x7320 0x6961 0x2073 0x203F 0x654A 0x6320 0x6F72 0x7369 0x7120 0x6575 0x4720 0x6572 0x6F67 0x6172 0x2076 0x7365 0x2074 0x6564 0x6576 0x756E 0x6620 0x756F 0x002E 0x5554
    endif
    end
  endevent
  event 5 0x0053
    ssVarSet #4 0x0001
    end
  endevent
  event 40 0x005E
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssXAStop #0
    endif
    end
  endevent
  event 40 0x005F
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssXAStop #0
    endif
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssNpcSetAwareness #94 0x0002
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 14 0x005E
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #1 0x0001
      ssDo #1
    endif
    end
  endevent
  event 14 0x005F
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #1 0x0001
      ssDo #1
    endif
    end
  endevent
  event 24 0x005E
    if
      cond ssNpcTargetIsLOS 0x005E
    then
      ssNpcChangeWeapon #94 0x0003
      ssNpcChangeWeapon #95 0x0003
      ssVarSet #2 0x0001
    else
      ssDo #1
    endif
    end
  endevent
  event 24 0x005F
    if
      cond ssNpcTargetIsLOS 0x005F
    then
      ssNpcChangeWeapon #95 0x0003
      ssNpcChangeWeapon #95 0x0003
      ssVarSet #2 0x0001
    else
      ssDo #1
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcTargetIsLOS 0x005E /not
      cond ssNpcIsAlive 0x005E /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0001
      then
        ssDo #1
        ssVarSet #2 0x0000
      endif
    endif
    if
      cond ssNpcTargetIsLOS 0x005F /not
      cond ssNpcIsAlive 0x005F /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0001
      then
        ssDo #1
        ssVarSet #2 0x0000
      endif
    endif
    end
  endevent
  event 11 0x0001
    ssNpcThrowGrenade #94 0x0002
    if
      cond ssNpcIsAlive 0x005E
    then
      ssTimerSet #2 0x0014
    else
      ssNpcThrowGrenade #95 0x0002
    endif
    end
  endevent
  event 8 0x0002
    ssNpcThrowGrenade #95 0x0002
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssXAPlayLow #113
    subtitle_wait .words 0x654A 0x6574 0x207A 0x6F76 0x7274 0x2065 0x7261 0x656D 0x6520 0x2074 0x6F73 0x7472 0x7A65 0x6420 0x2075 0xE262 0x6974 0x656D 0x746E 0x202C 0x6973 0x6F6E 0x206E 0x6F6E 0x7375 0x6F20 0x7675 0x6F72 0x736E 0x6C20 0x2065 0x6566 0x2075 0x0021 0xFE08
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssNpcEnable #61
    ssNpcEnable #62
    ssNpcEnable #97
    ssNpcEnable #98
    ssNpcEnable #96
    ssNpcCrouch #97 0x0001
    ssNpcCrouch #98 0x0000
    ssNpcSetTarget #61 0x0061
    ssNpcSetTarget #62 0x0062
    ssNpcSetTarget #97 0x003D
    ssNpcSetTarget #98 0x003D
    ssNpcSetFireMode #61 0x0001
    ssNpcSetFireMode #62 0x0001
    ssNpcSetFireMode #98 0x0001
    ssNpcSetFireMode #97 0x0001
    ssNpcCrouch #96 0x0001
    ssNpcSetAwareness #96 0x0000
    ssGobjEnable #20
    end
  endevent
  event 33 0x0014
    ssGabeTeleport 0x008C #18
    ssXAPlayGobj #64 0x0061
    subtitle_wait .words 0x654C 0x6220 0x74E2 0x6D69 0x6E65 0x2074 0x7365 0x2074 0x6563 0x6E72 0x2EE9 0x5620 0x756F 0x2073 0x656E 0x7020 0x756F 0x6576 0x207A 0x6170 0x2073 0x6F76 0x7375 0x6520 0x666E 0x6975 0x2E72 0x382F 0x2F30 0x7551 0x6527 0x7473 0x632D 0x2065 0x7571 0x6F27 0x206E 0x6166 0x7469 0x3F20 0x352F 0x2F30 0x6E4F 0x7420 0x7265 0x696D 0x656E 0x6C20 0x2061 0x696D 0x7373 0x6F69 0x2E6E 0x2000
    end
  endevent
  event 18 0x0014
    ssXAStop #0
    end
  endevent
  event 5 0x0040
    ssGobjDisable #20
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcCrouch #97 0x0000
    ssNpcCrouch #98 0x0000
    ssNpcSetMissFire #97 0x0001
    ssNpcSetMissFire #98 0x0001
    ssNpcSetFireMode #97 0x0003
    ssNpcSetFireMode #98 0x0003
    ssNpcSetAwareness #97 0x0002
    ssNpcSetAwareness #98 0x0002
    ssXARadio #36 0x0002
    end
  endevent
  event 5 0x0024
    ssParameterAdd #0
    ssXAPlay 0x018D
    subtitle_wait .words 0x754F 0x7276 0x7A65 0x6C20 0x2065 0x6566 0x2075 0x0021 0x13BD
    end
  endevent
  event 5 0x018D
    ssNpcSetFireMode #61 0x0003
    ssNpcSetFireMode #62 0x0003
    ssTimerSet #1 0x0014
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode #61 0x0000
    ssNpcSetFireMode #62 0x0000
    ssNpcChangeWeapon #61 0x0003
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot #96 0x0001
    endif
    ssNpcForcePath #96 0x0001
    end
  endevent
  event 9 0x0060
    ssNpcCrouch #96 0x0000
    ssNpcSetTarget #96 0x0043
    ssNpcSetFireMode #96 0x0003
    ssNpcSetAwareness #96 0x0002
    end
  endevent
  leftover 0x756F7020
endscript

script CAFE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcEnable #90
    end
  endevent
  event 3 0x001C
    ssBoxDisable #28
    ssNpcEnable #88
    ssNpcSetHeadShot #88 0x0001
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssNpcEnable #91
    ssNpcEnable #92
    ssNpcCrouch #91 0x0001
    ssNpcForcePath #91 0x0002
    ssNpcSetFireMode #92 0x0003
    ssNpcSetTarget #92 0x000B
    end
  endevent
  event 9 0x005B
    ssNpcCrouch #91 0x0000
    end
  endevent
  event 13 0x000B
    ssNpcSetTarget #92 0x000A
    end
  endevent
  event 13 0x000A
    ssNpcSetTarget #92 0x0009
    end
  endevent
  event 13 0x0009
    ssNpcSetTarget #92 0x0008
    end
  endevent
  event 13 0x0008
    ssNpcSetTarget #92 0x0007
    end
  endevent
  event 13 0x0007
    ssNpcSetTarget #92 0x0043
    ssNpcSetFireMode #92 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script BAR
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssNpcEnable #80
    ssNpcEnable #81
    ssNpcEnable #82
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssNpcEnable #83
    ssNpcSetFireMode #82 0x0003
    ssNpcSetFireMode #83 0x0003
    ssNpcForcePath #83 0x0003
    end
  endevent
  event 3 0x0021
    if
      cond ssHARD 0x0000
    then
      ssTimerSet #0 0x0032
    else
      ssTimerSet #0 0x00C8
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssBoxIsInUse 0x0021
      cond ssNpcIsAlive 0x0052 /and
    then
      ssNpcThrowGrenade #82 0x0004
      ssXAPlayGobj 0x0175 0x0052
      subtitle_wait .words 0x6143 0x7620 0x2061 0x6863 0x7561 0x6666 0x7265 0x2120 0x8300
    endif
    end
  endevent
  event 24 0x0052
    ssNpcChangeWeapon #82 0x0003
    ssNpcSetFireMode #82 0x0002
    end
  endevent
  tail 0x2061
  leftover 0x75616863
endscript

script BASEMENT
  flags 0x00FF0301
  data 0x0063 0x0064 0x0065 0x0000
  start event 1 +3
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcDisable NPCS
    ssNpcEnable 0x8300
    ssNpcForcePath #100 0x0006
    ssNpcForcePath #101 0x0005
    ssGobjMessage #124 0x0012
    ssXAPlayGobj #51 0x0064
    subtitle_wait "On devrait filer d'ici. La milice en a apr\xE8s nous."
    end
  endevent
  event 14 0x8300
    ssXAStop #0
    ssNpcWalk 0x8300 #0
    ssNpcForcePath #100 0x0004
    ssNpcForcePath #101 0x0004
    ssNpcForcePath #99 0x0002
    ssNpcSetFireMode #99 0x0003
    ssNpcSetFireMode #101 0x0002
    ssNpcSetFireMode #100 0x0002
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssNpcEnable #102
    ssNpcEnable #103
    ssNpcForcePath #103 0x0002
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssNpcEnable #105
    ssNpcEnable #106
    ssNpcDestinationPoint #105 0x0001
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssNpcEnable #104
    ssNpcEnable #107
    ssNpcEnable #120
    ssNpcCrouch #120 0x0001
    ssNpcThrowGrenade #107 0x0006
    end
  endevent
  event 24 0x006B
    ssNpcChangeWeapon #107 0x0003
    ssNpcForcePath #107 0x0005
    end
  endevent
  leftover 0x000419E4
endscript

script RAVE_ROOM_AND_BEYOND
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 3 0x0027
    ssBoxDisable #39
    ssGobjMessage #68 0x0012
    ssGobjMessage #69 0x0012
    ssNpcEnable #108
    ssNpcEnable #109
    ssNpcForcePath #109 0x0001
    ssNpcEnable #110
    ssNpcForcePath #110 0x0001
    ssNpcCrouch #109 0x0000
    ssNpcCrouch #110 0x0000
    ssNpcRun #109 0x0001
    ssNpcRun #110 0x0001
    ssNpcEnable #111
    ssNpcForcePath #108 0x000B
    ssNpcRun #108 0x0001
    ssNpcSetFireMode #108 0x0003
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHitpoints #109 0x015E
      ssNpcSetHitpoints #110 0x015E
    endif
    end
  endevent
  event 9 0x006D
    ssNpcMoveNormal #109
    ssNpcCrouch #109 0x0001
    end
  endevent
  event 9 0x006E
    ssNpcMoveNormal #110
    end
  endevent
  event 9 0x006C
    ssNpcSetFireMode #108 0x0002
    end
  endevent
  event 3 0x001B
    ssBoxDisable #27
    ssNpcEnable #63
    ssNpcEnable #64
    ssNpcEnable #65
    ssNpcEnable #118
    ssNpcEnable #119
    ssNpcCrouch #64 0x0000
    ssNpcCrouch #65 0x0000
    ssNpcSetMissFire #63 0x0001
    ssNpcSetTarget #63 0x0076
    ssNpcSetTarget #118 0x003F
    ssNpcSetTarget #119 0x003F
    ssNpcSetTargetHitProbability #118 0x0003
    ssNpcSetTargetHitProbability #119 0x0003
    ssNpcSetFireMode #63 0x0003
    ssNpcSetFireMode #118 0x0003
    ssNpcSetFireMode #119 0x0003
    end
  endevent
  event 9 0x003F
    ssNpcSetMissFire #118 0x0000
    ssNpcSetMissFire #119 0x0000
    end
  endevent
  event 40 0x003F
    ssNpcSetTargetNormal #118
    ssNpcSetTargetNormal #119
    ssNpcForcePath #118 0x0003
    ssNpcForcePath #119 0x0004
    end
  endevent
  event 9 0x0077
    ssNpcSetMissFire #118 0x0001
    ssNpcSetMissFire #119 0x0001
    ssNpcSetTarget #118 0x0040
    ssNpcSetTarget #119 0x0041
    ssNpcSetTarget #64 0x0076
    ssNpcSetTarget #65 0x0077
    ssNpcSetHeadShot #64 0x0001
    ssNpcSetHeadShot #65 0x0001
    ssNpcSetFireMode #64 0x0003
    ssNpcSetFireMode #65 0x0003
    ssNpcSetTargetHitProbability #64 0x0003
    ssNpcSetTargetHitProbability #65 0x0003
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0076
      cond ssNpcIsDown 0x0077 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssNpcSetTarget #64 0x0043
      ssNpcSetTarget #65 0x0043
      ssNpcSetFireMode #64 0x0000
      ssNpcSetFireMode #65 0x0000
      ssNpcSetHeadShot #64 0x0000
      ssNpcSetHeadShot #65 0x0000
      ssNpcSetTargetHitProbability #64 0x0000
      ssNpcSetTargetHitProbability #65 0x0000
    endif
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssNpcSetFireMode #64 0x0001
    ssNpcSetFireMode #65 0x0001
    ssXAPlayGobj 0x0158 0x0040
    subtitle_wait .words 0x654A 0x6574 0x207A 0x6F76 0x7274 0x2065 0x7261 0x656D 0x6920 0x6D6D 0x64E9 0x6169 0x6574 0x656D 0x746E 0x2120 0x6500
    end
  endevent
  event 5 0x0158
    ssNpcSetFireMode #64 0x0000
    ssNpcSetFireMode #65 0x0000
    end
  endevent
  event 3 0x0028
    ssBoxDisable #40
    ssNpcEnable #112
    ssNpcCrouch #112 0x0001
    end
  endevent
  event 40 0x0070
    ssXARadio #16 0x0002
    end
  endevent
  leftover 0x000014C1
endscript

script LEVEL
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcStop NPCS
    ssNpcChangeWeapon #113 0x0016
    ssNpcChangeWeapon #107 0x0016
    ssScriptEnable #1
    ssGobjHide #26
    ssGobjHide #1
    ssGobjHide #3
    ssGobjHide #37
    ssGobjHide #38
    ssGobjForceSorting #42 0x0004
    ssGobjForceSorting #43 0x0004
    end
  endevent
  event 16 0x0000
    ssGobjForceSorting #42 0x0004
    ssGobjForceSorting #43 0x0004
    end
  endevent
  event 3 0x0002
    ssGobjMessage #67 0x002C
    end
  endevent
  event 4 0x0002
    ssGobjMessage #67 0x002D
    end
  endevent
  event 3 0x0003
    ssGobjMessage #67 0x002C
    end
  endevent
  event 4 0x0003
    ssGobjMessage #67 0x002D
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssScriptEnable #2
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssScriptEnable #4
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssScriptEnable #5
    ssCheckpoint #0
    end
  endevent
  event 3 0x0011
    ssBoxDisable #17
    ssScriptEnable #3
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssScriptEnable #6
    ssCheckpoint #0
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssScriptEnable #7
    ssCheckpoint #0
    end
  endevent
  event 3 0x0029
    ssCheckpoint #0
    ssBoxDisable #41
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0004
      cond ssNpcIsDead 0x0049 /and
    then
      ssGobjEnable #32
    endif
    if
      cond ssParameterIsFailed 0x0000
      cond ssParameterIsFailed 0x0001 /or
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssScriptEnable #0
    endif
    end
  endevent
  leftover 0x00000000
endscript
