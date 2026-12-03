; SCRIPT/ARENA03.SS: 2 level scripts (format: docs/LEVEL_SCRIPTS.md)

script BARRELS
  flags 0x09515A01
  data 0x0001 0x0002 0x0003 0x0004 0x0005 0x0006 0x0007 0x0008 0x0009 0x000B 0x000C 0x000D 0x000E 0x000F 0x0010 0x0011 0x0012 0x0013 0x0015 0x0016 0x0017 0x0018 0x0019 0x001A 0x001B 0x001C 0x001D 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0025 0x0026 0x0027 0x0029 0x002A 0x002B 0x002C 0x002D 0x002E 0x002F 0x0030 0x0031 0x0033 0x0034 0x0035 0x0036 0x0037 0x0038 0x0039 0x003A 0x003B 0x003D 0x003E 0x003F 0x0040 0x0041 0x0042 0x0043 0x0044 0x0045 0x0047 0x0048 0x0049 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0051 0x0052 0x0053 0x0054 0x0055 0x0056 0x0057 0x0058 0x0059 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 80 +10
  event 1 0x0000
    ssGobjHide 0x8900
    ssGobjHide 0x8909
    ssGobjHide 0x8912
    ssGobjHide 0x891B
    ssGobjHide 0x8924
    ssGobjHide 0x892D
    ssGobjHide 0x8936
    ssGobjHide 0x893F
    ssGobjHide 0x8948
    end
  endevent
  event 13 0x0000
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0001
    end
  endevent
  event 13 0x0001
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0002
    end
  endevent
  event 13 0x0002
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0003
    end
  endevent
  event 13 0x0003
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0004
    end
  endevent
  event 13 0x0004
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0005
    end
  endevent
  event 13 0x0005
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0006
    end
  endevent
  event 13 0x0006
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0007
    end
  endevent
  event 13 0x0007
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0008
    end
  endevent
  event 13 0x0008
    ssTimerSet #0 0x04B0
    ssVarSet #81 0x0009
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0051 0x0001
    then
      if
        cond ssGabeIsNear 0x0001 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #1
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0002
    then
      if
        cond ssGabeIsNear 0x0002 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #2
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0003
    then
      if
        cond ssGabeIsNear 0x0003 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #3
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0004
    then
      if
        cond ssGabeIsNear 0x0004 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #4
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0005
    then
      if
        cond ssGabeIsNear 0x0005 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #5
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0006
    then
      if
        cond ssGabeIsNear 0x0006 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #6
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0007
    then
      if
        cond ssGabeIsNear 0x0007 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #7
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0008
    then
      if
        cond ssGabeIsNear 0x0008 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #8
      endif
    endif
    if
      cond ssVarIsEqual 0x0051 0x0009
    then
      if
        cond ssGabeIsNear 0x0009 0x0004
      then
        ssTimerSet #0 0x0064
      else
        ssGobjShow #9
      endif
    endif
    end
  endevent
  event 13 0x000A
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0001
    end
  endevent
  event 13 0x000B
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0002
    end
  endevent
  event 13 0x000C
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0003
    end
  endevent
  event 13 0x000D
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0004
    end
  endevent
  event 13 0x000E
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0005
    end
  endevent
  event 13 0x000F
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0006
    end
  endevent
  event 13 0x0010
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0007
    end
  endevent
  event 13 0x0011
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0008
    end
  endevent
  event 13 0x0012
    ssTimerSet #1 0x04B0
    ssVarSet #82 0x0009
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsEqual 0x0052 0x0001
    then
      if
        cond ssGabeIsNear 0x000B 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #11
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0002
    then
      if
        cond ssGabeIsNear 0x000C 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #12
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0003
    then
      if
        cond ssGabeIsNear 0x000D 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #13
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0004
    then
      if
        cond ssGabeIsNear 0x000E 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #14
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0005
    then
      if
        cond ssGabeIsNear 0x000F 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #15
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0006
    then
      if
        cond ssGabeIsNear 0x0010 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #16
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0007
    then
      if
        cond ssGabeIsNear 0x0011 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #17
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0008
    then
      if
        cond ssGabeIsNear 0x0012 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #18
      endif
    endif
    if
      cond ssVarIsEqual 0x0052 0x0009
    then
      if
        cond ssGabeIsNear 0x0013 0x0004
      then
        ssTimerSet #1 0x0064
      else
        ssGobjShow #19
      endif
    endif
    end
  endevent
  event 13 0x0014
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0001
    end
  endevent
  event 13 0x0015
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0002
    end
  endevent
  event 13 0x0016
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0003
    end
  endevent
  event 13 0x0017
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0004
    end
  endevent
  event 13 0x0018
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0005
    end
  endevent
  event 13 0x0019
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0006
    end
  endevent
  event 13 0x001A
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0007
    end
  endevent
  event 13 0x001B
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0008
    end
  endevent
  event 13 0x001C
    ssTimerSet #2 0x04B0
    ssVarSet #83 0x0009
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsEqual 0x0053 0x0001
    then
      if
        cond ssGabeIsNear 0x0014 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #21
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0002
    then
      if
        cond ssGabeIsNear 0x0015 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #22
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0003
    then
      if
        cond ssGabeIsNear 0x0016 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #23
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0004
    then
      if
        cond ssGabeIsNear 0x0017 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #24
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0005
    then
      if
        cond ssGabeIsNear 0x0018 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #25
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0006
    then
      if
        cond ssGabeIsNear 0x0019 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #26
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0007
    then
      if
        cond ssGabeIsNear 0x001A 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #27
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0008
    then
      if
        cond ssGabeIsNear 0x001B 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #28
      endif
    endif
    if
      cond ssVarIsEqual 0x0053 0x0009
    then
      if
        cond ssGabeIsNear 0x001C 0x0004
      then
        ssTimerSet #2 0x0064
      else
        ssGobjShow #29
      endif
    endif
    end
  endevent
  event 13 0x001E
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0001
    end
  endevent
  event 13 0x001F
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0002
    end
  endevent
  event 13 0x0020
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0003
    end
  endevent
  event 13 0x0021
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0004
    end
  endevent
  event 13 0x0022
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0005
    end
  endevent
  event 13 0x0023
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0006
    end
  endevent
  event 13 0x0024
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0007
    end
  endevent
  event 13 0x0025
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0008
    end
  endevent
  event 13 0x0026
    ssTimerSet #3 0x04B0
    ssVarSet #84 0x0009
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x0054 0x0001
    then
      if
        cond ssGabeIsNear 0x001E 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #31
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0002
    then
      if
        cond ssGabeIsNear 0x001F 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #32
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0003
    then
      if
        cond ssGabeIsNear 0x0020 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #33
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0004
    then
      if
        cond ssGabeIsNear 0x0021 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #34
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0005
    then
      if
        cond ssGabeIsNear 0x0022 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #35
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0006
    then
      if
        cond ssGabeIsNear 0x0023 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #36
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0007
    then
      if
        cond ssGabeIsNear 0x0024 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #37
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0008
    then
      if
        cond ssGabeIsNear 0x0025 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #38
      endif
    endif
    if
      cond ssVarIsEqual 0x0054 0x0009
    then
      if
        cond ssGabeIsNear 0x0026 0x0004
      then
        ssTimerSet #3 0x0064
      else
        ssGobjShow #39
      endif
    endif
    end
  endevent
  event 13 0x0028
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0001
    end
  endevent
  event 13 0x0029
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0002
    end
  endevent
  event 13 0x002A
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0003
    end
  endevent
  event 13 0x002B
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0004
    end
  endevent
  event 13 0x002C
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0005
    end
  endevent
  event 13 0x002D
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0006
    end
  endevent
  event 13 0x002E
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0007
    end
  endevent
  event 13 0x002F
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0008
    end
  endevent
  event 13 0x0030
    ssTimerSet #4 0x04B0
    ssVarSet #85 0x0009
    end
  endevent
  event 8 0x0004
    if
      cond ssVarIsEqual 0x0055 0x0001
    then
      if
        cond ssGabeIsNear 0x0028 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #41
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0002
    then
      if
        cond ssGabeIsNear 0x0029 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #42
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0003
    then
      if
        cond ssGabeIsNear 0x002A 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #43
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0004
    then
      if
        cond ssGabeIsNear 0x002B 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #44
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0005
    then
      if
        cond ssGabeIsNear 0x002C 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #45
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0006
    then
      if
        cond ssGabeIsNear 0x002D 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #46
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0007
    then
      if
        cond ssGabeIsNear 0x002E 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #47
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0008
    then
      if
        cond ssGabeIsNear 0x002F 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #48
      endif
    endif
    if
      cond ssVarIsEqual 0x0055 0x0009
    then
      if
        cond ssGabeIsNear 0x0030 0x0004
      then
        ssTimerSet #4 0x0064
      else
        ssGobjShow #49
      endif
    endif
    end
  endevent
  event 13 0x0032
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0001
    end
  endevent
  event 13 0x0033
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0002
    end
  endevent
  event 13 0x0034
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0003
    end
  endevent
  event 13 0x0035
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0004
    end
  endevent
  event 13 0x0036
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0005
    end
  endevent
  event 13 0x0037
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0006
    end
  endevent
  event 13 0x0038
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0007
    end
  endevent
  event 13 0x0039
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0008
    end
  endevent
  event 13 0x003A
    ssTimerSet #5 0x04B0
    ssVarSet #86 0x0009
    end
  endevent
  event 8 0x0005
    if
      cond ssVarIsEqual 0x0056 0x0001
    then
      if
        cond ssGabeIsNear 0x0032 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #51
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0002
    then
      if
        cond ssGabeIsNear 0x0033 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #52
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0003
    then
      if
        cond ssGabeIsNear 0x0034 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #53
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0004
    then
      if
        cond ssGabeIsNear 0x0035 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #54
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0005
    then
      if
        cond ssGabeIsNear 0x0036 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #55
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0006
    then
      if
        cond ssGabeIsNear 0x0037 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #56
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0007
    then
      if
        cond ssGabeIsNear 0x0038 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #57
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0008
    then
      if
        cond ssGabeIsNear 0x0039 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #58
      endif
    endif
    if
      cond ssVarIsEqual 0x0056 0x0009
    then
      if
        cond ssGabeIsNear 0x003A 0x0004
      then
        ssTimerSet #5 0x0064
      else
        ssGobjShow #59
      endif
    endif
    end
  endevent
  event 13 0x003C
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0001
    end
  endevent
  event 13 0x003D
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0002
    end
  endevent
  event 13 0x003E
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0003
    end
  endevent
  event 13 0x003F
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0004
    end
  endevent
  event 13 0x0040
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0005
    end
  endevent
  event 13 0x0041
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0006
    end
  endevent
  event 13 0x0042
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0007
    end
  endevent
  event 13 0x0043
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0008
    end
  endevent
  event 13 0x0044
    ssTimerSet #6 0x04B0
    ssVarSet #87 0x0009
    end
  endevent
  event 8 0x0006
    if
      cond ssVarIsEqual 0x0057 0x0001
    then
      if
        cond ssGabeIsNear 0x003C 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #61
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0002
    then
      if
        cond ssGabeIsNear 0x003D 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #62
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0003
    then
      if
        cond ssGabeIsNear 0x003E 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #63
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0004
    then
      if
        cond ssGabeIsNear 0x003F 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #64
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0005
    then
      if
        cond ssGabeIsNear 0x0040 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #65
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0006
    then
      if
        cond ssGabeIsNear 0x0041 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #66
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0007
    then
      if
        cond ssGabeIsNear 0x0042 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #67
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0008
    then
      if
        cond ssGabeIsNear 0x0043 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #68
      endif
    endif
    if
      cond ssVarIsEqual 0x0057 0x0009
    then
      if
        cond ssGabeIsNear 0x0044 0x0004
      then
        ssTimerSet #6 0x0064
      else
        ssGobjShow #69
      endif
    endif
    end
  endevent
  event 13 0x0046
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0001
    end
  endevent
  event 13 0x0047
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0002
    end
  endevent
  event 13 0x0048
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0003
    end
  endevent
  event 13 0x0049
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0004
    end
  endevent
  event 13 0x004A
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0005
    end
  endevent
  event 13 0x004B
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0006
    end
  endevent
  event 13 0x004C
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0007
    end
  endevent
  event 13 0x004D
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0008
    end
  endevent
  event 13 0x004E
    ssTimerSet #7 0x04B0
    ssVarSet #88 0x0009
    end
  endevent
  event 8 0x0007
    if
      cond ssVarIsEqual 0x0058 0x0001
    then
      if
        cond ssGabeIsNear 0x0046 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #71
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0002
    then
      if
        cond ssGabeIsNear 0x0047 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #72
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0003
    then
      if
        cond ssGabeIsNear 0x0048 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #73
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0004
    then
      if
        cond ssGabeIsNear 0x0049 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #74
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0005
    then
      if
        cond ssGabeIsNear 0x004A 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #75
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0006
    then
      if
        cond ssGabeIsNear 0x004B 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #76
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0007
    then
      if
        cond ssGabeIsNear 0x004C 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #77
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0008
    then
      if
        cond ssGabeIsNear 0x004D 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #78
      endif
    endif
    if
      cond ssVarIsEqual 0x0058 0x0009
    then
      if
        cond ssGabeIsNear 0x004E 0x0004
      then
        ssTimerSet #7 0x0064
      else
        ssGobjShow #79
      endif
    endif
    end
  endevent
  event 13 0x0050
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0001
    end
  endevent
  event 13 0x0051
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0002
    end
  endevent
  event 13 0x0052
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0003
    end
  endevent
  event 13 0x0053
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0004
    end
  endevent
  event 13 0x0054
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0005
    end
  endevent
  event 13 0x0055
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0006
    end
  endevent
  event 13 0x0056
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0007
    end
  endevent
  event 13 0x0057
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0008
    end
  endevent
  event 13 0x0058
    ssTimerSet #8 0x04B0
    ssVarSet #89 0x0009
    end
  endevent
  event 8 0x0008
    if
      cond ssVarIsEqual 0x0059 0x0001
    then
      if
        cond ssGabeIsNear 0x0050 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #81
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0002
    then
      if
        cond ssGabeIsNear 0x0051 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #82
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0003
    then
      if
        cond ssGabeIsNear 0x0052 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #83
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0004
    then
      if
        cond ssGabeIsNear 0x0053 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #84
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0005
    then
      if
        cond ssGabeIsNear 0x0054 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #85
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0006
    then
      if
        cond ssGabeIsNear 0x0055 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #86
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0007
    then
      if
        cond ssGabeIsNear 0x0056 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #87
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0008
    then
      if
        cond ssGabeIsNear 0x0057 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #88
      endif
    endif
    if
      cond ssVarIsEqual 0x0059 0x0009
    then
      if
        cond ssGabeIsNear 0x0058 0x0004
      then
        ssTimerSet #8 0x0064
      else
        ssGobjShow #89
      endif
    endif
    end
  endevent
  leftover 0x00640280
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
