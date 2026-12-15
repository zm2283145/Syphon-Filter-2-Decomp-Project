; SCRIPT/LABS2.SS: 9 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script FINAL_ACTIVATION
  flags 0x010B0C01
  data 0x0073 0x0074 0x0075 0x0076 0x0077 0x0079 0x0073 0x0074 0x0075 0x0076 0x0077 0x0000
  timers 0
  timerpad 0x424F
  start 0x1D4
  event 1 0x0000
    ssNpcSetAwareness 0x8600 #2
    ssNpcSetTarget 0x8600 0x0080
    if
      cond ssHARD 0x0000
    then
      ssNpcChangeWeapon #116 0x0015
    endif
    end
  endevent
  event 9 0x0079
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcSetAggression #121 0x000F
      ssNpcForcePath #121 0x0007
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcMoveNormal #121
    endif
    end
  endevent
  event 3 0x0044
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssNpcEnable 0x810A
      ssNpcStop 0x810A
      ssVarSet #11 0x0001
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssNpcEnable 0x810A
    endif
    end
  endevent
  event 3 0x002D
    ssNpcForcePath #119 0x0001
    ssBoxDisable #45
    end
  endevent
  event 9 0x0077
    ssNpcMoveNormal #119
    end
  endevent
  event 3 0x002C
    ssNpcEnable 0x8406
    end
  endevent
  event 3 0x0046
    ssBoxDisable #70
    ssGobjEnable 0x0085
    end
  endevent
  event 33 0x0085
    ssGabeTeleport 0x0083 #10
    ssXAPlay 0x0087
    end
  endevent
  event 34 0x0085
    ssXAStop #0
    ssTimerSet #0 0x0028
    ssCheckpoint #0
    end
  endevent
  event 8 0x0000
    ssNpcEnable #114
    ssNpcForcePath #114 0x0010
    end
  endevent
  event 9 0x0072
    ssNpcMoveNormal #114
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION02
  flags 0x00FF0201
  data 0x009E 0x009F
  start event 6
  event 3 0x001A
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001B
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001C
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001D
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x001E
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0015
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0016
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0017
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0018
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0019
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x007B
    ssNpcEnable 0x009D
    ssNpcEnable 0x00A5
    end
  endevent
  event 3 0x007C
    ssNpcEnable 0x009D
    ssNpcEnable 0x00A5
    end
  endevent
  event 3 0x0079
    ssNpcDisable 0x009D
    ssNpcDisable 0x00A5
    end
  endevent
  event 3 0x007A
    ssNpcDisable 0x009D
    ssNpcDisable 0x00A5
    end
  endevent
  event 3 0x0080
    ssBoxDisable 0x0080
    ssXAPlayGobj 0x01A1 0x009D
    ssNpcRun 0x009D #1
    ssNpcSetFireMode 0x009D #3
    ssNpcSetTarget 0x009D 0x0080
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x009D #3
    endif
    end
  endevent
  event 3 0x0081
    ssBoxDisable 0x0081
    ssNpcRun 0x00A5 #1
    ssNpcSetFireMode 0x00A5 #3
    ssNpcSetTarget 0x00A5 0x0080
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x00A5 #3
    endif
    end
  endevent
  event 3 0x005D
    ssBoxDisable #93
    ssBoxEnable #91
    ssBoxEnable #92
    ssNpcEnable 0x00A1
    ssNpcForcePath 0x00A1 #7
    ssNpcSetTarget 0x00A1 0x0080
    ssNpcRun 0x00A1 #1
    end
  endevent
  event 3 0x005B
    ssNpcEnable 0x00A1
    end
  endevent
  event 3 0x005C
    ssNpcEnable 0x00A1
    end
  endevent
  event 3 0x0059
    ssNpcDisable 0x00A1
    end
  endevent
  event 3 0x005A
    ssNpcDisable 0x00A1
    end
  endevent
  event 9 0x00A1
    ssNpcMoveNormal 0x00A1
    end
  endevent
  event 3 0x0060
    ssBoxDisable #96
    ssBoxEnable #95
    ssNpcEnable 0x00A2
    ssNpcForcePath 0x00A2 #10
    ssNpcSetTarget 0x00A2 0x0080
    ssNpcRun 0x00A2 #1
    end
  endevent
  event 3 0x005F
    ssNpcEnable 0x00A2
    end
  endevent
  event 3 0x005E
    ssNpcDisable 0x00A2
    end
  endevent
  event 9 0x00A2
    ssNpcMoveNormal 0x00A2
    end
  endevent
  event 3 0x0063
    ssBoxDisable #99
    ssBoxEnable #98
    ssNpcEnable 0x00A3
    ssNpcForcePath 0x00A3 #11
    ssNpcSetTarget 0x00A3 0x0080
    ssNpcRun 0x00A3 #1
    end
  endevent
  event 3 0x0062
    ssNpcEnable 0x00A3
    end
  endevent
  event 3 0x0061
    ssNpcDisable 0x00A3
    end
  endevent
  event 9 0x00A3
    ssNpcMoveNormal 0x00A3
    end
  endevent
  event 3 0x0068
    ssBoxDisable #104
    ssBoxEnable #102
    ssBoxEnable #103
    ssNpcEnable 0x00A4
    ssNpcForcePath 0x00A4 #7
    ssNpcSetTarget 0x00A4 0x0080
    ssNpcRun 0x00A4 #1
    end
  endevent
  event 3 0x0066
    ssNpcEnable 0x00A4
    end
  endevent
  event 3 0x0067
    ssNpcEnable 0x00A4
    end
  endevent
  event 3 0x0064
    ssNpcDisable 0x00A4
    end
  endevent
  event 3 0x0065
    ssNpcDisable 0x00A4
    end
  endevent
  event 9 0x00A4
    ssNpcMoveNormal 0x00A4
    end
  endevent
  leftover 0x00A41300
endscript

script ACTIVATION
  flags 0x030A1301
  data 0x0087 0x008C 0x008D 0x008B 0x008F 0x0090 0x0091 0x0092 0x0096 0x0097 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start events +304
  event 3 0x007E
    if
      cond ssVarIsEqual 0x000E 0x0000
    then
      ssNpcEnable 0x009C
      ssNpcForcePath 0x009C #1
      ssVarSet #14 0x0001
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
    then
      ssNpcEnable 0x009C
    endif
    end
  endevent
  event 9 0x009C
    if
      cond ssDATAIsEqual 0x0001
    then
      ssGobjMessage #106 0x0012
      ssNpcForcePath 0x009C #5
      ssTimerSet #1 0x0050
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcMoveNormal 0x009C
    endif
    end
  endevent
  event 8 0x0001
    ssGobjMessage #106 0x0012
    end
  endevent
  event 3 0x0032
    ssNpcEnable 0x8208
    ssVarSet #11 0x0001
    end
  endevent
  event 3 0x0033
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssNpcEnable 0x8208
    endif
    end
  endevent
  event 3 0x0030
    ssNpcDisable 0x8208
    end
  endevent
  event 3 0x0031
    ssNpcDisable 0x8208
    end
  endevent
  event 3 0x002F
    ssNpcSetAwareness 0x8208 #2
    ssNpcSetFireMode 0x0097 #2
    ssNpcSetTarget 0x0097 0x0080
    ssNpcForcePath 0x0096 #3
    ssNpcForcePath 0x0097 #7
    ssBoxDisable #47
    ssVarSet #12 0x0001
    end
  endevent
  event 9 0x0096
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcMoveNormal 0x0096
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop 0x0096
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcStop 0x0096
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcMoveNormal 0x0096
    endif
    end
  endevent
  event 9 0x0097
    ssNpcSetFireMode 0x0097 #0
    ssNpcMoveNormal 0x0097
    end
  endevent
  event 3 0x0052
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssNpcDestinationPoint 0x0096 #7
      ssVarSet #12 0x0002
    endif
    end
  endevent
  event 3 0x0053
    if
      cond ssVarIsEqual 0x000C 0x0002
    then
      ssNpcForcePath 0x0096 #10
      ssVarSet #12 0x0003
      ssTimerSet #0 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssNpcForcePath 0x0096 #18
    end
  endevent
  event 3 0x0054
    ssTimerSet #0 0x0000
    end
  endevent
  event 3 0x0037
    ssNpcEnable 0x0094
    ssBoxEnable #56
    ssBoxEnable #57
    ssBoxEnable #58
    ssBoxDisable #55
    end
  endevent
  event 3 0x0038
    ssNpcEnable 0x0094
    end
  endevent
  event 3 0x0034
    ssNpcDisable 0x0094
    end
  endevent
  event 3 0x0039
    ssNpcEnable 0x0094
    end
  endevent
  event 3 0x0035
    ssNpcDisable 0x0094
    end
  endevent
  event 3 0x003A
    ssNpcEnable 0x0094
    end
  endevent
  event 3 0x0036
    ssNpcDisable 0x0094
    end
  endevent
  event 14 0x0094
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssNpcSetAwareness 0x0094 #2
      ssNpcCrouch 0x0094 #1
      ssNpcSetFireMode 0x0094 #2
      ssTimerSet #2 0x003C
      ssNpcStop 0x0094
      ssVarSet #16 0x0001
    else
      ssNpcSetAwareness 0x0094 #2
      ssNpcSetFireMode 0x0094 #2
    endif
    end
  endevent
  event 8 0x0002
    ssNpcCrouch 0x0094 #0
    ssNpcSetFireMode 0x0094 #0
    ssNpcForcePath 0x0094 #19
    end
  endevent
  event 9 0x0094
    if
      cond ssDATAIsEqual 0x0013
    then
      ssNpcStop 0x0094
      ssNpcSetFireMode 0x0094 #0
    endif
    if
      cond ssDATAIsEqual 0x001A
    then
      ssNpcStop 0x0094
      ssNpcSetFireMode 0x0094 #0
    endif
    if
      cond ssDATAIsEqual 0x001E
    then
      ssGobjMessage #106 0x0012
      ssBoxDisable #40
      ssNpcDestinationPoint 0x0094 #31
    endif
    if
      cond ssDATAIsEqual 0x001F
    then
      ssGobjMessage #106 0x0012
      ssBoxEnable #40
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0011 0x0001
      cond ssNpcTargetIsLOS 0x0094 /and
      cond ssVarIsEqual 0x0012 0x0000 /and
    then
      ssNpcDestinationPoint 0x0094 #26
      ssGobjLookAt 0x0094 0x0080
      ssVarSet #18 0x0001
    endif
    if
      cond ssVarIsEqual 0x000F 0x0001
      cond ssVarIsEqual 0x0012 0x0001 /and
    then
      ssNpcDestinationPoint 0x0094 #30
      ssVarSet #18 0x0002
    endif
    end
  endevent
  event 3 0x0050
    ssVarSet #15 0x0001
    end
  endevent
  event 4 0x0050
    ssVarSet #15 0x0000
    end
  endevent
  event 3 0x0051
    ssVarSet #17 0x0001
    end
  endevent
  event 4 0x0051
    ssVarSet #17 0x0000
    end
  endevent
  event 3 0x003D
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssNpcEnable 0x8206
      ssNpcEnable 0x0093
      ssNpcSetTarget 0x8206 0x0080
      ssNpcSetTarget 0x0093 0x0080
      ssNpcSetHeadShot 0x8206 #1
      ssNpcSetFireMode 0x8206 #2
      ssNpcForcePath 0x8206 #2
      ssNpcForcePath 0x0093 #2
      ssVarSet #10 0x0001
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssNpcEnable 0x0093
      ssNpcEnable 0x8206
    endif
    end
  endevent
  event 3 0x003E
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssNpcEnable 0x8206
      ssNpcEnable 0x0093
    endif
    end
  endevent
  event 3 0x003B
    ssNpcDisable 0x8206
    end
  endevent
  event 3 0x003C
    ssNpcDisable 0x8206
    end
  endevent
  event 3 0x004F
    ssNpcEnable 0x0093
    end
  endevent
  event 3 0x004E
    ssNpcDisable 0x0093
    end
  endevent
  event 9 0x0091
    ssNpcCrouch 0x0091 #1
    ssNpcMoveNormal 0x0091
    end
  endevent
  event 9 0x0092
    ssNpcCrouch 0x0091 #1
    ssNpcMoveNormal 0x0092
    end
  endevent
  event 9 0x0093
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcStop 0x0093
      ssNpcMoveNormal 0x0093
      ssNpcRun 0x0093 #1
      ssNpcFollowGabe 0x0093 #0
      ssNpcSetTarget 0x0093 0x0080
      ssGobjLookAt 0x0093 0x0080
      ssNpcForcePath 0x0093 #36
    endif
    if
      cond ssDATAIsEqual 0x0024
    then
      ssNpcStop 0x0093
    endif
    end
  endevent
  event 14 0x0093
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssNpcStop 0x0093
      ssNpcMoveNormal 0x0093
      ssNpcFollowGabe 0x0093 #0
      ssBoxDisable #37
      ssNpcSetVisibilityDistances #0 0x0000
      ssVarSet 0x8001 0x0063
    endif
    end
  endevent
  event 14 0x0094
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssNpcStop 0x0094
      ssNpcMoveNormal 0x0094
      ssNpcFollowGabe 0x0094 #0
      ssBoxDisable #38
      ssNpcSetVisibilityDistances #0 0x0000
      ssVarSet 0x8002 0x0063
    endif
    end
  endevent
  event 3 0x0040
    ssNpcEnable 0x8204
    ssBoxDisable #66
    ssNpcSetTarget 0x8204 0x0080
    ssNpcSetHeadShot 0x8204 #1
    ssNpcSetFireMode 0x8204 #0
    end
  endevent
  event 3 0x003F
    ssNpcDisable 0x8204
    end
  endevent
  event 3 0x0042
    ssGobjDamage 0x0080 0x03E8
    ssBoxDisable #66
    end
  endevent
  event 3 0x0041
    ssNpcSetTarget 0x8204 0x0080
    ssNpcSetHeadShot 0x8204 #1
    end
  endevent
  event 3 0x0078
    ssNpcEnable 0x8301
    end
  endevent
  event 3 0x0077
    ssNpcDisable 0x8301
    end
  endevent
  event 3 0x0076
    ssBoxDisable #118
    ssNpcSetAggression 0x008C 0x0063
    ssNpcForcePath 0x008C #6
    end
  endevent
  event 9 0x008C
    ssNpcMoveNormal 0x008C
    ssNpcSetAggression 0x008C #22
    end
  endevent
  event 3 0x004D
    ssBoxDisable #77
    ssNpcForcePath 0x008D #18
    ssNpcSetAwareness 0x008D #2
    ssNpcSetFireMode 0x008D #3
    ssNpcForcePath 0x008B #23
    ssNpcSetAwareness 0x008B #2
    ssNpcSetFireMode 0x008B #3
    end
  endevent
  event 9 0x008D
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcDestinationPoint 0x008D #0
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcForcePath 0x008D #0
    endif
    end
  endevent
  event 9 0x008B
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcDestinationPoint 0x008B #0
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcForcePath 0x008B #0
    endif
    end
  endevent
  event 3 0x004C
    ssBoxDisable #76
    ssBoxEnable #74
    ssNpcEnable 0x008A
    ssNpcStop 0x008A
    end
  endevent
  event 3 0x004A
    ssNpcEnable 0x008A
    end
  endevent
  event 3 0x004B
    ssNpcEnable 0x008A
    end
  endevent
  event 3 0x0048
    ssNpcDisable 0x008A
    end
  endevent
  event 3 0x0049
    ssNpcDisable 0x008A
    end
  endevent
  event 3 0x0047
    ssNpcSetAwareness 0x008A #2
    ssNpcSetTarget 0x008A 0x0080
    ssBoxDisable #71
    ssNpcDestinationPoint 0x008A #2
    ssNpcSetTarget 0x008A 0x0080
    end
  endevent
  event 9 0x008A
    ssNpcCrouch 0x008A #1
    end
  endevent
  event 3 0x006C
    ssNpcEnable 0x8100
    ssNpcEnable 0x8204
    end
  endevent
  event 3 0x006A
    ssNpcDisable 0x8100
    ssNpcDisable 0x8204
    end
  endevent
  event 3 0x006B
    ssNpcDisable 0x8100
    end
  endevent
  event 3 0x0069
    ssNpcRun 0x0087 #1
    ssNpcActivateImmediate 0x0087
    ssNpcForcePath 0x0087 #2
    ssNpcSetTarget 0x8100 0x0080
    ssNpcSetFireMode 0x8100 #2
    ssBoxDisable #105
    end
  endevent
  event 9 0x0087
    ssXAPlayGobj 0x0148 0x0087
    end
  endevent
  event 3 0x0058
    ssBoxEnable #87
    ssBoxDisable #88
    end
  endevent
  event 3 0x0057
    ssNpcEnable 0x00A0
    ssNpcForcePath 0x00A0 #2
    ssNpcSetAwareness 0x00A0 #2
    ssNpcRun 0x00A0 #1
    ssBoxEnable #86
    ssBoxDisable #87
    end
  endevent
  event 9 0x00A0
    ssNpcMoveNormal 0x00A0
    if
      cond ssHARD 0x0000
    then
    endif
    end
  endevent
  event 3 0x0056
    ssNpcEnable 0x00A0
    end
  endevent
  event 3 0x0055
    ssNpcDisable 0x00A0
    end
  endevent
  leftover 0x06000001
endscript

script VENT_BOXES
  flags 0x00FF0001
  start events +0
  event 3 0x0014
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0014
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0006
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0006
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0007
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0007
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0008
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0008
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0009
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0009
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000A
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000A
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000B
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000B
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000C
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000C
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000D
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000D
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000E
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000E
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x000F
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x000F
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0010
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0010
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0011
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0011
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0012
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0012
    ssGobjMessage 0x0080 #45
    end
  endevent
  event 3 0x0013
    ssGobjMessage 0x0080 #44
    end
  endevent
  event 4 0x0013
    ssGobjMessage 0x0080 #45
    end
  endevent
  leftover 0x00000000
endscript

script XA
  flags 0x00FF0401
  data 0x0010 0x0011 0x0012 0x0013
  start 0xB0
  event 1 0x0000
    ssGobjHide 0x8400
    end
  endevent
  event 3 0x0083
    ssGobjEnable #122
    ssBoxDisable 0x0083
    end
  endevent
  event 33 0x007A
    ssGobjShow 0x8400
    ssGabeTeleport #124 0x0030
    ssXARadio #11 0x0001
    end
  endevent
  event 34 0x007A
    ssXAStop #0
    ssCheckpoint #0
    end
  endevent
  event 3 0x0084
    ssGobjEnable 0x00A6
    ssBoxDisable 0x0084
    end
  endevent
  event 33 0x00A6
    ssXAPlay #28
    end
  endevent
  event 34 0x00A6
    ssXAStop #0
    end
  endevent
  event 10 0x0069
    ssBoxEnable #35
    ssVarSet 0x8000 #1
    ssXARadio #37 0x0001
    end
  endevent
  event 5 0x0025
    ssNpcEnable #121
    ssNpcForcePath #121 0x0005
    end
  endevent
  leftover 0x00000000
endscript

script SPECIAL
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjHide 0x0084
    ssGobjHide #62
    end
  endevent
  event 13 0x0069
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssGobjEnable 0x0081
      ssXAPlay #87
    endif
    end
  endevent
  event 5 0x0057
    ssObjectiveFailed #0
    end
  endevent
  event 3 0x0045
    ssGobjShow 0x0084
    end
  endevent
  event 4 0x0045
    ssGobjHide 0x0084
    end
  endevent
  event 3 0x0024
    ssGobjShow #62
    end
  endevent
  event 4 0x0024
    ssGobjHide #62
    end
  endevent
  event 3 0x0021
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    end
  endevent
  event 3 0x0022
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #1
    ssBoxDisable #34
    end
  endevent
  event 10 0x0071
    ssCheckpoint #0
    end
  endevent
  event 3 0x0003
    ssGobjMessage 0x00AB #5
    end
  endevent
  event 4 0x0003
    ssGobjMessage 0x00AB #4
    end
  endevent
  leftover 0x00000000
endscript

script OPENKILLER
  flags 0x04FF0001
  timers 0 0 0 0
  start events +0
  event 34 0x002C
    ssTimerSet #3 0x0014
    ssNpcActivateImmediate 0x0089
    ssNpcStop 0x0089
    end
  endevent
  event 8 0x0003
    ssNpcSetFireMode 0x0089 #2
    ssNpcSetMissFire 0x0089 #1
    ssGobjMessage #108 0x0012
    ssTimerSet #2 0x001E
    ssNpcForcePath 0x0089 #4
    ssNpcRun 0x0089 #1
    end
  endevent
  event 9 0x0089
    if
      cond ssDATAIsEqual 0x0004
      cond ssHARD 0x0000 /and
    then
      ssNpcSetFireMode 0x0089 #0
      ssNpcCrouch 0x0089 #1
      ssTimerSet #0 0x0096
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcSetFireMode 0x0089 #0
      ssNpcCrouch 0x0089 #1
      ssTimerSet #0 0x0118
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssNpcSetMissFire 0x0089 #1
      ssNpcSetHeadShot 0x0089 #1
      if
        cond ssHARD 0x0000
      then
        ssNpcSetTargetHitProbability 0x0089 #3
      endif
      ssNpcMoveNormal 0x0089
      ssNpcSetMissFire 0x0089 #0
    endif
    end
  endevent
  event 8 0x0002
    ssGobjMessage #108 0x0012
    ssBoxEnable #39
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode 0x0089 #2
    ssNpcCrouch 0x0089 #0
    ssNpcForcePath 0x0089 #9
    end
  endevent
  event 13 0x0089
    ssNpcMoveNormal 0x0089
    ssTimerSet #1 0x01F4
    end
  endevent
  event 8 0x0001
    ssNpcDisable 0x0089
    ssScriptDisable #7
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0089 0x0019
    then
      ssNpcSetMissFire 0x0089 #0
      ssNpcSetFireMode 0x0089 #2
      ssNpcSetHeadShot 0x0089 #1
      ssNpcSetTargetHitProbability 0x0089 #3
    endif
    end
  endevent
  leftover 0x0004FE12
endscript

script LEVEL
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x11C
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssScriptEnable #4
    ssScriptEnable #3
    ssScriptEnable #2
    ssScriptEnable #6
    ssScriptEnable #5
    ssScriptEnable #7
    ssLevelDisableNPCs #0
    ssBoxDisable #32
    ssBoxDisable #35
    ssBoxDisable #56
    ssBoxDisable #57
    ssBoxDisable #58
    ssBoxDisable #39
    ssBoxDisable #87
    ssBoxDisable #86
    ssBoxDisable #91
    ssBoxDisable #92
    ssBoxDisable #95
    ssBoxDisable #98
    ssBoxDisable #102
    ssBoxDisable #103
    ssBoxDisable #74
    ssGobjMessage #0 0x0010
    ssBoxDisable 0x0086
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssGobjEnable #44
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 3 0x0025
    ssVarSet #1 0x0001
    ssVarSet #3 0x0001
    ssNpcSetVisibilityDistances #64 0x0040
    end
  endevent
  event 4 0x0025
    ssNpcSetVisibilityDistances #0 0x0000
    ssVarSet #1 0x0000
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x0026
    ssVarSet #2 0x0001
    ssVarSet #3 0x0001
    ssNpcSetVisibilityDistances #64 0x0040
    end
  endevent
  event 4 0x0026
    ssVarSet #2 0x0000
    ssVarSet #3 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssXARadio #91 0x0000
    end
  endevent
  event 13 0x0068
    ssGobjMessage #0 0x0011
    end
  endevent
  event 10 0x00D3
    ssCheatEnable #17
    ssXAPlay 0x0192
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsFailed 0x0000
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssScriptEnable #0
      ssVarSet #6 0x0001
    endif
    end
  endevent
  leftover 0x00000000
endscript
