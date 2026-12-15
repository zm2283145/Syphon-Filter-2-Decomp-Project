; SCRIPT/MOSCOW2.SS: 10 level scripts (format: docs/LEVEL_SCRIPTS.md)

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

script ACTIVATION
  flags 0x00FF1301
  data 0x000A 0x0012 0x000B 0x000C 0x000D 0x000E 0x000F 0x0010 0x0011 0x0021 0x0013 0x0014 0x0015 0x0016 0x0020 0x0017 0x0018 0x0019 0x001A 0x0000
  start 0x2B8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssNpcEnable 0x8200
    ssNpcEnable #7
    ssNpcStop #8
    ssNpcStop #7
    ssNpcSetHeadShot 0x850A #1
    end
  endevent
  event 3 0x0001
    ssNpcDisable 0x8302
    end
  endevent
  event 3 0x0003
    ssNpcEnable 0x8302
    end
  endevent
  event 3 0x0005
    ssNpcDisable 0x8302
    ssNpcEnable 0x8505
    end
  endevent
  event 3 0x0004
    ssNpcDisable 0x8505
    ssNpcEnable 0x8302
    end
  endevent
  event 3 0x0006
    ssNpcDisable #8
    ssNpcEnable 0x8505
    end
  endevent
  event 3 0x0007
    ssNpcDisable 0x8505
    ssNpcEnable #8
    end
  endevent
  event 3 0x000E
    ssNpcEnable 0x850A
    end
  endevent
  event 3 0x0013
    ssNpcDisable 0x850A
    end
  endevent
  event 3 0x0015
    ssNpcDisable 0x850A
    ssNpcEnable 0x840F
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script 3RD_FOREST
  flags 0x00FF0401
  data 0x0014 0x0015 0x0016 0x0020
  start 0xB8
  event 14 0x8400
    if
      cond ssHARD 0x0000
    then
      ssNpcSetAwareness 0x8400 #2
      subtitle_wait .words 0x6C45 0x656C 0x6520 0x7473 0x6C20 0x2DE0 0x6162 0x2073 0x0021 0x264A
    endif
    end
  endevent
  leftover 0x00000000
endscript

script PARKING_LOT
  flags 0x00FF0201
  data 0x0012 0x000A
  start event 5
  event 1 0x0000
    ssNpcStop #18
    ssNpcSetTarget #18 0x0035
    ssNpcSetFireMode #18 0x0003
    end
  endevent
  event 13 0x0035
    ssNpcSetTarget 0x8200 #52
    ssNpcForcePath #18 0x0002
    end
  endevent
  event 9 0x0012
    ssNpcMoveNormal #18
    end
  endevent
  event 3 0x000C
    ssNpcSetTarget 0x8200 #34
    end
  endevent
  event 13 0x0022
    ssNpcSetTarget 0x8200 #52
    ssBoxDisable #12
    end
  endevent
  event 3 0x000F
    ssNpcSetTarget 0x8200 #9
    end
  endevent
  event 13 0x0009
    ssNpcSetTarget 0x8200 #52
    ssBoxDisable #15
    end
  endevent
  event 3 0x000D
    ssNpcSetTarget 0x8200 #35
    end
  endevent
  event 13 0x0023
    ssNpcSetTarget 0x8200 #52
    ssBoxDisable #13
    end
  endevent
  tail 0x1362
  leftover 0xFF008200
endscript

script FIRST_FOREST
  flags 0x01040501
  data 0x001B 0x001C 0x001D 0x001E 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 5 +2
  event 3 0x0002
    ssBoxDisable #2
    ssNpcSetFireMode #7 0x0003
    ssNpcSetHeadShot #7 0x0001
    ssNpcEnable #7
    ssGobjSetDisableNever #7 0x0001
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable #31
    endif
    ssNpcSetHeadShot #31 0x0001
    ssNpcForcePath #7 0x0010
    ssNpcRun #7 0x0001
    ssNpcSetAwareness #7 0x0002
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssVarSet #4 0x0001
    ssNpcCrouch #7 0x0000
    ssNpcForcePath #7 0x0023
    ssNpcSetMissFire #7 0x0001
    ssTimerSet #0 0x003C
    ssBoxEnable #30
    ssXAPlayGobj 0x00BD #7
    ssCheckpoint #0
    end
  endevent
  event 8 0x0000
    ssNpcSetMissFire #7 0x0000
    ssNpcSetFireMode #7 0x0003
    end
  endevent
  event 9 0x0007
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcCrouch #7 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0023
    then
      ssGobjSetDisableNever #7 0x0000
      ssNpcDisable #7
      ssBoxDisable #31
    endif
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssNpcEnable 0x8400
    ssNpcSetAwareness 0x8400 #2
    ssNpcRun 0x8400 #1
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssParameterFailed #1
    end
  endevent
  leftover 0x45524946
endscript

script DARK_SPOT
  flags 0x00050601
  data 0x000E 0x000F 0x0010 0x0011 0x0021 0x0000
  start 0xFC
  event 14 0x8500
    ssVarSet #5 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x000E 0x0028
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssNpcIsAlive 0x000E /and
    then
      ssVarSet #5 0x0001
      ssXAPlayGobj #65 0x000E
      subtitle_wait "Je ne vois rien./40/Continue \xE0 chercher. La femme est oblig\xE9e de passer par l\xE0. /50/Ne la laisse pas passer."
    endif
    end
  endevent
  event 25 0x8500
    ssXAStop #0
    end
  endevent
  tail 0x0044
  leftover 0x00000000
endscript

script LIGHTS_OUT
  flags 0x01040A01
  data 0x003A 0x003B 0x003C 0x003D 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x188
  event 1 0x0000
    ssVarSet #8 0x003A
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssNpcSetFireMode #8 0x0002
    ssXAPlayGobj 0x0177 #8
    if
      cond ssVarIsEqual 0x0008 0x029A /not
    then
      ssNpcSetTarget #8 0x2008
    endif
    ssGobjSetDisableNever #8 0x0001
    end
  endevent
  event 13 0x8400
    ssVarSet #7 0x029A
    if
      cond ssNpcIsAlive 0x003A
    then
      ssVarSet #7 0x003A
    endif
    if
      cond ssNpcIsAlive 0x003B
    then
      ssVarSet #7 0x003B
    endif
    if
      cond ssNpcIsAlive 0x003C
    then
      ssVarSet #7 0x003C
    endif
    if
      cond ssNpcIsAlive 0x003D
    then
      ssVarSet #7 0x003D
    endif
    if
      cond ssVarIsEqual 0x0007 0x029A
    then
      ssVarSet #4 0x0001
      ssNpcSetMissFire #8 0x0001
      ssNpcSetHeadShot #8 0x0001
      ssNpcSetTarget #8 0x0034
      ssNpcSetFireMode #8 0x0003
      ssNpcForcePath #8 0x0004
      ssNpcCrouch #8 0x0000
      ssNpcRun #8 0x0001
      ssVarSet #9 0x0001
      ssBoxEnable #26
      ssVarSet #6 0x0001
      if
        cond ssBoxIsInUse 0x001A
        cond ssVarIsEqual 0x0006 0x0001 /and
      then
        ssNightVision #1
        ssTimerSet #0 0x0064
      endif
    else
      ssNpcSetTarget #8 0x2007
      ssVarSet #8 0x2007
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x0008
    then
      ssObjectiveFailed #0
    endif
    if
      cond ssVarIsEqual 0x0009 0x0000
      cond ssNpcIsDead 0x003A /and
      cond ssNpcIsDead 0x003B /and
      cond ssNpcIsDead 0x003C /and
      cond ssNpcIsDead 0x003D /and
    then
      ssBoxEnable #26
      ssVarSet #9 0x0001
    endif
    end
  endevent
  event 3 0x001A
    ssNightVision #1
    ssTimerSet #0 0x0064
    ssNpcSetMissFire #8 0x0001
    end
  endevent
  event 4 0x001A
    ssNightVision #0
    ssTimerSet #0 0x0064
    ssNpcSetMissFire #8 0x0001
    end
  endevent
  event 9 0x0008
    ssGobjSetDisableNever #8 0x0000
    ssNpcDisable #8
    ssBoxDisable #7
    end
  endevent
  event 8 0x0000
    ssNpcSetMissFire #8 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script CHARGE
  flags 0x02040601
  data 0x0017 0x0018 0x0019 0x001A 0x0000 0x0000
  timers 0 0
  start event 4 +8
  event 1 0x0000
    ssNpcSetFireMode 0x8400 #2
    ssXAPlayGobj 0x0159 #55
    subtitle_wait .words 0x2041 0x276C 0x7461 0x6174 0x7571 0x2065 0x0021 0x4726
    ssNpcForcePath #23 0x0006
    ssNpcForcePath #24 0x0009
    ssNpcForcePath #25 0x0007
    ssNpcForcePath #26 0x0008
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    if
      cond ssNpcIsAlive 0x8400 /any
    then
      ssXAPlayGobj 0x00CC #55
      subtitle_wait "Elle va sous le pont ! Ne la laissez pas s'enfuir !" 27
    endif
    ssNpcForcePath #25 0x0016
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0019 0x0008
    then
      ssNpcMoveNormal #25
    endif
    end
  endevent
  event 3 0x0016
    ssNpcSetAwareness #23 0x0000
    ssNpcSetAwareness #24 0x0000
    ssNpcSetAwareness #26 0x0000
    ssTimerSet #0 0x0041
    ssVarSet #4 0x0001
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcThrowGrenade #23 0x0007
      ssTimerSet #1 0x0041
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcThrowGrenade #23 0x0008
      ssTimerSet #0 0x0046
    endif
    end
  endevent
  event 31 0x0017
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 31 0x0018
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 31 0x001A
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 14 0x0017
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 14 0x0018
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 14 0x001A
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssNpcSetAwareness 0x8400 #2
    ssNpcChangeWeapon #23 0x0003
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    if
      cond ssNpcIsDown 0x0019 /not
    then
      ssXAPlayGobj 0x013B #25
      subtitle_wait .words 0x6544 0x7272 0xE869 0x6572 0x7620 0x756F 0x2073 0x2021 0x7554 0x7A65 0x6C2D 0x2061 0x0021 0x8D00
      ssDo #0
    endif
    if
      cond ssHARD 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  tail 0x4298
  leftover 0x429A0000
endscript

script NIGHTVISION
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +5
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      if
        cond ssBoxIsInUse 0x0017
        cond ssBoxIsInUse 0x0020 /or
        cond ssBoxIsInUse 0x0021 /or
        cond ssBoxIsInUse 0x0022 /or
        cond ssBoxIsInUse 0x0023 /or
        cond ssBoxIsInUse 0x001A /or
      then
        ssDo #0
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      if
        cond ssBoxIsInUse 0x0017 /not
        cond ssBoxIsInUse 0x0020 /not,and
        cond ssBoxIsInUse 0x0021 /not,and
        cond ssBoxIsInUse 0x0022 /not,and
        cond ssBoxIsInUse 0x0023 /not,and
        cond ssBoxIsInUse 0x001A /not,and
      then
        ssDo #1
      endif
    endif
    end
  endevent
  event 11 0x0000
    ssNightVision #1
    ssVarSet #0 0x0001
    end
  endevent
  event 11 0x0001
    ssNightVision #0
    ssVarSet #0 0x0000
    end
  endevent
  tail 0x001A
  leftover 0xFF002881
endscript

script LEVEL
  flags 0x00000101
  data 0x0000 0x0000
  start events +16
  event 1 0x0000
    ssNpcInvulnerable #62
    ssNpcInvulnerable #63
    ssNpcInvulnerable #64
    ssNpcInvulnerable #65
    ssBoxDisable #26
    ssBoxDisable #30
    ssScriptEnable #1
    ssScriptEnable #3
    ssScriptEnable #4
    ssScriptEnable #2
    ssScriptEnable #8
    ssScriptEnable #6
    end
  endevent
  event 16 0x0000
    ssNpcInvulnerable #62
    ssNpcInvulnerable #63
    ssNpcInvulnerable #64
    ssNpcInvulnerable #65
    end
  endevent
  event 13 0x0035
    ssBoxDisable #37
    end
  endevent
  event 10 0x0033
    if
      cond ssCheatIsEnabled 0x0008 /not
    then
      ssCheatEnable #8
      ssXAPlay 0x01EC
    endif
    end
  endevent
  event 3 0x001B
    ssBoxDisable #27
    ssScriptEnable #5
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssScriptEnable #7
    end
  endevent
  event 3 0x001C
    ssBoxDisable #28
    ssCheckpoint #0
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    ssCheckpoint #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      if
        cond ssParameterIsFailed 0x0000
      then
        ssScriptEnable #0
        ssVarSet #0 0x0001
      endif
    endif
    end
  endevent
  leftover 0x00000000
endscript
