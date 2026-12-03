; SCRIPT/MOVIE1.SS: 3 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
      ssXAPlay 0x0157
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlay 0x013F
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlay 0x0158
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlay 0x010E
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssXAPlay 0x0140
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x0005
  leftover 0x00008400
endscript

script MOVIETIME
  flags 0x00FF0001
  start events +0
  event 10 0x0016
    ssMoviePlay #26
    end
  endevent
  event 10 0x0000
    ssMoviePlay #0
    end
  endevent
  event 10 0x0001
    ssMoviePlay #1
    end
  endevent
  event 10 0x0002
    ssMoviePlay #2
    end
  endevent
  event 10 0x0003
    ssMoviePlay #3
    end
  endevent
  event 10 0x0004
    ssMoviePlay #4
    end
  endevent
  event 10 0x0005
    ssMoviePlay #5
    end
  endevent
  event 10 0x0006
    ssMoviePlay #6
    end
  endevent
  event 10 0x0007
    ssMoviePlay #7
    end
  endevent
  event 10 0x0008
    ssMoviePlay #8
    end
  endevent
  event 10 0x0009
    ssMoviePlay #9
    end
  endevent
  event 10 0x000A
    ssMoviePlay #10
    end
  endevent
  event 10 0x000B
    ssMoviePlay #11
    end
  endevent
  event 10 0x000C
    ssMoviePlay #12
    end
  endevent
  event 10 0x000D
    ssMoviePlay #13
    end
  endevent
  event 10 0x000E
    ssMoviePlay #14
    end
  endevent
  event 10 0x000F
    ssMoviePlay #16
    end
  endevent
  event 10 0x0010
    ssMoviePlay #17
    end
  endevent
  event 10 0x000A
    ssMoviePlay #0
    end
  endevent
  event 10 0x0011
    ssMoviePlay #18
    end
  endevent
  event 10 0x0012
    ssMoviePlay #19
    end
  endevent
  event 10 0x0012
    ssMoviePlay #19
    end
  endevent
  event 10 0x0012
    ssMoviePlay #19
    end
  endevent
  event 10 0x001A
    ssScriptEnable #0
    end
  endevent
  event 10 0x001B
    ssScriptEnable #0
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #19
    ssSndSetReverb 0x1999 #1
    if
      cond ssCheatIsEnabled 0x0012
    then
      ssBoxDisable #20
    else
      ssBoxDisable #0
    endif
    if
      cond ssCheatIsEnabled 0x0013
    then
      ssBoxDisable #21
    else
      ssBoxDisable #1
    endif
    ssGabeForceWalk #1
    ssNpcSetAwareness NPCS #0
    ssNpcCASAction #25 0x005A
    ssScriptEnable #1
    end
  endevent
  leftover 0x00000000
endscript
