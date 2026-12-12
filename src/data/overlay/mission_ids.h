#ifndef SF2_MISSION_IDS_H
#define SF2_MISSION_IDS_H

/* Both prototype maps place these four-byte $SN_OVL_title sections in
 * this order. The retail TITLE overlay anchors the sequence at 10.
 * These identifiers are independent of the gLevelNames indices. */
enum Sf2OverlayId {
    SF2_OVL_TITLE = 10,
    SF2_OVL_COLO,
    SF2_OVL_HWAY,
    SF2_OVL_BRIDGE,
    SF2_OVL_AIRBASE,
    SF2_OVL_AIRBASEX,
    SF2_OVL_TRAIN,
    SF2_OVL_TRAIN2,
    SF2_OVL_WRECK,
    SF2_OVL_LABS1,
    SF2_OVL_LABS2,
    SF2_OVL_SLUMS,
    SF2_OVL_SLUMS2,
    SF2_OVL_GARAGE,
    SF2_OVL_DARKMUSE,
    SF2_OVL_CHINBOSS,
    SF2_OVL_DISCO,
    SF2_OVL_MOSCOW,
    SF2_OVL_MOSCOW2,
    SF2_OVL_MOSCOW3,
    SF2_OVL_GULAG,
    SF2_OVL_GULAG2,
    SF2_OVL_ARENA1
};

#endif
