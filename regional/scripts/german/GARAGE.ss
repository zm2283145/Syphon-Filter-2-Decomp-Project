; SCRIPT/GARAGE.SS: 5 level scripts (format: docs/LEVEL_SCRIPTS.md)

script CHANGE_WEAPON_FAKE
  flags 0x00010201
  data 0x0017 0x0000
  start event 0 +30
  event 1 0x0000
    ssVarSetInfo #1 0x0000
    if
      cond ssWeaponIsEqual 0x0001 0x0000
    then
      ssNpcChangeWeapon 0x8100 #0
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0003
    then
      ssNpcChangeWeapon 0x8100 #3
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0004
    then
      ssNpcChangeWeapon 0x8100 #4
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0005
    then
      ssNpcChangeWeapon 0x8100 #5
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0006
    then
      ssNpcChangeWeapon 0x8100 #6
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0008
    then
      ssNpcChangeWeapon 0x8100 #8
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000A
    then
      ssNpcChangeWeapon 0x8100 #10
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000D
    then
      ssNpcChangeWeapon 0x8100 #13
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000E
    then
      ssNpcChangeWeapon 0x8100 #14
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000F
    then
      ssNpcChangeWeapon 0x8100 #15
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0010
    then
      ssNpcChangeWeapon 0x8100 #16
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0014
    then
      ssNpcChangeWeapon 0x8100 #20
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0015
    then
      ssNpcChangeWeapon 0x8100 #21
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

script TRASH_TALK
  flags 0x02000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 5 +78
  event 1 0x0000
    ssTimerSet #0 0x00F0
    end
  endevent
  event 8 0x0000
    ssTimerSet #0 0x00F0
    if
      cond ssProbIsPct 0x004B
    then
      ssVarSetRandom #0 0x0003
    endif
    end
  endevent
  event 12 0x000D
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #0 0x0003
    endif
    end
  endevent
  event 24 0x000D
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssVarSet #0 0x0004
    endif
    end
  endevent
  event 31 0x000D
    if
      cond ssNpcIsActive 0x0017 /not
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #0 0x0005
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0014 /not
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      if
        cond ssGabeIsNear 0x000D 0x0050
      then
        if
          cond ssVarIsEqual 0x0000 0x0000
          cond ssVarIsEqual 0x0001 0x0000 /and
        then
          ssVarSet #1 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj #126 0x000D
        endif
        if
          cond ssVarIsEqual 0x0000 0x0001
          cond ssVarIsEqual 0x0002 0x0000 /and
        then
          ssVarSet #2 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj #94 0x000D
        endif
        if
          cond ssVarIsEqual 0x0000 0x0002
          cond ssVarIsEqual 0x0003 0x0000 /and
        then
          ssVarSet #3 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj 0x0086 #13
        endif
        if
          cond ssVarIsEqual 0x0000 0x0003
          cond ssVarIsEqual 0x0004 0x0000 /and
        then
          ssVarSet #4 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj 0x00E0 #13
        endif
        if
          cond ssVarIsEqual 0x0000 0x0004
          cond ssVarIsEqual 0x0005 0x0000 /and
        then
          ssVarSet #5 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj 0x01C0 #13
        endif
        if
          cond ssVarIsEqual 0x0000 0x0005
          cond ssVarIsEqual 0x0006 0x0000 /and
        then
          ssVarSet #6 0x0001
          ssXAAttenuate 0x0082
          ssXAPlayGobj 0x0114 #13
        endif
        ssVarSet #7 0x0001
        ssTimerSet #1 0x0050
      endif
      ssVarSet #0 0x0014
      ssTimerSet #0 0x00F0
    endif
    end
  endevent
  event 8 0x0001
    ssVarSet #7 0x0000
    end
  endevent
  leftover 0x00F00280
endscript

script BEHAVIOR
  flags 0x01FF0001
  timers 0
  start events +0
  event 0 0x0000
    if
      cond ssNpcTargetIsLOS 0x000D
    then
      ssNpcWalk #13 0x0001
    else
      ssNpcRun #13 0x0001
    endif
    end
  endevent
  event 31 0x000D
    ssTimerSet #0 0x000A
    ssNpcSetFireMode #13 0x0001
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode #13 0x0000
    end
  endevent
  tail 0x448D
  leftover 0xFF000001
endscript

script INTRO_MOVIE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #1
    end
  endevent
  event 16 0x0000
    ssGobjEnable #1
    end
  endevent
  event 33 0x0001
    ssNpcActivateImmediate #23
    ssModelOp #4 0x0017
    ssScriptEnable #0
    ssNpcForcePath #23 0x0003
    ssNpcRun #23 0x0001
    ssNpcSetTarget #23 0x000D
    ssNpcSetFireMode #23 0x0003
    end
  endevent
  event 9 0x0017
    ssGobjLookAt #23 0x000D
    end
  endevent
  event 34 0x0001
    ssModelOp #5 0x002B
    ssNpcDisable #23
    ssScriptDisable #3
    ssNpcTeleportToPoint #13 0x0011
    ssNpcFollowGabe #13 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssNpcDisable #23
    ssNpcSetHitpoints #13 0x03E8
    ssGobjRadarBlink #13 0x0001
    ssScriptEnable #2
    ssScriptEnable #3
    ssScriptEnable #1
    ssNpcForcePath #13 0x0011
    end
  endevent
  event 16 0x0000
    ssNpcDisable #23
    ssNpcSetHitpoints #13 0x03E8
    ssGobjRadarBlink #13 0x0001
    ssScriptEnable #2
    ssScriptEnable #3
    ssScriptEnable #1
    ssNpcForcePath #13 0x0002
    end
  endevent
  event 9 0x000D
    ssNpcFollowGabe #13 0x0000
    end
  endevent
  event 13 0x000D
    ssXAStop #0
    ssScriptDisable #1
    ssTimerSet #0 0x0064
    ssGobjEnable #14
    end
  endevent
  event 8 0x0000
    if
      cond ssHARD 0x0000
    then
      ssCheatEnable #21
      ssGobjEnable #22
    else
      ssCheatEnable #3
      ssGobjEnable #22
    endif
    end
  endevent
  event 5 0x0192
    end
  endevent
  event 3 0x000A
    ssGobjMessage #49 0x0010
    ssGobjMessage #42 0x0011
    end
  endevent
  event 4 0x000A
    ssGobjMessage #49 0x0011
    ssGobjMessage #42 0x0010
    end
  endevent
  leftover 0x00000000
endscript
