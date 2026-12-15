; SCRIPT/MOSCOW.SS: 14 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x01D5
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01FE
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x01B7
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x0186
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01D6
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script FIRST_GUYS_BLOW_UP
  flags 0x01020301
  data 0x00A7 0x00A8 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 4 +1
  event 1 0x0000
    ssNpcStop #68
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetTarget 0x8200 0x0044
    ssNpcSetFireMode 0x8200 #3
    ssNpcStop 0x8200
    ssNpcChangeWeapon #68 0x0016
    ssTimerSet #0 0x0078
    end
  endevent
  event 3 0x000B
    ssDo #0
    ssBoxDisable #11
    end
  endevent
  event 8 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcThrowGrenade #68 0x0001
    ssXAPlayGobj 0x0140 0x00A7
    subtitle_wait "Achtung!\x09\x09"
    ssNpcDisable #57
    ssBoxDisable #11
    ssTimerSet #0 0x0000
    end
  endevent
  event 24 0x0044
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcChangeWeapon #68 0x0003
      ssNpcDestinationPoint #68 0x0002
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 5 0x0140
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssNpcForcePath #64 0x0002
    ssNpcForcePath #65 0x0001
    ssNpcSetFireMode #65 0x0003
    end
  endevent
  event 9 0x0040
    ssNpcMoveNormal #64
    end
  endevent
  event 3 0x0011
    ssBoxDisable #17
    ssNpcDisable 0x00A8
    ssNpcDisable 0x00A7
    ssNpcEnable #66
    ssNpcEnable #67
    ssNpcForcePath #66 0x0001
    ssNpcForcePath #67 0x0001
    end
  endevent
  event 3 0x0010
    ssBoxDisable #16
    ssNpcEnable #69
    ssNpcMoveNormal #69
    end
  endevent
  event 9 0x0045
    ssNpcMoveNormal #69
    end
  endevent
  event 3 0x002D
    ssBoxDisable #45
    ssXARadio #90 0x0002
    end
  endevent
  leftover 0xD80EFF00
endscript

script COPS_BY_DISCO
  flags 0x00040501
  data 0x00A9 0x00AA 0x004E 0x004F 0x0000 0x0000
  start 0xE0
  event 1 0x0000
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetMissFire 0x8202 #1
    ssNpcSetTarget 0x00A9 0x004E
    ssNpcSetTarget 0x00AA 0x004E
    ssNpcSetTarget #78 0x00AA
    ssNpcSetTarget #79 0x00A9
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssGabeIsNear 0x00A9 0x0014 /and
    then
      ssVarSet #4 0x0000
      ssDo #0
    endif
    end
  endevent
  event 14 0x00A9
    ssDo #0
    end
  endevent
  event 14 0x00AA
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssXAPlayGobj 0x00D4 0x00A9
      subtitle_wait "Haltet sie auf!\x09\x09" 10
      ssNpcSetTarget 0x8200 0x00A6
      ssNpcSetMissFire 0x8200 #0
      ssNpcSetMissFire 0x8202 #0
      ssVarSet #4 0x0001
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ROAD_BLOCK
  flags 0x00FF0901
  data 0x00AB 0x00AC 0x00AD 0x00AE 0x00AF 0x00AB 0x00AF 0x0046 0x0047 0x0000
  start event 6 +39
  event 1 0x0000
    ssNpcForcePath 0x00AC #4
    ssNpcForcePath 0x00AD #3
    ssNpcForcePath 0x00AE #4
    ssNpcSetAwareness 0x8500 #0
    ssNpcSetFireMode 0x8500 #1
    ssNpcDisable 0x8207
    ssNpcEnable 0x8205
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssGobjEnable 0x00BB
    else
      ssXAPlayGobj 0x00D4 0x0058
      subtitle_wait "Haltet sie auf!" 9
    endif
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssNpcSetTargetHitProbability 0x8500 #3
    end
  endevent
  event 33 0x00BB
    ssGabeTeleport 0x00C7 #11
    ssXARadio #24 0x0000
    subtitle_wait "Werfen Sie Ihre Waffe weg! Geben Sie sofort auf!/60/"
    end
  endevent
  event 18 0x00BB
    ssXAStop #0
    end
  endevent
  event 5 0x0018
    ssGobjDisable 0x00BB
    end
  endevent
  event 34 0x00BB
    ssNpcTeleportToPoint 0x00AC #4
    ssNpcTeleportToPoint 0x00AD #3
    ssNpcTeleportToPoint 0x00AE #4
    ssGobjLookAt 0x8500 0x00A6
    ssObjectiveAdd #1 0x0001
    ssGobjEnable 0x00BF
    end
  endevent
  event 33 0x00BF
    ssGobjLookAt 0x8500 0x00A6
    ssXAPlayGobj #106 0x0058
    subtitle_wait .words 0x7245 0x6567 0x6562 0x206E 0x6953 0x2065 0x6973 0x6863 0x6F20 0x6564 0x2072 0x6977 0x2072 0x6577 0x6472 0x6E65 0x6420 0x7361 0x4620 0x7565 0x7265 0x6520 0xF672 0x6666 0x656E 0x216E 0x382F 0x2F30 0x614E 0x6720 0x7475 0x2021 0x6546 0x6575 0x2072 0x7265 0x66F6 0x6E66 0x6E65 0x0021 0x00AE
    end
  endevent
  event 18 0x00BF
    ssXAStop #0
    end
  endevent
  event 5 0x006A
    ssGobjDisable 0x00BF
    end
  endevent
  event 34 0x00BF
    ssNpcSetTarget 0x8500 0x00A6
    ssNpcSetAwareness 0x8500 #2
    ssNpcSetFireMode 0x8500 #0
    end
  endevent
  event 5 0x00D4
    ssNpcSetTarget 0x8500 0x00A6
    ssNpcSetAwareness 0x8500 #2
    ssNpcSetFireMode 0x8500 #0
    end
  endevent
  tail 0x0E86
  leftover 0x85005943
endscript

script HALLOWEEN2
  flags 0x01FF0D01
  data 0x0048 0x0049 0x0065 0x0070 0x0071 0x0023 0x007E 0x0087 0x0088 0x0091 0x0092 0x004E 0x004F 0x0000
  timers 0
  timerpad 0x424F
  start 0x1F0
  event 3 0x0015
    ssBoxDisable #21
    ssNpcDisable 0x820B
    ssNpcEnable 0x8200
    ssNpcForcePath #72 0x0001
    ssNpcForcePath #73 0x0003
    ssTimerSet #0 0x0028
    end
  endevent
  event 8 0x0000
    ssGobjShow 0x8902
    ssGobjRadarBlink #101 0x0001
    ssGobjEnable #101
    end
  endevent
  event 21 0x0065
    ssGobjMessage #36 0x0010
    ssGobjDamage #101 0x1388
    ssGobjDamage 0x00B4 0x1388
    ssScriptDisable #4
    end
  endevent
  leftover 0x00000000
endscript

script HOLLYWOOD_MOMENT
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x0019
    end
  endevent
  event 8 0x0000
    ssGobjDamage #58 0x1388
    ssScriptDisable #5
    end
  endevent
  leftover 0x00000000
endscript

script GREGOROV
  flags 0x01FF0001
  timers 0
  start events +0
  event 3 0x001D
    ssBoxDisable #29
    ssNpcDisable #65
    ssNpcEnable #51
    ssNpcCrouch #51 0x0001
    end
  endevent
  event 3 0x001F
    end
  endevent
  event 25 0x0033
    ssBoxDisable #31
    ssNpcCrouch #51 0x0000
    ssNpcForcePath #51 0x0003
    ssXAPlayGobj 0x019E #51
    end
  endevent
  event 9 0x0033
    ssNpcDisable #51
    end
  endevent
  event 3 0x0035
    ssBoxDisable #53
    ssNpcSetTarget #52 0x00A6
    ssTimerSet #0 0x0050
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #52 0x0003
    end
  endevent
  event 9 0x0034
    ssNpcDisable #52
    ssNpcEnable #53
    ssGobjShow #53
    ssNpcStop #53
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssNpcEnable #54
    ssNpcForcePath #54 0x0007
    end
  endevent
  event 9 0x0036
    ssNpcDisable #54
    end
  endevent
  event 3 0x0039
    ssBoxDisable #57
    ssNpcEnable #55
    ssNpcSetFireMode #55 0x0002
    ssNpcSetAwareness #55 0x0002
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssNpcForcePath #55 0x0003
    end
  endevent
  event 9 0x0037
    ssNpcDisable #55
    ssCheckpoint #0
    end
  endevent
  tail 0x0002
  leftover 0x000242B7
endscript

script ALLEYCAR
  flags 0x02101101
  data 0x0060 0x0066 0x006F 0x0097 0x0098 0x00A1 0x00A2 0x0066 0x006F 0x0097 0x0098 0x0000 0x0001 0x0003 0x0004 0x0005 0x0000 0x0000
  timers 0 0
  start 0x278
  event 1 0x0000
    ssGobjEnable 0x00BC
    ssTimerSet #0 0x003C
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0005
    then
      ssGobjShow 0x850B
      ssGobjDisable #53
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssTimerIsEqual 0x0000 0x001E
    then
      ssGobjShow 0x8407
    endif
    if
      cond ssTimerIsEqual 0x0000 0x0019
    then
      ssGobjRadarBlink #96 0x0001
      ssGobjEnable #96
    endif
    if
      cond ssTimerIsEqual 0x0000 0x0000
    then
      ssGobjDisable 0x00BC
      ssGobjShow #53
      ssNpcCrouch #53 0x0000
      ssNpcForcePath #53 0x0003
    endif
    if
      cond ssVarIsEqual 0x0010 0x0002
    then
      ssVarInc #16
      ssScriptDisable #7
    endif
    end
  endevent
  event 18 0x00BC
    ssGobjShow 0x8407
    ssGobjEnable #96
    ssNpcCrouch #53 0x0000
    ssNpcForcePath #53 0x0003
    end
  endevent
  event 9 0x0035
    ssNpcDisable #53
    ssVarInc #16
    end
  endevent
  event 21 0x0060
    ssNpcSetHitpoints #96 0x01F4
    ssGobjDamage #96 0x03E8
    ssGobjShow 0x850B
    ssGobjMessage #37 0x0010
    ssCheckpoint #0
    ssVarSet #16 0x0005
    end
  endevent
  leftover 0x00000000
endscript

script MORE_ALLEY_CAR_STUFF
  flags 0x00000101
  data 0x0000 0x0000
  start event 1
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcSetHitpoints 0x00B7 0x03E8
      ssNpcSetHitpoints 0x00B6 0x03E8
    endif
    end
  endevent
  event 3 0x003B
    ssBoxDisable #59
    ssGobjRadarBlink 0x00B6 #1
    ssGobjRadarBlink 0x00B7 #1
    ssGobjEnable 0x00B6
    ssGobjEnable 0x00B7
    end
  endevent
  event 21 0x00B6
    ssNpcEnable #81
    ssNpcEnable #82
    ssBoxEnable #65
    ssGobjRadarBlink 0x00B6 #0
    ssGobjRadarBlink 0x00B7 #0
    ssNpcSetHitpoints 0x00B6 0x03E8
    ssVarSet #0 0x0001
    end
  endevent
  event 21 0x00B7
    ssNpcSetHitpoints 0x00B7 0x03E8
    ssVarSet #0 0x0001
    end
  endevent
  leftover 0x220000B7
endscript

script STREET_O_DEATH
  flags 0x00FF0401
  data 0x004A 0x004B 0x004C 0x004D
  start event 4
  event 1 0x0000
    ssXAPlayGobj 0x015E 0x004A
    subtitle_wait "Lass uns hier verschwinden!" 15
    ssNpcEnable #74
    ssNpcEnable 0x00B2
    ssNpcEnable 0x00B3
    ssNpcForcePath 0x00B2 #4
    ssNpcForcePath 0x00B3 #4
    ssNpcRun 0x00B2 #1
    ssNpcRun 0x00B3 #1
    ssNpcSetAwareness 0x8400 #2
    ssNpcSetFireMode 0x8400 #3
    ssNpcSetTarget #74 0x0028
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0000
    then
      ssNpcSetTarget #76 0x00A6
      ssNpcSetTarget #77 0x00A6
    endif
    end
  endevent
  event 13 0x0028
    ssNpcSetTarget #74 0x0029
    end
  endevent
  event 13 0x0029
    ssNpcSetTarget #74 0x00B5
    end
  endevent
  event 13 0x00B5
    ssNpcSetTarget #74 0x002A
    end
  endevent
  event 13 0x002A
    ssNpcSetFireMode #74 0x0000
    ssNpcSetTarget #74 0x00A6
    end
  endevent
  event 40 0x00B2
    ssNpcSetFireMode #74 0x0000
    ssNpcSetTarget #74 0x00A6
    end
  endevent
  event 9 0x00B2
    ssNpcDisable 0x00B2
    end
  endevent
  event 9 0x00B3
    ssNpcDisable 0x00B3
    end
  endevent
  event 3 0x002A
    ssBoxDisable #42
    ssNpcEnable #75
    ssNpcSetTarget #75 0x002B
    end
  endevent
  event 13 0x002B
    ssNpcSetTarget #75 0x002C
    end
  endevent
  event 13 0x002C
    ssNpcSetTarget #75 0x0055
    end
  endevent
  event 13 0x0055
    ssNpcSetFireMode #75 0x0000
    ssNpcSetTarget #75 0x00A6
    end
  endevent
  event 3 0x002B
    ssBoxDisable #43
    ssNpcEnable #76
    ssNpcSetTarget #76 0x003B
    end
  endevent
  event 13 0x003B
    ssNpcSetTarget #76 0x003C
    end
  endevent
  event 13 0x003C
    ssNpcSetTarget #76 0x002E
    end
  endevent
  event 13 0x002E
    ssNpcSetTarget #76 0x002F
    end
  endevent
  event 13 0x002E
    ssNpcSetFireMode #76 0x0000
    ssNpcSetTarget #76 0x00A6
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssNpcSetTarget #77 0x003C
    end
  endevent
  event 13 0x003C
    ssNpcSetTarget #77 0x0030
    end
  endevent
  event 13 0x0030
    ssNpcSetTarget #77 0x0031
    end
  endevent
  event 13 0x0031
    ssNpcSetTarget #77 0x0032
    end
  endevent
  event 13 0x0032
    ssNpcSetFireMode #77 0x0000
    ssNpcSetTarget #77 0x00A6
    end
  endevent
  tail 0x0055
  leftover 0x000014CB
endscript

script FINAL_GREG
  flags 0x01080901
  data 0x0078 0x0079 0x009F 0x00A0 0x0076 0x0077 0x009D 0x009E 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x168
  event 1 0x0000
    ssNpcEnable #56
    ssNpcSetAwareness #56 0x0002
    ssNpcSetFireMode #56 0x0000
    ssNpcSetHeadShot #56 0x0001
    ssNpcSetTarget #56 0x00A6
    ssTimerSet #0 0x0032
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #56 0x0006
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssNpcForcePath #56 0x0008
    end
  endevent
  event 3 0x0004
    ssBoxDisable #4
    ssNpcForcePath #56 0x0009
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssNpcForcePath #56 0x000E
    end
  endevent
  event 9 0x0038
    ssNpcSetHeadShot #56 0x0001
    ssNpcSetFireMode #56 0x0000
    end
  endevent
  event 3 0x0031
    ssGobjChangeData #61 0x0003
    ssGobjChangeData #86 0x0003
    ssVarSet #8 0x0001
    if
      cond ssGabeIsNear 0x0056 0x0064 /not
    then
      ssGobjHide #86
      ssGobjHide #119
      ssGobjHide #118
    endif
    end
  endevent
  event 3 0x0030
    ssVarSet #8 0x0000
    ssGobjChangeData #61 0x0005
    ssGobjChangeData #86 0x0005
    ssGobjShow 0x8800
    ssGobjShow #86
    ssGobjRadarBlink #61 0x0001
    ssGobjEnable #61
    ssGobjRadarBlink #86 0x0001
    ssGobjEnable #86
    end
  endevent
  event 21 0x0056
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssGobjRadarBlink #86 0x0000
    endif
    end
  endevent
  event 3 0x0023
    ssBoxDisable #35
    ssBoxEnable #36
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    ssXARadio 0x00FE #0
    end
  endevent
  event 5 0x00FE
    ssObjectiveFailed #0
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x00FF5101
  data 0x0040 0x0041 0x0041 0x0042 0x0043 0x0044 0x0045 0x0046 0x0047 0x0048 0x0049 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0050 0x00A7 0x00A8 0x00A9 0x00AA 0x00AB 0x00AB 0x00AC 0x00AD 0x00AE 0x00AF 0x00B0 0x00B1 0x0040 0x0041 0x0044 0x00A7 0x00A8 0x00A9 0x00AA 0x004E 0x00B0 0x00B1 0x0050 0x00AC 0x00AD 0x00AE 0x00AB 0x00AF 0x0046 0x0047 0x0045 0x004A 0x004B 0x004C 0x004D 0x0065 0x0070 0x0071 0x0023 0x007E 0x0087 0x0088 0x0091 0x0092 0x0033 0x0034 0x0035 0x0036 0x0037 0x0038 0x0000 0x0001 0x0003 0x0004 0x0005 0x0078 0x0079 0x009F 0x00A0 0x0066 0x006F 0x0097 0x0098 0x0000
  start 0xAF4
  event 1 0x0000
    ssGobjHide #53
    ssGobjHide 0x844D
    ssLevelDisableNPCs #0
    ssNpcDisable 0x863E
    ssNpcRun 0x9E00 #1
    ssNpcRun 0x863E #1
    ssNpcStop 0x9E00
    ssNpcStop 0x863E
    ssNpcEnable 0x851E
    ssGobjHide 0x8935
    ssGobjHide 0x8449
    ssNpcSetHeadShot 0x863E #1
    ssNpcSetHeadShot #51 0x0000
    ssNpcSetHeadShot #53 0x0000
    ssNpcCrouch 0x863E #0
    ssGobjHide 0x8544
    ssBoxDisable #65
    end
  endevent
  event 3 0x000F
    ssNpcDisable 0x8323
    ssNpcEnable 0x822E
    end
  endevent
  event 3 0x000E
    ssNpcDisable 0x822E
    ssNpcEnable 0x8323
    end
  endevent
  event 3 0x002E
    ssNpcDisable 0x822E
    ssNpcEnable 0x851E
    end
  endevent
  event 3 0x002F
    ssNpcDisable 0x851E
    ssNpcEnable 0x822E
    end
  endevent
  event 3 0x0026
    ssNpcDisable 0x822C
    ssNpcEnable 0x822E
    end
  endevent
  event 3 0x0014
    ssNpcDisable 0x822E
    ssNpcEnable 0x822C
    end
  endevent
  event 3 0x0013
    ssNpcDisable 0x8130
    ssNpcEnable 0x8329
    end
  endevent
  event 3 0x0012
    ssNpcDisable 0x8329
    ssNpcEnable 0x8130
    end
  endevent
  event 3 0x0033
    ssNpcDisable 0x00AE
    ssNpcEnable #52
    end
  endevent
  event 3 0x0034
    ssNpcDisable #52
    ssNpcDisable #53
    ssNpcEnable 0x00AE
    end
  endevent
  event 3 0x0017
    ssNpcEnable 0x8326
    ssNpcSetTarget 0x8326 0x00A6
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssNpcSetFireMode 0x8326 #3
    if
      cond ssNpcIsIncapacitated 0x00B0 /not
    then
      ssXAPlay 0x0141
      subtitle_wait "Dort oben!  Schiessen!"
    endif
    end
  endevent
  event 3 0x0018
    ssNpcDisable 0x8326
    end
  endevent
  event 3 0x0037
    ssNpcDisable 0x8329
    if
      cond ssNpcIsDead 0x0060 /not
    then
      ssNpcEnable #53
    endif
    end
  endevent
  event 3 0x0036
    end
  endevent
  event 3 0x0019
    ssNpcDisable 0x8431
    ssNpcEnable 0x8326
    end
  endevent
  event 3 0x001A
    ssNpcDisable 0x8326
    end
  endevent
  event 3 0x001B
    ssNpcForcePath #80 0x0002
    ssBoxDisable #27
    ssNpcSetFireMode 0x8326 #0
    end
  endevent
  leftover 0x424F4726
endscript

script LEVEL_START
  flags 0x00FF0001
  start events +0
  event 28 0x0000
    ssNpcEnable #57
    ssNpcRun #57 0x0001
    ssNpcCrouch #57 0x0000
    ssNpcForcePath #57 0x0003
    ssGobjEnable 0x00BD
    ssXAPlay 0x00E9
    end
  endevent
  event 18 0x00BD
    ssXAStop #0
    end
  endevent
  event 5 0x00E9
    ssGobjDisable 0x00BD
    end
  endevent
  event 34 0x00BD
    ssNpcDisable #57
    ssScriptDisable #12
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000101
  data 0x0000 0x0000
  start events +16
  event 1 0x0000
    ssScriptEnable #12
    ssScriptEnable #11
    ssScriptEnable #1
    ssScriptEnable #6
    ssNpcInvulnerable #57
    ssNpcInvulnerable #99
    ssNpcInvulnerable #96
    ssBoxDisable #36
    end
  endevent
  event 16 0x0000
    ssNpcInvulnerable #99
    ssNpcInvulnerable #96
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssScriptEnable #2
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    ssScriptEnable #3
    end
  endevent
  event 10 0x00A3
    ssScriptEnable #4
    ssObjectiveCompleted #1
    end
  endevent
  event 40 0x0046
    ssScriptEnable #5
    end
  endevent
  event 3 0x000A
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssScriptEnable #7
    end
  endevent
  event 3 0x0038
    ssBoxDisable #56
    ssScriptEnable #8
    end
  endevent
  event 3 0x0029
    ssScriptEnable #9
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssScriptEnable #10
    end
  endevent
  event 3 0x003C
    ssBoxDisable #60
    end
  endevent
  event 3 0x003D
    ssBoxDisable #61
    ssGobjMessage #38 0x0012
    end
  endevent
  event 10 0x00A5
    if
      cond ssCheatIsEnabled 0x000A /not
    then
      ssCheatEnable #10
      ssXAPlay 0x01AF
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      if
        cond ssParameterIsFailed 0x0000
        cond ssParameterIsFailed 0x0001 /or
      then
        ssScriptEnable #0
        ssVarSet #0 0x0001
      endif
    endif
    end
  endevent
  leftover 0x52494643
endscript
