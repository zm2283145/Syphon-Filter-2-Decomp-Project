; SCRIPT/HWAY.SS: 8 level scripts (format: docs/LEVEL_SCRIPTS.md)

script APC_TUNNEL
  flags 0x0B101D01
  data 0x010E 0x010F 0x003B 0x003C 0x00C8 0x00C9 0x00CA 0x00CB 0x00CC 0x00CD 0x00CE 0x003D 0x0043 0x0044 0x0045 0x0046 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0
  start events +464
  event 1 0x0000
    ssNpcDisable #48
    ssNpcDisable 0x008D
    ssNpcDisable 0x008C
    ssGobjSetActivationDist 0x010E
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssVarSet #19 0x0000
    ssGobjEnable #45
    ssGobjSetDisableNever #45 0x0001
    ssNpcMoveNormal #45
    ssNpcForcePath #45 0x0022
    ssNpcSetFireMode #45 0x0001
    ssNpcFakeSetTarget 0x8200 0x009F
    ssNpcInvulnerable 0x8200
    ssNpcSetFireMode #50 0x0000
    ssNpcSetAwareness #50 0x0002
    ssNpcSetTarget #50 0x009F
    ssNpcBlind #50 0x0000
    end
  endevent
  event 16 0x0000
    ssNpcFakeSetTarget 0x8200 0x009F
    ssNpcInvulnerable 0x8200
    ssGobjSetActivationDist 0x010E
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssBoxDisable #1
      ssBoxDisable #11
      ssBoxDisable #0
      ssNpcTeleportToPoint #45 0x0005
      ssGobjSetDisableNever #45 0x0000
      ssNpcDisable #45
      ssBoxDisable #48
      ssBoxDisable #47
      ssVarSet #27 0x0000
      ssNightVision #1
      ssVarSet 0x8002 #1
      ssVarSet #19 0x0001
      ssNpcFakeSetFireMode 0x8200 #1
      ssNpcBlind 0x8202 #1
    endif
    end
  endevent
  event 6 0x3FFF
    ssNpcSetTarget THIS 0x009F
    if
      cond ssBoxIsInUse 0x0035
    then
      ssNpcWalk THIS #1
    else
      ssNpcSetTargetHitProbability THIS #3
      ssNpcSetTargetModifier THIS #7
    endif
    end
  endevent
  event 4 0x0035
    if
      cond ssBoxIsInUse 0x0036 /not
      cond ssVarIsZero 0x8002 /and
    then
      ssGeneratorDisable #5
      ssGeneratorDisable #6
      ssGeneratorEnable #5
      ssGeneratorEnable #6
      ssGeneratorEnable #0
      ssNpcSetTargetHitProbability 0x4005 #3
      ssNpcSetTargetHitProbability 0x4006 #3
      ssNpcSetTargetModifier 0x4005 #7
      ssNpcSetTargetModifier 0x4006 #7
    endif
    end
  endevent
  event 5 0x00B8
    ssVarSet #20 0x0000
    end
  endevent
  event 5 0x0144
    ssVarSet #20 0x0000
    end
  endevent
  event 9 0x0032
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #50
      ssNpcCrouch #50 0x0001
      ssNpcSetAwareness #50 0x0002
    endif
    end
  endevent
  event 3 0x0037
    ssXAPlay 0x00D9
    ssGobjDamage #45 0x03E8
    end
  endevent
  event 25 0x8704
    if
      cond ssVarIsZero 0x0014
    then
      if
        cond ssProbIsPct 0x0032
      then
        ssXAPlayGobj 0x00B8 THIS
        ssNpcCrouch 0x8704 #1
      else
        ssXAPlayGobj 0x0144 THIS
      endif
      ssVarSet #20 0x0001
    endif
    ssNpcBlind 0x8704 #0
    end
  endevent
  event 25 0x4004
    if
      cond ssVarIsZero 0x0014
    then
      if
        cond ssProbIsPct 0x0032
      then
        ssXAPlayGobj 0x00B8 THIS
        ssNpcCrouch 0x8704 #1
      else
        ssXAPlayGobj 0x0144 THIS
      endif
      ssVarSet #20 0x0001
    endif
    ssNpcBlind 0x4004 #0
    end
  endevent
  event 9 0x003B
    if
      cond ssDATAIsEqual 0x0003
    then
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssXAPlayGobj #65 0x003B
      endif
      ssTimerSet #4 0x0064
    endif
    end
  endevent
  event 3 0x0000
    if
      cond ssVarIsEqual 0x001C 0x0001
    then
      ssNpcSetTarget #45 0x010E
      ssVarSet #26 0x0001
    endif
    if
      cond ssVarIsZero 0x0016
    then
      ssVarSet #22 0x0001
      if
        cond ssVarIsZero 0x0015 /not
      then
        ssNpcSetTarget #45 0x010E
        ssVarSet #26 0x0001
      else
        ssNpcDestinationPoint #45 0x0021
        ssNpcRun #45 0x0001
      endif
    endif
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x0022
      cond ssVarIsZero 0x0015 /and
    then
      ssNpcCrouch #45 0x0001
      ssNpcStop #45
      ssTimerSet #3 0x001E
      ssVarSet #21 0x0001
      ssVarSet #28 0x0001
      if
        cond ssBoxIsInUse 0x0000
      then
        ssVarSet #26 0x0001
        end
      endif
      if
        cond ssGabeIsNear 0x002D 0x001E /not
        cond ssGabeIsNear 0x002D 0x0046 /and
      then
        if
          cond ssVarIsEqual 0x001B 0x0000
        then
          ssXAPlayGobj 0x0095 #45
        endif
      endif
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssVarSet #28 0x0001
      ssGobjLookAt #45 0x010E
    endif
    if
      cond ssDATAIsEqual 0x0021
      cond ssVarIsZero 0x0015 /and
    then
      ssVarSet #28 0x0001
      ssVarSet #23 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0013
      cond ssVarIsZero 0x0013 /and
    then
      ssNpcSurrender #45 0x0001
      ssNpcStop #45
      ssNpcFakeSetTarget 0x8200 #45
      ssNpcFakeSetFireMode 0x8200 #1
    endif
    if
      cond ssDATAIsEqual 0x0012
      cond ssVarIsZero 0x0013 /and
    then
      if
        cond ssVarIsZero 0x0012
      then
        ssNpcDestinationPoint #45 0x0021
        end
      endif
      ssNpcFakeSetTarget 0x8200 #45
      ssNpcFakeSetFireMode 0x8200 #1
      ssNpcForcePath #45 0x0013
      ssGobjSetDisableNever 0x8202 #1
      ssNpcEnable 0x8202
      ssNpcRun 0x8202 #1
      ssNpcForcePath 0x8202 #3
      ssNpcSetTarget 0x8202 #45
      ssNpcSetFireMode 0x8202 #1
    endif
    if
      cond ssDATAIsEqual 0x0024
    then
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssXAPlay #51
      endif
    endif
    end
  endevent
  event 0 0x0000
    ssNpcSetHeadShot 0x4006 #1
    if
      cond ssVarIsZero 0x0017 /not
      cond ssVarIsZero 0x0018 /and
      cond ssBoxIsInUse 0x0000 /and
    then
      ssVarSet #24 0x0001
      ssNpcSetTarget #45 0x010E
      ssVarSet #26 0x0001
    endif
    if
      cond ssVarIsZero 0x8005
      cond ssNpcIsDead 0x850B /and,any
    then
      ssVarSet 0x8005 #1
      ssNpcFakeSetFireMode 0x8200 #1
      ssNpcFakeSetTarget 0x8200 0x009F
      ssNpcBlind 0x8202 #1
      ssGobjDamage 0x8202 0x03E8
      ssGobjSetDisableNever #45 0x0000
      ssNpcDisable #45
      ssGeneratorEnable #4
      ssNpcEnable 0x8704
      ssNpcWalk 0x8704 #1
      ssNpcWalk 0x8202 #1
      ssVarSet 0x8002 #1
      ssVarSet #19 0x0001
      ssNpcForcePath #45 0x0024
      ssGobjSetDisableNever 0x8202 #0
      ssGobjSetDisableNever #50 0x0000
      ssObjectiveCompleted #2
      ssXARadio #13 0x0000
      ssNpcDisable #45
    endif
    if
      cond ssVarIsEqual 0x001A 0x0001
      cond ssGabeIsClimbing 0x0000 /not,and
    then
      ssVarInc #26
      ssGobjEnable 0x00AF
      ssBoxEnable #48
      ssBoxEnable #47
      ssNpcFakeSetTarget 0x010E 0x0075
    endif
    end
  endevent
  event 33 0x00AF
    ssGobjSetState 0x010E #0
    ssGobjSetState 0x0114 #0
    ssGobjEnable 0x8200
    ssGobjEnable 0x0114
    ssNpcFakeSetFireMode 0x010E #1
    ssNpcStop #45
    ssNpcCrouch #45 0x0001
    ssGabeTeleport #0 0x0006
    ssNpcTeleportToPoint #45 0x0021
    ssGobjLookAt #45 0x009F
    ssXAPlay #6
    ssNpcFakeSetTarget 0x010E 0x0075
    ssTimerSet #7 0x0023
    end
  endevent
  event 8 0x0007
    ssNpcFakeSetTarget 0x010E 0x006D
    ssTimerSet #8 0x001E
    end
  endevent
  event 8 0x0008
    ssNpcFakeSetTarget 0x010E 0x006C
    end
  endevent
  event 18 0x00AF
    ssXAStop #0
    end
  endevent
  event 5 0x0006
    ssGobjDisable 0x00AF
    end
  endevent
  event 34 0x00AF
    ssXAStop #0
    ssXAPlay #88
    ssVarSet #25 0x0001
    ssTimerSet #2 0x0064
    ssNpcFakeSetTarget 0x010E 0x009F
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssGobjShow #56
      ssBoxEnable #33
      ssGobjHide #55
      ssBoxDisable #20
    endif
    end
  endevent
  event 3 0x002F
    ssXAStop #0
    ssVarSet #27 0x0001
    end
  endevent
  event 3 0x0030
    ssVarSet #27 0x0000
    end
  endevent
  event 3 0x003E
    ssVarSet #17 0x0001
    end
  endevent
  event 8 0x0003
    ssNpcCrouch #45 0x0001
    ssNpcDestinationPoint #45 0x0021
    end
  endevent
  event 8 0x0001
    end
  endevent
  event 8 0x0004
    if
      cond ssVarIsZero 0x0013
      cond ssNpcIsAlive 0x003B /and
    then
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssXAPlayGobj 0x0085 #59
      endif
      ssNpcBeating #60
      ssTimerSet #5 0x00C8
    endif
    end
  endevent
  event 8 0x0005
    if
      cond ssVarIsZero 0x0013
      cond ssNpcIsAlive 0x003B /and
    then
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssXAPlayGobj #92 0x003B
      endif
      ssTimerSet #6 0x0960
      ssTimerSet #10 0x0039
    endif
    end
  endevent
  event 8 0x000A
    if
      cond ssVarIsZero 0x0013
    then
      ssNpcBeating #60
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssXAPlayGobj 0x0086 #45
      endif
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsZero 0x0013
    then
      if
        cond ssNpcIsAlive 0x002D
      then
        if
          cond ssVarIsEqual 0x001B 0x0000
        then
          ssXAPlayGobj #31 0x002D
        endif
        ssNpcForcePath #45 0x0012
        ssVarSet #18 0x0001
        ssNpcChangeWeapon #45 0x0000
        ssNpcCrouch #45 0x0000
        ssNpcWalk #45 0x0001
      endif
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsZero 0x0012 /not
      cond ssVarIsZero 0x0019 /not,or
    then
      ssTimerSet #2 0x0000
      ssTimerSet #1 0x0000
      if
        cond ssVarIsZero 0x0013
        cond ssObjectiveIsCompleted 0x0002 /not,and
      then
        ssNpcSurrender #45 0x0000
        ssNpcMoveNormal #45
        ssNpcRun #45 0x0001
        ssNpcForcePath #45 0x0024
        ssNpcSetHeadShot 0x8202 #0
        ssNpcForcePath #59 0x0006
        ssNpcForcePath #60 0x0006
        ssNpcSetTarget 0x8202 0x009F
        ssNpcSetFireMode 0x8202 #3
        ssNpcFakeSetFireMode 0x8200 #3
        ssNpcFakeSetTarget 0x8200 0x009F
        ssVarSet #19 0x0001
        ssXAStop #0
        if
          cond ssVarIsEqual 0x001B 0x0000
        then
          if
            cond ssProbIsPct 0x0032
          then
            ssXAPlayGobj #99 0x003B
          else
            ssXAPlayGobj 0x0097 #59
          endif
        endif
      endif
    endif
    end
  endevent
  event 13 0x8202
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssNpcSetTarget 0x8202 #45
      ssNpcSetFireMode 0x8202 #3
      ssNpcForcePath #45 0x0024
      ssDo #0
    endif
    end
  endevent
  event 10 0x009A
    ssObjectiveAdd #2 0x0001
    end
  endevent
  event 3 0x0001
    ssDo #0
    end
  endevent
  event 14 0x8202
    ssDo #0
    end
  endevent
  event 3 0x000B
    ssDo #0
    end
  endevent
  event 15 0x009F
    if
      cond ssVarIsZero 0x0012 /not
      cond ssBoxIsInUse 0x0000 /and
    then
      ssDo #0
    endif
    end
  endevent
  event 22 0x009F
    if
      cond ssVarIsZero 0x0012 /not
      cond ssBoxIsInUse 0x0000 /and
    then
      ssDo #0
    endif
    end
  endevent
  tail 0x1FFF
  leftover 0xFE07009F
endscript

script OPEN_AREA
  flags 0x01101901
  data 0x008C 0x008D 0x008E 0x008E 0x0030 0x00A8 0x0030 0x00A8 0x0032 0x0030 0x008C 0x008D 0x008E 0x0030 0x00A8 0x0032 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 21 +81
  event 1 0x0000
    ssVarSet #16 0x0000
    ssVarSet #17 0x07D0
    ssFogTerrain 0x07D0 #2
    ssNpcEnable 0x8300
    ssNpcSetTarget 0x8300 0x009F
    ssNpcSetAwareness #45 0x0000
    ssNpcStop 0x00A8
    ssNpcStop #48
    ssNpcReport #45 0x0001
    end
  endevent
  event 16 0x0000
    ssGobjSetDisableNever #45 0x0001
    ssNpcDestinationPoint #45 0x000F
    ssNpcRun #45 0x0001
    ssVarSet #17 0x07D0
    ssFogTerrain 0x07D0 #2
    ssNpcSetAwareness #45 0x0000
    end
  endevent
  event 11 0x0000
    ssBoxDisable #45
    if
      cond ssBoxIsInUse 0x002E
    then
      end
    endif
    ssNpcSetHeadShot #45 0x0000
    ssXAStop #0
    ssVarSet #16 0x0001
    ssNpcSetTarget 0x860A 0x009F
    ssNpcSetAwareness 0x860A #2
    ssNpcStop 0x8300
    ssNpcStop 0x00A8
    ssNpcCrouch 0x8300 #1
    ssNpcCrouch #45 0x0000
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssNpcEnable 0x860A
    ssNpcForcePath #50 0x0003
    ssGobjSetDisableNever #50 0x0001
    ssNpcRun #50 0x0001
    ssNpcSetAwareness #45 0x0002
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x860A #1
      ssNpcSetHeadShot #50 0x0000
    endif
    if
      cond ssNpcIsActive 0x0030 /not
    then
      ssNpcDisable #48
    else
      ssNpcMoveNormal #48
    endif
    if
      cond ssNpcIsActive 0x00A8 /not
    then
      ssNpcDisable 0x00A8
    endif
    ssNpcCrouch #45 0x0000
    ssNpcFollowGabe #45 0x0013
    ssNpcSetFireMode #45 0x0000
    if
      cond ssProbIsPct 0x0032
    then
      ssXAPlay 0x00B6
    else
      ssXAPlay 0x00AA
    endif
    end
  endevent
  event 6 0x0005
    ssNpcSetHeadShot THIS #1
    ssNpcSetTarget THIS 0x009F
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability THIS #3
    endif
    end
  endevent
  event 6 0x0006
    ssNpcSetHeadShot THIS #1
    ssNpcSetTarget THIS 0x009F
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability THIS #3
    endif
    end
  endevent
  event 9 0x00A8
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcSetTarget 0x00A8 #45
    endif
    end
  endevent
  event 11 0x0002
    ssVarSet #24 0x0000
    ssNpcMoveNormal #48
    ssNpcMoveNormal 0x00A8
    ssNpcForcePath 0x00A8 #1
    end
  endevent
  event 11 0x0001
    ssXAPlay 0x0080
    end
  endevent
  event 5 0x007F
    ssDo #1
    end
  endevent
  event 5 0x00B6
    ssDo #1
    end
  endevent
  event 5 0x00AA
    ssDo #1
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssNpcEnable 0x8300
    ssNpcSetTarget 0x8300 0x009F
    end
  endevent
  event 3 0x002D
    if
      cond ssNpcIsDown 0x008E /not
    then
      ssNpcSetAwareness 0x008E #2
      ssDo #0
    endif
    end
  endevent
  event 9 0x0032
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #50
      ssNpcCrouch #50 0x0001
      ssNpcSetAwareness #50 0x0002
    endif
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssNpcEnable 0x8303
      ssNpcStop 0x8303
      ssNpcSetTarget 0x8303 0x009F
    endif
    end
  endevent
  event 3 0x0019
    ssBoxDisable #25
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssXAStop #0
      ssNpcCrouch #45 0x0000
      ssNpcRun #45 0x0001
      ssNpcForcePath #45 0x001B
      ssGobjSetDisableNever #50 0x0001
      ssNpcForcePath #50 0x0003
      ssNpcReport #50 0x0001
      ssNpcRun #50 0x0001
    endif
    end
  endevent
  event 3 0x001A
    ssBoxDisable #26
    ssNpcDisable 0x00A8
    ssGeneratorDisable #6
    ssScriptDisable #1
    ssScriptEnable #0
    ssCheckpoint #0
    end
  endevent
  event 13 0x0032
    ssNpcCrouch #45 0x0000
    ssNpcFollowGabe #45 0x0013
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssNpcEnable 0x860A
    ssNpcSetFireMode #45 0x0001
    ssNpcSetTarget 0x860A 0x009F
    ssNpcSetAwareness 0x860A #2
    end
  endevent
  event 5 0x004B
    ssDo #2
    end
  endevent
  event 5 0x004E
    ssDo #2
    end
  endevent
  event 3 0x0009
    ssBoxDisable #22
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssNpcCrouch #45 0x0000
      ssNpcRun #45 0x0001
      ssNpcForcePath #45 0x001C
      ssNpcDisable 0x008D
      ssNpcDisable 0x008C
      ssNpcEnable 0x8306
      ssNpcStop #50
    endif
    ssBoxDisable #9
    ssVarSet #24 0x0001
    if
      cond ssVarIsZero 0x0010
    then
      if
        cond ssProbIsPct 0x0032
      then
        ssXAPlayGobjLow #75 0x0030
      else
        ssXAPlayGobjLow #78 0x0030
      endif
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsAlive 0x00A8
      cond ssNpcIsAlive 0x0030 /not,and
      cond ssVarIsZero 0x0010 /and
    then
      ssGobjDistanceFcn 0x00A8 #48
      ssVarSetPoint@97 #23
      if
        cond ssVarIsLessThan 0x0017 0x000F
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssDo #0
      endif
    endif
    if
      cond ssVarIsGreaterThan 0x0011 0x0514
    then
      ssVarSub #17 0x0005
      ssFogTerrain 0x2011 #2
    endif
    if
      cond ssGabeIsNear 0x8109 0x0014 /any
      cond ssGabeIsRunning 0x0000 /and
      cond ssGabeIsCrouching 0x0000 /not,and
      cond ssVarIsZero 0x0010 /and
    then
      if
        cond ssNpcIsAlive 0x8109 /any
      then
        ssXAPlayGobjLow 0x0103 #48
      endif
      if
        cond ssVarIsEqual 0x0010 0x0000
      then
        ssDo #0
      endif
    endif
    if
      cond ssGabeIsNear 0x008D 0x001E
      cond ssVarIsZero 0x0010 /and
      cond ssVarIsZero 0x0016 /and
    then
      ssXAPlayGobjLow 0x00DA 0x008D
      ssVarSet #22 0x0001
    endif
    if
      cond ssVarIsNonZero 0x0013 /not
    then
      ssNpcGetHitpointsFcn #45
      ssVarSetPoint@97 #18
      if
        cond ssVarIsLessThan 0x0012 0x0028
        cond ssVarIsGreaterThan 0x0012 0x0000 /and
      then
        ssXAPlay 0x00D9
        ssVarSet #19 0x0001
      endif
    endif
    if
      cond ssBoxIsInUse 0x0015
    then
      ssNpcSetTargetHitProbability 0x4005 #2
      ssNpcSetTargetHitProbability 0x4006 #2
    else
      ssNpcSetTargetHitProbability 0x4005 #0
      ssNpcSetTargetHitProbability 0x4006 #0
    endif
    if
      cond ssBoxIsInUse 0x001F
    then
      ssNpcSetTarget 0x4005 #45
      ssNpcSetTarget 0x4006 #45
    else
      ssNpcSetTarget 0x4005 0x009F
      ssNpcSetTarget 0x4006 0x009F
    endif
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x0018
    then
      if
        cond ssNpcIsDown 0x008C /not
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssDo #0
      endif
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      if
        cond ssNpcIsDown 0x008D /not
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssDo #0
      endif
    endif
    if
      cond ssDATAIsEqual 0x0027
    then
      if
        cond ssNpcIsDown 0x008E /not
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssDo #0
      endif
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      if
        cond ssNpcIsDown 0x0030 /not
        cond ssVarIsEqual 0x0010 0x0000 /and
      then
        ssDo #0
      endif
    endif
    if
      cond ssDATAIsEqual 0x001B
    then
      ssVarSet #20 0x0001
      ssNpcForcePath #45 0x001E
      if
        cond ssBoxIsInUse 0x0035
        cond ssBoxIsInUse 0x002E /or
      then
        ssXAPlay #116
      endif
      ssNpcSetAwareness #45 0x0003
    endif
    end
  endevent
  event 13 0x008C
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssNpcCrouch #45 0x0000
      ssNpcRun #45 0x0001
      ssNpcForcePath #45 0x0019
      ssXAPlay 0x00B7
    endif
    end
  endevent
  event 13 0x008D
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssNpcCrouch #45 0x0000
      ssNpcRun #45 0x0001
      ssNpcForcePath #45 0x0017
      ssXAPlay 0x00AB
      if
        cond ssNpcIsAlive 0x008C
      then
        ssTimerSet #0 0x0050
        ssVarSet #21 0x008C
      endif
    endif
    end
  endevent
  event 13 0x00A8
    if
      cond ssVarIsZero 0x0018 /not
    then
      ssXAStop #0
    endif
    end
  endevent
  event 13 0x0030
    if
      cond ssVarIsZero 0x0018 /not
    then
      ssXAStop #0
    endif
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssXAPlay 0x0111
      ssNpcCrouch #45 0x0001
      ssNpcRun #45 0x0000
      ssNpcForcePath #45 0x001D
      if
        cond ssNpcIsAlive 0x008D
      then
        ssTimerSet #0 0x0050
        ssVarSet #21 0x008D
      endif
    endif
    end
  endevent
  event 3 0x000E
    if
      cond ssNpcIsAlive 0x0030
    then
      ssTimerSet #0 0x0050
      ssVarSet #21 0x0030
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget 0x860A #45
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 6 0x3FFF
    ssNpcSetHeadShot THIS #1
    if
      cond ssProbIsPct 0x0032
    then
      ssNpcSetTarget THIS 0x009F
    else
      ssNpcSetTarget THIS #45
    endif
    end
  endevent
  event 22 0x009F
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssDo #0
    endif
    end
  endevent
  event 25 0x3FFF
    if
      cond ssVarIsNonZero 0x0010 /not
    then
      ssDo #0
    endif
    end
  endevent
  event 13 0x009F
    ssNpcSetTarget NPCS #45
    ssNpcSetTarget 0x4006 #45
    ssNpcSetTarget 0x4005 #45
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssNpcBlind 0x008C #0
    end
  endevent
  tail 0x1300
  leftover 0x009F8303
endscript

script OPEN_AREA_MOVIE
  flags 0x00000201
  data 0x0000 0x0000
  start event 3
  event 1 0x0000
    ssNpcCrouch #45 0x0000
    ssNpcMoveNormal #45
    ssGobjSetDisableNever #45 0x0001
    ssNpcDestinationPoint #45 0x000F
    ssNpcSetFireMode #45 0x0001
    ssNpcStop 0x00A8
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcMoveNormal #45
      ssNpcFollowGabe #45 0x0013
    endif
    end
  endevent
  event 3 0x002B
    ssBoxDisable #43
    ssGobjEnable 0x00AC
    end
  endevent
  event 33 0x00AC
    ssNpcEnable 0x008C
    ssNpcTeleportToPoint 0x008C #1
    ssNpcSetAwareness 0x008C #0
    ssNpcStop #45
    ssNpcTeleportToPoint #45 0x000F
    ssGabeTeleport 0x0098 #17
    ssXAPlay #28
    end
  endevent
  event 5 0x001C
    ssScriptDisable #2
    ssScriptEnable #1
    ssNpcSetAwareness #45 0x0000
    ssNpcBlind 0x008C #1
    ssNpcSetAwareness 0x008C #3
    ssCheckpoint #0
    end
  endevent
  leftover 0x24000EAB
endscript

script FLAMETHROWER_FIGHT
  flags 0x02060B01
  data 0x00DC 0x00DD 0x00DE 0x011C 0x011D 0x010C 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start events +176
  event 1 0x0000
    ssVarSet #6 0x07D0
    ssVarSet #8 0x0000
    end
  endevent
  event 16 0x0000
    ssNpcEnable #45
    ssGobjSetDisableNever #45 0x0001
    ssNpcSetMissFire #45 0x0000
    ssVarSet #6 0x08FC
    end
  endevent
  event 3 0x0033
    ssNpcFollowGabe #45 0x0013
    ssGeneratorEnable #2
    ssGeneratorSetMaxActive #2 0x0002
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssGobjEnable 0x00B0
    ssGeneratorDisable #2
    ssNpcDisable 0x8303
    ssNpcSetTarget 0x8300 0x009F
    ssNpcSetFireMode #45 0x0001
    ssNpcCrouch #45 0x0001
    ssNpcStop #45
    ssGobjSetDisableNever 0x8300 #1
    ssNpcActivateImmediate 0x8300
    ssNpcRun 0x8300 #1
    ssNpcSetMissFire 0x8300 #1
    end
  endevent
  event 33 0x00B0
    ssGabeTeleport #72 0x0012
    ssNpcTeleportToPoint #45 0x0015
    ssXAPlay #59
    end
  endevent
  event 9 0x8300
    ssNpcSetAwareness 0x8300 #2
    end
  endevent
  event 34 0x00B0
    ssNpcTeleportToPoint 0x00DC #1
    ssNpcTeleportToPoint 0x00DD #1
    ssNpcTeleportToPoint 0x00DE #1
    ssNpcForcePath 0x00DC #3
    ssNpcForcePath 0x00DD #3
    ssNpcForcePath 0x00DE #4
    ssNpcRun 0x8300 #1
    ssNpcSetAwareness 0x8300 #0
    ssGabeTeleport #73 0x0012
    ssTimerSet #0 0x01F4
    ssGobjMessage #74 0x0006
    ssVarSet #7 0x0001
    end
  endevent
  event 8 0x0000
    ssGobjMessage #74 0x0007
    ssNpcSetTargetHitProbability 0x00DF #3
    ssNpcSetFireMode 0x00DF #3
    ssNpcSetMissFire 0x00DF #0
    ssVarSet #7 0x0000
    ssNpcForcePath #45 0x000D
    ssNpcSetFireMode #45 0x0000
    ssNpcSetFireMode 0x4001 #3
    ssBoxEnable #8
    end
  endevent
  event 8 0x0001
    ssXAPlay 0x00A9
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssNpcMoveNormal #45
    ssNpcDestinationPoint #45 0x0015
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcCrouch #45 0x0001
      ssNpcStop #45
    endif
    end
  endevent
  event 3 0x0031
    ssBoxDisable #49
    ssXAAttenuate #127
    ssXAPlayGobj 0x0094 #45
    end
  endevent
  event 3 0x002B
    ssNpcSetTarget 0x4001 #45
    ssXAPlay 0x00D9
    ssGobjDamage #45 0x03E8
    end
  endevent
  event 13 0x00DF
    if
      cond ssNpcIsDown 0x00DC
    then
      ssNpcDisable 0x00DC
    endif
    if
      cond ssNpcIsDown 0x00DD
    then
      ssNpcDisable 0x00DD
    endif
    if
      cond ssNpcIsDown 0x00DE
    then
      ssNpcDisable 0x00DE
    endif
    end
  endevent
  event 6 0x3FFF
    ssNpcSetTarget THIS 0x009F
    end
  endevent
  event 0 0x0000
    ssVarSet #9 0x0000
    if
      cond ssNpcIsDead 0x00DC
    then
      ssVarInc #9
    endif
    if
      cond ssNpcIsDead 0x00DD
    then
      ssVarInc #9
    endif
    if
      cond ssNpcIsDead 0x00DE
    then
      ssVarInc #9
    endif
    if
      cond ssVarIsGreaterThan 0x0009 0x0001
      cond ssVarIsZero 0x0008 /and
    then
      ssGobjSetDisableNever 0x8300 #0
      ssVarSet #8 0x0001
      ssGeneratorDisable #2
      ssGeneratorEnable #1
      ssNpcEnable 0x00DF
      ssNpcForcePath 0x00DF #5
      ssTimerSet #1 0x0014
      ssXAPlay 0x00CB
    endif
    if
      cond ssVarIsNonZero 0x0007
    then
      ssNpcSetMissFire 0x4001 #1
      ssNpcSetMissFire 0x8300 #1
    else
      ssNpcSetMissFire 0x4001 #0
      ssNpcSetMissFire 0x8300 #0
    endif
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssNpcIsDead 0x00DF /and
      cond ssGeneratorIsDead 0x0001 /and
    then
      if
        cond ssVarIsZero 0x0007 /not
      then
        ssVarSet #7 0x0000
        ssGobjMessage #74 0x0007
        ssNpcForcePath #45 0x000D
        ssNpcSetFireMode #45 0x0000
        ssBoxEnable #8
      endif
      ssScriptDisable #3
      ssScriptEnable #2
    endif
    if
      cond ssGabeIsNear 0x004B 0x0064
    then
      ssVarSub #6 0x000A
    else
      ssVarAdd #6 0x000A
    endif
    if
      cond ssVarIsGreaterThan 0x0006 0x0A5A
    then
      ssVarSet #6 0x0A5A
    endif
    if
      cond ssVarIsLessThan 0x0006 0x0578
    then
      ssVarSet #6 0x0578
    endif
    ssFogTerrain 0x2006 #2
    end
  endevent
  tail 0xC905
  leftover 0x42428300
endscript

script TUNNEL_FIGHT
  flags 0x00050701
  data 0x0119 0x011B 0x011C 0x011D 0x010C 0x0000 0x0000 0x0000
  start event 8 +4
  event 14 0x8200
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssXAPlayGobj 0x00B4 THIS
      ssNpcStop 0x8200
      ssNpcCrouch 0x8200 #1
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 11 0x0000
    ssVarSet #6 0x0001
    ssGobjEnable 0x00AD
    end
  endevent
  event 33 0x00AD
    ssNpcStop #45
    ssNpcTeleportToPoint #45 0x000A
    ssGobjLookAt #45 0x009F
    ssGabeTeleport 0x010D #21
    ssXAPlay #41
    end
  endevent
  event 3 0x0034
    ssNpcSetTarget 0x8200 #45
    ssNpcSetTarget 0x8302 #45
    end
  endevent
  event 4 0x0034
    ssNpcSetTarget 0x8200 0x009F
    ssNpcSetTarget 0x8302 0x009F
    end
  endevent
  event 10 0x0033
    if
      cond ssNpcIsAlive 0x011B
    then
      ssNpcSetAwareness 0x8200 #2
      ssNpcSetTarget 0x8200 0x009F
      ssNpcSetFireMode 0x8200 #3
      if
        cond ssGabeIsNear 0x011A 0x0020 /not
      then
        ssNpcEnable 0x011A
        ssNpcSetFireMode 0x011A #3
      endif
      ssXAPlayGobj 0x00B4 0x011B
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x000A
    then
      if
        cond ssBoxIsInUse 0x0038
        cond ssVarIsZero 0x0006 /and
      then
        ssDo #0
      endif
    endif
    end
  endevent
  event 3 0x0039
    if
      cond ssVarIsZero 0x8004 /not
    then
      ssBoxDisable #57
      if
        cond ssVarIsZero 0x0006
      then
        ssDo #0
      endif
    endif
    end
  endevent
  event 5 0x0029
    ssGobjDisable 0x00AD
    ssNpcFollowGabe #45 0x0013
    if
      cond ssObjectiveIsCompleted 0x0000 /not
    then
      ssObjectiveCompleted #0
    else
      ssCheckpoint #0
    endif
    end
  endevent
  event 9 0x011B
    if
      cond ssVarIsNonZero 0x0005 /not
    then
      ssNpcCrouch 0x011B #1
      ssXAAttenuate #120
      ssXAPlayGobjLow #87 0x011B
    endif
    end
  endevent
  event 9 0x0119
    if
      cond ssVarIsNonZero 0x0005 /not
    then
      ssNpcCrouch 0x0119 #1
    endif
    end
  endevent
  event 13 0x8200
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x009F
    ssNpcSetFireMode 0x8200 #3
    ssNpcEnable 0x011A
    ssNpcSetFireMode 0x011A #3
    end
  endevent
  leftover 0x82001300
endscript

script TUNNEL_STUB
  flags 0x00040601
  data 0x0116 0x0118 0x0119 0x011B 0x0000 0x0000
  start 0xFC
  event 3 0x003A
    ssVarSet #5 0x0001
    ssNpcDisable 0x8200
    ssNpcDisable 0x00C5
    ssNpcEnable 0x8202
    ssNpcRun 0x8202 #1
    ssNpcDestinationPoint 0x011B #7
    ssNpcDestinationPoint 0x0119 #7
    end
  endevent
  event 3 0x003B
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #4 0x0001
      ssXAAttenuate #110
      ssXAPlayGobj 0x00B5 0x0047
    endif
    end
  endevent
  leftover 0x424F4726
endscript

script CHANCE_PINNED
  flags 0x030A1301
  data 0x0116 0x0118 0x0119 0x011B 0x00DC 0x00DD 0x00DE 0x011C 0x011D 0x010C 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start events +304
  event 1 0x0000
    ssTimerSet #2 0x07D0
    ssVarSet #12 0x029A
    ssNpcEnable #45
    ssNpcEnable 0x8200
    ssNpcEnable #76
    ssNpcEnable 0x00C5
    ssNpcSetAwareness 0x00C5 #2
    ssNpcSetTarget 0x8200 #45
    ssNpcSetTarget 0x00C5 #45
    ssNpcSetTarget #45 0x002E
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetFireMode #45 0x0003
    ssNpcSetFireMode 0x00C5 #1
    ssNpcCrouch 0x00C5 #1
    ssNpcForcePath 0x0116 #2
    ssNpcForcePath 0x0118 #2
    ssNpcDestinationPoint 0x0116 #3
    ssNpcDestinationPoint 0x0118 #3
    if
      cond ssHARD 0x0000
    then
      ssNpcChangeWeapon 0x0116 #2
      ssNpcChangeWeapon 0x0118 #4
    endif
    ssGobjSetDisableNever #45 0x0001
    ssGobjSetDisableNever 0x8200 #1
    ssGobjSetDisableNever 0x00C5 #1
    ssNpcSetMissFire #45 0x0001
    ssNpcStop #45
    ssNpcReport #45 0x0001
    end
  endevent
  event 16 0x0000
    ssGobjSetDisableNever #45 0x0001
    ssNpcEnable #45
    end
  endevent
  event 40 0x004C
    if
      cond ssObjectiveIsEnabled 0x0000
      cond ssObjectiveIsCompleted 0x0000 /not,and
    then
    endif
    end
  endevent
  event 10 0x011E
    if
      cond ssNpcIsAlive 0x004C /not
    then
      ssXARadio #50 0x0000
    endif
    ssTimerSet #2 0x04B0
    ssNpcSetFireMode 0x00C5 #0
    ssNpcSetMissFire 0x00C5 #1
    end
  endevent
  event 3 0x000F
    if
      cond ssVarIsNonZero 0x000D
    then
      ssDo #0
    endif
    end
  endevent
  event 3 0x0031
    ssNpcEnable 0x8304
    ssNpcSetTarget 0x8304 0x009F
    end
  endevent
  event 3 0x003A
    ssVarSet #13 0x0001
    ssScriptEnable #4
    ssNpcDisable 0x8200
    ssNpcDisable 0x00C5
    ssNpcEnable 0x8202
    ssNpcRun 0x8202 #1
    ssNpcDestinationPoint 0x011B #7
    ssNpcDestinationPoint 0x0119 #7
    end
  endevent
  event 3 0x003B
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssVarSet #15 0x0001
      ssXAAttenuate #110
      ssXAPlayGobj 0x00B5 0x0047
    endif
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    if
      cond ssVarIsEqual 0x8004 0x0000
    then
      ssXAPlay 0x00D9
    endif
    end
  endevent
  event 3 0x0028
    if
      cond ssVarIsNonZero 0x000D
    then
      ssNpcEnable 0x8200
    endif
    end
  endevent
  event 4 0x0037
    if
      cond ssVarIsNonZero 0x000D
    then
      ssNpcEnable 0x00C5
    endif
    end
  endevent
  event 9 0x0116
    ssNpcSetTarget #45 0x0118
    ssNpcCrouch 0x0116 #1
    if
      cond ssDATAIsEqual 0x0003
    then
      ssTimerSet #0 0x003C
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetMissFire 0x00C5 #0
    ssNpcSetTargetHitProbability 0x00C5 #3
    ssNpcSetTargetHitProbability 0x0118 #3
    if
      cond ssGabeIsNear 0x002D 0x0096 /not
    then
      ssXAPlay 0x00D9
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCrouch 0x0116 #0
    ssNpcDestinationPoint 0x0116 #4
    end
  endevent
  event 11 0x0001
    if
      cond ssObjectiveIsEnabled 0x0000
      cond ssObjectiveIsCompleted 0x0000 /not,and
    then
      ssObjectiveAdd #0 0x0000
      ssBoxEnable #63
    endif
    ssNpcCrouch #45 0x0000
    ssNpcForcePath #45 0x000A
    ssBoxDisable #61
    ssScriptEnable #3
    ssScriptDisable #6
    ssVarSet 0x8001 #1
    ssNpcSetHeadShot #45 0x0001
    ssVarSet 0x8004 #1
    ssNpcSetMissFire #45 0x0000
    ssNpcEnable 0x8307
    ssNpcSetFireMode 0x8307 #3
    ssNpcSetTargetHitProbability #45 0x0002
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsZero 0x0012
    then
      ssNpcSetMissFire 0x8200 #0
      ssNpcSetFireMode 0x00C5 #3
      ssNpcSetMissFire 0x00C5 #0
      ssNpcSetTarget 0x0116 0x009F
      ssNpcSetTarget 0x0118 0x009F
      ssVarSet #18 0x0001
      ssVarSet 0x8001 #1
      ssNpcSetFireMode 0x8200 #3
      if
        cond ssObjectiveIsCompleted 0x0000 /not
      then
        ssNpcSetMissFire #45 0x0000
        ssNpcStop #45
        ssNpcDestinationPoint #45 0x0005
        ssXAPlay #83
        ssTimerSet #1 0x00FA
        if
          cond ssVarIsEqual 0x000C 0x029A /not
        then
          ssNpcSetTarget 0x200C 0x009F
        endif
        if
          cond ssHARD 0x0000
        then
          ssNpcSetTargetHitProbability 0x0116 #3
          ssNpcSetTargetHitProbability 0x0118 #3
          ssNpcSetTargetHitProbability 0x00C5 #3
        endif
      endif
    endif
    end
  endevent
  event 13 0x0116
    ssVarSet #12 0x0118
    ssDo #0
    end
  endevent
  event 9 0x002D
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcFollowGabe #45 0x0013
    endif
    end
  endevent
  event 13 0x0118
    ssVarSet #12 0x0116
    ssDo #0
    end
  endevent
  event 14 0x8200
    ssDo #0
    end
  endevent
  event 5 0x0083
    ssXAPlayGobj #86 0x0116
    end
  endevent
  event 5 0x0066
    if
      cond ssObjectiveIsCompleted 0x0000
      cond ssBoxIsInUse 0x0033 /not,and
    then
      ssXAPlay 0x008D
      end
    endif
    ssXAPlay 0x00C7
    end
  endevent
  event 0 0x0000
    ssVarSet #16 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssNpcIsDead 0x00C5 /and
    then
      if
        cond ssVarIsZero 0x000D
      then
        ssDo #1
        ssScriptEnable #5
        end
      endif
      if
        cond ssNpcIsAlive 0x0119
      then
        ssVarSet #16 0x0001
      endif
      if
        cond ssNpcIsAlive 0x011B
      then
        ssVarSet #16 0x0001
      endif
      if
        cond ssNpcIsActive 0x011A
        cond ssNpcIsAlive 0x011A /and
      then
        ssVarSet #16 0x0001
      endif
      if
        cond ssVarIsZero 0x0010
      then
        if
          cond ssNpcIsActive 0x0119 /not
        then
          ssNpcDisable 0x0119
        endif
        if
          cond ssNpcIsActive 0x011A /not
        then
          ssNpcDisable 0x011A
        endif
        if
          cond ssNpcIsActive 0x011B /not
        then
          ssNpcDisable 0x011B
        endif
        ssDo #1
      endif
    endif
    if
      cond ssVarIsNonZero 0x8001 /not
    then
      if
        cond ssTimerIsEqual 0x0002 0x0258
        cond ssBoxIsInUse 0x0037 /and
        cond ssVarIsZero 0x0011 /and
      then
        ssVarSet #17 0x0001
        ssXAPlay #102
      endif
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssGabeIsNear 0x002D 0x0096 /not
    then
      ssXAPlay 0x00D9
    endif
    if
      cond ssGabeIsNear 0x002D 0x0095
    then
      ssDo #0
    endif
    end
  endevent
  event 34 0x00AB
    ssNpcSetFireMode #45 0x0000
    ssXAStop #0
    ssXAPlay 0x008E
    end
  endevent
  event 40 0x002D
    ssXAStop #0
    end
  endevent
  event 5 0x00D9
    ssGobjDamage #45 0x03E8
    end
  endevent
  leftover 0x000D9200
endscript

script LEVEL
  flags 0x02000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 11 +2
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #6
    ssBoxDisable #63
    ssBoxDisable #8
    ssBoxDisable #47
    ssBoxDisable #48
    ssBoxDisable #33
    ssGobjHide #56
    ssGobjSetDisableNever #45 0x0001
    ssFogTerrain 0x07D0 #2
    end
  endevent
  event 16 0x0000
    ssNpcSetTargetHitProbability #45 0x0002
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssGobjHide #56
      ssGobjShow #55
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjHide #55
      ssGobjShow #56
    endif
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssGobjHide #55
      ssGobjHide #56
    endif
    end
  endevent
  event 28 0x0000
    if
      cond ssObjectiveIsEnabled 0x0000
    then
      ssXAPlay 0x0083
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      if
        cond ssVarIsNonZero 0x0007 /not
      then
        ssVarSet #7 0x0001
        ssDo #0
      endif
    endif
    end
  endevent
  event 11 0x0000
    ssSndSetReverb 0x0666 #1
    if
      cond ssVarIsNonZero 0x0002
    then
      ssNightVision #1
      ssVarSet #3 0x0001
      ssTimerSet #0 0x0014
      ssTimerSet #1 0x0000
    endif
    end
  endevent
  event 11 0x0001
    ssSndSetReverb #0 0x0001
    if
      cond ssVarIsNonZero 0x0002
    then
      ssNightVision #0
      ssVarSet #3 0x0000
      ssTimerSet #1 0x0014
      ssTimerSet #0 0x0000
    endif
    end
  endevent
  event 18 0x3FFF
    ssXAStop #0
    end
  endevent
  event 3 0x0033
    ssDo #0
    end
  endevent
  event 3 0x0035
    if
      cond ssBoxIsInUse 0x0036 /not
    then
      ssDo #0
    endif
    end
  endevent
  event 4 0x0033
    ssDo #1
    end
  endevent
  event 4 0x0035
    if
      cond ssBoxIsInUse 0x0036 /not
    then
      ssDo #1
    endif
    end
  endevent
  event 3 0x0036
    ssGobjMessage 0x00C6 #4
    end
  endevent
  event 4 0x0036
    ssGobjMessage 0x00C6 #5
    end
  endevent
  event 10 0x0031
    ssCheatEnable #16
    ssXAPlay 0x0150
    end
  endevent
  event 10 0x0037
    ssVarSet #6 0x0001
    end
  endevent
  event 13 0x002D
    if
      cond ssObjectiveIsEnabled 0x0000
      cond ssObjectiveIsCompleted 0x0000 /not,and
    then
      ssObjectiveFailed #0
      end
    endif
    if
      cond ssObjectiveIsEnabled 0x0001
      cond ssObjectiveIsCompleted 0x0001 /not,and
    then
      ssObjectiveFailed #1
      end
    endif
    ssParameterFailed #0
    end
  endevent
  event 6 0x0000
    ssNpcSetHeadShot THIS #1
    ssNpcSetTargetHitProbability 0x4000 #3
    ssNpcSetTargetModifier 0x4000 #7
    end
  endevent
  leftover 0x50435041
endscript
