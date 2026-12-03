; SCRIPT/ARENA14.SS: 2 level scripts (format: docs/LEVEL_SCRIPTS.md)

script BARRELS
  flags 0x03060901
  data 0x0001 0x0002 0x0004 0x0005 0x0007 0x0008 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start 0x168
  event 1 0x0000
    ssGobjHide 0x8200
    ssGobjHide 0x8202
    ssGobjHide 0x8204
    end
  endevent
  event 13 0x0000
    ssTimerSet #0 0x04B0
    ssVarSet #6 0x0001
    end
  endevent
  event 13 0x0001
    ssTimerSet #0 0x04B0
    ssVarSet #6 0x0002
    end
  endevent
  event 13 0x0002
    ssTimerSet #0 0x04B0
    ssVarSet #6 0x0003
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjHide #0
      ssGobjShow #1
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssGobjHide #1
      ssGobjShow #2
    endif
    end
  endevent
  event 13 0x0003
    ssTimerSet #1 0x04B0
    ssVarSet #7 0x0001
    end
  endevent
  event 13 0x0004
    ssTimerSet #1 0x04B0
    ssVarSet #7 0x0002
    end
  endevent
  event 13 0x0005
    ssTimerSet #1 0x04B0
    ssVarSet #7 0x0003
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssGobjHide #3
      ssGobjShow #4
    endif
    if
      cond ssVarIsEqual 0x0007 0x0002
    then
      ssGobjHide #4
      ssGobjShow #5
    endif
    end
  endevent
  event 13 0x0006
    ssTimerSet #2 0x04B0
    ssVarSet #8 0x0001
    end
  endevent
  event 13 0x0007
    ssTimerSet #2 0x04B0
    ssVarSet #8 0x0002
    end
  endevent
  event 13 0x0008
    ssTimerSet #2 0x04B0
    ssVarSet #8 0x0003
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssGobjHide #6
      ssGobjShow #7
    endif
    if
      cond ssVarIsEqual 0x0008 0x0002
    then
      ssGobjHide #7
      ssGobjShow #8
    endif
    end
  endevent
  leftover 0x00000043
endscript

script LEVEL
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssScriptEnable #0
    end
  endevent
  leftover 0x00000000
endscript
