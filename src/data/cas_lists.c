/* CAS animation sequence, callback-function and animation-callback pointer lists.
 * Retail .data 0x80113050-0x801132C8. Names from the prototype SYPHON.MAP; in retail
 * gCASAnimSeqList has 97 entries (one more than the prototype) and gCASFuncList 22.
 * Pointer targets use prototype MAP names where the routine was placed in retail by
 * signature, otherwise func_/D_ placeholders. */

extern void NPCActionDoneCAS();
extern void func_8003C5A8();
extern void PlayerUseCAS();
extern void PlayerChangeWpnCAS();
extern void PlayerCameraModeCAS();
extern void PlayerGogglesCAS();
extern void PlayerKnifeTaserCAS();
extern void PlayerChangeSniperWpnCAS();
extern void PlayerReloadCAS();
extern void ParachuteCAS();
extern void PostEventCAS();
extern void TargetAcquireCAS();
extern void TargetAcquireNoneCAS();
extern void TargetAimCAS();
extern void TargetSetCAS();
extern void MovementGobjMoveCAS();
extern void MovementGobjJumpCAS();
extern void MovementGobjCrouchCAS();
extern void MovementGobjGetSetPositionCAS();
extern void NPCRegPCSound();
extern void func_8008A5FC();
extern void DamageDeathCAS();
extern void CollisionGobjReleaseModeGrabCAS();
extern char iCallbackPeekREL[];
extern char iCallbackBEAT[];
extern char iCallbackAIM[];
extern char iCallbackJP1[];
extern char iCallbackPUL4[];
extern char iCallbackPUL8[];
extern char iCallbackCLIMBA[];
extern char iCallbackSHIML[];
extern char iCallbackSHIMR[];
extern char iCallbackIDLE13[];
extern char iCallbackSTLOB[];
extern char iCallbackWKLOB[];
extern char iCallbackRNLOB[];
extern char iCallbackKNLOB[];
extern char iCallbackCWLOB[];
extern char iCallbackWK[];
extern char iCallbackCW[];
extern char iCallbackRN[];
extern char iCallbackLAND[];
extern char iCallbackKIKDR[];
extern char iCallbackDEATHCAM[];
extern char iCallbackLONGJUMP[];
extern char iCallbackHANDTASER[];
extern char iCallbackSLASH_STAND[];
extern char iCallbackSLASH_KNEEL[];
extern char iCallbackSLIT[];
extern char iCallbackGOGGLES_ON[];
extern char iCallbackGOGGLES_OFF[];
extern char iCallbackSNDSTRLD1B[];
extern char iCallbackSNDRN1RLD[];
extern char iCallbackSNDST2RLD_RN2RLD_KN2RLD[];
extern char iCallbackSNDWK1RLD_WK2RLD[];
extern char iCallbackSNDCW2RLD[];
extern char iCallbackSNDRNLUN0[];
extern char iCallbackSNDRNLUN2[];
extern char iCallbackSNDSTROL0[];
extern char iCallbackSNDSTROL2[];
extern char iCallbackSNDKNROL[];
extern char seq_auto_target[];
extern char seq_target_cycle[];
extern char seq_stand[];
extern char seq_walk[];
extern char seq_run[];
extern char seq_turn_left[];
extern char seq_turn_right[];
extern char seq_kneel[];
extern char seq_stkn[];
extern char seq_kneel_rel[];
extern char seq_cwkn_transition[];
extern char seq_kncw_transition[];
extern char seq_strn_transition[];
extern char seq_death_gunshot_kneel[];
extern char seq_death_gunshot_crouch[];
extern char seq_death_gunshot[];
extern char seq_death_riddled_kneel[];
extern char seq_death_riddled_crouch[];
extern char seq_death_riddled[];
extern char seq_death_explosion[];
extern char seq_death_gas_kneel[];
extern char seq_death_gas_crouch[];
extern char seq_death_gas[];
extern char seq_death_fall[];
extern char seq_death_fire[];
extern char seq_death_land[];
extern char seq_death_incapacitate[];
extern char seq_death_headshot[];
extern char seq_death_parachute[];
extern char seq_death_knife[];
extern char seq_death_electrocution_start[];
extern char seq_death_electrocution_end[];
extern char seq_death_resurrect[];
extern char seq_shoot[];
extern char seq_grenade[];
extern char seq_pul4[];
extern char seq_pul8[];
extern char seq_climb_down[];
extern char seq_crouch_climb_down[];
extern char seq_jump[];
extern char seq_pickup[];
extern char seq_disarm_bomb[];
extern char seq_80110468[];
extern char seq_kneel_switch[];
extern char seq_switch[];
extern char seq_reach[];
extern char seq_open_door_fwd[];
extern char seq_open_door_rel[];
extern char seq_jack[];
extern char seq_pickup_table[];
extern char seq_change_weapon[];
extern char seq_aim[];
extern char seq_grab_ledge[];
extern char seq_hang[];
extern char seq_shim_right[];
extern char seq_shim_left[];
extern char seq_release_ledge[];
extern char seq_ledge_drop[];
extern char seq_roll[];
extern char seq_fall[];
extern char seq_fall_shallow[];
extern char seq_land[];
extern char seq_shallow_land[];
extern char seq_use_rel[];
extern char seq_draw_none[];
extern char seq_draw_1H[];
extern char seq_draw_2H[];
extern char seq_reload[];
extern char seq_reload_stop[];
extern char seq_reload_shotgun[];
extern char seq_side_step_L[];
extern char seq_side_step_R[];
extern char seq_fire_walk[];
extern char seq_surrender[];
extern char seq_flee[];
extern char seq_radio[];
extern char seq_radio_stand[];
extern char seq_radio_rel[];
extern char seq_radio_stand_rel[];
extern char seq_long_jump[];
extern char seq_long_jump_rel[];
extern char seq_parachute[];
extern char seq_hand_taser[];
extern char seq_knife_slash[];
extern char seq_knife_slit[];
extern char seq_flamethrower[];
extern char seq_goggles_on[];
extern char seq_goggles_off[];
extern char seq_peek_left[];
extern char seq_peek_right[];
extern char seq_peek_rel[];
extern char seq_beat_npc[];
extern char seq_beat_npc_rel[];
extern char seq_ouch[];
extern char seq_cough[];
extern char seq_transponder[];
extern char seq_shotback[];

void *gCASAnimSeqList[97] = {
    seq_auto_target, seq_target_cycle, seq_stand, seq_walk,
    seq_run, seq_turn_left, seq_turn_right, seq_kneel,
    seq_kneel_rel, seq_death_gunshot, seq_death_riddled, seq_death_explosion,
    seq_death_gas, seq_death_fall, seq_death_land, seq_jump,
    seq_pul4, seq_pul8, seq_climb_down, seq_grab_ledge,
    seq_shim_left, seq_shim_right, seq_hang, seq_release_ledge,
    seq_land, seq_use_rel, seq_pickup, seq_change_weapon,
    seq_draw_none, seq_draw_1H, seq_draw_2H, seq_aim,
    seq_roll, seq_switch, seq_open_door_fwd, seq_open_door_rel,
    seq_jack, seq_fall, seq_cwkn_transition, seq_kncw_transition,
    seq_shoot, seq_reload, seq_shallow_land, seq_kneel_switch,
    seq_pickup_table, seq_ledge_drop, seq_strn_transition, seq_side_step_L,
    seq_side_step_R, seq_death_fire, seq_stkn, seq_fire_walk,
    seq_death_electrocution_start, seq_death_electrocution_end, seq_death_resurrect, seq_reload_shotgun,
    seq_surrender, seq_flee, seq_death_headshot, seq_radio,
    seq_radio_rel, seq_crouch_climb_down, seq_radio_stand, seq_radio_stand_rel,
    seq_reload_stop, seq_death_gunshot_kneel, seq_death_gunshot_crouch, seq_death_riddled_kneel,
    seq_death_riddled_crouch, seq_death_gas_kneel, seq_death_gas_crouch, seq_fall_shallow,
    seq_long_jump, seq_parachute, seq_grenade, seq_knife_slash,
    seq_flamethrower, seq_death_knife, seq_goggles_on, seq_goggles_off,
    seq_knife_slit, seq_reach, seq_long_jump_rel, seq_hand_taser,
    seq_peek_left, seq_peek_right, seq_peek_rel, seq_beat_npc,
    seq_ouch, seq_cough, seq_death_parachute, seq_beat_npc_rel,
    seq_transponder, seq_shotback, seq_death_incapacitate, seq_disarm_bomb,
    seq_80110468,
};

void *gCASFuncList[22] = {
    MovementGobjMoveCAS, MovementGobjCrouchCAS, MovementGobjJumpCAS, NPCRegPCSound,
    NPCActionDoneCAS, func_8008A5FC, DamageDeathCAS, PlayerCameraModeCAS,
    PlayerUseCAS, PlayerChangeWpnCAS, PlayerReloadCAS, func_8003C5A8,
    PlayerChangeSniperWpnCAS, TargetSetCAS, TargetAcquireCAS, TargetAcquireNoneCAS,
    TargetAimCAS, CollisionGobjReleaseModeGrabCAS, ParachuteCAS, PlayerKnifeTaserCAS,
    MovementGobjGetSetPositionCAS, PlayerGogglesCAS,
};

void *gCASAnimCBList[39] = {
    PostEventCAS, iCallbackLAND, iCallbackAIM, iCallbackPUL4,
    iCallbackPUL8, iCallbackCLIMBA, iCallbackSTLOB, iCallbackWKLOB,
    iCallbackRNLOB, iCallbackKNLOB, iCallbackCWLOB, iCallbackSNDRNLUN0,
    iCallbackSNDRNLUN2, iCallbackSNDSTROL0, iCallbackSNDSTROL2, iCallbackSNDKNROL,
    iCallbackJP1, iCallbackLONGJUMP, iCallbackSNDSTRLD1B, iCallbackSNDWK1RLD_WK2RLD,
    iCallbackSNDRN1RLD, iCallbackSNDST2RLD_RN2RLD_KN2RLD, iCallbackSNDCW2RLD, iCallbackIDLE13,
    iCallbackSHIML, iCallbackSHIMR, iCallbackWK, iCallbackRN,
    iCallbackCW, iCallbackDEATHCAM, iCallbackKIKDR, iCallbackHANDTASER,
    iCallbackSLASH_STAND, iCallbackGOGGLES_ON, iCallbackGOGGLES_OFF, iCallbackSLIT,
    iCallbackBEAT, iCallbackSLASH_KNEEL, iCallbackPeekREL,
};
