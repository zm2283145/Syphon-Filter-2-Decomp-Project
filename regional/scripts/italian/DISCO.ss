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
      ssXAPlay 0x01E8
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01B5
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x01F9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01E9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01EA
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
  start event 3 +3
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
      ssXARadio #36 0x0000
      subtitle_wait "/185/Non ho idea di chi tu sia... ma ti uccidero`...!" 28
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 18 0x0013
    ssXAStop #0
    end
  endevent
  event 5 0x0024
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
        ssXAPlay 0x01D2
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
        ssXAPlay 0x01D2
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
        ssXAPlay 0x01D2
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
  leftover 0x22D500FA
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
  start event 4 +2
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
      subtitle_wait "Cosa stiamo facendo? A chi stiamo sparando?/80/Non lo so! Sembra che Gregorov sia impazzito."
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
    ssXAPlayLow #116
    subtitle_wait .words 0x6547 0x7474 0x7461 0x2065 0x2061 0x6574 0x7272 0x2061 0x656C 0x6120 0x6D72 0x2069 0x6465 0x7520 0x6373 0x7469 0x2065 0x6F63 0x206E 0x656C 0x6D20 0x6E61 0x2069 0x6C61 0x617A 0x6574 0x202C 0x6C61 0x7274 0x6D69 0x6E65 0x6974 0x6120 0x7270 0x7269 0x6D65 0x206F 0x6C69 0x6620 0x6F75 0x6F63 0x0021 0xFF00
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
    ssXAPlayGobj #65 0x0061
    subtitle_wait .words 0x274C 0x6465 0x6669 0x6369 0x6F69 0xE820 0x6320 0x7269 0x6F63 0x646E 0x7461 0x2E6F 0x4E20 0x6E6F 0x7020 0x746F 0x7465 0x2065 0x7566 0x6767 0x7269 0x2E65 0x382F 0x2F30 0x6F43 0x6173 0x6620 0x6361 0x6963 0x6D61 0x3F6F 0x352F 0x2F30 0x6F43 0x706D 0x656C 0x6974 0x6D61 0x206F 0x616C 0x6D20 0x7369 0x6973 0x6E6F 0x2065 0x6465 0x6520 0x696C 0x696D 0x696E 0x6D61 0x206F 0x676F 0x696E 0x6F20 0x7473 0x6361 0x6C6F 0x2E6F 0x5020 0x6F72 0x6563 0x7564 0x6172 0x7320 0x6174 0x646E 0x7261 0x2E64 0x2000
    end
  endevent
  event 18 0x0014
    ssXAStop #0
    end
  endevent
  event 5 0x0041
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
    ssXARadio #35 0x0002
    end
  endevent
  event 5 0x0023
    ssParameterAdd #0
    ssXAPlay 0x01A7
    subtitle_wait .words 0x7041 0x6972 0x6574 0x6920 0x206C 0x7566 0x636F 0x216F 0x1B00
    end
  endevent
  event 5 0x01A7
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
  leftover 0x2F30352F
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
      ssXAPlayGobj 0x018A 0x0052
      subtitle_wait .words 0x6E49 0x6964 0x7465 0x6F72 0x0021 0x0006
    endif
    end
  endevent
  event 24 0x0052
    ssNpcChangeWeapon #82 0x0003
    ssNpcSetFireMode #82 0x0002
    end
  endevent
  leftover 0x6E49F907
endscript

script BASEMENT
  flags 0x00FF0301
  data 0x0063 0x0064 0x0065 0x0000
  start event 0 +46
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcDisable NPCS
    ssNpcEnable 0x8300
    ssNpcForcePath #100 0x0006
    ssNpcForcePath #101 0x0005
    ssGobjMessage #124 0x0012
    ssXAPlayGobj #50 0x0064
    subtitle_wait .words 0x6F44 0x6262 0x6169 0x6F6D 0x7520 0x6373 0x7269 0x2065 0x6964 0x7120 0x6975 0x202C 0x7571 0x6C65 0x696C 0x6420 0x6C65 0x616C 0x4D20 0x6C69 0x7A69 0x6169 0x6320 0x2069 0x6F73 0x6F6E 0x6120 0x6464 0x736F 0x6F73 0x202E 0x382F 0x2F30 0x4C20 0x6F27 0x6570 0x6172 0x697A 0x6E6F 0x2065 0x20E8 0x6F63 0x636E 0x756C 0x6173 0x2021 0x6F44 0x6262 0x6169 0x6F6D 0x6120 0x7272 0x6E65 0x6564 0x6372 0x2169 0x6900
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
  tail 0x19E4
  leftover 0x19E50004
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
    ssXAPlayGobj 0x0169 0x0040
    subtitle_wait "Getta a terra le armi!"
    end
  endevent
  event 5 0x0169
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
  tail 0x14C1
  leftover 0xFF000000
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
