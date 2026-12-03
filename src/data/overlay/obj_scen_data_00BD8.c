/* OBJ_SCEN.BNR .data file offset 0x00BD8-0x01208 (runtime 0x00000BD8, 1584 bytes), 55 object(s).
 * Split at the addresses the overlay code references and at string literals. D_<address> names are
 * placeholders; <overlay>_<offset> label code addresses inside the overlay. Element types are storage
 * widths; the original declarations are not reconstructed. */

char D_00000BD8[4] = "0";
char D_00000BDC[8] = "h/egs.h";
char D_00000BE4[32] = "EGSDEGREES(360) - 1 == 0x0fff";
char D_00000C04[12] = "h/egsmath.h";
char D_00000C10[12] = "limit >= 0";
char D_00000C1C[28] = "matrix: %6hd, %6hd, %6hd\n";
char D_00000C38[28] = "        %6hd, %6hd, %6hd\n";
char D_00000C54[24] = "trans:  %hd, %hd, %hd\n";
char D_00000C6C[44] = "(m != NULL) && (s != NULL) && (r != NULL)";
char D_00000C98[24] = "vectorApproxLength >= 0";
char D_00000CB0[24] = "( ( denominator) ) != 0";
char D_00000CC8[12] = "h/egsgeo.h";
unsigned int D_00000CD4[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
char D_00000CF4[32] = "EGS_FRAME_HAS_HIERARCHY (frame)";
char D_00000D14[16] = "h/egsframe.h";
char D_00000D24[12] = "lightSource";
char D_00000D30[12] = "h/egslens.h";
char D_00000D3C[28] = "frame->hierarchy != NULL";
char D_00000D58[36] = "LevelGameObjectIsInvisible(gobjID)";
char D_00000D7C[12] = "h/level.h";
char D_00000D88[28] = "boolError == EGSBoolTrue";
char D_00000DA4[12] = "h/camera.h";
char D_00000DB0[32] = "ABS (xzSide->vy) < EGSVal(.866)";
char D_00000DD0[12] = "h/gamecam.h";
char D_00000DDC[28] = "movementInfoGetCASInfo (mi)";
char D_00000DF8[16] = "h/movement.h";
char D_00000E08[52] = "ABS(movementInfoGetPos (mi).vx) <= MAX_SIGNED_SHORT";
char D_00000E3C[28] = "ABS(y ) <= MAX_SIGNED_SHORT";
char D_00000E58[52] = "ABS(movementInfoGetPos (mi).vz) <= MAX_SIGNED_SHORT";
char D_00000E8C[36] = "ABS(point->vx) <= MAX_SIGNED_SHORT";
char D_00000EB0[36] = "ABS(point->vy) <= MAX_SIGNED_SHORT";
char D_00000ED4[36] = "ABS(point->vz) <= MAX_SIGNED_SHORT";
char D_00000EF8[28] = "ABS(y) <= MAX_SIGNED_SHORT";
char D_00000F14[32] = "ABS(bounce) <= MAX_SIGNED_SHORT";
char D_00000F34[36] = "ABS(friction) <= MAX_SIGNED_SHORT";
char D_00000F58[60] = "(gobj) && (gobj)->anim && egsAnimGetFrame ((gobj)->anim)";
char D_00000F94[100] = "! (gobj) || ! movementGobjHasInfo (gobj) || ! IS_LOCAL_MOVEMENT (gobj, gameSysGobjGetFrame (gobj))";
char D_00000FF8[28] = "Invalid move info: %s %d\n";
char D_00001014[12] = "h/path.h";
char D_00001020[24] = "Invalid gobj: %s %d\n";
char D_00001038[16] = "(gobj)!=NULL";
char D_00001048[16] = "h/wpninlin.h";
char D_00001058[36] = "vehicle->catID == CAT_ID_VEHICLE";
char D_0000107C[12] = "h/object.h";
char D_00001088[36] = "gobj->catID == CAT_ID_FLASH_LIGHT";
char D_000010AC[56] = "levelGetGameModelClass (beamObj->id) == CLASS_ID_BEAM";
char D_000010E4[84] = "(((msg->senderID) < 0 ? (tGOBJ *)0xBAD1BAD1 : gGobjArray[(msg->senderID)]))!=NULL";
char D_00001138[16] = "rel/obj_scen.c";
char D_00001148[52] = "gobjIsPlayer (levelGetGameObject (msg->senderID))";
unsigned int D_0000117C[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
char D_0000118C[16] = "Scenery GOBJ\n";
char D_0000119C[4] = "m";
char D_000011A0[24] = "Scenery collision on.\n";
char D_000011B8[20] = "Hit end of world.\n";
unsigned int D_000011CC[15] = {
    0x00000000, 0x00000100, 0x00000000, 0x00000001, 0x00000000, 0x00000000,
    0x00000000, 0x000015B8, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x000003E7, 0xFFFFFFFF, 0x00000001,
};
