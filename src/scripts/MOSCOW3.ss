; SCRIPT/MOSCOW3.SS: 4 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x01E9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x01B6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0200
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x01EA
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x01EB
    endif
    end
  endevent
  leftover 0x0005FE07
endscript

script LIGHTS_OUT
  flags 0x02040501
  data 0x001B 0x001C 0x001D 0x001E 0x0000 0x0000
  timers 0 0
  start 0xE0
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x001B /not
      cond ssNpcIsAlive 0x001C /not,and
      cond ssNpcIsAlive 0x001D /not,and
      cond ssNpcIsAlive 0x001E /not,and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssTimerSet #0 0x001E
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssNightVision #1
    ssNpcRun #1 0x0000
    ssNpcCrouch #1 0x0001
    ssGobjChangeData #1 0x000D
    ssXAPlayGobj 0x018C #1
    ssTimerSet #1 0x00C8
    if
      cond ssHARD 0x0000 /not
    then
      ssNpcSetHeadShot #1 0x0000
    endif
    ssVarSet 0x8000 #1
    end
  endevent
  event 8 0x0001
    ssXAPlayGobj 0x0116 #1
    end
  endevent
  leftover 0x0000264A
endscript

script LEVEL_START
  flags 0x01FF0001
  timers 0
  start events +0
  event 28 0x0000
    ssGobjEnable #23
    ssXAPlay 0x0101
    end
  endevent
  event 18 0x0017
    ssXAStop #0
    end
  endevent
  event 5 0x0101
    ssGobjDisable #23
    ssNpcMoveNormal #1
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    ssXARadio #18 0x0000
    end
  endevent
  event 5 0x0012
    ssScriptDisable #2
    end
  endevent
  tail 0x0101
  leftover 0x1C812597
endscript

script LEVEL
  flags 0x02000301
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 4 +11
  event 1 0x0000
    ssNpcStop #1
    ssNpcCrouch #1 0x0000
    ssNpcSetHeadShot #1 0x0001
    ssTimerSet #0 0x0258
    ssScriptEnable #2
    ssScriptEnable #1
    end
  endevent
  event 25 0x0001
    ssNpcRun #1 0x0001
    ssXAPlayGobj 0x00DC #1
    ssVarSet #1 0x0001
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssXAPlayGobj 0x016C #1
    endif
    end
  endevent
  event 17 0x0001
    ssGobjEnable #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      if
        cond ssParameterIsFailed 0x0000
      then
        ssScriptEnable #0
        ssVarSet #2 0x0001
      endif
    endif
    end
  endevent
  event 13 0x0001
    ssParameterFailed #0
    end
  endevent
  leftover 0x00000000
endscript
