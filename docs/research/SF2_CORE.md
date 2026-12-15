# SF2-specific core batches

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

The initial ninety-two January 17 SF2 prototype linker-map names are attributed to
reviewed intervals in the supplied NTSC-U retail main executable. Eighty-two
complete prototype intervals have one aligned raw-identical retail hit.
`snd_CDPosToLong` has two full hits, distinguished by mapped neighbors and
direct callers. `EGSDisplayAddMovie` and `EGSDisplayBuildPoly4FTrans` differ
by relocated internal jumps. The three add and three removal wrappers differ
by relocated calls to the independently matched `EGSListAdd` and
`EGSListRemove`. Their MIPS code was
reviewed, and bounded C views were reconstructed for the observed fields.
`EGSDisplayInit` has a unique full pattern after its call, GP-data, and
indexed-table addresses are relocated between builds.
The authored C was compiled with the pinned PS1 toolchain and compared with
the retail function bytes. Each function matched in full on both retail discs.

| Function | Retail address | Exact bytes | Observed behavior |
| --- | --- | ---: | --- |
| `EGSDisplayInit` | `0x80012704` | 100 | Initializes lists and animation, clears ten table heads at a 20-byte stride, clears display and renders twice, then clears a final halfword |
| `EGSDisplayAddMovie` | `0x80012768` | 44 | Sets mask `2` in the movie halfword at offset 6, or returns 29 if already set |
| `EGSDisplayAddChar` | `0x800127AC` | 52 | Adds the object to the display list at offset `0x94` and saves the returned node at object offset 0 |
| `EGSDisplayAddSprite` | `0x80012828` | 52 | Adds the object to the display list at offset `0x90` and saves the returned node at object offset `0x28` |
| `EGSDisplayAddPoly` | `0x800128A4` | 52 | Adds the object to the display list at offset `0x98` and saves the returned node at object offset 0 |
| `EGSDisplayDeleteChar` | `0x800127E0` | 72 | Removes a saved node from the display list at offset `0x94` and clears object offset 0 when present |
| `EGSDisplayDeleteSprite` | `0x8001285C` | 72 | Removes a saved node from the display list at offset `0x90` and clears object offset `0x28` when present |
| `EGSDisplayDeletePoly` | `0x800128D8` | 72 | Removes a saved node from the display list at offset `0x98` and clears object offset 0 when present |
| `EGSDisplayBuildPoly3F` | `0x80012920` | 52 | Builds a flat triangle packet from color and coordinates |
| `EGSDisplayBuildPoly3FT` | `0x80012954` | 76 | Builds a flat textured triangle packet from color, coordinates, and packed UV words |
| `EGSDisplayBuildPoly3G` | `0x800129A0` | 68 | Builds a shaded triangle packet with three colors and coordinates |
| `EGSDisplayBuildPoly4F` | `0x800129E4` | 60 | Builds a flat quadrilateral packet from color and four coordinates |
| `EGSDisplayBuildPoly4FTrans` | `0x80012A20` | 100 | Builds a flat quadrilateral and enables blending for modes below four |
| `EGSDisplayBuildPoly4G` | `0x80012BF8` | 84 | Builds a shaded quadrilateral packet with four colors and coordinates |
| `EGSDisplayBuildLineG` | `0x80012C4C` | 52 | Builds a shaded line packet with two colors and coordinates |
| `EGSDisplayBuildLineF` | `0x80012C80` | 44 | Initializes a flat line packet's header, color, and coordinates |
| `EGSDisplayBuildTile1` | `0x80012CAC` | 40 | Initializes a tile packet's header, color, and coordinate |
| `EGSDisplaySetScreenWashOutBrightness` | `0x80013AD0` | 8 | Stores one screen-wash brightness byte |
| `EGSCameraSetReferenceAnim` | `0x80015C8C` | 40 | Sets the reference animation, flag, and initial frame word |
| `EGSDisplayGetHA` | `0x80015D84` | 68 | Finds a display HA item by type, or returns the first for a negative type |
| `EGSDisplayFlashlightInit` | `0x80017624` | 84 | Initializes display light parameters and clears four trailing words |
| `EGSDisplayRegisterFogScrim` | `0x80017974` | 20 | Stores the full raw input word, then sets one independently bound byte to one |
| `EGSHMDSetAnimationFinishedCallback` | `0x80019840` | 12 | Stores the full callback-address word; corrects the former infrared-model misidentification |
| `EGSDisplayRegisterInfraredModel` | `0x8001A734` | 12 | Stores the independently identified infrared-model address word |
| `FindFreeCallback` | `0x8002137C` | 136 | Initializes five observed slot markers when needed, then claims the first free marker in ascending order |
| `EGSDeviceCounterInitSystemClock` | `0x800226A0` | 52 | Clears two callback-related words and one byte, passes the genuine callback address to `VSyncCallback`, and returns zero |
| `EGSDeviceCounterSetPeriodicCallback` | `0x800226D4` | 168 | Claims a real callback slot, stores full argument words, links the head, publishes the output word, and restores the raw progress byte |
| `EGSDeviceGraphicsGetDrawingEnvironment` | `0x80022814` | 20 | Stores the SDK drawing-environment address into the output word and returns zero |
| `EGSDeviceCdInit` | `0x80022828` | 48 | Calls the genuine CD initializer/control APIs with the observed literal arguments, ignores both results, and returns zero |
| `EGSMath_ValueTan` | `0x800228DC` | 100 | Calls the genuine sine/cosine APIs, writes zero/status seven for zero cosine, otherwise stores the fixed-division result/status zero |
| `EGSMath_VectorGetModulusAndNormalize` | `0x80022978` | 160 | Normalizes a four-word vector copy and clamps its wrapped fixed-point dot product to nonnegative |
| `EGSMath_VectorApplyReverseMatrix` | `0x80023220` | 136 | Calls the genuine inverse and SDK vector transform, then adds three current translation words with wrapping arithmetic |
| `EGSMath_MatrixInvert` | `0x80023450` | 184 | Calls canonical transpose, preserves ordered translation copies and wrapping negations, and applies the genuine SDK transform in place |
| `EGSFrameGetPosition` | `0x80025004` | 300 | Handles four observed frame/reference cases, preserves ordered output publication and in-place SDK application, then negates output Y modulo 32 bits |
| `EGSFrameTransformPoint` | `0x80025620` | 144 | Obtains the full matrix, applies the SDK transform, adds three current translation words modulo 32 bits, and returns the full provider result |
| `EGSFrameTransformVector` | `0x800256B0` | 88 | Obtains the rotation matrix, applies the SDK transform without translation adds, and returns the full provider result |
| `EGSMemInit` | `0x80025A88` | 44 | Initializes the observed heap boundary, current/end words, and end-of-memory word |
| `EGSMemRegisterVariableOverlayEnd` | `0x80025AB4` | 12 | Replaces the observed heap lower-bound word |
| `EGSMemMalloc` | `0x80025AD0` | 108 | Allocates downward on four-byte alignment; negative sizes skip clearing, positive sizes call BIOS `memset` |
| `EGSMemFree` | `0x80025B3C` | 12 | Restores the heap cursor to the supplied guest address |
| `EGSMemSetHeap` | `0x80025B48` | 12 | Independently called cursor setter, genuinely byte-identical to `EGSMemFree` |
| `EGSMemGetHeap` | `0x80025B54` | 12 | Returns the current heap guest address |
| `EGSListInit` | `0x80025B60` | 156 | Initializes the observed 880-node doubly linked free pool, clears values/count, and publishes its head |
| `EGSListFind` | `0x80025BFC` | 64 | Finds a linked list node by pointer or its leading word |
| `EGSListAdd` | `0x80025C3C` | 100 | Pops a free node, prepends it, and returns the reloaded list head |
| `EGSListAddToEnd` | `0x80025CA0` | 156 | Appends using a supplied tail or a next-link walk |
| `EGSListRemove` | `0x80025D3C` | 172 | Applies the observed guest-address checks, relinks neighbors, and returns the node to the free head |
| `EGSListFlush` | `0x80025DE8` | 88 | Saves each next link before removal and finally clears the head |
| `EGSMiscMemset` | `0x80025E40` | 68 | Expands one byte across a word and fills complete four-byte chunks |
| `EGSMiscBitCopy` | `0x80025E84` | 212 | Copies forward in alignment-selected 1/2/4-byte units, rounding a positive bit remainder up to a whole unit |
| `EGSDebugInit` | `0x80025F58` | 12 | Stores the input's low byte in the independently identified debug flag and returns zero |
| `EGSFileSearchCD` | `0x80025F64` | 248 | Searches the observed 20-entry fog directory before forwarding to the real SDK search |
| `FileCloseFog` | `0x8002605C` | 48 | Closes through the mapped fog file-pointer word when its separate header word is nonzero, then clears the header |
| `FindFreeFile` | `0x80026114` | 136 | Initializes five free markers once, claims the first free slot, or returns zero |
| `fileSetCdLocation` | `0x8002619C` | 152 | Retries the original CD-location/seek sequence up to ten times and surfaces failure through the error callback |
| `EGSFileOpen` | `0x80026234` | 400 | Preserves allocation, five search attempts, cleanup callbacks, descriptor copies, end-sector arithmetic, and seek status |
| `EGSFileGetBufferSize` | `0x800263C4` | 80 | Copies the raw size for a negative word at offset 8, otherwise rounds the unsigned size to 2 KiB with wrapping arithmetic |
| `EGSFileRead` | `0x80026414` | 404 | Preserves sector counts, pause status, ten read attempts, position updates, and original error handling |
| `EGSFileRewind` | `0x800265A8` | 132 | Checks the word at offset 8, conditionally pauses, copies the four-byte location, resets remaining size, and returns the seek status |
| `EGSFileClose` | `0x8002662C` | 128 | Conditionally pauses the matching stream, reloads and marks the slot free, then clears the caller's handle |
| `fileCallErrorCallback` | `0x800266AC` | 40 | Forwards the unchanged error word through a non-null mapped callback |
| `EGSHogOpen_Common` | `0x80026A60` | 288 | Reads/closes into a provided or allocated buffer and optionally publishes an allocated handle |
| `EGSHogOpenDirectoryOnly` | `0x80026B80` | 268 | Reads the signed directory extent and publishes its raw data address, retaining original error behavior |
| `EGSHogOpen` | `0x80026C8C` | 120 | Checks name/address sentinel/output, opens the file and invokes the real common helper |
| `EGSFileReadHogDirectory` | `0x8002723C` | 92 | Reads a sector and stamps its runtime start-sector/file-size trailer |
| `EGSHogGetIdByName` | `0x80026F4C` | 236 | Scans sequential zero-terminated names with signed count gates, returning the full index or -1 |
| `EGSHogGetBlockName` | `0x80027038` | 212 | Validates the signed index and returns the guest address of the indexed zero-terminated name |
| `EGSGeometry_GetDistancePoint2Plane` | `0x80027470` | 176 | Computes three signed fixed-point displacement/normal products and stores their wrapped sum |
| `EGSGeometry_VectorReflectAboutUnitNormal` | `0x80027520` | 248 | Subtracts normal components scaled by twice the fixed-point dot product |
| `EGSGeometry_VectorProjectOnPlane` | `0x80027E9C` | 244 | Subtracts normal components scaled by the fixed-point dot product |
| `SYSRelocInit` | `0x8002A050` | 68 | Visits 132 mandatory dispatch pointers and clears each observed word at +20 only when it equals one |
| `iSysCloseWindows` | `0x8002A300` | 56 | Forwards the full demo-window word unless it is -1, then stores -1 after removal |
| `SysChangeLevel` | `0x8002A338` | 436 | Clears the measured rectangle, loads level resources, then pushes or halts and always updates the continue word |
| `SysScriptEvent` | `0x8002A4EC` | 44 | Splits message word +12 into unsigned high/low halves for the genuine script-event call |
| `SysPostMessage` | `0x8002AC88` | 796 | Preserves optional preparers, synchronous dispatch and selective three-key duplicate suppression |
| `SysCopyMsgQueue` | `0x8002AFA4` | 300 | Snapshots the signed count once, copies seven-word messages in five priority passes, then publishes counts |
| `SysLoadTextureCacheOverlay` | `0x8002B354` | 132 | Clears an absent name or loads/copies a changed mutable cache name, ignoring loader status |
| `iSysFinallyPause` | `0x8002B698` | 240 | Preserves native camera flags, reloaded multiplayer selection, object-mode call and final state pop |
| `StallOverlayCallback` | `0x8002B788` | 16 | Sets the observed stall-loaded byte; identified by its genuine callback producer |
| `SysStall` | `0x8002B7F0` | 224 | Guards state9, reloads state for the native fade bypass and starts the original overlay sequence |
| `SysStallCheck` | `0x8002B8D0` | 176 | Advances the wrapping signed-halfword counter and preserves timeout/repeated-callback behavior |
| `RestoreIRMode` | `0x8002B980` | 40 | Forwards the original named camera-array address and full word3 to the actual infrared helper |
| `SysStatePush` | `0x8002BC44` | 60 | Increments/stores depth, writes the full new state to its indexed slot, then starts it in push mode |
| `SysStatePop` | `0x8002BC80` | 60 | Decrements/stores depth before loading the selected state, then starts it in pop mode |
| `SysSaveScreen` | `0x8002BCBC` | 56 | Pauses terrain, pushes state4 and forwards the unchanged word to the paired title-screen target |
| `SysReallyHalt` | `0x8002BD24` | 156 | Uses the cached halt byte to stop vibration/audio, optionally close windows, push state2 and initialize text |
| `SysHalt` | `0x8002BDC0` | 12 | Stores the input word's low byte as the halt state |
| `SysGetMovieStatus` | `0x8002BDCC` | 16 | Returns the observed unsigned status byte as a full zero-extended word |
| `SysStartLevel` | `0x8002BE3C` | 44 | Sets the level-ready byte before stopping the movie |
| `GameVelocityToMilesPerHour` | `0x8002D0E8` | 76 | Converts a fixed-point velocity through the observed integer scaling |
| `GetHighestSetState` | `0x8002D134` | 108 | Scans a possibly unaligned bitfield from the highest state index down |
| `LevelGetMenuHogHeader` | `0x8002E7FC` | 12 | Returns the full raw word from the independently bound menu-HOG-header slot |
| `LevelGetDeathLandDistance` | `0x8002E808` | 48 | Reads one signed halfword; returns full 1024 for 9, 2112 for 17, otherwise 704 |
| `GameSysFrameInit` | `0x8002CA78` | 8 | Returns immediately; no data access, call or frame setup |
| `SYSGameInit` | `0x8002C7CC` | 16 | Clears two independently observed halfwords; no array layout or original counter type inferred |
| `GameCameraSetCollision` | `0x80035858` | 8 | Sets the camera's collision-state byte |
| `GameCameraCurrentModeGetDefaultDistance` | `0x80036050` | 60 | Looks up the current camera mode's default distance |
| `GameCameraCurrentModeGetDefaultPitchAngle` | `0x8003608C` | 60 | Looks up the current camera mode's default pitch |
| `iGameCameraFindFirstFixedCamWithMatchingCameraMode` | `0x80036C40` | 64 | Finds a fixed camera with the requested mode |
| `iGameCameraFindFixedCamListEntry` | `0x80036C80` | 164 | Finds an entry by candidate address or matching mode and coordinates |
| `iGameCameraScriptedCamGetMidPoint` | `0x80037F00` | 144 | Averages signed 16-bit coordinate triples with division toward zero |
| `iGameCameraScriptedCamCollapsePathToSinglePoint` | `0x800384C0` | 76 | Copies the first path point into all later entries |
| `PhysicsGobjDampenRotation` | `0x80039B24` | 240 | Scales each summed rotation component by the negated damping coefficient, then updates three deltas |
| `BFSet` | `0x80041D04` | 60 | ORs bitfield words from source into destination |
| `BFCompEQ` | `0x80041D40` | 88 | Tests whether all masked bits are present across the bitfield |
| `BFCompNZ` | `0x80041D98` | 76 | Counts bitfield words with any masked bit set |
| `iCASRequest` | `0x80042CBC` | 56 | Enqueues a request when the queue has capacity |
| `ObjectSpecialLightDataInit` | `0x80044468` | 56 | Clears a word, fills 12 words with `-1`, and stores three parameters |
| `ObjectSoundBlockInit` | `0x80044FDC` | 40 | Clears one word and fills 12 subsequent words with `-1` |
| `iObjectRestorePosition` | `0x80046598` | 116 | Expands three saved signed halfwords and tests Y against the `-32768` sentinel |
| `ObjectHelicopterPartsCheck` | `0x80047CE0` | 36 | Returns true for part IDs 46 or 25 |
| `SniperModeHasCursor` | `0x8004AB40` | 48 | Tests nested mode value for 7 or 1 |
| `SniperModeHasZoomScope` | `0x8004AB70` | 28 | Tests nested mode value for 2 or 3 |
| `SniperModeHasScope` | `0x8004AB8C` | 56 | Tests nested mode value for 2, 3, or 6 |
| `JoystickDirInputDeactivate` | `0x80050180` | 28 | Writes the observed joystick input word and state byte |
| `JoystickIsDirInputDeactivated` | `0x8005019C` | 164 | Checks actual per-object state and the low byte of the existing turning helper |
| `JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall` | `0x80050240` | 140 | Combines observed input, action-state, and movement-flag conditions |
| `JoystickGobjIsStrafeKeyPressedAndInPureStrafe` | `0x800502CC` | 56 | Checks strafe key state and one of two movement modes |
| `JoystickGobjIsInFastWalkBack` | `0x800503B4` | 148 | Requires an eligible type-1 actor, a nonzero low-byte full-retreat result, and input byte `+0x211` other than 2 |
| `iJoystickGobjShouldAllowTurning` | `0x80050B90` | 248 | Rejects types 5/16 and the observed bit-29/41/40 combination, including unaligned flag pointers |
| `iJoystickUpdateLookState` | `0x80051738` | 20 | Clears the observed joystick look-state word |
| `SpriteInit` | `0x80056AF8` | 140 | Initializes the observed 44-byte sprite records |
| `iInterpColor` | `0x800576A8` | 216 | Interpolates three packed color bytes with a reflected phase, preserving the fourth byte |
| `WeaponNumAvailable` | `0x80062FF4` | 80 | Counts set bits in two weapon availability masks |
| `MovementGobjGetPivotPointHeightAboveLowestPoint` | `0x8006601C` | 28 | Applies a signed halfword height adjustment with a six-unit offset |
| `movementGobjIsStopMovingAndRotating` | `0x80066300` | 288 | Checks movement and rotation axes against stop thresholds |
| `iMovementInfoInitPathInfo` | `0x80066AEC` | 44 | Clears ten path-state words |
| `iMovementGobjUpdateMovement` | `0x8006852C` | 132 | Conditionally adds translation and rotation delta triples |
| `imovementGobjIsFrozen` | `0x800685B0` | 104 | Combines owner-state tests and the movement freeze flag |
| `MovementGobjRegisterCharacterFacing` | `0x8006969C` | 124 | Copies four direction words, then clears and normalizes a nonzero vertical component |
| `npcIsPosInThisDirection` | `0x80077C00` | 148 | Normalizes a horizontal displacement and returns its wrapped dot product with a direction |
| `NPCDeltaToPathPoint` | `0x8007C2B0` | 92 | Normalizes horizontal displacement to an indexed 12-byte path point |
| `NPCPathDeltaToAction` | `0x8007C30C` | 76 | Normalizes the horizontal object-to-target displacement through the observed GTE helper |
| `NPCUninitSlot` | `0x80086C2C` | 36 | Sets flag bits `0xF00`, clears two slot words |
| `npcForcePath` | `0x80087684` | 64 | Sets path flags and stores the selected path byte |
| `iDamageGetDir` | `0x80087D70` | 124 | Computes a direction vector from the source and an object position with inverted Y |
| `DamageSetDamagedCallback` | `0x80089298` | 16 | Exchanges the full input word with the independently bound damaged-callback word, returning its previous value |
| `DamageSetDestroyedCallback` | `0x800892A8` | 16 | Exchanges the full input word with the separate destroyed-callback word, returning its previous value |
| `SysSetMusicExciteLevel` | `0x8008E448` | 32 | Forwards the low argument byte to the independently matched SF2 clamp/store callee |
| `SysUpdateMusicExciteLevel` | `0x8008E468` | 84 | Compares the full excitation word and signed target, conditionally subtracts five, and narrows only at the setter |
| `CollisionGobjSetMode` | `0x8008F878` | 32 | Writes one mode byte through nested pointers |
| `CollisionGetHumanSphereCenter` | `0x8009C78C` | 56 | Copies a sphere center and adds height to its Y coordinate |
| `iAnimateFrameSaveOffLocalMatrix` | `0x800A0BD4` | 192 | Copies a 32-byte local matrix and reflects its rotation and translation Y components |
| `DataStreamCallback` | `0x800A3D1C` | 92 | Invokes completion, reloads context and publishes its tagged low byte |
| `InitStreamRequests` | `0x800A3B90` | 88 | Publishes the cache base and initializes thirty 36-byte slot markers/indices |
| `StreamRequest` | `0x800A3BE8` | 308 | Rejects duplicate destination/context, claims the first free slot and appends to the reselected list |
| `DataStream` | `0x800A3D78` | 64 | Queues the actual dispatcher callback and installs the guest completion |
| `StreamOverlay` | `0x800A3DB8` | 180 | Searches, rounds a file extent and queues a capacity-checked sector transfer |
| `StreamLock` | `0x800A3E6C` | 100 | Calls pause and returns one only when the selected list is empty and pause was clear |
| `StreamSynchronous` | `0x800A3ED0` | 104 | Drains the reselected list with two dispatcher calls per iteration |
| `OpenHogForStreaming` | `0x800A3F38` | 88 | Publishes the supplied directory and independently decoded start-sector globals |
| `StreamHogBlock` | `0x800A3F90` | 200 | Queues a named relative block with the original sentinel override and status ABI |
| `FlushStreamReqList` | `0x800A4058` | 104 | Removes each saved node and marks its captured request after removal |
| `FlushAllStreamRequests` | `0x800A40C0` | 76 | Sends the original CD command and flushes only the mode-selected list |
| `iStopCD` | `0x800A410C` | 72 | Issues blocking commands 14/8 and sync through the actual separate SDK APIs |
| `PauseTerrainStream` | `0x800A4A10` | 96 | Preserves the sentinel/current-node wait loop and pause-byte transition |
| `FlushStreamRequests` | `0x800A4A84` | 252 | Cancels full-context requests with the original protected-dispatch identity |
| `iMaybeTextUpdate` | `0x800A566C` | 172 | Tests wrapped unsigned ticks and low-byte pause state before queueing/posting the text update |
| `iPlaceString` | `0x800A5758` | 340 | Aligns each monotonic-X glyph line using right/center/left flags and signed halfword positions |
| `iMoveString` | `0x800A5930` | 124 | Places the first string, then translates linked glyph Y or writes the empty string's first glyph |
| `TextInitialize` | `0x800A59AC` | 336 | Optionally creates the text camera, resets window/string caches and initializes the existing sprite cache |
| `TextAddWindow` | `0x800A5B48` | 416 | Reuses matching geometry and expires strings, or initializes the first free window without clearing its list |
| `iTextRemoveWindow` | `0x800A5CE8` | 128 | Marks a window's strings for removal, retaining its upper-bound-only pointer guard |
| `TextRemoveWindow` | `0x800A5D68` | 100 | Updates text even for an invalid index, then returns the low-byte removal status |
| `TextRemoveWindowNow` | `0x800A5DCC` | 188 | Deletes strings with post-callback head reloads and conditionally deletes the background |
| `TextSetWindowJustification` | `0x800A5E88` | 172 | Changes the two alignment bits for full signed modes -1, 0 and 1 |
| `TextSetWindowMini` | `0x800A5F34` | 92 | Sets or clears the mini bit from the input word's low byte |
| `TextSetWindowColor` | `0x800A5F90` | 68 | Stores three low-byte color components |
| `TextSetWindowBackground` | `0x800A5FD4` | 152 | Returns the old background, initializes the new flat packet and stamps its command halfword |
| `Textstrlen` | `0x800A6238` | 88 | Counts non-space, non-tab, non-newline, non-carriage-return bytes |
| `iTextAnimateStringOff` | `0x800A8444` | 116 | Reduces three sprite bytes across each text animation node |
| `iUseUpdateStringData` | `0x800AA4F8` | 156 | Removes one parallel-array entry and fills the new-count slot with sentinels |
| `PickupSetDataIDs` | `0x800AB584` | 24 | Splits low six packed bits and bit 6 into separate halfwords |
| `iPickupUpdateData` | `0x800AC048` | 168 | Shifts parallel-array entries through the old-count sentinel, then resets that slot |
| `IsWideDoor` | `0x800AC6B4` | 84 | Tests either observed door span against 225 |
| `SaveVerifyData` | `0x800AE02C` | 88 | Verifies trailing XOR and modular-sum checksums for 3,294 payload words |
| `iCollisionAugmentBox` | `0x800B3F60` | 160 | Extends lower bounds by negative deltas and upper bounds by positive deltas |
| `CollisionClearFakeFaces` | `0x800B8E8C` | 152 | Unlinks recorded fake faces from a face list, then clears their count |
| `iBonesModGetSkeletonState` | `0x800C06FC` | 88 | Selects the highest enabled skeleton state among six inputs |
| `GetTPage` | `0x800F4860` | 60 | Packs texture page mode and position bits; excludes trailing padding nop |
| `TransposeMatrix` | `0x800F6364` | 64 | Transposes nine halfwords through the observed packed-word and halfword writes |
| `CdIntToPos` | `0x800F8268` | 260 | Converts a signed sector count plus 150 to three BCD position bytes |
| `CdPosToInt` | `0x800F836C` | 128 | Decodes three BCD position bytes and subtracts 150 |
| `snd_GetDopplerPitchMod` | `0x800F8744` | 56 | Scales a signed pitch value through the observed integer ratio |
| `snd_SetGlobalExcite` | `0x800F9210` | 40 | Clamps the full signed argument to 0..127 and stores the complete word |
| `snd_GetGlobalExcite` | `0x800F9238` | 12 | Reads the complete excitation word, not SF1's unsigned low-byte API |
| `snd_GetXAPos` | `0x800F9A88` | 12 | Returns the full observed XA-query word without normalization or an inferred unit |
| `snd_CDPosToLong` | `0x800F9A94` | 128 | Separately mapped sound copy of the BCD-position decoder |
| `snd_CDLongToPos` | `0x800F9B14` | 216 | Converts an unsigned sector count plus 150 to three BCD position bytes |
| `snd_InitLoader` | `0x800FC124` | 24 | Clears the independently named transfer state, callback and bank/MIDI list heads |
| `snd_IsCurrentTransferComplete` | `0x800FC268` | 12 | Returns one exactly when the full existing transfer-state word is zero, otherwise zero |
| `snd_FindMIDIBlock` | `0x800FC910` | 56 | Returns the first linked MIDI node with a matching full-word ID, or zero |
| `snd_InitVoiceAllocator` | `0x800FCDE0` | 72 | Clears three observed SDK words, word zero at 24 reverse-indexed positions of stride 72, then five more SDK words |
| `snd_GetVoiceStatusPtr` | `0x800FD584` | 28 | Returns the full SDK channel-base address plus the full input times 72, modulo 32 bits, without dereferencing or checking the index |
| `ReadVarLen` | `0x800FE4B0` | 72 | Reads a MIDI-style variable-length integer and reports bytes consumed |
| `snd_ResetControllers` | `0x800FEAA4` | 64 | Resets sixteen sound controller entries to default values |
| `SetDrawMove` | `0x80100200` | 96 | Builds the observed move packet, preserving its leading three bytes and still writing all command words for zero extents |
| `TransMatrix` | `0x80100D70` | 36 | Copies three translation words to matrix offsets 20, 24, and 28, then returns the matrix |
| `snd_GetTick` | `0x80104D30` | 12 | Returns the full mutable sound-counter word without normalization or a time-unit assumption |

These 199 routines add **22,040 exact main-code bytes**. With the SF1- and SF3-derived
batches, the verified SF2 total is **28,616 main bytes** and **52 `INIT.OVL` bytes**.
The complete `EGSDisplayInit` body matches the January prototype and both
retail discs. The January map names its three data fields; the C uses their
observed halfword accesses and 20-byte table stride. Those views do not claim
complete original declarations or the runtime meaning of the two render calls.
`EGSDisplayAddMovie` has one complete 44-byte match in the January prototype and
each retail disc. The January map names it twice, and its following 24 bytes are
the already matched `EGSDisplayDeleteMovie`. The C matches all three inputs.
The halfword at offset 6 is the minimum observed view, not a complete original
movie type or a claim about callers.
The three display list add wrappers each have one complete 52-byte hit in the
January prototype and both retail discs. Each calls the already matched
`EGSListAdd`; the verified C reproduces all three bodies in all three inputs.
Their field offsets are observed minimum views, not complete object layouts.
The three adjacent removal wrappers each have one complete 72-byte hit in the
January prototype and both retail discs. Each calls the already matched
`EGSListRemove` and clears its saved node handle only when a nonzero handle
was present. The independently authored C matches all three builds.
The partial C structure names describe observed offsets; they are not claims
about the original declarations or complete layouts. Exact function bytes
validate the PS1 build, not the entire game or a playable executable.

The round-22 packet builders retain the January 17 `SYPHON.MAP` names
at prototype addresses `0x800128F4`, `0x80012984`, and `0x80012B98`.
Their complete intervals match both retail executables, including the
return delay slots. `Poly3FT` and `Poly4F` are retail direct-call targets;
`Poly4G` has no in-scope direct caller in the current inventory, so no
caller or runtime-use claim is made for it. Parameter names describe
observed packet fields, not recovered original variable symbols.

Round 23 adds `EGSDisplayBuildPoly4FTrans` (prototype `0x800129C0`) and
`NPCPathDeltaToAction` (prototype `0x8007B0E0`). The latter calls
`GTEMath_VectorNormal` at `0x80010B14`, matching the prototype symbol and
call target. That callee's 304-byte body differs only in its lookup-table
reference: prototype `_nrm_dat` at `0x800BC288` moves to retail `0x800BE254`,
with all 384 table bytes unchanged. The callee and table are attribution
evidence, not additional recovered C or matched-code credit.

Round 24 adds `NPCDeltaToPathPoint` (prototype `0x8007B084`) and
`iMovementGobjUpdateMovement` (prototype `0x80067CB4`), both exact through
their prototype and retail intervals. The path helper uses the same
symbol-attributed GTE callee as `NPCPathDeltaToAction`; its point stride
and coordinate widths describe observed accesses, not a complete path type.

Round 26 adds `iGameCameraScriptedCamGetMidPoint`, retaining its prototype
name at `0x8003809C`. All 144 mapped bytes equal the retail interval.
The C uses signed 32-bit sums and division before the observed halfword
stores, preserving negative odd-coordinate rounding rather than replacing
division with an arithmetic shift.

Round 28 adds `iObjectRestorePosition` (prototype `0x80046054`),
`imovementGobjIsFrozen` (`0x80067D38`), and
`MovementGobjRegisterCharacterFacing` (`0x80068DC4`). All three complete
named intervals equal the uniquely located retail bodies, and all 344 bytes
independently compile exactly on both discs. The position routine uses the
pinned `gcc-2.7.2-psx` variant and zero-instruction constraints to preserve
the signed stack reloads; the other two use the default CDK variant.
All three entries are retail direct-call targets.
Facing registration calls the same verified `GTEMath_VectorNormal` target
as the NPC helpers, without adding the callee to matched-code credit.

Round 30 originally byte-credited eight short routines, totaling 156 bytes,
outside the original 32-byte-minimum candidate inventory. Round 71 corrects
one semantic identity: the 12 bytes at `0x80019840` are the animation-finished
callback setter, not the infrared-model setter. Equal encoded GP offsets
across different layouts did not establish the same data owner. That old
12-byte credit is retained once under its correct name; the other seven
source bodies are unchanged. The true model setter is separately proven
and adds only 12 new bytes in round 71, as detailed below.

Round 32 adds `iCollisionAugmentBox` (prototype `0x800B23DC`) and
`CollisionClearFakeFaces` (`0x800B6FE4`). Their complete 160- and 152-byte
mapped intervals each have one aligned retail hit and an in-scope direct
caller (`0x800B70A8` and `0x800A9AFC`, respectively). Both authored C bodies
independently match both discs. Box augmentation preserves 32-bit modular
addition, the untouched word between lower and upper triples, and every
reload/store. Zero-instruction operand constraints retain its branchless
masks under the CDK compiler; no target instructions are embedded.
Fake-face removal uses the PSX compiler and a preincrement loop condition
to retain the observed count reload and counter ordering. Its 48-byte
record stride and next-link offset four are observed accesses, not a
claim about complete face layouts.

Round 33 adds the camera-list lookup, long strafe predicate, and two matrix
helpers in `core_round33.c`. All four have unique aligned prototype/retail
matches and in-scope direct callers; their C independently matches both
discs. The camera and strafe routines use the PSX compiler; the matrix
routines use CDK. The camera comparison retains the observed materialized
equality and branch-delay copies with zero-instruction constraints.
The strafe predicate observes input-owner offset `0xDC`, not SF3's `0xF4`.

The matrix code preserves the original read/write ordering, including
overlapping storage and the packed stores in `TransposeMatrix`. Its
halfword/word views describe only observed memory, not complete SDK type
declarations. `TransMatrix` ends at exclusive address `0x80100D94`, after
its return delay slot; the following 12 zero alignment bytes before the next mapped
entry are excluded from authored-C credit. Its complete 48-byte prototype
interval still equals retail, but only the 36-byte function is counted.

Round 34 adds five routines from `core_round34.c`, totaling 880 bytes.
Both CD-position encoders retain their distinct signed/unsigned division
and modulo semantics and the observed modular addition of 150. The four
conversion functions use plain C with the default CDK compiler.
`CdPosToInt`'s 140-byte mapped interval includes 12 trailing zero padding
bytes; its complete 128-byte body is counted without that padding.

The same decoder body also occurs at `0x800F9A94`. This is a genuine second
entry, not a suffix hit: January names it `snd_CDPosToLong` at `0x800F79F4`,
immediately before the independently unique `snd_CDLongToPos` interval,
and retail directly calls it from `0x8008CB70` and `0x8008CC10`.
The SDK copy likewise follows the uniquely matched `CdIntToPos` interval.
The two decoder definitions therefore intentionally compile to the same
128-byte hash at distinct verified entries; no uniqueness claim is made
for their shared body.

The NPC routine calls the same independently attributed
`GTEMath_VectorNormal` as earlier NPC helpers. That callee reads and writes
only the three supplied vector words; it is still not recovered-C credit.
A zero-instruction memory constraint preserves the intermediate Y-delta
write before zeroing it. Widened signed products and unsigned accumulation
retain the observed low-word dot product without signed-overflow assumptions.
All five routines independently match both actual retail executables.

Round 35 adds four routines from `core_round35.c`, totaling 780 bytes.
Their complete January mapped intervals each have one aligned exact retail
hit and direct retail callers. All four C bodies independently match both
actual retail executables with the CDK compiler.

Rotation damping preserves all six reads of the movement pointer at object
offset `0x0C`, the two local triples, and modular sums and negation. Its
three direct calls bind `EGSMathFIXMul` to the independently inspected
`0x80010654` entry. That signed fixed-point callee rounds negative products
toward zero; it remains external, not recovered-C credit.

Color interpolation preserves signed division/remainder, alternating
reflected phases, wrapped low-word products and sums, the unchanged fourth
color byte, and the original signed 32-bit stack-address comparison.
Widened products and zero-instruction constraints retain the retail
HI/LO sequencing without C signed-multiplication overflow. The existing
`--expand-div` assembler option preserves both divide-by-zero and signed
division-overflow checks.

The two removal helpers deliberately differ: string data decrements its
count before choosing the loop limit and sentinel slot, whereas pickup data
retains the old count for both. The latter copies the old-count sentinel
into the preceding slot before resetting the old-count slot. Neither
routine gains new bounds checks or an inferred full structure layout.
Separate source/destination indices preserve the observed parallel-array
traversals. Empty operand constraints retain the distinct sentinel
materializations and old-count copy; no target opcodes are embedded.

Round 36 adds two core routines from `core_round36.c`, totaling 264 bytes.
Both full January intervals uniquely locate the retail bodies, and direct
callers corroborate their entries. `SaveVerifyData` accumulates a modular
32-bit sum and XOR over 3,294 words, then compares the trailing XOR and sum
words. It does not read the sum word when the XOR check fails.
The geometry helper subtracts the plane origin from the point, calls the
same externally attributed `EGSMathFIXMul` for three normal components,
stores their modular sum, and returns zero. An empty operand constraint
keeps the first two products distinct through the third call.
Both compile exactly on both discs with CDK. The separately imported
208-byte point-sector query is documented in [shared code](SHARED_CODE.md).

Round 37 adds three routines from `core_round37.c`, totaling 684 bytes.
Each complete January interval has one aligned exact retail hit.
Projection has direct callers at `0x80054EA0` and `0x80054EC0`; matrix save
has direct callers at `0x800A1350`, `0x800A1374`, and `0x800A1398`.
Reflection immediately follows the verified point-to-plane body in both
the January map and retail. No in-scope direct caller was found for it,
so no caller or runtime-use claim is made.

Both vector helpers call the externally attributed `EGSMathFIXMul` six
times. They preserve the original modular dot sum, stack coefficient
reloads, and component load/store ordering. Reflection doubles the
coefficient with a wrapping shift for each scaling call. Empty operand
constraints retain the original value lifetimes and scheduling; they
emit no instructions. Matrix save copies the matrix referenced at frame offset
`0x20` through two 16-byte chunks, negates rotation halfwords 1/3/5/7
and translation Y, and preserves the observed identity stores and
padding halfword. All three compile exactly on both discs with CDK.

Round 38 adds `EGSMath_VectorGetModulusAndNormalize` from `core_round38.c`.
Its full 160-byte January interval uniquely locates the retail body;
five direct retail callers corroborate the entry. It copies all four
input words before calling externally attributed `GTEMath_VectorNormal`,
then calls `EGSMathFIXMul` for three original/normalized component pairs.
The modular sum is retained in the observed local stack slot and returned
only when signed-positive, otherwise zero. Empty product-lifetime
constraints and the retained stack store reproduce all bytes with CDK
on both discs. Neither external callee gains recovered-C credit.
The separate 24-byte table-hook import is documented in
[shared code](SHARED_CODE.md).

Round 39 adds `iJoystickGobjShouldAllowTurning` from `core_round39.c`.
Its full 248-byte January interval uniquely matches retail, with direct
callers at `0x800501F8` and `0x80054724`. It rejects initial type 5,
then rejects bit 29 set with both bits 41 and 40 clear. The remaining
path reloads object offset `0x10` and rejects type 16. The shared
single-evaluation `SF_BITFIELD_TEST` macro reuses the established
unaligned-pointer adjustment from `GetHighestSetState`: align the address
down and add its byte displacement to the bit index. It does not infer a
full flag structure. Empty comparison/result constraints preserve the
original register lifetimes and common return without emitting code.
CDK reproduces every byte on both discs. Two separately named retreat
imports are documented in [shared code](SHARED_CODE.md).

Round 40 adds `JoystickGobjIsInFastWalkBack` from `core_round40.c`.
Its complete 148-byte January interval at `0x8004FBFC` uniquely locates
retail `0x800503B4`, with direct callers at `0x8005064C` and `0x8005074C`.
Only the two eligible-object data immediates and the call to the already
recovered full-retreat routine differ from January. It retains the
observed type-1 check, explicitly tests the low byte of that call's result,
and follows object `+0x20`, owner `+0xDC`, then input byte `+0x211`.
That final byte must differ from 2. Narrow empty call-result, comparison,
and return constraints preserve the original lifetimes and delay slots;
they emit no instructions. CDK independently matches both actual discs.
Two small SF1-derived memory/terrain helpers and the credited SF3
scheduling adaptation are documented in [shared code](SHARED_CODE.md).

Round 41 adds six independently authored memory routines from
`core_round41.c`, totaling 200 bytes. SF3's inspection-only module landmarks
prompted the comparison; no SF3 C or data bindings were imported.
SF3 concurrently published four corresponding routines in `5a205c5`;
that separate proof is not an SF2 match claim. Every complete body here
was reconstructed from actual SF2 retail and independently matched both
discs with CDK and real `-G8` assembly.

The January map names `gStaticChunk`, `gStaticChunkCurrent`,
`gStaticChunkEnd`, and `gEndOfMemory` at `0x8011CCC8` through `0x8011CCD4`.
Actual retail GP accesses independently bind them at `0x8011EE28`
through `0x8011EE34`, with their own GP offsets `0x1C4` through `0x1D0`.
Initialization's observed boundary is `0x80158878`; its January role is
shared by `_SN_OVL_title_orgend` and `_title_orgend` at `0x801599A0`.
The incomplete external byte-array alias is address-only and does not
infer a retail symbol name or array allocation. Narrow empty constraints
retain the original wrapped span subtraction/addition and ordered four
word stores without emitting instructions.

January's register-overlay and free routines each span 72 bytes with
assertions; their retail bodies are distinct 12-byte store-only variants.
Its 144-byte allocator also differs semantically from retail, not merely
by assertion removal. The 108-byte retail C preserves zero-size failure
without changing the cursor, unsigned magnitude calculation for negative
inputs including `INT32_MIN`, downward four-byte alignment, and clearing
only the requested byte count for positive sizes. Negative sizes skip
that clear. Separate preallocation/returned-address lifetimes reproduce
the original register allocation without an extra constraint.
The actual call at `0x80025B1C` binds `memset` at `0x800F4190`: January's
named `0x800F20B0` entry has the same 12-byte BIOS `0xA0`/`0x2B` thunk and
four padding bytes. Neither that thunk nor the BIOS implementation gains
recovered-C credit.

`EGSMemFree` and `EGSMemSetHeap` genuinely share the same 12 bytes at two
distinct direct-call entries; neither receives a false uniqueness claim.
A unique 48-byte relocation-normalized `EGSHogOpen_Common` call context
pairs January `0x80026B8C` with retail `0x80026B44`, distinguishing Free.
SetHeap is corroborated by the separate `SysChangeLevel` and
`iSysStartState` call pairs and the unique 180-byte relocated
SetHeap/GetHeap/list-init neighborhood. Its following 156-byte
`EGSListInit` is comparison evidence for that round; Round 42 independently
promotes its C without counting the neighborhood twice.

Round 42 adds three independently reconstructed bodies from
`core_round42.c`, totaling 208 bytes. Each complete retail interval is
unique and independently compiles exactly against both actual discs.
`EGSListInit` uses the existing PSX compiler profile and real `-G8`
assembly to retain the original offset-based loop. Its complete
156-byte January interval differs only by data/GP relocations and
two internal jumps. Actual instructions establish `tempList` at
`0x801236B4`, head word `listCache` at `0x8011EE38`, and the halfword
`listCount` reset at `0x8011EE3C`. The bounded node view has value,
previous, and next words at offsets 0, 4, and 8. The observed 10,560-byte
loop initializes exactly 880 nodes, with null first-previous and
last-next links, zero values, and the published pool head. The existing
list finder independently agrees on the value and next offsets.
No original allocation type or scalar signedness is inferred.

The excitation pair follows SF1's `cf2d4cd` source lead but is not an SF1
C import. January explicitly names `snd_SetGlobalExcite` and
`snd_GetGlobalExcite` at `0x800F7170` and `0x800F7198`; their full
52-byte pair uniquely locates retail `0x800F9210` and `0x800F9238`
after only the two actual GP load/store relocations. Three setter
callers and one return-consuming getter caller corroborate those entries.
SF2 clamps the entire signed argument to 0..127 and uses a store-only
setter reconstruction; SF1 instead clamps a low-byte argument and
returns its value. SF2's getter performs a full word load, not SF1's
unsigned byte load. Actual retail binds the shared word at `0x8011F394`
(GP `+0x730`), versus January `0x8011D240` (GP `+0x774`).
The scalar name is an analysis alias, not a recovered global symbol.
Both CDK C bodies use real `-G8` assembly; the setter's empty memory
barrier retains the store before the empty return delay slot.
SF3 independently published its own corresponding API variant in
`706b3b3`; no SF3 C or binding was copied here.

Round 43 independently reconstructs four adjacent list operations, totaling
516 bytes. The complete January intervals at `0x80025A20`, `0x80025A84`,
`0x80025B20`, and `0x80025BCC` uniquely locate the retail entries above.
All opcode/register/control-flow differences are the recorded GP immediates,
two internal jumps, and Flush's call to the independently matched remover.
All four C bodies match both actual retail discs, with no emitted assembly
or tool changes. The first three use CDK; Flush uses the existing PSX profile.
`core_round43.c` and `list_flush.c` are separate so the existing single-body
extractor can distinguish the remover's definition from its caller.

The shared free-head and count bindings are independently consistent with
Round 42's initializer. `LHU`/`SH` establish the observed unsigned
halfword counter view: increments and decrements retain modulo-65536
wrapping. Add and AddToEnd preserve their unconditional write to the new
free head's previous link, and return a reloaded list head rather than
substituting the allocated node. AddToEnd accepts a supplied tail for a
nonempty list; only a null tail triggers traversal.

Remove first checks the node and list head, then requires high byte `0x80`,
low 24 bits above `0xFFFF`, an address no greater than `0x801FF000`, and
four-byte alignment. These are not pool-ownership or list-membership checks.
It preserves the successor's reload of the removed node's previous link,
the unconditional old-free-head update, and the counter decrement. Flush
saves each next link before the remover can overwrite it; it does not
silently replace that walk with repeated removal of the current head.

Explicit assembler flags `-G8 --dont-force-G0` let the existing extern-aware
adapter recognize small-data stores while scheduling load delays. Merely
allowing GNU as's default G8 leaves the adapter at G0 and misses the
load-to-store delay nop in both insertion bodies. The explicit supported
profile reproduces those instructions without a source nop, opcode emission,
or assembler modification. Full hashes, relocations, and direct JAL sites
are recorded in the core manifest.

Round 44 adds three complete bodies from `core_round44.c`, totaling 328
bytes and independently exact on both retail discs. The complete named
January `EGSMiscBitCopy` interval at `0x80025D48` uniquely matches retail
`0x80025E84` after its five internal J26 relocations. Its address delta
is different from the earlier list routines; no missing prototype
routine is credited by adjacency. The existing PSX compiler profile
retains the original alignment-selection branches; CDK produced 208
rather than 212 bytes. The two actual callers are `0x800AD934` and
`0x800ADB48`.

BitCopy ORs the source and destination addresses to choose byte,
halfword, or word accesses. Each forward iteration copies an entire
selected unit and subtracts 8, 16, or 32 from the signed bit count.
Nonpositive counts perform no data access; positive remainders are
rounded up to a whole unit. It is not replaced with an exact-bit-tail
copy or an overlap-safe library routine.

SF1's `c62bcad` wrapper source lead identifies distinct SF2 core
variants, not unchanged C imports. January names the complete 32/84-byte
music wrappers at `0x8008C978` and `0x8008C998`; retail's unique full
intervals differ only at calls to the independently matched SF2 getter
and setter. The standalone wrapper forwards a low-byte argument; its
actual caller at `0x8002C11C` immediately overwrites V0. The updater
consumes the full word getter, not SF1's unsigned-byte getter. It uses
signed comparisons, subtracts five when the target is lower, compares
again, and narrows only before the real setter. The C subtraction
explicitly preserves 32-bit wrapping, even for an arbitrary stored
word. Both CDK reconstructions use the SF2 store-only callee view
without inferring an original return declaration or SF1's returned-value
contract. The updater's actual direct caller is `0x8008E804`.

The separately named 12-byte `EGSDebugInit` interval was located at
`0x80025F58`, with actual callers and byte storage `gDebugFlag` at
`0x8011EE3E` (January `0x8011CCDE`). It remains unpromoted because the
existing external-symbol guard requires four-byte alignment. No
combined object, shifted alias, guard bypass, or debug-helper C credit
is introduced. No complete normalized `EGSMiscBitNumSet` hit was found;
this is not proof that a different retail implementation is absent.

Round 45 independently reconstructs two file helpers from
`core_round45.c`, totaling 128 bytes and exact against both actual discs.
January names `FileCloseFog` at `0x80026008` and
`EGSFileGetBufferSize` at `0x80026394`. Complete unique retail intervals,
actual callers, and only the recorded data/call/internal-jump relocations
corroborate both. Both natural C bodies use the default CDK profile;
the fog helper retains the existing backend G8 flag.

The fog globals are separate mapped guest-address words:
`gFogFilePtr` at retail `0x8011EE64` and `gFogHeader` at `0x8011EE68`,
versus January `0x8011CD04` and `0x8011CD08`. No combined object is
invented. A nonzero header triggers `EGSFileClose(&gFogFilePtr)`;
the header is then cleared even if that call returns an error.
The complete 128-byte mapped callee at retail `0x8002662C` is independently
grounded against January `0x800265FC` with its actual GP/J26 changes,
but receives no C credit in that round; Round 46 independently promotes it.

The size helper returns one without writing for a null input or output.
It reads the signed word at offset 8 and the unsigned size at
offset 4. A negative word copies the raw size; otherwise wrapping
addition of 2047 followed by logical right/left shifts by 11 rounds it
to the observed 2 KiB boundary. Success returns zero. This preserves
overflow behavior rather than substituting an unbounded-size ceiling.
The file views are observed offsets, not original type declarations.

The accompanying 64-byte sniper helper is an unchanged SF3 source
transfer, not part of this core subtotal; see the shared-code batch.

Round 46 adds two complete file-state bodies from `core_round46.c`,
totaling 264 bytes and independently exact on both actual discs.
`EGSFileClose` promotes Round 45's separately grounded 128-byte callee;
its descriptive binding record receives no extra matching bytes.
Actual GP loads establish `gIsStreamingFlag` at `0x8011EE50` and
`gStreamFilePointer` at `0x8011EE4C`, versus January `0x8011CCF0`
and `0x8011CCEC`. The natural CDK C returns one for a null root
or handle. It calls the actual pause entry with argument one only
when the byte flag equals one and the handle matches the stream.
The subsequent handle reload is preserved: a callback may change
it. Only slot offset 4 receives `0xCACACACA`, then the caller's
handle is cleared and success zero is returned.

The pause entry at `0x80026910` is bound against named January
`0x80026924` and the actual 96-byte entry prefix with only decoded
GP/call relocations. That is not a complete-function equality claim
and grants no pause-helper C credit.

`FindFreeFile` has a unique complete 136-byte retail interval at
`0x80026114`, named January `0x800260E4`, and actual caller
`0x80026284`. The observed `gFileArray` view is five 20-byte slots
at `0x80125FF4`, versus January `0x801239E4`. Its anonymous
one-time byte is independently decoded at `0x8011EE6C`, versus
January `0x8011CD0C`; the C name is an analysis alias. A zero flag
sets it and initializes only the five offset-4 markers in descending
byte-offset order. The subsequent ascending scan claims the first
`0xCACACACA` marker by clearing just that word, or returns zero.
Other slot words are not initialized or cleared speculatively.

The existing PSX compiler profile retains this byte-offset induction.
A single empty tied-marker constraint preserves the constant-load
order before the loop counter initialization. It emits no instructions,
uses no fixed registers, and does not change any tool. The bounded
five-word slot view describes the measured stride, not an original
structure declaration.

Round 47 adds three complete file-module bodies, 324 bytes, exact on
both actual discs. All three are natural C: the existing PSX profile
matches `fileSetCdLocation` and `EGSFileRewind`, while the default CDK
profile matches `fileCallErrorCallback`. No inline assembly or constraints
are used in this round.

The 152-byte location helper has the original status-first condition
`while (!status && attempt++ < 10)`. It retries command 2 with file
offset 12 and a null result pointer, and issues command 21 with null
arguments only when the first call returned exactly one. Any nonzero
final status returns success zero; ten unsuccessful attempts call
the actual error dispatcher with 37 and return 37. Reordering the
short-circuit operands or rewriting this as an unconditional loop
with a break changes the old compiler's control flow and does not
reproduce the executable.

The external SDK `CdControl` binding at `0x800F5DB0` is independently
grounded against the complete named January 316-byte body at
`0x800F3CD0`: six data-address and three call relocations are the
only differences. That reference evidence receives no C-match bytes.

The 132-byte rewind body at `0x800265A8`, January `0x80026578`,
returns one for null and four for a negative word at offset 8.
A streaming byte exactly one invokes pause with zero, without the
stream-handle equality test used by close. It then copies exactly four
alignment-one bytes from offset 0 to 12, producing the observed
LWL/LWR and SWL/SWR pairs, copies size offset 4 to offset 16,
and propagates the actual location helper's status.

The 40-byte dispatcher at `0x800266AC`, January `0x8002667C`,
loads the separately named `gFileErrorCallback` at `0x8011EE60`,
versus January `0x8011CD00`. A null pointer does nothing; otherwise
the full error argument is forwarded without byte narrowing.
Its six actual direct callers and both other complete entry/caller
proofs are recorded in the manifest. The bounded location byte-view
and callback call-view do not claim original structure or return types.

Round 48 reconstructs the complete 404-byte `EGSFileRead` at
`0x80026414`, named January `0x800263E4`, independently exact on both
actual discs. Seven direct callers and all thirteen prototype
relocations are recorded, including five own-function jumps whose
relative destinations are preserved rather than blindly masked.

The original invalid-input path stores zero through the output pointer
even when that pointer is null. This deliberate preservation of observed
guest-memory behavior is not a repaired or host-safe API. A nonnegative
word at offset 8 also requires at least 2048 requested bytes. End of file returns
success with zero bytes. A streaming byte exactly one invokes pause zero;
the actual full-word return test and error propagation establish the
minimum word-status call-view, replacing the earlier unused-return view.

The request is floored to whole sectors. Remaining bytes cap the reported
count and determine a rounded-up sector count when smaller. The original
status-first loop attempts at most ten command-2 operations. It ignores
the immediate `CdRead` result, passes mode 128, and treats
`CdReadSync(0, 0) != -1` as success, not an invented zero-only predicate.
Success advances the location and subtracts reported bytes; failure
zeroes the count, calls the existing dispatcher with 36, and returns 36.

Complete named SDK `CdRead` and `CdReadSync` binding intervals are
independently checked with only decoded data/call/own-jump relocations,
but receive no C-match bytes. Round 34's already confirmed CD-position
helpers and Round 47's dispatcher are reused without new credit.
The existing PSX compiler reproduces the C with one v0-bound final
result and empty tied-result constraint retaining the common-return
block. That constraint emits no instructions.

Round 49 adds the complete 400-byte `EGSFileOpen` at `0x80026234`,
January `0x80026204`, exact on both actual discs under the existing
PSX profile. This is natural C with a common final result, no inline
assembly or constraints. The entry is unique, with nine actual direct
callers and twelve individually decoded data/call/own-jump relocations.

Null name or output root returns one without modifying the output.
The exact-one streaming test propagates a full pause-zero error before
allocation. Allocation writes the actual slot or zero and returns three
when exhausted. The status-first search loop tries up to five times.
A missing entry or zero size marks only the slot's free word, clears
the caller's handle before notification, and dispatches/returns five
or four respectively.

The measured 24-byte local descriptor has four alignment-one location
bytes, a size word, and a 16-byte untyped tail. Only search-return
nullness is used; subsequent fields come from this supplied descriptor.
Both location copies, size, remaining bytes, and unsigned wraparound
sector arithmetic are preserved. In particular, slot offset 8 is
initialized to position plus rounded-up sectors minus one: a computed
end-sector value, not an inferred kind/type enum. Earlier tentative
kind wording is corrected without changing any previously matched C.
The final seek status is returned without freeing a handle on seek
failure, preserving the original ownership behavior.

The separately named 248-byte search callee at `0x80025F64`, January
`0x80025F10`, is grounded with its complete interval, three decoded
`gFogHeader` GP accesses, six calls, and two relative own-jumps.
It remains external binding evidence, not reconstructed C or additional
matched bytes. Other promoted helpers are reused without new credit.

Round 50 follows SF1's pinned `5227ab2` source lead but independently
reconstructs the different 164-byte SF2 `JoystickIsDirInputDeactivated`
at `0x8005019C`, named January `0x8004F9E4`. The complete prototype
differs only by its call at offset `0x5C` to the already confirmed
248-byte turning helper. The full retail body is unique and the
natural CDK C is exact on both actual discs without assembly or constraints.

Unlike SF1's 104-byte no-argument/global-state body, SF2 accepts an
object and loads its owner at offset `0x20`, then the input pointer
at owner offset `0xDC`. The exact predicate checks a nonzero full
word at input `0x1FC`, an unsigned byte exactly one at `0x200`,
the full mode word at offset 8 equal to 5 or 7, a zero unsigned
low byte from the real turning helper, or a byte exactly one at
`0x14`. That final byte is read after the call through the retained
input pointer. No global-layout, original enum, or return-bool type
is inferred.

The pinned SF1 common-result source form is credited as the lead,
not counted as unchanged imported C or a shared ABI. All three
actual SF2 callers mask the result with `0xFF` before branching.
The existing turning C receives no additional bytes.

Round 51 independently confirms SF3's pinned `ee14984` Hog block and
size C against the complete named SF2 intervals on both actual discs.
These 216 bytes are attributed shared-source imports, not additional
core reconstructions. The existing 36-byte count getter stays separately
credited once. The minimum header view now covers the observed offset
table and data offsets, while leaving its word at `0x0C` unknown.
See [the SF3 check](SF3_CHECKS.md) for the full-body relocation proof
and deliberately different output-pointer checks.

Round 52 independently reconstructs the complete 248-byte
`EGSFileSearchCD` at `0x80025F64`, named January `0x80025F10`.
Natural PSX C matches both actual discs without assembly or constraints.
The full unique interval has exactly three independently decoded accesses
to the existing `gFogHeader` word, six callee relocations and two own
J26 instructions with the same relative return target. Its five actual
direct callers corroborate the entry. The earlier Open binding is now
promoted, not counted a second time.

With a header present, search takes the part after the last backslash,
truncates it at semicolon, and compares against 20 entries beginning
at header+16 with a 28-byte stride. The original does not initialize
its scratch buffer if no backslash is present; that behavior is
preserved, not advertised as a host-safe path. The authored 40-byte
array models the observed stack window, not a recovered original
declaration. The header word is reloaded across calls/iterations.
On a match, location conversion uses header word+8 plus entry word+20
**before** testing entry sector count+24. A zero count returns null
after writing location but without writing size. Otherwise unsigned
`count << 11` is stored and the supplied descriptor is returned.
No match/header forwards both original arguments to the real SDK.

The four string callees are individually verified genuine 12-byte
BIOS-A0 wrappers with their own named January counterparts. In
particular, the 1,392-byte `strrchr` map gap is not a function size;
the adjacent wrappers' four padding bytes are also excluded.
The SDK `CdSearchFile` binding has a separately proven 728-byte
body ending at its actual JR/stack-restoration delay slot, rather
than the 2,416-byte map gap containing separately callable helpers.
Every other SDK word agrees after 18 explicit low-address fields,
nine calls and six closed own-J26 relocations; repeated data bindings
and six string-data pairs agree. One address combines its LUI base
with an unchanged index add before the low-field access, which is
tracked explicitly rather than mistaken for a direct LUI/LO pair.
These remain external binding proofs, not SDK C or extra matched
bytes. Existing `CdIntToPos` C is reused without additional credit.

Round 53 independently reconstructs the complete 236-byte
`EGSHogGetIdByName` at `0x80026F4C`, named January `0x80026FD4`.
The unique full retail body differs only by its genuine `strcmp`
call at offset `0x44`. Both actual discs match the PSX C with
one local v0-bound result and empty tied constraint; no instructions
are emitted by that constraint. The real caller at `0x8002B42C`
saves the full result and branches on negative before passing a
nonnegative ID to the separately matched size/block helpers.

The minimum header's previously unknown word at `0x0C` is now
independently observed as the relative name-table offset. Search
walks sequential zero-terminated strings, advancing an unsigned
byte offset through each terminator, including empty strings.
Count comparisons are signed, so a nonpositive count produces -1.
There are deliberately no hog/header/name null checks. Header/name
bases are reloaded after a failed external comparison and the
count is reread at the end; caching those pointers or strengthening
the old compiler's read-only views changed the actual instructions.
Mutable bounded views are used without claiming original qualifiers.

The adjacent named 332-byte `EGSHogGetBlockByName` interval is
independently grounded, but its C draft still differs and stays
private, outside all source/accounting claims. Its distinct
invalid/not-found API is not conflated with the signed ID result.
The genuine BIOS comparison wrapper receives no C or padding credit.

Round 54 independently reconstructs the complete 212-byte
`EGSHogGetBlockName` at `0x80027038`, named January `0x800270C0`.
Both full intervals are unique; their only differences are the two
internal jumps at `0x20` and `0x44`, each retaining relative target
`0xC8`. Both actual discs match natural PSX C with no assembly or
constraints. Inline guest views, rather than a long-lived local
header pointer, preserve the original allocation and eight-byte
leaf frame without dummy stack objects.

Null hog, guest header or output pointer returns 1 before the signed
index tests; a negative index or one at/above the signed count returns
14. Neither failure writes output. The loop advances a wrapping byte
offset over each sequential name including its terminator, even for
an empty name. Success writes the guest string address and returns 0;
it neither copies a string nor invents bounds absent from the target.
The minimum header/name-table view and observed reloads are retained.

No direct caller appears within the verified main-code scope. A real
count-bounded loop in both actual `INIT.OVL` files calls the function
at file offset `0xE738`, passing index and output `sp+0x38`, and ignores
status. The identical embedded executable call is at `0x801CACC8`;
that is a copy location, not a recovered runtime overlay load address.
No caller or overlay bytes receive extra credit. The separate 332-byte
block-by-name draft remains private and nonmatching.

Round 55 triages the related native sound-bank/MIDI family together,
following SF1's pinned `e035e85` discovery lead without importing its
different array-based APIs. Only `snd_InitLoader` at `0x800FC124`/24
and `snd_FindMIDIBlock` at `0x800FC910`/56 match complete C on both
actual discs. Both use the existing CDK/backend-G8 profile with no
assembly or constraints. January `0x800F9A98` and `0x800FA284`
respectively differ only at four GP store fields and one GP load.

The original named words `gTransfering`, `gTransferDoneCallback`,
`gBankListHead`, `gMIDIListHead` independently bind retail
`0x8011F400/04/08/0C`. The other normalized four-word clear at
`0x800FCE10` binds different words and is rejected. The actual
initialization caller `0x800FACA4` ignores its result. The MIDI
lookup walks nodes via guest link `+0x0C`, compares the full ID
at `+8`, and returns the first matching guest address or zero.
Its actual caller `0x800FC64C` stores that full result at record
`+0x1C`. This is not an index result, bounded slot array, halfword
key or first-empty-slot search. The minimum node view is 16 bytes.

Five larger related source drafts are explicitly timeboxed and
excluded: the 64-byte ID/number bank lookups, 236-byte registration,
252-byte unregistration and 76-byte insertion. Their complete
entry identities do not make nonmatching C into a confirmed family.
Concrete blockers remain return merging, dispatcher allocation,
GP-store hazard and epilogue placement; none is patched with opcodes.
Exploration checks only affected functions. The extractor now finds
the unique definition rather than counting calls, permitting natural
cohesive and recursive source files without artificial callee aliases.
Focused regressions cover recursion, prototypes/conditional calls,
and rejection of actual duplicate definitions.

Round 56 reconstructs the cohesive 676-byte native Hog-open family
in one source file: common `0x80026A60`/288, directory-only
`0x80026B80`/268, and public open `0x80026C8C`/120. All three are
complete C-exact on both actual discs using the natural PSX profile,
without assembly or constraints. Reusing the real file/memory APIs
and definition-aware extractor avoids callee aliases or duplicate
credit. Explicit cleanup flow and a buffer-pointer view retain the
observed status precedence, register allocation and output shapes.

The January common helper is 344 bytes and checks the provided
buffer's fifth-argument capacity with an assertion at source line
703. Retail omits that check, fifth-word tracking and its saved
register, reducing the frame from 48 to 40. January's 328-byte
directory helper has two allocation assertions (lines 754/780);
retail omits both and reallocates registers. These are native
reconstructions, not blanket-relocation equality. All nine genuine
callees of each remain in the independently verified original order;
all native jumps/conditional branches stay inside their full bodies.
The public 120-byte wrapper differs only at two genuine calls,
one GP address field and one closed jump. Its address-only sentinel
is January `0x8011CD10`, retail `0x8011EE70`; comparison is pointer
identity, not string contents or an invented sentinel value.

Common's output slot holds the guest address of an eight-byte
allocated handle; only that handle's first data-pointer word is
observed. It accepts a null output and a provided buffer. Read
failure keeps its status even if close fails; cleanup frees even
provided data. Initial data-allocation failure returns 3 without
closing, and successful null-output operation does not free data.
Retail ignores input words two/five, but callers' five-word ABI is
kept. Public Open clears the handle slot, propagates status, and
passes the second word unchanged plus buffer/fifth word zero.

Directory-only instead publishes the raw header address. Allocation
of 2048 precedes the null-name check/open and is never null-checked.
It grows to the SIGNED maximum of 2048 and header data offset `+0x10`,
then reallocates, rewinds and rereads. No new output guard, capacity
check, exact-count check or error-path buffer free is invented.
Read/rewind failure closes and returns 4; success ignores close
status and returns zero. Early failures retain original leaks.

The contiguous boundaries are real return-delay/prologue boundaries;
a tentative split that swallowed the next prologue is rejected.
The supposed 12-byte close routine is only directory's epilogue,
not a named function or extra credit. Verified `INIT.OVL` callers
occur at file offsets `0xA000` for directory and
`0x5A0/0x4D1C/0xFAAC` for public Open; consumers distinguish raw
header from handle/data indirection. Embedded executable addresses
are copy views, not recovered runtime overlay load addresses.
The additional decoded common caller at copy view `0x801E1234`
corroborates null output/provided data/capacity 65536, without
attributing an unknown overlay file or crediting any caller bytes.

Round 57 independently reconstructs `EGSFileReadHogDirectory` at
`0x8002723C`/92 bytes while confirming SF3's newly pinned 304-byte
HeaderInfo consumer. Its complete January `0x800272C4` interval differs
only in genuine calls to already verified Read and CdPosToInt. First
natural CDK C is exact on both discs. It reads 2048 bytes, returns
zero on error, otherwise writes the file's converted start sector to
header `+0x7F8`, then RELOADS raw file-size word `+4` into `+0x7FC`
and returns one. No null/full-read-count check, close, or extra callee
credit is added. A failed read can itself modify the buffer even
though no later trailer stamping occurs.

This producer independently grounds the sector view and HeaderInfo's
last-block arithmetic; the existing 20-byte header prefix is not
enlarged. Main caller `0x8002C330` and the both-disc `INIT.OVL` call
at file `0xE688` corroborate the directory API. The latter closes the
file and copies 32 WORDS before consuming the directory; embedded
copy addresses and those callers receive no extra code credit.
The remaining 332-byte named-block draft is explicitly timeboxed:
natural PSX gets the native branch edge but not the 48-byte frame/
register allocation; other source shapes remain nonmatching. It is
private, never patched or counted. The round publishes the useful
396-byte producer/consumer pair rather than holding it for that lead.

Round 58 uses the newly confirmed HeaderInfo dependency to reconstruct
five related streaming functions/624 bytes in `streaming_hog.c`.
Nine-member strict prototype triage takes 0.009 seconds and yields
three full candidates, without C credit from the scan. Native
callback/dispatcher proof supplies the other two. All five full
bodies independently match both actual discs; existing Search,
CdPosToInt and HeaderInfo callees are not counted again.

The callback observes a minimum 28-byte request view, invokes a
nonzero guest completion with the full context, then reloads that
context before testing its upper byte for `0xFF` and writing its
low byte to `tcOverlay`. The original named object `0x8010A558`
independently binds retail `0x8010C60C` through the real LUI/store
pair. Its full 92-byte body otherwise agrees with January.
The 64-byte DataStream constructor forwards six real request
arguments, then unconditionally installs completion at `+0x14`.
January's 164-byte form retains a sentinel/assertion at line 141
and additional save liveness; it is not blanket-relocation equal.
The actual 308-byte request allocator and its 36-byte record stride
were grounded as external-only in this round; Round 60 separately
credits that allocator once. The minimum view is not an original
allocation-size declaration or duplicate allocator credit.
No new null guard repairs its possible zero return.

Overlay streaming rounds the file byte size upward with wrapping
32-bit arithmetic and rejects insufficient unsigned capacity.
Hog streaming preserves low-byte-only found testing, status 5/31,
the `0xCD00CD00` capacity override, truncating byte-to-sector shifts,
wrapping base addition and ignored queue result. The mapped words
`gHogHeader/gHogPos` independently bind `0x8011F9A8/0x8011F9A4`;
no common data shift or header-null check is assumed.
Four bodies are natural C. The 88-byte open wrapper uses the
repository's established local `v0` result carrier/one empty tie
to retain its common-result edge, with no emitted instructions.
Other nonmatching 80/84-byte forms receive no credit.

Round 59 reconstructs seven cohesive cancellation/flush/lock bodies,
804 bytes in `streaming_control.c`. All seven first natural PSX
reconstructions match both actual discs; no assembly, constraints,
fixed registers, cache-only certification or toolchain changes are used.
The existing 20-byte shared Unpause source and its two empty barriers
are unchanged and counted once. Its pause byte independently agrees
with the new routines at `0x8011F20C`.

Conservative private triage now optionally recognizes adjacent
LUI/signed-low pairs only when the complete original address has an
exact January-map name. Opcodes/registers and closed relative jumps
remain checked; computed native addresses must be in PS1 RAM.
The scan explicitly flags declared-match overlaps, not new C credit.
It finds five of ten cancellation candidates in 0.036 seconds,
versus two in 0.010 seconds without those pairs, and additionally
finds Lock/Synchronous in the previous nine-member shortlist.
These are different scan modes, not a measured compilation speedup.
The native 104-byte list flusher is separately reconstructed:
January's 84 bytes lack its post-removal request-marker store and
use a different frame/register allocation.

The request view grows from 28 to 32 observed bytes, preserving
completion/context at `+0x14/+0x18` and exposing dispatch at `+0x10`
and marker at `+0x1C`. This is still not the allocator's 36-byte
allocation declaration. Both flush loops save next/request before
the existing remover overwrites node links, then mark the request.
Context flush captures its initial head but reselects the removal
list from the current full system-state word for each matching node.
Its protected dispatch is only a compared constant: January names
`AckVram` at `0x80163D10`, while the actual constant is `0x80162514`.
No runtime overlay entry/body is inferred. The replacement's full
mapped eight bytes agree at `0x800A2368`; its JR delay slot clears
request context at `+0x18`, so it is NOT an empty callback. It
remains external-only, with identity corroborated by the complete
252-byte caller's pointer-construction pair.

Pause caches the current list-node address, skips an existing pause
or `0xCACACACA`, and otherwise polls Check(1) until the reloaded
global changes, then sets pause to one. Lock returns one after
calling Pause even when the sentinel makes that call do nothing.
Synchronous calls Check(0) twice per loop and reloads the full mode;
no timeout or single-call simplification is added. The complete
native 1,200-byte Check and its different 1,220-byte original are
grounded but are not claimed relocation-equivalent or reconstructed C.

SDK F/B/Sync are distinct from the earlier 316-byte CdControl.
Their complete 308/332/32-byte mapped intervals uniquely agree with
both actual discs after explicit access/call/J26 relocations,
including nonadjacent LUI/branch-delay store pairs. Both control
forms agree on the table/callback/status bindings and nested
CD_cw/CD_sync targets. All real return delays are retained;
no SDK C bytes are credited. The 88-byte SwapCancel draft remains
private after bounded 88-byte PSX/84-byte CDK scheduling mismatches.

Round 60 follows the new marker consumers back to their actual
pool initializer and allocator: 88/308 bytes in `streaming_queue.c`,
both natural PSX and independently exact on both retail discs.
Initializer is the complete named January 88-byte form after
explicit GP and absolute pairs. Its indexed marker/index pairs
change BOTH high and low halves (`8014/8198,819C` to
`8013/6BF8,6BFC`), retaining the intervening base-plus-index
instructions, thirty iterations and 36-byte stride. Adjacent-only
triage correctly did not certify these unknown indexed fields.

The original mapped `gTextureCache` word at `0x8011D808` independently
binds `0x8011F984`. Its assigned `0x80142150` constant corresponds
to January's `0x801436C0` BSS-end/tcache/heap aliases; the linked
byte alias is address-only, not an allocated buffer or inferred
runtime overlay entry. Initialization clears only current/Run/Pause
head words, not the terrain-pause byte, and only writes marker
`-1`/index `0..29` in the thirty slots. Other request bytes persist.
The 32-byte request prefix now names its observed destination,
sector/count and kind byte; the slot view adds index at `+0x20`
for the independently observed 36-byte stride, not an original-type
claim.

The allocator preserves duplicate FULL destination/context rejection,
the last-node cache, first NONZERO-marker claim, wrapping word stores,
low-byte-only kind write and untouched padding/index. Mode is
reloaded when appending, and stored kind is reloaded after the
existing list helper before optional Check(0). Exhaustion deliberately
still appends a null request and reads its kind; no new success-shaped
fallback or null guard repairs that retail behavior. Only a duplicate
returns null early. The original 340-byte routine has a null-pool
assertion at source line 111 and extra saved-tail liveness; it is not
blanket-relocation/C equivalent to release 308. Natural post-scan
request lifetime and separate mode-specific append branches retain
the release frame/register allocation after an initial nonmatching
292-byte form. DataStream's previous external-only metadata now
references this separately credited body; no callee/caller bytes
are counted twice.

Round 61 reconstructs the cohesive text-placement/update family in
`text_strings.c`: 340/124/172 bytes, all natural PSX C and independently
exact on both actual retail executables. Complete named January intervals,
unique native intervals, real boundaries, closed relative branches/jumps,
three explicit absolute address pairs, three GP accesses and five genuine
call bindings are separately checked. There are six in-scope direct calls
to Place, one to Move and seven to MaybeUpdate in each actual image.

The minimum observed string/glyph views are 28/16 bytes, not original
declarations. Place reads signed halfword X and unsigned byte width;
right flag `0x40` takes priority over center `0x08`, whose signed division
by two truncates toward zero. It reads the next glyph X before checking
the final-index bound. Line stores retain 16-bit truncation and mutable
owner count/base reloads. A natural typed `glyph_base + (count - 1)`
limit preserves the real arithmetic/load order; byte-offset
reassociations left four nonmatching words and are not patched.

Move caches the original glyph base, writes anchor X and reads the first
signed Y before Place, even for an empty string. Its Y delta wraps as a
32-bit word. It reloads count after Place, invokes the existing shared
linked-node Translate132 only when nonzero, and otherwise reloads the
glyph base and writes its first Y anyway. The shared implementation and
its inherited controls stay unchanged and count once. Its complete
132-byte January `0x800A3B90` interval is independently identical to native
`0x800A58AC`; this does not add another callee or peer-import credit.

MaybeUpdate masks only the pause result's low byte. Its overdue unsigned
tick branch can run while paused; `tick + 1` retains word wrapping.
`FFFFFFFF` skips only callback registration, not the eight-word
`post(29,4,FFFE,FFFE,0,0,0,0)`. It reloads the tick after external calls
before publishing `+1`. The registered TextUpdate address and the three
minimum-observed external word-call ABIs are grounded by real paired
calls/address construction; no standalone SDK/callback body equivalence
or C credit is claimed.

The overlap guard excluded the already credited Translate132 before
reconstruction. The separate 64-byte getter remains private and uncredited:
its best natural PSX common-result form still differs in three return
carrier/delay words, while CDK and a return-register-hint trial also fail.
No hint, assembly, barrier or dummy storage from those trials is present
in the three promoted natural C bodies.

Round 62 adds eight related window methods in `text_windows.c`, **1,316 bytes**.
All eight fresh complete C bodies match both actual retail executables and
their full named January originals. Separate proof bounds each original by
its next MAP entry, checks unique complete actual intervals and closed
control edges, and decodes every changed call, absolute pair and GP operand.
The ordinary shared inline lookup retains the unsigned eight-slot guard;
it has no standalone source credit or compiler controls.

The minimum window stride is 24 bytes. Justification uses the full signed
mode, while mini/color consume low bytes. Background replacement retains
the old packet return, flags `0x24`, existing Poly4F call and halfword7 at
packet+4; it does not invent a null-packet guard. Internal removal checks
only the upper address bound, not null/lower/alignment. It reads next
AFTER RemoveString and clears active bit1 only on the empty-list path.
The public deferred wrapper updates even for an invalid index; immediate
removal instead returns before update and reloads the list head after
DeleteString before calling ListRemove.

AddWindow compares all eight geometries regardless of active flags, using
full input words versus signed16 fields. Reuse expires on unsigned
`tick >= deadline`, saves next before deletion, and removes the original
node. The new-slot scan reads flags before the index limit, including the
adjacent word when all eight slots are busy. Initialization stores RGB80,
truncates geometry to halfwords and clears background/byte7, but leaves
the string head unchanged. These are retained retail behaviors, not fixes.

Poly4F, ListRemove and MaybeUpdate stay credited once. RemoveString,
DeleteString and DeletePoly have only genuine paired call/minimum-ABI
evidence here, not new standalone C credit. The table+192 upper bound
lands beside original `mContactLianXingMsg`; no message access or alias
credit is inferred. ActivateAllWindows460 was timeboxed at a nonmatching
464-byte safe unsigned-cursor form and remains private/uncredited; its
API/global and all failed compiler exploration are excluded.

Round 63 adds four native system-control bodies in `sys_state.c`, **268 bytes**,
alongside the separately attributed 48-byte SF3 pause predicate. All five
fresh C bodies independently match both actual retail executables and every
complete named January original. Closed control edges, exact boundaries,
unique intervals and each paired JAL/GP/absolute operand are checked.

SaveScreen preserves its full input word across the existing, once-counted
PauseTerrainStream96, pushes4, then forwards the word to TitleSaveScreen.
The latter is only the decoded paired JAL target with a minimum word-call
ABI: no standalone title body or runtime-overlay file/address mapping is
asserted. Other external declarations likewise describe observed calls,
not recovered original prototypes or additional SDK C credit.

ReallyHalt caches the unsigned halt byte BEFORE either controller call.
It sends `(2,0,0,0)` and `(2,4,0,0)`; cached3 stops all songs, cached4 skips
StopSound, other values stop sound, and cached5 additionally closes windows.
It then pushes2 and initializes text with0. Reloading the halt byte after
the calls would change retail behavior. Halt stores only the input's low
byte; StartLevel stores byte1 before StopMovie and does not clear adjacent
storage. The state-push and text-initializer targets remain external-only,
not whole-callee equivalence claims.

The cross-manifest exclusion guard rejects four already credited Hog
helpers before promotion; their existing source and inherited controls
remain untouched. No duplicate Hog bytes or natural-C replacement credit
is introduced by exploratory recompilation.

Round 64 reconstructs `TextInitialize` at `0x800A59AC` and
`SysGetMovieStatus` at `0x8002BDCC`, adding 352 native bytes. Both
complete C bodies match both actual discs and their full named January
intervals; all control edges and address/call operands are independently
reviewed. Unnamed data operands explain the earlier name-only prefilter
misses, not a missing or merely similar implementation.

The initializer always copies a linked read-only 16-byte view to its
stack before testing the full input word; no original template bytes
are embedded. Nonzero input invokes the genuine eight-word
`EGSCameraCreate` binding, then reloads the camera and ORs mask `0x0001`
into halfword `+6`. Eight 24-byte windows and 64 28-byte strings reuse
the proven layouts. String clears preserve anchor, opaque words,
generation and padding rather than zeroing whole records. The
persistent head clears after both loops; the existing 76-byte sprite
initializer is called with 175 and remains counted once. Camera-create
has only observed caller-ABI evidence, not new callee C credit.

The movie getter reads only byte `+3` of an authored aligned four-byte
anchor and returns 0..255, not a boolean or a word load. The strict
aligned-symbol policy is unchanged. All new data declarations are
minimum linked views, not allocated storage or original object claims.
System-parent notes refer to the canonical ledgers for separately
credited children rather than duplicating their credit.

Round 65 adds the native state-stack pair and its related IR callback
for 160 bytes. Both actual executables match all three complete public
C bodies. The 60-byte Push/Pop variants are not equated with their
116/96-byte assertion-bearing originals. Original names, full
reference hashes, independently paired GP depth/absolute stack bases,
genuine starter calls and ten/eleven direct native callers establish
their roles. Only the 40-byte IR callback also has a complete original
C match; its actual function-pointer producer is independently decoded.

The depth uses an unsigned four-byte view for explicit native wrap.
There is no invented retail bounds check or stack-capacity claim.
Pop stores its decremented depth BEFORE loading the slot, unlike the
prototype's post-load store. `iSysStartState` remains external-only:
its 668-byte native dispatcher uses a generated 15-case jump table
at `0x801090B0`. Reproducing and independently placing/checking that
table needs more than the current text-only linker placement; no
partial body, computed-goto workaround or new matcher exception is
promoted. The infrared callee likewise gets no extra SDK/C credit.

Round 66 adds three native stall routines for 416 bytes. Their first
natural PSX C flows independently match both actual executables.
The complete 16-byte overlay callback and 176-byte checker also match
their full named January originals. Real callback-argument producers,
the adjacent 88-byte fade reference and the existing IR callback
establish the complete native boundaries; all own jumps/branches close
inside their credited parents.

The 224-byte native starter is not equated with its 176-byte original.
It returns without global writes/calls in state9, reloads state after
the interface call and bypasses the fade callback for unsigned
states11/12. Otherwise it installs that callback BEFORE clearing
the fade byte. The full third-word callback and ignored second word,
counter reset, XA pause, null-name path and unchecked formatter/copy/
stream sequence are preserved. The format is externally bound:
neither its bytes nor an inferred string capacity is committed.
The loader destination reuses the existing independently established
stream-constructor texture-cache binding, not a new storage/alias claim.

The checker retains signed thresholds31/76 and 16-bit wrapping.
Setting faded on the first branch skips that call's timeout branch;
later timeout loads and completion calls can repeat. No new null
check, one-shot flag, flag clear or error fallback is introduced.
The 88-byte fade callback remains reference-only/uncredited: natural
byte/typed PSX and typed CDK drafts cache an address in saved S0,
unlike the actual RA-only frame. Only an eight-byte camera minimum
was observed; no larger invented view, volatile/barrier, register
constraint or matcher change is used to force it. Other loader,
interface, audio and SDK targets remain external-only; Push retains
its existing canonical credit.

Round 67 adds the complete 132-byte texture-cache loader and 240-byte
pause-completion callback. Both public C bodies independently match both
actual executables; only the cache loader also matches its whole named
January body. A real A2 producer at `0x8002BC18/0x8002BC1C`, consumed by
the stall call at `0x8002BC20`, identifies the callback. Its 164-byte
original lacks the native second-camera and object-mode paths and is
reference-only, not a C-equivalent body.

The cache loader passes the low byte of its full flag word, ignores the
loader result and copies the potentially modified name even on failure.
Its incomplete string view shares the existing `tcOverlay` byte address;
neither declaration claims storage or an original array extent.
The external overlay loader's observed mutable name/full-word return API
is retained without claiming its C implementation. Natural private
stream180, HOG236 and overlay468 drafts remain nonmatching and uncredited.

Pause completion uses only eight-byte camera flag views, reloads primary
flags after IR-off and multiplayer before its final object-mode choice,
and reuses canonical `gCameraArray` and `sf2_joystick_actor_0` bindings.
The native-only two-word object-mode target has an authored role name,
not an invented MAP name or callee match. The newly imported IR-off52
and packet-free80 are separately credited once in the shared ledger.
SDK/model/caller aliases confer no additional credit.

Round 68 adds `iSysCloseWindows` at `0x8002A300` (56 bytes) and
`SysScriptEvent` at `0x8002A4EC` (44 bytes). Both complete public C bodies
independently match both actual discs and their full named January
intervals. The former uses the existing natural PSX profile, preserves
the full signed `mDemoWin` word, skips only -1 and invalidates it only
after removal. It adds neither an index guard nor another text-body credit.

The script wrapper uses the existing default CDK profile; its PSX draft
was 40 bytes and is not certified. A minimum read-only 16-byte message
prefix exposes only the word at +12. Unsigned high/low halves are passed
as two full words. Its actual static carrier at `0x8010C61C` corresponds
to mapped `sysTable` at `0x8010A568`; the function word is at +16 in both.
This establishes a callback carrier, not a direct address producer,
complete message/table declaration, formal callback return convention
or implementation of the script engine.

The complete 464-byte data-loader draft remains private: its wrap-safe
signed-ABS PSX form has the correct size but different registers, and one
bounded existing-CDK check is 468 bytes. Prior stream/HOG/overlay/fade
and starter exclusions remain unchanged. The two newly verified SF3
SDK ports are separately attributed in the shared ledger.

Round 69 adds `SysCopyMsgQueue` at `0x8002AFA4` (300 bytes) and
`SysChangeLevel` at `0x8002A338` (436 bytes), using natural PSX C.
Both complete bodies independently match both actual discs. Only the
queue copier also matches its whole named January interval; the level
changer's 368-byte original is explicitly reference-only.

The queue count is snapshotted once: its outer backedge targets the NOP
after the initial count load, not that load. Five priority passes retain
source order, type-zero filtering and conditional EOL suppression of
types 9/15. The genuine `EGSMiscMemcpy` argument is seven words, not
seven bytes; retaining that call preserves its block-copy and partial
overlap behavior. Source type clearing follows the call, and input count
clearing precedes output count publication. Header4/cursor8 are minimum
biased access views, not array capacities or original message types.
The helper's inspected 100 bytes confer no helper C credit.

The native level changer has three full input words, a measured eight-byte
rectangle/ClearImage/DrawSync prefix, unsigned level clamp at 43 and
signed multiplayer split at 23. Both name lookups reload the signed
level halfword. Existing heap/state functions retain their own credit;
the multiplayer byte-address view reuses the canonical byte without
allocating storage. After either Push12 or Halt4, the full continue
word is always the inverse of the full second input. The original instead
has two observed inputs, an extra song call and a conditional continue
store, so it is not equated with the native C.

The 200-byte native stack frame fixes the rectangle and three observed
argument reservations without claiming original local types or string
capacities. Format/name/destination bindings contain addresses only, no
extracted payload. The sound-init and clear-below symbols are authored
roles for genuine out-of-core call operands, paired with named original
calls; no runtime overlay/file mapping, complete callee ABI or callee C
implementation is claimed. Earlier loader/fade/starter timeboxes remain
uncredited. The new SF3 life-color88 port is separately attributed.

Round 70 adds the complete `SysPostMessage` at `0x8002AC88` (796 bytes).
Its natural PSX C independently matches both actual discs and the whole
named January original. It has eight ABI word slots: the first two
consume low bytes, while the other six retain their full words.
The existing translated-string caller passes constants 29/4; its
unchanged complete body remains covered by the full actual rebuild.
No original formal types or callback return convention are asserted.

Type zero or signed count at least 100 skips posting; there is no added
negative-count or capacity guard. The original slot pointer is reserved
before four payload stores and any optional five-argument preparer.
Full selector `0xFFFF` chooses the default table and `0xFFFE` the
runtime table. Preparers can change the slot and global state: preserve
the reserved pointer, post-call count/table reads and selective re-store
of only the first payload word.

Priority five dispatches immediately. The two sentinel dispatch calls
remain unguarded; ordinary object dispatch constructs all 28 local bytes
and optionally passes the full object word and byte kind. Other priorities
scan only type and the two full selectors, not priority or payload.
Ordinary duplicates are suppressed, but the second selector's two full
sentinels are exempt. The final count increment reloads the global word
and retains 32-bit wrapping. No callback implementation is credited.

The minimum slot28/dispatch12/runtime-pointer8 views describe observed
PS1 accesses, not original declarations or capacities. The incomplete
slot-array view aliases the existing queue at +4 and allocates nothing.
The runtime table uses the existing `gSysInfo` address view; object-header
pitch 76, byte kind +42 and parallel pointer-word stride four do not
establish a complete object layout. Its 104-byte frame contains a
28-byte temporary, with no manufactured filler.

The default-table load now supplies a conditional address producer for
the earlier script callback carrier: type one/priority five/full second
selector `0xFFFF` selects `sysTable+16`. The table remains mutable, so
this is not an unconditional runtime script call, callback-return proof
or additional wrapper credit. The new SF3 direction-zero40 import is
separately attributed; prior private timeboxes remain unchanged.

Round 71 corrects the old callback/model identity error before continuing
the system initializer. Native `EGSHMDSetAnimationFinishedCallback` is
`0x80019840`/12 and writes the full word at `0x8011EDA0`; the true named
January counterpart is `0x80019330`, writing
`mEGSHMDAnimationFinishedCallback` at `0x8011CC30`. Both initializer
references call their respective setter at offset `+0xD8`, and the
following HMD reference intervals read the same callback word at
native `0x80019C3C` / January `0x80019708`. These references establish
the owner without crediting initializer, sort or runtime callback C.

The true `EGSDisplayRegisterInfraredModel` is `0x8001A734`/12, writing
`0x8011ED78` (native GP `+0x114`). January's `0x8001A278` writes named
`gInfraredModel` at `0x8011CC08` (January GP `+0x13C`).
The complete 136-byte model12/request124 context has one relocated
native hit: only the model's real GP operand and the request's genuine
animation-call target require relocation. The existing request is not
credited again, and the model has no direct caller in the main-code
inventory; adjacency/context does not establish runtime use.

Both corrected public 12-byte bodies independently compile exactly
against both actual discs and both complete true named originals,
using the existing natural default CDK/G8/SDA profile. The own round-30
model assignment is retained for its now-correct entry and binding.
No assembly, constraints, matcher changes, additional storage or peer
C credit are introduced. The old callback12 bytes remain counted once;
only the true model12 adds bytes. Native initializer712 / original708
remain reference-only and are not asserted equivalent.

Round 72 timeboxes the native `SysInit`712 reconstruction: none of the
bounded natural source forms reproduces its complete bytes, so it remains
private and adds no C credit. The January708 body is not an equivalent
substitute; graphics reset, actor-clear lengths (2744 versus 2504) and
the final window stores differ. No new window alias or allocation is
inferred from those differences.

Round 73 independently reconstructs three of its callees in
`system_init_helpers.c`, adding 132 native bytes. All three public bodies
compile exactly against both actual discs and all three complete named
January originals (nine focused whole-function C checks). Debug12 uses
the existing default CDK/SDA profile; clock52 and relocation68 use natural
PSX, with SDA retained for clock52. The indexed relocation loop replaces
a same-size nonmatching cursor draft without assembly, constraints,
barriers, invented padding, new flags or matcher changes.

`EGSDebugInit` at `0x80025F58` pairs with January `0x80025E1C`. It stores
the low eight input bits at `0x8011EE3E` (named January `gDebugFlag` at
`0x8011CCDE`) and returns a full zero word, without boolean normalization.
Its aligned extern view accesses only byte two of a minimum three-byte
span. An independent complete 32-byte initializer bracket calls
debug-zero, the already-canonical heap initializer with `0x801FF000`,
then debug-zero; only the three genuine call operands relocate.
Native's following entry is the already-canonical `EGSFileSearchCD`,
not January's following `DebugAssert`. No false adjacent-consumer
equivalence is used.

`EGSDeviceCounterInitSystemClock` at `0x800226A0` pairs with January
`0x800223E8`. It clears word `0x8011F51C`, the callback-list word at
`0x8011F520`, and the progress byte at `0x8011F524`, then supplies code
address `0x80022584` to `VSyncCallback` at `0x800F4C50` and returns zero.
The January addresses are `0x8011D3C4/8/C`,
`ServiceCallbacks` at `0x80021FEC`, and `VSyncCallback` at `0x800F2B70`.
The first word is deliberately unnamed: proximity to mapped
`gSystemClock` at `0x8011D3C0` does not prove a shared allocation,
64-bit layout or time units. The code address is a producer only;
the different service-reference spans receive no callback C,
signature, runtime-execution or whole-body-equivalence credit.

`SYSRelocInit` at `0x8002A050` pairs with January `0x80029F6C` and reuses
canonical `gDispatchFunctions` at `0x8010C3D4` / January `0x8010A320`.
For exactly 132 mandatory entries it reads the word at pointer +20 and
writes zero only when that full word equals one; other values remain
unchanged. There is no null guard. The minimum 24-byte view describes
observed accesses through these code addresses, not a new allocation,
complete record/stub/header type or original table capacity.
No dispatch-handler, service, SDK callee, overlay or parent-initializer
implementation is credited by these three helpers.

Round 74 adds two separately attributed peer adaptations, not native-core
credit: SF3's sort-offset112 and SF1's coordinate-initializer112 both
independently match complete SF2 actual bodies. The native-core ledger
remains 168 functions / 19,832 bytes. January's sort132 has an additional
byte guard and is explicitly not whole-C equivalent; January's complete
coordinate112 does match. See the [shared-code batch](SHARED_CODE.md).

Round 75 adds only the separately attributed SF3 point-source controls
88/72. The known native ListAdd100 and ListRemove172 remain unchanged
and counted once. The native-core ledger is still 168 / 19,832 bytes;
the complete caller matches do not add SDK-callee or neighboring credit.

Round 76 reconstructs two own device wrappers in
`src/recovered/device_sdk_helpers.c`. Both public bodies match both actual
inputs and both complete named January counterparts with the first natural
default CDK/G8/defaultG0 form. All 235 previous ledger rows and source bodies
are preserved; the shared ledger is unchanged.

`EGSDeviceGraphicsGetDrawingEnvironment` at `0x80022814` / January
`0x8002255C` stores the address of SDK `GsDRAWENV` into the mandatory output
word and returns zero. It does not load environment contents or return a
pointer. The independently unique 68-byte getter20/CD-wrapper48 context and
the SDK drawing consumer establish its identity, not the short getter shape
alone. Named `GsSetDrawBuffClip` independently produces the same data address,
actual `0x8013E644` / January `0x8013FBB4`, writes its clip fields, and calls
`PutDrawEnv`. That consumer has a 120-byte body plus eight mapped alignment
bytes; it receives no C credit. The incomplete extern is address-only and
allocates nothing; neither a complete SDK layout nor direct runtime use of
the getter is asserted.

`EGSDeviceCdInit` at `0x80022828` / January `0x80022570` is independently
paired by the initializer call. It calls real `CdInit`, then existing
`CdControl` with register words 14, 128, and zero, ignores both results, and
unconditionally returns zero. The literal second argument `0x80` is preserved
through the existing pointer-shaped API with an address-width cast. No
parameter buffer, error propagation, initialization-success guarantee, SDK
ABI change, or extra callee/parent-initializer implementation is invented.
Only the two complete wrappers add 68 bytes, bringing the native ledger to
170 functions / 19,900 bytes.

Round 77 reconstructs `FindFreeCallback` at `0x8002137C`/136 and
`EGSDeviceCounterSetPeriodicCallback` at `0x800226D4`/168 in
`src/recovered/device_counter_callback.c`. Both first natural PSX/G8/SDA
bodies and final public C match the complete actual functions and both
complete named January counterparts, `0x80020CD8`/136 and `0x8002241C`/168.
The final public bodies are also independently compared to both actual
inputs. All 237 previous ledger rows and source bodies remain unchanged.

The finder uses named SDK `gCallbackArray`, actual `0x8012340C` / January
`0x80120DFC`. Only when a separate raw byte is zero does it write one to
that byte and mark word +4 of five stride16 slots `0xCACACACA`, descending
from slot4 to slot0. It then scans those five ascending, clears only the
first free marker and returns that slot's full address, or zero if none.
The byte at actual `0x8011EDE4` / unnamed January `0x8011CC74` is not the
progress byte or evidence of a shared neighboring allocation. The incomplete
outer array and four-word stride allocate nothing and do not assert an
original pool capacity or complete original declaration.

The setter reuses the already canonical head/progress owners from clock52.
It saves the raw progress byte before checking the two full argument words.
Either zero returns one without writing the output or flag. Otherwise it
sets the flag to one and calls the independently matched finder; a zero or
`0xFFFFFFFF` result restores the prior byte and returns three. A valid slot
receives the callback word and two copies of the second word. The old head
is cached, the new head is published before its next word, then the mandatory
output is written and the raw byte restored. No null-output guard, callback
signature, time units, heap allocation, service implementation or runtime
callback-execution guarantee is inferred.

The existing own `FindFreeFile` supplies algorithm prior art only; its
inherited assembly constraint is not copied. Both new bodies are plain C,
without new barriers, flags, padding or matcher changes. The adjacent
unset152 remains a private148-byte nonmatch missing a required load-delay
NOP; modulus132 remains a private96-byte nonmatch lacking the checked-div
sequence. Bounded natural compiler controls did not resolve either. Neither
gets a public API, manufactured instruction sequence or match credit.
Only finder136/setter168 add 304 bytes, taking the own ledger to
172 functions / 20,204 bytes.

Round 78 reconstructs only `EGSMath_ValueTan` at `0x800228DC`/100 in
`src/recovered/math_value_tan.c`. The entire public body independently
matches both actual inputs and complete named January `0x80022624`.
The full input word reaches genuine `rsin` and then `rcos`. A zero cosine
writes zero to the mandatory output and returns seven without division;
otherwise genuine `EGSMathFIXDiv(sine, cosine)` is stored and zero returned.
No null-output guard, argument narrowing, angle units or original formal
SDK ABI is inferred.

The complete `rsin`60, `rcos`160 and closed fixed-division148 references are
independently checked for binding identity. Actual targets are `0x800F6574`,
`0x800F64D4` and `0x80010698`; true named January targets are `0x800F44D4`,
`0x800F4434` and `0x80010698`. Only genuine jumps/calls and consistently
relocated table-load offsets differ. Division's mapped184 context is
byte-identical but contains the closed148-byte entry plus a separate
unnamed36-byte copy-like entry at `0x8001072C`. The division entry ends
with JR/NOP at offsets140/144 and its normal CFG cannot reach that tail.
These are reference evidence, not extra SDK/core C, table contents,
capacity, immutability or whole-game runtime credit.

The initial positive-cosine source was a same-size100 branch/block-order
nonmatch. An evidence-led zero-cosine early guard gives the full exact100
under the same existing default CDK/G8/defaultG0 profile. There is no
first-source claim, new assembly, barrier, padding, flag or matcher change.

The neighboring vector conversion56 was also compiled independently,
but the final ledger duplicate guard identified the already canonical
SF1-derived `EGSMath_VectorINTtoFIX` in `position.c`. Its temporary own
definition and duplicate declaration were removed before promotion.
The original SF1 row, source and declaration remain unchanged and counted
once; this was not a before-compiler exclusion. It and canonical
normalize160 establish the following boundaries. All 239 previous rows
and source bodies are preserved, with the shared ledger unchanged.
Only tangent100 adds bytes, taking the own ledger to 173 / 20,304 bytes.

Round 80 independently confirms SF3's SDK boundary clarification above
and corrects the single existing tangent metadata subrecord from a
claimed184-byte callee to division148 plus separate mapped-context36.
Both actual inputs and the named original agree; an independent normal
CFG walk establishes the closed boundary. Tangent100 source, bindings,
target bytes and credit are unchanged, and neither SDK entry gains C
or a tail name. All other own-ledger records remain unchanged. The new
frame-node32 is SF3-derived shared C, not another own-core routine.

Round 81's bounded scalar preflight added no public C. The scale helper's
104-byte natural bodies differed in branch-delay scheduling; the magnitude
limiter's 40-byte bodies did not reproduce the original56-byte stack accesses.
Both remain private, uncredited nonmatches without source/type/profile sweeps,
invented arrays, volatile, barriers, padding or instruction forcing.

Round 82 reconstructs two own routines in `src/recovered/math_matrix_inverse.c`:
`EGSMath_VectorApplyReverseMatrix` at `0x80023220`/136 and
`EGSMath_MatrixInvert` at `0x80023450`/184. Both complete shapes are
independently unique in retail, and both-order January map entries establish
their original `0x80022F68`/136 and `0x80023198`/184 intervals. Only their
two genuine call operands relocate. Inverse ends at already canonical
SF1-derived `EGSMathINT_Solve2LinearEquationsIn2Unknowns`; that source and
credit remain unchanged.

Reverse passes the full input vector and mandatory output to genuine
`ApplyMatrixLV` after the genuine inverse fills a local32-byte matrix view.
It then adds the three current translation words to output words0/4/8 with
unsigned32 wrapping and returns zero. Inverse first calls existing canonical
`TransposeMatrix`, streams source translation words20/24/28 into the output,
then copies the current three source words into a real12-byte local vector.
It negates each modulo32, calls genuine `ApplyMatrixLV` with that SAME local
as input and output, and copies its three results back to output translation.
The genuine callee results are ignored; zero is not a new success guarantee.
No guards, whole12-byte snapshot/memmove or portable-overlap claim is added.

The minimum matrix view has an opaque20-byte prefix and three translation
words. The SDK vector producer at actual `0x800F0F4C` / January
`0x800EEE10` has identical mapped352-byte context on both actual inputs
and the original: it reads and writes exactly vector words0/4/8 and returns
the full output address. That evidence supports a real12-byte local, not
guessed16-byte vector padding, original full types, units or allocation.
The caller bodies contain no inline GTE instructions; the SDK call remains
external and gains no C credit.

`TransposeMatrix` at actual `0x800F6364` / January `0x800F42C4` is already
canonical own64-byte C, not another import. Its byte-pointer API and inherited
implementation remain unchanged and counted once. The complete identical
reference uses packed word/halfword overwrites in rotation bytes0..17, not
nine assumed halfword stores; it leaves translation20..31 untouched. No
original complete matrix layout or general mathematical-inverse guarantee
is inferred from the routine name.

Reverse's initial natural CDK/G8/defaultG0 source matches136 bytes. Inverse's
initial aggregate copy gives196 NONMATCH; explicit copies of the three real
words remove the diagnosed local reloads and give the complete184-byte
match under the SAME existing profile. There is no first-source claim for
inverse, new assembly, constraint, barrier, volatile, padding, flag or matcher
change. Final public C matches both actual inputs and both complete named
January originals. All245 prior C bodies, rows, byte credits and APIs remain
unchanged, including the corrected fixed-division148+separate36 metadata.
Only these two complete own routines add320 bytes, taking the own ledger
to175 functions /20,624 bytes.

Round 83's independently verified local-rotation36 wrapper is SF3-derived
shared C, not a third own matrix function. The entire175-function own
ledger, both matrix bodies, canonical transpose64 and SDK148+36 metadata
remain unchanged and counted once.

Round 84 adds only two SF3-derived80-byte frame readers. The existing
real12-byte `SfVector3Words12` is reused rather than duplicated or expanded.
A separate bounded32-byte rotation view preserves the actual provider's
write at+28; this does not change the earlier opaque matrix view or any
own API. The provider500 remains reference-only, and all175 own records
and bodies, matrix320, canonical transpose64 and SDK148+36 metadata
remain unchanged.

Round 85 adds only own `EGSFrameTransformPoint` at `0x80025620`/144
and `EGSFrameTransformVector` at `0x800256B0`/88, with complete named
January entries `0x80025368`/144 and `0x800253F8`/88. Their complete
unique shapes and genuine calls are established before C compilation.
The observed argument order is vector FIRST, then frame, relative frame
and output; no original formal ABI is inferred from parameter names.

Point calls genuine `EGSFrameGetMatrix` at `0x80024684`, whereas vector
calls the distinct previously grounded `EGSFrameGetRotationMatrix` at
`0x80024490`. Both retain the full provider result across genuine
`ApplyMatrixLV` and ignore the SDK's returned output pointer. Point then
adds three current translation words modulo32; vector performs no
translation adds. Neither gains guards, status filtering or a success
guarantee. Existing minimum32-byte matrix views and the12-byte vector
contract are reused without new types, padding or initialization guesses.

The complete mapped324-byte point-provider context is independently unique
against the named original. Its three internal jumps close within that
context; its two inverse calls bind canonical own184-byte C and its other
real call binds mapped SDK `CompMatrixLV`592. The decoded engine-identity
address is January `0x8010A300` / actual `0x8010C3B4`. Its3/3/2-word
copy reads32 bytes, extending earlier rotation-provider18-byte access
evidence, not proving runtime identity contents, immutability, allocation
or an alias with the distinct SDK `GsIDMATRIX`.

Both initial ordinary public bodies match both actual inputs and their
whole named January originals under unchanged default CDK/G8/G0.
Only the two callers add232 own bytes, taking the own ledger to177
functions /20,856 bytes. All250 previous rows/C bodies/APIs remain
unchanged. The providers and mapped SDK352/592 contexts gain no C
credit; inverse184 and transpose64 remain counted once. No peer
transform body, private provider draft, assembly, constraints, volatile,
barrier, flag, ABI forcing or matcher change is used.

Round 88 adds only own `EGSFrameGetPosition` at `0x80025004`/300,
January `0x80024D4C`/300. Its whole unique shape, closed internal
jumps and all three real call operands are independently established
before C. Both calls to canonical own inverse184 and the genuine SDK
`ApplyMatrixLV`352 producer are rechecked against both actual inputs
and the named original; neither gains duplicate C credit.

The four observed cases are preserved: equal frame pointers INCLUDING
both null write three zero words; null relative frame streams the
frame's words20/24/28; null input frame inverts the relative frame into
a local and streams its three translations; both nonnull first publish
the frame's three translation words BEFORE inverse, apply the SDK using
the output as BOTH input and output, then add three current local
translations modulo32. Every path finally negates output Y modulo32
and returns zero, not a new success guarantee. Ordered stores and
alias-sensitive rereads are retained, without a snapshot, portable
overlap guarantee, added guards or inferred coordinate units.

Existing frame fields and the minimum32-byte translation view are
reused. The actual calls use separate branch-local addresses SP+16
and SP+48; the genuine inverse writes through+28. Two branch-scoped
minimum32-byte objects reproduce that evidence, not a guessed64-byte
matrix,16-byte vector or filler stack padding. Output requires three
full words; no original full frame/layout/allocation or formal ABI is
claimed. The private provider324 and parent60 nonmatches remain
uncredited and are not dependencies or source imports.

Initial ordinary private C and identical first public C both match
under unchanged default CDK/G8/G0; public C matches both actual
inputs and the whole named January original. Only300 adds own C,
now178 functions /21,156 bytes. All252 previous rows, bodies and APIs,
the entire75-record shared ledger, canonical inverse184 and transpose64
remain unchanged and counted once. No new types, assembly, constraints,
qualifiers, barriers, padding, flags, ABI forcing or matcher changes
are introduced.

Round 89 adds only the separately validated SF3-derived LocalAxes176
reader. The entire178-function own ledger /21,156 bytes, position300,
point/vector232, canonical inverse184 and transpose64 remain unchanged
and counted once. Existing frame/min32 matrix/min12 vector views are
reused without new types; provider500, camera caller260 and setter136
remain reference-only rather than new own or SDK C.

Round 91 reconstructs only the complete SDK `SetDrawMove` at actual
`0x80100200`/96, named January `0x800FDE00`/96, in
`src/recovered/gpu_draw_move.c`. All96 unmodified bytes have exactly one
aligned hit in each actual executable. Both map orders place `memcpy`
immediately after the96-byte entry; all24 instructions are reachable,
with closed branches and a return at88 whose genuine store delay slot
is at92. No alignment, tail, caller or callee bytes are counted. The
current scoped direct-call scans find no caller in either image, so
no runtime-use or full original formal-ABI claim is made.

The existing signed rectangle view is reused through a minimum8-byte
word union. A minimum24-byte packet view preserves bytes0..2, writes
byte3 as5 only when BOTH signed width/height halfwords are nonzero,
and otherwise writes0. Negative extents remain nonzero. Even for a
zero extent, the routine still writes the two observed command words,
the current packed source word, low16-bit X/Y destination packing,
and the later current packed extent word. No snapshot, added guard,
zero-extent early return, normalization, complete SDK type/allocation
or portable-overlap guarantee is invented. This is a void C packet
builder with the native scratch V0 left naturally; it does not submit
GPU work, manufacture a return status or guarantee runtime success.

Initial opaque-view96 and alternate conditional-assignment92 drafts
were NONMATCH. The proper typed minimum-view API with the original
ordinary body, and identical first public C, match in full under
unchanged default CDK/G8/G0 against both actuals and the whole named
January entry. No extra profile, assembly, constraints, code-generation
qualifier, barrier, padding, flag or matcher changes are used. Only96
adds own C, now179 functions /21,252 main bytes; all254 previous rows,
bodies and APIs and the entire76-record shared ledger remain unchanged.
The private frame-setter/provider/parent nonmatches stay uncredited.

Round 92 separately validates only public SF3 `53dc410`'s complete
204-byte position setter. It calls the existing own point144 twice
at genuine branch-specific call sites; that canonical implementation,
the new SDK draw-move96, and the entire179-function own ledger
/21,252 bytes remain unchanged and counted once. No new own,
SDK, caller or private-provider source is imported or credited.

Round 93's `SetDrawArea`128 remains private and uncredited. Ordinary
typed void C emits132 bytes with SP restoration before JR/NOP rather
than the native JR/SP delay slot; the unchanged existing PSX control
emits144 nonmatching bytes. No return-ABI, qualifier, padding, flag or
instruction forcing is used, and the provisional packet view is removed.
The two genuine unnamed SDK152 entries and their anonymous adjacent
bounds halfwords are references only, not named SDK globals or extra C.

Round 94 adds only own `snd_GetVoiceStatusPtr` at actual
`0x800FD584`/28, named January `0x800FAEF8`/28. Before C, both complete
entries and the complete named `snd_InitVoiceAllocator`72
(actual `0x800FCDE0`, January `0x800FA754`) are independently unique
in all three inputs. Both original MAP orders name `gChannelStatus`
at `0x80142830`; the getter and initializer independently materialize
its actual base `0x801412C0`. Only decoded real LUI/ADDIU address fields
and genuine initializer SWzero/GP fields relocate; all other words
match, without changing any matching policy.

The FIRST ordinary private C and identical FIRST public C reproduce
the whole getter under unchanged default CDK/G8/G0 on both actual
inputs and the complete January original. It uses the FULL unsigned
input times72 modulo32, adds the full base modulo32, and returns the
complete address word. JR20's genuine ADDU delay24 is included.
There is no index guard, narrowing, dereference, write or voice-validity
claim. The function-local incomplete byte-array declaration is only
an address view, not an original SDK type, capacity or host ABI.
The initializer's reverse24 word0 stores at72 stride prove context,
not total allocation, array capacity, initialized record tails or
extra initializer/global/data C. All256 previous rows, bodies, APIs
and the entire77-record shared ledger remain unchanged; no new
types, qualifiers, assembly, constraints, barriers, padding, flags,
ABI forcing or tool changes are needed.

The previously documented uncredited MIDI88/volume124 leads were
also independently re-drafted without reading earlier private C.
Both same-sized first CDK/PSX results remain NONMATCH; one ordinary
positive-success form emits84/128 nonmatching bytes. They remain
stopped/private, with their provisional views removed and no credit.

Round 95 independently imports only public SF3 `97ceb08`'s complete
`GetVideoMode`16. The entire180-function own ledger /21,280 bytes,
including SDK voice-pointer28, remains unchanged and counted once.
The adjacent SDK setter20, mutable word and mapped trailing12 zero
NOPs are references only, not own C or additional shared code.

Round 96 separately promotes the previously reference-only
`snd_InitVoiceAllocator`72 at actual `0x800FCDE0`, named January
`0x800FA754`. Its complete entry and canonical getter28 are rehashed
on all three inputs before C. Both original MAP orders name the
shared SDK array and all eight zero-stored globals. Each actual
GP-relative store is individually decoded; established GP values
January `0x8011CACC` / actual `0x8011EC64` are independently rechecked
at the real executable entry plus124, not inferred from a global delta.

The FIRST ordinary private C and identical FIRST public C reproduce
the whole72 bytes on both actual inputs and the complete January
original. Default CDK/G8 uses the EXISTING native SDA assembler path
`--dont-force-G0` with an explicit `_gp`, required by the eight native
GP-relative stores. No alternative sources, compiler profiles, new
flags, qualifiers, assembly, constraints, barriers, padding, artificial
uses or ABI forcing are used. JR64 plus NOP68 closes the function;
all18 instructions are reachable.

The ordered full-word zero stores clear `gNeedsAllocator`,
`gVoiceAllocationBlocked`, `gTickAttentionNeeded`, then word zero
at indices23 down to0 with stride72, then `gAwaitingKeyOn`,
`gAwaitingKeyOff`, `gKeyedOnVoices`, `gKeyedOffVoices`, `gReverbVoices`.
There is no extra global clear, index guard, callee or manufactured
return status. Existing incomplete byte-array declarations remain
compatible; word accesses are minimum aligned views, not original
SDK types. The observed24 positions do not prove total array capacity,
an allocation of1728 bytes, original record size or initialized
68-byte tails. The highest observed word ends at offset1659.
The eight named GP words are minimum4 views, with no data emission,
flag-meaning, initial-value or runtime-validity claim.

Only the new initializer72 receives credit. Getter28, startup GP,
data bindings and all258 previous rows, bodies and APIs remain
unchanged and counted once; the shared78 ledger is unchanged.
Previously stopped GPU, frame and sound-query drafts remain private.

Round 97's newly inspected `snd_LockVoiceAllocator`48 remains private
and uncredited. The FIRST ordinary CDK source emits48 nonmatching
bytes: a merged return and J replace the two native returns. One
unchanged-source existing PSX control emits52 nonmatching bytes.
No source variants, qualifier, padding, flag or ABI forcing follow.
The full nonzero input is stored to `gNeedsAllocator` when busy;
it is not narrowed or assumed boolean. The native unlock later loads,
clears and indirectly calls that full word, but no original callback
type or ABI is inferred. No public lock/unlock API is added.

Round 98 adds only `snd_GetTick`12 at actual `0x80104D30`, named
January `0x80102930`. BEFORE C, the complete adjacent
`snd_SoundTickHandler`496 plus getter12 forms a unique508-byte
context in all three inputs. Both original MAP orders name both
entries. Only eight explicit adjacent LUI/low address pairs, genuine
GP-relative fields and genuine JAL fields relocate; the three real
internal J destinations retain their exact in-span offsets. All
branch fields and both indirect calls remain exact. Canonical SDK
initializer72/getter28 data roles and real startup GP are independently
rechecked. No generic getter shape or GP delta alone establishes identity.

The handler's real LW100 / wrapping increment108 / SW112 and the
getter's LW at496 co-bind the anonymous word at January `0x8011D30C`
/ actual `0x8011F464`. Authored `sf_sound_tick_word` is only a mutable
minimum4 address view, not an official SDK global name, original type,
owner, allocation, initial value or time unit. The handler increments
only on the path after its earlier checks; no clock rate, wall-clock,
normalization, valid-state or original ABI claim is made.

FIRST ordinary private and identical FIRST public C reproduce the
complete12 on both actual inputs and the whole January original,
using default CDK/G8 and the existing native SDA path with explicit
`_gp`. JR4/NOP8 closes12 bytes; all three instructions are reachable.
No source alternatives, new flags, types, data emission, qualifiers,
assembly, constraints, barriers, padding or instruction forcing are used.
The closed496-byte handler, native unlock80, callees, startup and
data bindings remain reference-only, with no C or padding credit.
All259 previous rows, bodies and APIs and the shared78 ledger stay
unchanged; stopped lock48 and earlier private drafts are not retried.

Round 99 independently imports only public SF3 `dbe5e4d`'s complete
`EGSMathArccos`80 after its SF2 native body and both genuine SDK
targets are qualified. The entire182-function own ledger /21,364 bytes,
including the sound initializer72 and getter12, remains unchanged
and counted once. SDK SquareRoot12/ratan2 bodies, tables and
unreachable12-byte tails remain reference-only, not own C.

Rounds 100-101 end private with zero new C or public APIs. The complete
native SDK unlock80 is grounded, but ordinary CDK80 and unchanged-source
PSX80 both place the SP restore before JR instead of in its real delay
slot. Separately, `snd_GetTickRate` at actual `0x800FAEB0` /
January `0x800F8DF4` is closed88 with four real return paths and two
genuine in-span J destinations. Its full signed mode word maps
0/1/2 to120/60/50 and all other words to0. Ordinary CDK84 and the
unchanged-source PSX72 both fail the complete88-byte comparison.
Neither timebox is retried or credited; no return-ABI, qualifier,
assembly, barrier, constraint, padding or flag forcing is used.
The mode word's original type, enum and returned units are not inferred.

Round 102 adds only `snd_GetXAPos`12 at actual `0x800F9A88`,
named January `0x800F79E8`. BEFORE C, the complete adjacent
`snd_PlayingXA`56 plus getter12 is unique as a68-byte context
in all three inputs, with both entries named in both original MAP
orders. The genuine J at28 must target offset40; the genuine
JAL at16 must target the freshly rechecked whole canonical
`snd_GetTick`12, not an arbitrary call target. All three GP-relative
LW fields are individually decoded with the real executable-entry
startup GP. A generic getter shape alone does not establish identity.

The root's full-word load observes January `0x8011D244` /
actual `0x8011F398`. Authored `sf_xa_position_word` is only an
anonymous mutable minimum4 address view, not an original SDK global
name, type, owner, allocation, initial value, signed interpretation,
status, origin, sector or time unit, enum or formal ABI. There is
no normalization, narrowing, guard, write or data emission. The
context's first word and this getter relocate by `0x2154`, whereas
the independently named `done_lag` word relocates by `0x2158`;
no blanket GP/global delta is used.

FIRST ordinary private and identical FIRST public C reproduce
the complete12 on both actual inputs and the whole January original,
using default CDK/G8 and the existing native SDA path with explicit
`_gp`. JR4/NOP8 closes12 bytes and all three instructions are
reachable. No alternative sources, compiler profiles, new flags,
types, qualifiers, assembly, constraints, barriers, padding or
instruction forcing are used. The closed56-byte neighboring routine,
its already canonical callee, startup and data remain reference-only
with no additional C credit. All261 previous rows, bodies and APIs
and the shared79 ledger stay unchanged; every earlier private hold
remains stopped.

Round 103 adds only `snd_IsCurrentTransferComplete`12 at actual
`0x800FC268`, named January `0x800F9BDC`. It reads the full
existing `uint32_t gTransfering` view at January `0x8011D2A8` /
actual `0x8011F400` and returns1 exactly when that word is zero,
otherwise0. JR4 has the real SLTIU1 at delay8: this is not a raw
flag return, byte narrowing, signed comparison or assumption that
the underlying word can hold only zero and one. The SDK name is
retained without claiming a runtime hardware-completion guarantee,
original type, enum, allocation, owner, initial value or formal ABI.
No new type, alias or data definition is introduced.

BEFORE C, the complete canonical `snd_InitLoader`24 plus native
`snd_BankTransfer`300 and getter12 forms a unique336-byte context
on all three inputs. Both original MAP orders name the entries and
the four canonical loader words. Startup GP and all four real SW
bindings are rechecked individually; the parent's LW0/SW260 and
getter LW co-bind the same full transfer word. The parent preserves
three genuine internal J destinations, five genuine JAL fields and
one explicit address low at232 with both fixed LUI definitions
at52/164. All other words, branches, stack operations and error
constants remain exact. The parent's JR292/SP-delay296 closes300
before the separate getter. No opcode3 direct reference to the
getter is observed on any input; this does not establish that it
is unused or assert runtime callers. The whole context, bound data
and named original establish identity, not a generic three-instruction
shape or a guessed address delta.

FIRST ordinary private and identical FIRST public C reproduce
the complete12 on both actual inputs and the whole January original,
using default CDK/G8 and the existing native SDA path with explicit
`_gp`. The definition is added to the existing loader/MIDI source
without changing either prior definition, and only one prototype
is added. All262 previous rows, bodies and APIs and the shared79
ledger remain unchanged. The parent300, its callees, materialized
address, callback ABI, bank layout, startup and data remain reference-only
with no additional C or padding credit. No source alternatives,
flags, qualifiers, assembly, barriers, constraints or instruction
forcing are used; all earlier private holds remain stopped.

Round 104 adds only the shared SF3-derived linear-parameter wrapper88
at actual `0x80023E34`, January `0x80023B7C`, not another own-ledger
routine. Its complete native88, genuine provider1772 and scale-helper104
are independently unique on all three inputs, with both original MAP
orders and exact executable hashes checked before the public source is
read. Canonical and both original/actual private-hold intervals exclude
the new root. The helper is exactly the held round81 scale104 and the
following limiter56 is also held: both remain native-reference-only,
with no private C body read or compiler retry.

The include-only public adaptation copies four16-byte-stride input
records' words0/4/8, requiring only60 input bytes, into a fully written
48-byte local transpose before any output writes. Indexed input reads
avoid even an unused C pointer past that minimum. The full output
pointer is forwarded to the independently qualified native provider,
whose six full-word stores require24 bytes, and its full return is
preserved. These are word views, not original vector16, padding,
fraction, units, status, domain or formal ABI claims. Only the closed
88-byte wrapper receives new C credit; native1772/104 and all held
scalar work remain uncredited references. The own184 routines and
21,388 bytes remain unchanged.

Round 105 adds only the separately attributed SF1-derived XA
query32 at actual `0x8008D804`, January `0x8008BEC8`. Its full
native body, real SF2 PlayingXA56 call and canonical tick/XA
getter/GP/startup context are checked before selecting the public
definition. The low8 result is preserved without boolean
normalization; SF1's different12-byte SDK callee is not transplanted.
Only the closed32 receives new C credit. Native SDK56, existing
getters, boot and data remain references; own184 /21,388 bytes
and every earlier stopped private hold remain unchanged.

Round 106 adds only the separately attributed SF3-derived MIDI
pause16 at actual `0x800FDD7C` and unpause12 at `0x800FDD8C`,
January `0x800FB6F0` / `0x800FB700`. Their generic pair repeats;
identity instead comes from the independently unique whole324
parent/pair context, real GP word roles and canonical voice28
call before public body selection. Full-word1/0 stores through
the minimum4 mapped `gPauseMIDIPlayback` view do not infer an
underlying boolean, initial value, owner or formal SDK return.
The word is before the startup BSS range, not claimed zeroed
by it. Only28 receives new C credit; native parent296, callees,
boot and data remain references. Own184 /21,388 bytes and all
earlier private holds remain unchanged.

Round 107 adds only three separately attributed SF3-derived event
controls totaling40 bytes at actual `0x80105134`, `0x80105140` and
`0x80105150`, January `0x80102D34`, `0x80102D40` and `0x80102D50`.
Their identity is the whole independently unique168-byte parent/control
context, not the repeated generic pause pair. Own MAP labels
`gLockoutEventProcessing` / `gSEventsPaused` bind separate minimum4
full-word views at actual `0x8011F47C` / `0x8011F480`. Only zero/one/zero
stores receive C credit; parent128, its JAL84 callee, boot and data
remain references. Neither word is in the startup BSS range; no
original C types, initial values, owner or formal SDK ABI follow.
Own184 /21,388 bytes and all private holds remain unchanged.

Round 108 adds only the separately attributed SF3-derived XA
constructor24 at actual `0x800F9274` and setter20 at `0x800F9354`,
January `0x800F71D4` / `0x800F72B4`. Whole244, genuine SDK68,
fresh canonical getters, both MAP orders and private interval
gates precede public body selection. The constructor stores a raw
code-entry address, not a boolean query or callback type; the
setter stores three full raw argument words in order, without
narrowing, dereferencing or calling them. Only44 receives C
credit; Tick200, SDK56, getters, boot and data remain references.
Own184 /21,388 bytes and all private holds remain unchanged.

Round 109 adds only the separately attributed SF3-derived
`SysSoundIsXAQueued`24 at actual `0x8008E320`, January `0x8008C850`.
Whole80 query/reference-wrapper context, both MAP orders and private
interval gates precede source selection. A full minimum4 word at
actual `0x80134D2C`, January `0x801362D4`, equals `0xFFFFFFFD` for
result1, otherwise0; neither low-byte nor underlying boolean/queue
state-machine semantics are inferred. Only24 receives C credit;
reference56, its SDK callee entry, boot and data receive none.
Own184 /21,388 bytes and every private hold remain unchanged.

Round 110 adds only the separately attributed SF3-derived game
`SysSoundGetMasterVolume`20 at actual `0x8008CCB8`, January
`0x8008B3E8`, and `SysFlushXA`40 at actual `0x8008CCCC`,
January `0x8008B3FC`. Whole60, independent native SDK112,
fresh canonical Unpause20, both MAP orders and private interval
gates precede public source selection. The getter is a SIGNED
byte load at actual `0x8011F1A4`, January `0x8011D05C`, plus
FULL unmasked A0 index; minimum1 address view is not a capacity,
bounds, units, scale or original-type/ABI claim. Flush preserves
two ordered calls, not an original SDK prototype or return/status
guarantee. Only60 receives new C credit; native SDK112, canonical
Unpause20 and its unchanged barrier C, boot and data receive none.
Own184 /21,388 bytes and every private hold remain unchanged.

Round 111 adds only the separately attributed SF3-derived game
`SysSoundSetReverbDepth`56 at actual `0x8008E338`, January
`0x8008C868`. Whole56 and canonical-query24/root56 context80
are independently unique on all three inputs before public C.
One authored call receives signed low16 A0, signed low16 of
unsigned32-wrapped60 times FULL A1, and full third word3.
This is not signed32 multiplication, float/clamp, a units or
timing-scale claim, original SDK prototype/type, formal return,
status or ABI. Only56 receives new C credit; canonical query24,
SDK callee entry, boot and data receive none. Own184 /21,388
and every private hold remain unchanged.

Round 113 independently reconstructs `DamageSetDamagedCallback`16 at
actual `0x80089298`, January `0x80087C04`, and
`DamageSetDestroyedCallback`16 at actual `0x800892A8`, January
`0x80087C14`. Before first C, the complete60-byte pair/`DamageInit`28
context is unique on all three inputs. Both MAP orders independently
give16/16/28 boundaries and `mDamageDamagedCallback`/
`mDamageDestroyedCallback` labels. Only eight genuine GP fields vary;
all other words stay fixed. Each root's load/store and the reference
initializer's zero store bind the same separate minimum4 word:
January `0x8011D044`/`0x8011D048`, actual
`0x8011F18C`/`0x8011F190`. Real startup GP/BSS, all276 canonical
intervals and554 prior private JSON native-metadata files pass
before source authoring; no peer or held private C is read.

Each authored uint32 interface exchanges FULL raw A0 with its word
and returns the FULL previous value. The mapped names do not prove
original callback signatures, global types, formal prototypes,
initial values, ownership, allocation, status or ABI. The stored
word is not validated, dereferenced or called; there is no narrowing
or boolean conversion. Both complete16 bodies match all three
inputs on the first ordinary private and identical first public
default-CDK attempt, using the existing native-SDA profile and real
GP, without variants, qualifiers, barriers, asm or forcing.
Each has four reachable instructions, JR8/NOP12, not padding.
Only32 receives C credit: `DamageInit`28, its unaligned byte-flag
references, boot and data receive none. No byte extern, array-base,
packed-struct or matcher workaround is introduced. Every old276
row, body and API, shared92 row and private hold remains unchanged.
Own totals become186 /21,420; shared attribution is unchanged.

Round 114 independently reconstructs `LevelGetMenuHogHeader`12 at actual
`0x8002E7FC`, January `0x8002EA8C`. Before first C, complete60
with following reference `LevelGetDeathLandDistance`48 is unique
on all three images. Both MAP orders give12/48 boundaries and the
`gMenuHogHeader` data label twice. Only real GP0, LUI12/LH16 and
the genuine J32 closed to52 vary; all other words, branches,
delays and literals9/17/1024/2112/704 remain fixed. The five
generic LW-GP/JR/NOP12 hits on each image are not independently
qualified identities. Real boot GP/BSS, current278 canonical
intervals and564 prior private JSON native-metadata files pass
before source authoring; no peer or private C is read.

The authored nullary uint32 interface returns the FULL word at
actual `0x8011F5C0`, January `0x8011D468`, without narrowing,
conversion, validation or dereferencing the returned value.
This minimum4 view and mapped name do not establish original
global types, a valid pointer, header layout/content/length,
capacity, ownership, allocation, initial values, status, formal
prototype or ABI. The first ordinary private7.3615728s and
identical first public5.7907743s complete12 match all three
inputs with default CDK/G8 and existing native-SDA/real GP,
without PSX retry, variants, qualifiers, barriers or forcing.
All three instructions are reachable, JR4/NOP8, not padding.
Only12 receives C credit: reference48, its halfword, boot and
data receive none; no units or level-domain claim is inferred.
Every old278 row, body and API, shared92 row and private hold
is unchanged. Own totals become187 /21,432.

Round 117 adds only the separately attributed SF3-derived
`SysSoundSetShootingExciteLevel`52 at actual `0x8008E838`,
January `0x8008CD48`. Own R115 independently qualified the
complete64-byte native callback/root context on all three inputs,
but stopped before compilation because its genuine byte
`0x8011F1A7` was rejected by the old linker validator.
General compiler-byte-extern support was separately published
in tooling-only `c9bad7279d33b371ac9fce26cf072fd62b338921`;
it preserves reserved `_gp` alignment and earns no C credit.
The first proper ordinary private and identical public C now
match all52 bytes on all three images. Only52 receives C credit;
callback12, known Queue entry, canonical caller172, boot and data
receive none. Own187 /21,432, all279 previous rows/bodies/APIs
and every unrelated private hold remain unchanged.

Round 118 separately validates only public SF3-derived `DamageInit`28
at actual `0x800892B8`, January `0x80087C24`. Before selecting
public C, the complete canonical-setters32/root28 context60 is
freshly unique on all three inputs, with both MAP16/16/28
boundaries, real GP/BSS, canonical word bindings/full hashes
and current280/594 prior JSON native-metadata gates.
R113 used initializer28 only as native reference, never C.
The first ordinary private and identical public complete28 now
match all three images with unchanged general byte-extern tooling.
Two full-word zero stores reuse canonical callback slots; separate
minimum1 byte views receive0 and16. These are not original
callback/global types, boolean storage, capacity, timing, ownership,
initial contents or ABI. Only28 receives C credit: canonical32,
boot, data and alignment add none. Own187 /21,432, all280 prior
rows/bodies/APIs/tools/profiles and unrelated private holds stay unchanged.

Round 119 separately validates public SF3-derived
`LevelTimerSetParameterAndDeath`32 at actual `0x8002DCD4`,
January `0x8002DF6C`. Before public C, complete32 is unique on
all three inputs, both MAP orders give32, and real GP/BSS plus
current281/607 prior JSON native-metadata gates pass.
Only two genuine repeated LUI/LW pairs vary; constants,
NOP8, SB-A0 at45, JR24 and SB-A1 at18 in its delay slot stay fixed.
The same minimum4 raw-address word is reloaded between byte
writes. First ordinary private and identical public whole32
match all three images without new profiles, types or barriers.
Only32 receives C credit; neighbor140, boot, data and alignment
add none. Own187 /21,432, all281 prior C/rows/APIs/tools/profiles
and unrelated private holds remain unchanged.

Round 120 separately validates public SF3-derived `LevelDoRestart`68
at actual `0x8002D8D0`, January `0x8002DB68`. Before public C,
whole68 is unique on all three inputs, both MAP orders give68,
and executable/MAP hashes, real GP/BSS and current282/621 prior
JSON native-metadata gates pass. Only five genuine JAL targets
vary. Fresh canonical halt12 and distinct pause actual240 versus
original164 full native hashes bind the last and third calls.
Other callee entries remain address-only, not SDK/game bodies,
original prototypes, status or ABI. One unchanged existing PSX
control resolves the first ordinary CDK's single MOVE-source word;
identical private/public whole68 matches all three images.
Only68 receives C credit: canonical12, pause context, other
entries, boot, data and alignment add none. Own187 /21,432,
all282 prior C/rows/APIs/tools/profiles and private holds remain unchanged.

Round 121 closes the separate own NPC flag getter lead before C:
complete12+564 native context is absent from both actual discs,
and two generic12 hits each are not identity or an actual data
binding. No source, API, compiler attempt or credit follows.

Round 122 separately validates public SF3-derived `LevelGetModel`72
at actual `0x8002D4B4`, January `0x8002D770`. Whole72 is
strictly unique on all three inputs, with both MAP72 extents,
executable/MAP hashes, real GP/BSS and current283/638 JSON
native-interval gates before public C. Only the genuine LUI20/
LW24 pair and JAL32 vary. A minimum4 loaded address word,
full unchanged first input and the original second word address
reach an entry-only callee. The root preserves full raw V0,
stores full zero at the original second input iff V0 is nonzero,
and returns unchanged V0. No guard or boolean conversion is added;
callee effects and original types/bounds/status/ABI remain unknown.
First ordinary private and identical public whole72 match all
three images without retry or new flags/types/barriers/tools.
Only72 earns C credit; entry, boot, data and alignment add none.
Own187 /21,432, all283 prior C/rows/APIs/tools/profiles and
unrelated private holds remain unchanged.

Round 123 independently reconstructs own `LevelGetDeathLandDistance`48
at actual `0x8002E808`, January `0x8002EA98`. This was R114's
native-only reference, never a failed or held C attempt.
Before first C, complete canonical-menu-getter12/root48 context60
is freshly unique on all three inputs, with both MAP12/48 bounds,
executable/MAP hashes, real startup GP/BSS, current284/649 prior
JSON native-interval gates and fresh canonical getter12 hashes/word
bindings. Only getter GP0, genuine LUI12/LH16 and closed J32
to context52 vary; all other words and constants remain fixed.

One signed LH reads minimum2 bytes at actual `0x8012B02C`,
January `0x8012C5FC`. The root returns full1024 if the selector
equals9, full2112 if17, otherwise full704. These are authored
signed-selector/full32-return views, not original global types,
names, level-ID domains, units, timing, ownership, runtime initial
values, status, original prototype or ABI. Both genuine addresses
are naturally word aligned; no extern-alignment workaround is used.
The first ordinary CDK48 differs in six words' branch/arm order.
One unchanged-source existing PSX profile, first private5.359798s
and identical first public5.9398592s, matches complete48 on all
three inputs with G8/G0 and no root GP, new flags, types, qualifiers,
variants, asm, barriers, constraints, forcing or tool changes.
All12 instructions are reachable: closed J20 to40, JR40/NOP44.
Only48 counts; canonical getter12, boot, data and alignment add none.
All284 old C/rows/APIs/tools/profiles, own187 prefix, shared97
and every unrelated private hold remain unchanged.
Own totals become188 /21,480.

Round 124 separately validates public SF3-derived
`LevelRemoveContactMeiXingMsgForRadio`68 at actual `0x8002E670`,
January `0x8002E900`. Before public C, complete120 native context
and independent root68 are each unique on all three SF2 inputs;
both MAP orders give68/52, executable/MAP hashes, real GP/BSS
and current285/663 JSON native-metadata gates pass.
Four genuine LBU/SB fields co-bind byte actual `0x8011F5C4`,
January `0x8011D46C`; actual delayed entry `0x8002E628` and
January `0x8002E8B8` point back72 without callback-body/extent
or original-type claims. First entry-only call receives full0,
then the root reads the byte; if nonzero it clears0 before
queueing the delayed entry, full40 and full0. Units, scheduler
semantics, MeiXing runtime behavior, callback/callee types,
formal returns, original prototypes and ABI remain unclaimed.
First ordinary CDK68 differs only in three scheduling words.
One unchanged existing public PSX profile privately and identically
publicly matches whole68 with native SDA/real GP, no new flags,
types, qualifiers, variants, barriers, forcing or tool changes.
Only68 counts: adjacent52, callback/callee entries, boot, data
and alignment add none. The separate52 private UNLINKED hold
is not read/imported/retried; no farword data contents are read
and no type, array, address, profile or tooling workaround is used.
All285 prior C/rows/APIs/tools/profiles, own188 /21,480 and
unrelated private holds remain unchanged.

Round 125 separately validates public SF3-derived
`iLevelAddingObjectiveMsgDelayedByXA`72 at actual `0x8002E628`,
January `0x8002E8B8`. Its previous use was code entry only.
Before public C, complete callback72/radio68/neighbor52 context192
and independent root72 are each unique on all three inputs;
both MAP72/68/52 extents, executable/MAP hashes, real GP/BSS
and current286/677 prior JSON native-metadata gates pass.
Fresh canonical radio68 hashes and its contact-byte, Queue,
first-callee and callback-entry bindings independently fix this
root's self address and Queue entry. The root reads minimum1
byte actual `0x8011F6D0`, January `0x8011D570`. Nonzero
queues its raw self entry, full1 and full0; zero calls the
other entry with full0. There are no direct root data stores
or direct recursive C calls. Callee bodies, original byte/bool
types, XA state, units, scheduler guarantees, formal returns,
prototypes, callback types and ABI remain unclaimed.
First ordinary private and identical public complete72 match
all three inputs with default CDK/G8/G0 and no root GP,
retry, new flags/types/qualifiers/barriers/forcing/tool changes.
Only72 earns C credit; canonical radio68, neighbor52, callee
entries, boot, data and alignment add none. All286 prior
C/rows/APIs/tools/profiles, own188 /21,480 and unrelated
private holds remain unchanged; no held52 or math/SDK body
is read/imported/retried and no farword data contents are read.

Round 127 first reconstructs own `GameSysFrameInit`8 at actual
`0x8002CA78`, January `0x8002CCBC`. The root is only JR0/NOP4,
with no direct data access, callee, stack-frame setup or allocation.
An empty authored void-call view matches these two instructions;
no runtime initialization, original formal return/arguments,
prototype or ABI is inferred from its name.
Before first C, full64 with adjoining native `GameSysRequestMove`56
is unique on both actual inputs and January, with both MAP8/56
extents, executable/MAP hashes, real startup GP and current287/
689 prior native-JSON gates. Generic empty8 alone is not identity.
Only the reference's two genuine GP halfword fields and real
LUI/indexed-word-store address pair vary; every other register,
stack, arithmetic30, branch20 to52 and delay-slot word stays fixed.
First ordinary private5.5302163s and identical first public5.8632533s
whole8 match all three inputs with default CDK/G8/G0, no root GP,
retries, new types/flags/qualifiers/variants/asm/barriers/forcing/tools.
The initial conservative native audit compared January
`GameSysIsTime` at `0x8002CA64`/28 with the actual frame root,
not the separate January frame root. Explicit January prototype
address fields now check their own input namespace; unknown
fields retain both-root conservatism. No genuine interval overlap,
native mask/source/profile/tool change or held retry is hidden.
Only8 earns C credit. Reference56 and its halfword/indexed-word
bindings, neighbors, boot, data and alignment add none; their
original types/layout/capacity/owner/initial contents remain unclaimed.
All287 prior C/rows/APIs/tools/profiles and shared99 /6,588 remain
unchanged; own totals become189 /21,488.
Fresh full actual build320.398s and independent every-ELF
comparison to both actual discs0.209s preserve all287 old
complete ELF hashes. The measured report has1,962 candidate
entries and431 units, with main287 /28,024 and overall288 /28,076.

Round 128 independently validates only public SF3 terrain-fog28
at actual `0x80015CFC`, January `0x80015C68`, after strict
full100/independent28 uniqueALL3/BOTHMAP16-56-28/hashes/current288/
699 prior native-JSON/realGP gates and fresh canonical fog16/
color56 complete hashes and both input addresses. Only include/
alias prefixes change. First ordinary private5.8408479s and
identical first public5.1314051s whole28 match ALL3 with existing
CDK/G8/native SDA/real GP, no retry/new flags/types/qualifiers/
variants/barriers/forcing/tools. Store unsigned modulo32
`(fullA1 << 16) + signExtendedLow16A0`, not bitwise OR, to
minimum4 word actual `0x8011EC84`, January `0x8011CAEC`;
both MAP `gTerrainFog` labels only. No original types, units,
owner/prior contents, formal return/prototype/ABI, guards or
normalization are inferred. Canonical72/boot/data/alignment
add zero C; own189 /21,488 and all288 prior rows/C/APIs/tools/
profiles and private frame/GPU/math/SDK holds stay unchanged.

Round 129 independently validates public SF3 register-level12
at actual `0x800126F8`, January `0x80012698`. Before public
body/C, full112 with native reference Init100 is uniqueALL3,
with both MAP12/100 extents, executable/MAP hashes, real GP
and current289/709 prior native-JSON gates. Generic12 is not
identity. Only three real GP fields, reference LUI44/indexed
ADDU48/SW52 and five JALs vary; repeated calls76/84 co-bind,
all180/20/loop60-to44/register/stack/delay words stay fixed.
Only include/alias prefixes change. First ordinary private
7.7012294s and identical first public4.7963643s whole12 match
ALL3 with existing CDK/G8/native SDA/real GP, no retries/new
flags/types/qualifiers/variants/barriers/forcing/tools.
The root stores full raw A0 once to aligned minimum4 word
actual `0x8011ECA0`, January `0x8011CB08`, with no calls,
dereference, guard or normalization. Authored uint32/void/
word views imply no original global/argument/pointee types,
bounds, owner/prior contents, formal return/prototype/ABI
or runtime guarantee. Reference Init100/callees/halfwords/
indexed carrier/boot/data/alignment add zero C; all289
old C/rows/APIs/tools/profiles, own189 /21,488 and all
private holds remain unchanged/unread/unretried.

Round 132 independently fixes the naturally aligned halfword-data limitation
in a separate tooling-only publication, `f7bc45f4`. Consistent raw compiler
`.extern symbol, 2` metadata also requires a direct base `lh`, `lhu` or `sh`;
size alone, address-only/byte-only uses, odd addresses and mixed declarations
do not establish the exception. All17 guards pass on both hosts, and a fresh
290-function actual rebuild retains every prior complete ELF hash, C row,
source, API, profile and report. It adds zero C credit and imports no SF1
`access_width` schema or candidate-specific layout/address/flag workaround.

Round 133 resumes independently qualified `SYSGameInit`16 at actual
`0x8002C7CC`, January `0x8002CA54`. R130's declaration-only diagnostic was
not a compiler attempt or C nonmatch. Fresh full68 with canonical time28
and hook24 is unique on all three inputs, with both MAP16/28/24 extents,
full executable/MAP hashes, real startup GP and all canonical symbol
bindings. Canonical frame-init8/request-move56 full64 hashes independently
co-bind the first counter's halfword load/store. Current290 plus725 recursive
prior JSON records pass; seven foreign public SYSGameInit24 entries are
explicit January-native16 references, not prior SF2 C attempts or body imports.

First ordinary private8.0809759s and identical first public5.0659743s
complete16 match all three inputs with default CDK/G8/native SDA/real GP.
Actual compiler size2 declarations and direct base SH instructions prove
both data views; no PSX retry, variants, qualifiers, barriers or new flags.
Two distinct minimum2 halfwords at actual `0x8011EEEC`/`0x8011EEEE`,
January `0x8011CDAC`/`0x8011CDAE`, receive zero. The second is naturally
two-byte aligned, not word aligned. MAP labels alone do not prove original
signedness, object types/sizes, count units/capacity, ownership, prior contents,
formal prototype/ABI or runtime initialization behavior. All four root
instructions are reachable; only16 earns C. Canonical116/boot/data/alignment
add zero, and unrelated stopped candidates remain unread/unretried.

Round 134 resumes the deferred, native-only fog-scrim lead and independently
authors `EGSDisplayRegisterFogScrim`20 at actual `0x80017974`,
January `0x800178E4`. Before C, complete52 with adjoining NoSort32 is
unique on all three inputs; both MAP20/32 extents, executable/MAP hashes,
real startup GP and current291 plus735 recursive prior JSON gates pass.
Only genuine GP SW4/SB8 and reference JAL28 address fields vary; literal1,
registers, stack and all delay/other words stay fixed. SF3's native exclusion
is not SF2 proof, and no peer/private C, header or API is imported.

First ordinary private5.2891527s and identical first public5.5932125s
whole20 match all three inputs with default CDK/G8/native SDA/real GP.
The compiler proves the size1 byte view through the existing byte gate;
no PSX retry, variants, qualifiers, barriers, new flags/profiles or tooling.
Full raw A0 is stored to minimum4 word actual `0x8011F4B4`, January
`0x8011D35C`, then literal1 to minimum1 byte actual `0x8011EC9A`,
January `0x8011CB02`. MAP gFogInfo/gFogScrimFlag labels alone establish
no original argument/global/pointee types/sizes, Boolean/status, owner,
prior contents, formal prototype/ABI or runtime behavior. No root calls,
reads, guards, dereferences or normalization. Five reachable instructions
include JR12/NOP16; only20 earns C. Native NoSort32/entry-only callee,
boot/data/alignment add none; all291 old C/rows/APIs/tools/profiles and
unrelated stopped candidates stay unchanged/unread/unretried.

Rebuild against the local retail executable:

```sh
python tools/match_shared.py --manifest config/sf2_functions.json
```

For a ROM-free CI check against tracked retail fingerprints:

```sh
python tools/match_shared.py --verify --manifest config/sf2_functions.json
```

The same script accepts a different retail executable with `--exe`. Only
source, target addresses, sizes, and hashes are tracked; generated objects
and game bytes stay under ignored `local/` and `analysis/`.

Non-leaf manifest entries can supply a `linker_symbols` mapping to bind
declared external callees to verified retail addresses. The matching tool
validates names and PS1 RAM ranges before writing linker assignments.
Reserved `_gp`, unknown, unsupported-size and code-entry externs retain word alignment.
Compiler `.extern symbol, 1` data permits a byte address; consistent size2
metadata plus a direct base halfword access permits natural halfword alignment,
not odd addresses or address-only/byte-only size inference. Wider/COP accesses
still need aligned effective addresses and valid ranges. Direct code uses
do not inherit these exceptions. The guard does not rewrite generated instructions or count callee
bytes. Run its focused guard tests with `python -m unittest discover -s tests`.

The sector-light getter was also investigated from retail MIPS. Its initial C
draft did not reproduce the full bytes and was not promoted into the verified
source batch. The temporary face-proximity-bit routine was later matched using
SF3 source and is documented in the shared-code batch.
The earlier `SaveVerifyData` draft was resolved and promoted in round 36.
The earlier `iSniperGetHighestSetMode` draft was resolved using SF3 source
and independently promoted in Round 45; see the shared-code batch.
The current `SetDrawTPage` and `snd_GetRealMIDIStream` drafts remain local
because their compiled bytes differ from retail.
The `snd_GetSoundVol` and `snd_MIDITo360Pan` drafts likewise remain ignored
and uncounted: neither pinned compiler reproduced their multiple retail
return sites. `EGSMiscMemcpy` was inspected but not promoted to matching C.
`SysSoundGetStereoFlag` at `0x8008CC64` is a new 12-byte retail match on both
discs. The January 17 prototype map names it immediately after
`SysSoundSetStereoFlag`; the retail getter reads the same GP-relative flag that
the adjacent setter writes. Retail returns the flag's zero test, while the
prototype returns the raw flag. The tracked C is matched only against retail.
The direct-JAL target at `0x8005689C` is an eight-byte routine that clears
the word at argument offset `+4` in its return delay slot. Natural C matches
both retail discs. January SF2 `SYPHON.MAP` names the identical eight-byte
prototype routine `SpriteDestroyMulti`, immediately before `SpriteSetMultiXY`;
the retail `SpriteSetMultiXY` is also immediately adjacent. SF1's recovered
`SpriteDestroyMulti` has the same target hash. A typed `SfSpriteMulti.count = 0`
probe matches SF2 retail; the tracked source and report now use the mapped
name and type.
The 12-byte direct-JAL target at `0x8007B740` reads a word at `GP+0x518`
and returns whether it is zero. Natural C matches both retail discs. The
original function and global names are not yet established.
The 32-byte direct-JAL target at `0x80017E8C` returns 1 for a null source;
otherwise it copies the word at source offset `+12` to the output and returns
0. Its natural C matches both retail discs. The January SF2 prototype map
identifies the aligned 32-byte routine as `EGSAnimGetFrame`; its code differs
only at the relocated jump target. SF1's recovered source uses the same
`SfAnim.frame` layout. The tracked typed source and report use the map-backed
name and match both retail discs.
The 16-byte direct-JAL target at `0x8008357C` returns a word from
`0x801348D8`. Its natural C matches both retail discs. The original function
and global names remain unresolved.
`SysXAGetQuipID` at `0x8008D824` returns a sign-extended halfword from
`0x80134D24`. Its natural C matches both retail discs. The January SF2 map
names the unique same-shape prototype interval. The global name and value
semantics remain unresolved.
`SYSMovementInit` at `0x80066B44` clears two GP-relative words. The January
prototype map places the same four-instruction shape at `0x80066264`, with
version-specific GP offsets; adjacent `iMovementInfoInitPathInfo` has the same
retail address shift. The named C matches both retail discs.
`SetNextTickAllowMsgLongText` at `0x800AA090` raises the unsigned global
`gNextTickAllowMsgLongText` only when the new value is larger. The January
prototype has a unique same-shape 32-byte body and names both the routine and
global. Typed C matches both retail discs.
`CheckCallback` at `0x800F4CB4` returns the zero-extended halfword at
`0x8011BDF2`. The January map names its 16-byte counterpart at `0x800F2BD4`;
the preceding `VSyncCallbacks` and following `SetIntrMask` routines align
with the same retail code shift and instruction shapes. The natural C matches
both retail discs. The halfword's original name remains unknown.
`iTranslateString` was later matched using SF3 source and is documented in
the shared-code batch.
`iTextGetWindowOffsets` was later independently matched using
SF3 source and is documented in the shared-code batch.

The adjacent camera helpers `GameCameraSetScrimFlag` (`0x80037940`, 8 bytes)
and `GameCameraSetScrimFR` (`0x80037948`, 12 bytes) write observed camera
offsets `+0x132C` and `+0x1328` respectively. The latter masks its value to
eight bits before storing a word. January SF2 `SYPHON.MAP` names both
prototype intervals; each complete prototype body has a unique raw-identical
retail main-code hit. Natural C rebuilds both exactly on Disc 1 and Disc 2.

`NPCGetGeneratorNumRemaining` at `0x800801C8` indexes 16-byte generator
records through a global pointer and returns the first word masked to 11
bits. Its January prototype 28-byte body has the same six of seven
instructions; only the global address differs. `iCollisionGobjGetLowCeilingBox`
at `0x80091B80` follows two observed object pointers and writes a box
address to an output pointer. Its January counterpart has the same six of
seven instructions, with retail using `+0x160` where the prototype uses
`+0x15C`. Both natural C routines rebuild their 28 retail bytes exactly
on Disc 1 and Disc 2. The complete struct layouts and global name remain
unresolved.

`ResetProbTimers` at `0x8004B9DC` clears observed state fields at `+0x3E`
and `+0xDC`, stores `0x80000000` at `+0xE0`, and copies a global word to
`+0xE4`. Seven of eight instructions match the January prototype interval
at `0x8004B460`; only the global address differs. Natural C rebuilds all
32 retail bytes exactly on both discs. The full state layout and global
name remain unresolved.

`CdLastPos` at retail `0x800F5D1C` returns the address of the last CD
position buffer at `0x8011D1D4`. The January prototype map names its
12-byte counterpart at `0x800F3C3C`; the only instruction difference is the
buffer address. The adjacent mapped `CdSync` position supports the retail
code shift. Authored C reproduces the full 12 bytes on both retail discs.

`SpriteFootFxTextureGet` at retail `0x80056D28` returns a record in a
44-byte-stride texture table starting at `0x8012EBE4`. The January prototype
map names the 36-byte counterpart at `0x800565EC`; eight of nine instruction
words are identical, and the remaining word relocates the table from
`0x801301AC`. Authored C reproduces all 36 retail bytes on both discs.

`NPCDisableGenerator` at retail `0x80080F14` clears bit 15 in the first
word of a 16-byte generator record. The January prototype map names its
40-byte counterpart at `0x8007FBD0`; nine of ten instruction words are
identical, and the remaining word relocates the table pointer from
`0x8011D460` to `0x8011F5B8`. Authored C reproduces all retail bytes on both
discs.

Four short wrappers now rebuild exactly on both retail discs:
`EGSDisplayNoSort` (`0x80017988`, 32 bytes),
`EGSGeometry_ReverseTransformPoint` (`0x8002881C`, 32 bytes),
`EGSGeometry_ReverseTransformVector` (`0x8002883C`, 40 bytes), and
`GameCameraDisplay` (`0x800357E8`, 32 bytes). The January map names all four
prototype counterparts. Each differs from retail in exactly one relocated
call instruction; the callee symbols in the reconstructed C remain explicit
address labels where their original names are not established.

## Resumed round 139: camera list flush

Independently authored `EGSDisplayFlushCamera` reproduces the complete 72 bytes
at retail `0x8001792C`, January `0x8001789C`. The respective SHA-256 values are
`3471e473aa10004c8d906e284b2b79cff381426858b965a19b8ace4f71c529a5`
and `34a8b0da33260765330d65e2acee80ae90acd4c406a96f87227caca482d3ed91`.
Before C, the whole 124-byte root/FogScrim20/NoSort32 context and the
canonical 88-byte `EGSListFlush` provider are each unique on both retail
discs and January. Both prototype MAP orders independently establish the
72/88 boundaries, and direct-call sites `0x80016B8C` / `0x80016ACC` identify
the entry. Complete input hashes, boot GP and 515 current rows plus 1,864
current/prior metadata files are checked without reading held C.

The initial conservative audit is preserved. Nine apparent overlaps are
existing Text44 actual addresses compared with coincident January coordinates;
their complete actual target hashes independently identify the correct image.
The remaining record is failed Fuzzy emission: its explicitly recorded
64-byte native target ends at the next MAP-established entry, whereas its
nonmatching 68-byte compiler output is not a larger native interval.
Only these exact hash-pinned records are qualified, without general
metadata skips, width/mask changes, source variants or held-body retries.
The failed Fuzzy body remains stopped, unshared and uncredited.

FIRST ordinary private 10.2037369s and identical FIRST public 13.0411858s
reproduce whole 72 on all three inputs with existing CDK/G8/default-G0.
The byte-pointer input is a naturally word-aligned minimum-160-byte view:
four ordered calls to the existing typed `EGSListFlush` receive base offsets
140, 144, 148 and 152, followed by one full word-zero store at 156.
This preserves call order and potential aliasing without a root guard,
GP access or indirect call. It does not establish original object/head/field
types, layout, owner, array size, count, capacity, units, formal prototype,
return, ABI or lifetime/runtime guarantees. All 18 instructions, including
the real JR64/NOP68 delay, are reachable; no padding is credited.
Only the new root earns 72 C bytes. Existing provider88/reference20/32,
native removal entry, caller, boot and data earn none.

Own SF2 main totals become 221 functions / 22,604 bytes. Shared main remains
6,620 bytes; combined main is 322 / 29,224. Overlay code stays 20,056,
initialized data 2,032 and all 22 unique partial mission scopes across
43 placements remain target-only. The legacy INIT52 alias remains included
in the overlay total, not added again for its separately validated ledger row.

## Resumed round 142: HMD point-sector lookup

`EGSDisplayGetHMDSector` reproduces the complete 76 bytes at retail
`0x8001926C` and January `0x80018D00`, with respective SHA-256 values
`751bac98baa294158726c065b4acc33a54ba93fc1e52a90f87a8baa8ae339329`
and `4eb333cc6add5abd4ed42aa2edb171b3686e25965ed2ed55df8af5b6a879385b`.
The complete 132-byte provider-and-predicate context is unique in both retail
inputs and January; only two genuine JAL fields vary. Both map orderings,
input hashes, boot evidence, all 516 current rows and 1,888 recursive JSON
receipts were checked before C, with no overlaps.

The routine reads a word address at input offset 12, copies three referenced
words at offsets 20, 24 and 28 into a local vector, negates its Y word modulo
32 bits and forwards it to the existing canonical `EGSDisplayGetPointSector`.
That complete 208-byte callee already has shared C and remains unchanged;
it earns no new credit. The new bounded views require a naturally word-aligned
minimum 16-byte input and minimum 32-byte referenced region. These are not
original types, layout, ownership, vector capacity, formal ABI or runtime
safety guarantees. No null guard is invented. The unsigned subtraction and
explicit signed conversion preserve PS1 word negation without a signed-overflow
input assumption. All 19 instructions, including the real JR and delay slot,
belong to the target; no padding is credited.

The initial private declaration conflicted with the already published point
API. Its gcc exit-33 preprocessed and assembly artifacts are preserved; no
object, ELF or byte-comparison result existed. Reconciliation uses the existing
`SfAddress` return and signed position API, rather than a compiler profile or
instruction-shaping variant. The first valid API-reconciled ordinary CDK build
matches all three inputs, and public C is identical to that valid private body.
Default G8/G0 and all existing guards remain unchanged. The adjacent
`EGSDisplayHMDInActiveSector` 56-byte target still has its separate failed
60-byte first emission held, unshared, uncredited and unretried.

Own SF2 main becomes 222 functions / 22,680 bytes; combined main becomes
323 / 29,300. Shared main remains 6,620 bytes, overlay code 20,056,
initialized data 2,032 and all 22 unique partial mission scopes across
43 placements remain target-only. The legacy INIT52 alias is not counted again.

## Resumed round 143: animation-sector query

`EGSDisplayGetAnimSector` reproduces the complete 80 bytes at retail
`0x800192F0`, January `0x80018D84`. Their SHA-256 values are
`ba28c9da0204aac09a89e4c1edc440daf116633b5dcbf4b8cd05c6af1c2d9da9`
and `daf9ffb65a2bda33d54393969e42b33af2bf5dcf86c82dcdd0609f067f598310`.
The whole routine is unique in both retail discs and January with only its
genuine JAL field varying. That call binds the complete canonical HMD76,
which in turn binds canonical Point208; both full callee bodies remain exact
and uniquely identified. Both map orderings, input hashes, boot evidence,
517 canonical rows and 1,907 recursive JSON receipts were checked before C.

The conservative audit retained five apparent overlaps. Four are exact
January callback12 records at `0x80019330`, not retail query coordinates;
the original input and complete target hashes distinguish them. The fifth
is the failed HMD predicate's emitted 60 bytes versus its native 56-byte
target ending at the new query entry. Original observations and separate
qualification receipts are preserved; no general skip, mask, width, body
retry or credit rule was changed.

The routine forwards both inputs to canonical HMD76, returns signed `-1`
for a null result or zero word at offset zero, otherwise follows word
addresses at offsets 16 and 32 and returns the signed halfword at offset 2.
The bounded returned, intermediate and leaf views require minimum 20, 36
and 4 bytes with natural alignments 4, 4 and 2. They do not establish original
types, field layout, capacity, ownership, formal ABI or runtime safety.
No later null checks are invented. All 20 instructions, including JR72
and NOP delay76, belong to the native target; no padding is credited.

The first ordinary private build and identical first public body reproduce
all 80 bytes on all three inputs using unchanged CDK G8/default G0. There
are no source, type, qualifier, barrier, compiler-profile or instruction-forcing
variants. Canonical HMD76 and Point208 earn no new credit. The separate failed
HMD56/60 predicate and all older held candidates remain unread and unretried.

Own main becomes 223 functions / 22,760 bytes; combined main becomes
324 / 29,380. Shared main stays 6,620 bytes, overlay code 20,056,
initialized data 2,032 and all 22 unique partial mission scopes across
43 placements remain target-only. The legacy INIT52 alias is not added again.

## Resumed round 148: native NPC hook installer

`npcSetupHooks` reproduces the complete 72 bytes at retail `0x80077658`,
January `0x80076798`, with hashes
`0df40c7ca772094cade80cd96f4f293f68741d27362e6b0c342aae6ad125c8a2` and
`52d325d872f24930645995eb27ddf9861d34911f8621a4b45a3f1dd58608dc37`.
Both map occurrences name the original 72-byte interval. All three full
executables, real startup/GP pins, previous JR/delay and next prologue were
checked. Only four real absolute LUI/load-or-store address pairs differ;
the complete remaining instructions and side-effect order are identical.
The routine has no calls or GP references and includes its store delay slot.

Before C, 519 canonical rows and 1,990 recursive JSON receipts were audited.
The only three conservative interval/MAX observations were this new native
receipt's three exact-image roots, explicitly with zero C attempts/credit.
No prior same-image C/hold was found. Complete ALL3 payload raw direct-transfer
and address-word scans found no root/interior incoming observations.
Independently, GARAGE's complete 1,496-byte native reference caller forms
A1/A2/A3 as `0x8014B990`, `0x8014BEDC`, `0x8014C6F0` before its real JAL at
file `0x744` to this retail entry; signed LH at `0x738` supplies A0.
This proves a raw four-argument reference, not original callback signatures
or runtime registration/invocation.

The existing `gGobjArray` pointer-word binding was cross-checked with both
map occurrences and canonical `SysPostMessage`'s complete old ELF and both
actual inputs. The native root reads the indexed object address, stores full
A1/A2/A3 words to `0x80134ABC`, `0x80134AB4`, `0x80134AB8`, then follows the
object's address at offset 28 and ORs `0x40000` into pointee word 4.
January maps the three destinations to offsets 8/0/4 from `npcIQHookTable`
at `0x8013605C`. These are three observed word slots, not a recovered original
table declaration or capacity. Minimum views are four bytes for the pointer
and indexed words, 32 for the object, eight for the flags pointee, and 12 for
the three hook slots, all naturally aligned to four. No bounds/null guards,
original layout, ownership, lifetime or formal callback ABI is invented.

SF3's native 72-byte metadata supplied a semantic lead, not imported C.
SF2 saves the indexed object address, then stores the three raw words
**before** dereferencing/updating object flags. SF3's subsequent native report
describes the same order. The earlier comparison overinterpreted an unordered
peer summary, not an independently established cross-game difference.
This provenance correction changes no SF2 source, API or binary, and no peer C
body was read or imported.
The first ordinary private and identical public C each match all 72 bytes
on all three SF2 inputs with CDK G8/default adapter G0, no GP and no variants.

Own main becomes 224 functions / 22,832 bytes; combined main becomes
325 / 29,452. Overlay code stays 20,096, including the separately published
GARAGE40 mission match; data stays 2,032. This round adds no mission/caller,
global/data, duplicate-copy or legacy INIT52 credit.

## Resumed round 151: SF3 crouch-release source reuse

`npcCrouchRelease` reproduces all 140 bytes at retail `0x80087758`,
January `0x80086168`, with hashes
`e1e591ee7acdc273e0fcbf47460a6b18f1848b5e75d31d785ef52a1e73ced4f1` and
`e014a81ca3f285f997b1383059d409b0072060babf689fba7bc32b2760cccf74`.
Before reading SF3 C, all three full inputs/startup/GP pins, both map names,
unique complete closed CFGs, all reachable words, incoming raw transfers
including COP branches, and 2,035 owned JSONs were checked. No prior caller
C/hold or overlap with the 325 canonical main functions was found.
Only genuine JAL64 and internal J72 address fields differ; J72 targets +100.

The JAL targets native `CASRequestAction`212 at retail `0x80042CF4`,
January `0x800427E0`. Its complete unique CFGs and precise two absolute
LUI/LW pairs, seven GP operands, internal jump and three calls to existing
`iCASRequest`56/`EGSListFind`64/`EGSListAdd`100 were independently bound.
Fourteen foreign bitfield coordinates and 18 callee-only scalar observations
were individually resolved without granting callee C/hold clearance.
The next entry at +140 is a separate mapped JR/NOP8 stub, not a prologue.
The uncredited prologue at +148 has different January/retail frame sizes.

Before C, 1,920 original-instruction cases checked ordered nonstack accesses,
values, saved registers and true R3000 load/branch delays on all three inputs.
They include 624 genuine calls into the **real native** 212-byte callee,
not a mock. Forty-two actual expiry-store/global-alias cases distinguish
the caller's fresh post-call flags reload; only the callee's selected
early-return/expiry paths were tested, not all its behavior or three helpers.

Only then was SF3's public source imported from
[`25d8365`](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/25d8365138aa51b504137e318290c54269eab3d9),
blob `a38fdf44ba2ca8f6b82a6e24c70155c1b2c79281`.
Only the header include changes. The function body and external calling-view
alias remain unchanged; its exact primitive declarations were present before
the first private attempt. First ordinary private and public C match the
whole 140 bytes on all three inputs with existing CDK/default G0, no GP,
new types/flags/qualifiers, compiler variants, barriers or retries.
This is SF3-attributed reuse, not independently authored SF2 C.

Input word28 supplies the cached state address. State word0 bit80 selects
conditional request(signed input halfword2, 12) when flags word4 bit200 is
clear; the other arm sets bit200. Then byte22 becomes 255 and a **fresh**
word4 is masked to clear bit100. Minimum input/state views are 32/23 bytes,
naturally word aligned; the halfword is naturally aligned to two. These
are observed accesses and a reconstructed call view, not original layouts,
capacity, ownership, formal return ABI, null/lifetime or runtime guarantees.

Own main remains 224 / 22,832; shared main becomes 102 / 6,760 and combined
main 326 / 29,592. Physical matched code becomes 520 functions / 49,688 bytes;
the raw 521 C rows include the already-accounted legacy INIT52 alias.
Overlay code remains 20,096, initialized data 2,032 and all scope denominators
unchanged. Native callee212/old helpers/next stub and functions/GARAGE caller
add no C, data or duplicate credit. Round 150's first-C PathInfo104-to96
nonmatch remains stopped, private, unshared and uncredited.

## Resumed round 152: SF3 sound-excite word store

`SysSoundSetExciteConstant` reproduces all 12 bytes at retail `0x8008E86C`,
January `0x8008CD7C`, hashes
`71d774dc230ea79f8def741852f2854bea652d74fa169b019bc6bf97d540a91d` /
`4e3eebaeffb0024cdc650fb028f4d78b73ba5285835bee349f5620314ccc731f`.
Before any candidate words, 2,071 owned JSONs contain zero overlapping
MAX intervals, root/interior scalar values, scalar-list observations or
named C paths. The conservative scan includes large size fields, bare
hexadecimal and signed32 values; no namespace or MAX waiver is used.

Identity requires the existing whole canonical
`SysSoundSetShootingExciteLevel`52 at retail `0x8008E838` / January
`0x8008CD48`, not generic12 shape. All three authenticated full images and
real startup GPs, both map names and the +52/next12 boundary, unique
complete52/12/context64, separate closed reachable CFGs, all raw incoming
transfers including COP branches, and current 326 main ranges are checked.
All 521 prior complete ELFs and source/API/tools/scopes are retained before C.
The 64-byte context contains two routines, not a newly credited function.

Only the SW's GP-relative low16 field varies. Genuine signed displacements
1352/1432 select retail `0x8011F1AC` / January `0x8011D064`; these are decoded
independently, not obtained with a blanket GP shift. The minimum view is
one naturally aligned four-byte cell. All raw A0 bits are stored, followed
by JR/NOP, without data loads, calls, readback or a V0 write. Before reading
public C, 1,296 original three-instruction cases check ordered stores,
canaries, initial cell/V0 values, all registers and the actual delay slot.
These are not host-C or engine/runtime calls.

Only then is public SF3 source
[`494d12c`](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/494d12c2c6eed2f0bb9320f44c92ba6bc344cfb3),
blob `2c1fa1984a7e30692c17dc4b581597633de031f3`, imported with only the
header include changed. Its exact uint32 extern and function declarations
are present before first private C, and the header stays identical through
first public C. Both first controls match all three whole12 bodies using
the existing CDK-G8/dont-force-G0 recipe selected from native GP evidence
before source read. There are no type/source/qualifier/compiler/PSX/profile/
flag/barrier/address-binder variants or retries. New-file LF formatting is
completed before its first public marker/compiler.

This adds only 12 SF3-attributed main bytes, not newly authored SF2 C.
Own main remains 224 / 22,832; shared main becomes 103 / 6,772 and combined
main 327 / 29,604. Physical matched code becomes 521 functions / 49,700 bytes;
the raw 522 C rows retain the legacy INIT52 alias without duplicate credit.
Overlay code stays 20,096, initialized data 2,032 and all scope denominators
unchanged. No old52/callback/word-data/GP credit, original signedness,
formal return ABI, allocation, ownership, initialization or runtime
guarantee is inferred.

## Resumed round 153: SF3 shooting-excite byte clear

`iSndExciteShootCB` matches all 12 bytes at retail `0x8008E82C` and January
`0x8008CD3C`, hashes
`1f14ce9be8e56bd8132262c8018f0e8d61cff69d6e50da5487f072ebd4758e00` /
`e47610bee2f570edbbbbb16e64a4a3f642a4f8ff8a2db1c0ee3019d7c3c7f1ab`.
The 2,100-JSON pre-word census finds zero ordinary overlapping MAX intervals.
All 48 scalar roles, four text references and 23 named C paths are individually
resolved as old successful52/raw code aliases, native-only context, public
positive sources or disjoint compiled caches, not a prior callback C trial.
A deliberately broader camel-case/end/list-pair scan produces 1,984 possibilities:
1,348 symbol addresses mistaken for lengths/ends by their names, 363 native
BSS endpoints paired with explicit data starts beyond the candidate, 222 caller
site enumerations, 19 native hit enumerations, 30 image code scopes and two
call-target index entries. Each exact node and image/field role is resolved,
not waived. Seeking only headers/string/symbol/section tables in all 1,097
historical/current linked ELFs finds zero executable-section MAX overlaps;
five size-zero absolute code aliases are not emitted callback definitions.
No held C or executable section is opened by that metadata audit.

Fresh full-image/startup-GP/MAP checks then independently pin the whole unique
callback12 and canonical shooting52/context64 on all three inputs. The canonical
52 starts +12, materializes this exact raw code entry, and writes byte1 to the
same byte that the callback clears. Its next canonical wordstore12 is also
unchanged. Both original MAP occurrences, closed/reachable separate CFGs, all
loaded-word incoming transfers including COP branches, all 327 old main ranges,
all 522 prior complete current ELFs and source/API/tools/scopes are checked.
Neither generic12 shape nor the old code-address alias alone supplies identity.

The only varying field is genuine SB-zero GP-low16 at byte0. Signed offsets
1347/1428 independently select retail `0x8011F1A7` / January `0x8011D060`.
This is the existing minimum-one-byte, naturally one-aligned view, not a forced
word alignment or inferred boolean/global owner. Before public C/API selection,
9,216 original three-instruction cases cover all 256 initial byte values,
three A0 values, two V0 values and two six-neighbor canary patterns. Each observes
only one zero-byte store, real JR/NOP delay and all 32 registers preserved.
There are no loads, calls or V0 writes; this is not a host-C or runtime test.

Only then is public SF3
[`ea2191e`](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/ea2191e27d38c40ca93efd285b6c1112d78ff6eb),
blob `65e42792f7da9fd9c3a8ff226baa69f939128995`, reused with only include and
existing byte-alias spelling changes. The existing uint8 extern is unchanged;
the exact void prototype is added before first private C and the header stays
identical through first public. Both first ordinary controls match whole12 on
all three inputs with the exact existing parent52 CDK-G8/dont-force-G0 recipe
selected before public source/API read. No source/type/qualifier/profile/PSX/
compiler/flag/binder variant or retry is used. New-file LF formatting precedes
the first markers. Local pre-body proof-script schema/lookup stops precede all
candidate words and C; they do not erase the old R115 pre-compiler validator
history preserved by R117.

Only 12 SF3-attributed main bytes are added. Own main stays 224 / 22,832;
shared main becomes 104 / 6,784 and combined main 328 / 29,616. Physical code
is 522 functions / 49,712 bytes; raw 523 retains the legacy INIT52 alias.
Overlay code remains 20,096, initialized data 2,032 and all denominators
unchanged. Old52, raw code-entry alias, Queue reference, wordstore12 and byte
data gain no duplicate credit. No original callback/return ABI, bool type,
ownership, initialization, service registration or runtime behavior is inferred.

## Resumed round 155: SF3 FriendlyInit word clear

`FriendlyInit` reproduces all 12 bytes at retail `0x800B8E80` and January
`0x800B6FD8`, hashes
`98d400c8901ba67f75f0353211f293e4407ca05dbfbfcfbf34fe9329c311360c` /
`582c4f27aa10c91ac3a1a6d6228e7ffe15ecdc50e7d8ce6d45ddbdb1f018293e`.
Both original MAP occurrences pin its 12-byte boundary immediately before
`CollisionClearFakeFaces`152. That entire unique canonical body is identical
on all three own images and already matches C; the new whole12 and combined
164-byte context are independently unique, with closed/reachable separate
CFGs. Generic three-word store shape and adjacency alone are not identity.

Before new candidate words, all 2,135 owned JSONs and 1,102 historical/current
ELF header/section/symbol inventories are audited, with zero emitted MAX overlaps.
The 5,867 ordinary and 8,541 supplemental conservative range possibilities are
traced individually to 548 exact original field-role nodes. Copied observations
do not become new physical C ranges. Typed caller/hit/index enumerations,
linker-symbol addresses, separately paired BSS bounds and full reviewed code
domains are distinguished from function extents. Seven explicitly foreign
SF3 AUGUST coordinates remain foreign, not primary SF3 retail or either own
SF2 input. One scalar, five texts and 19 C-path STAT-only roles are resolved.
A historical whole-provenance-node assertion stops before native words;
the exact old published node is then authenticated and only its already-closed
R153 report/source digest differences are permitted. No range is waived.

All three full images, real startup/GP, both MAP boundaries, 328 old main
ranges, 523 prior complete current ELFs and source/API/tools/scopes are checked.
Raw loaded-word transfers including COP branches and literal address words
have no outside-root interior references. Genuine SW-zero GP offsets1776/1844
select retail `0x8011F354` / January `0x8011D200`, minimum4/natural4.
Before peer source/API, 3,264 original-instruction cases use 68 initial word
patterns, four A0 values, two V0 values and two eight-neighbor canary patterns.
Only one zero-word store occurs, with the real JR/NOP delay and all32 registers
preserved. These are not host-C, callee, mock or runtime invocations.

Only then is public SF3
[`25a2bd1`](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/25a2bd10c310f5d9ad7fe59a370947a260e3b361),
blob `cbf8cd210bc67b47f42aa5f4e01ec6861acba425`, reused. Only the include changes;
the uint32 extern and body remain unchanged. The exact public file-scope
extern and common-header void prototype are installed in the own common
header before first private C, because the lifter strips source-file
declarations. Both first controls match whole12 on all three inputs with the
existing canonical GP-word-store CDK-G8 recipe selected before peer source,
not the neighboring152's PSX recipe. A public Python-template CRLF/LF setup
stop precedes its first compiler and changes no candidate source, header,
profile or binding. No C failure, type/qualifier/profile/flag/PSX variant or
retry is hidden. Header/body stay identical through first public.

Only 12 SF3-attributed main bytes are added. Own main stays 224 / 22,832;
shared main becomes 105 / 6,796, combined main 329 / 29,628. Physical code
is 523 functions / 49,724 bytes; raw524 retains the legacy INIT52 alias.
Overlay code remains 20,096, initialized data 2,032 and all denominators
unchanged. New FIRST-private emitted .text16 MAX ranges
`[800B8E80,800B8E90)` / `[800B6FD8,800B6FE8)` are retained, not counted as
16 native bytes or waived for future candidates. The preceding round's five
Crouch140/.text144 overlaps still block its proposed adjacent8 before body
read or C. No original global/return ABI, bool, allocation, owner, initialization,
registration or runtime claim follows from either source name.

## Resumed round 157: SF3 NPC deactivation word exchange

`NPCSetDeactivateCallback` reproduces all 16 bytes at retail `0x800875D4`,
SHA-256 `42930687cb3bc5129ef4d0e512cf6009df40a74787cd1f7bbf5889cb805e9fec`,
on both retail discs. It loads the previous raw word into V0 before storing
full raw A0 to the same aligned minimum-four-byte cell, `0x8011F174`, through
real GP `0x8011EC64`; JR/NOP returns the previous word. This is not a void
setter, callback invocation, validation or atomicity claim.

Before any context words, 2,174 JSON pins and 1,107 historical/current ELF
metadata inventories yield zero executable MAX overlaps. All 466,095
conservative observations trace to 979 exact origin-role nodes, with five
scalars, ten texts and 16 C-path stats individually resolved. Two existing
`NPCInitData` ELF symbols are zero-size ABS STT_NOTYPE external-address aliases
`InitCallee_800875C4/D4`, not callee C/native/MAX extents. All 524 previous
complete current ELFs, 329 old main ranges, source/API/tools and scopes remain
unchanged before C.

Separate complete canonical `npcCrouchRelease`140 at `0x80087758` derives
context40 at canonical-412 and selected16 at canonical-388. Whole40, the
8+16+16 MAP-metadata layout, and selected16 are unique on both actual inputs.
Strict context40 SHA-256
`9250688ce0b44fda4dd8b3536f2a626c587811c4b1fdf2ae7cb60ae5d6c89e1c`
clears only the four genuine GP signed-low16 fields at bytes8/12/24/28;
every other bit is fixed. Context raw SHA-256 is
`ac3ec5f219f3da278aac255c48c242c00743843a3bafc8d9d390503462312166`.
The intervening372 and held8 are not read as bodies or context148.
Loaded-word transfer/address-field probes exclude held8 as a source, so no
complete-global incoming-absence assertion across those two unsearched words
is made. There are no searched outside-interior or literal-address hits.
Before peer source/API, 36,992 original four-instruction cases execute the real
R3000 load and JR/NOP delays: 68 old words, 68 new raw words, two initial V0
values and two eight-neighbor canaries on each retail image. Only V0 receives
the old word; other registers and neighboring bytes remain unchanged.

Public SF3
[`3c68dd3`](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/3c68dd3e1b3dab9a6a1473643da28efe33214efc),
blob `942bff1dc161adaeb1e574f6b7b714e8fd9fbcaf`, is read only after those
gates. Only the include changes. The exact extern and prototype precede first
C; existing `SfAddress` remains the unchanged uint32 view, not an original
callback-target signature. Own same-native16 `DamageSetDamagedCallback`
preselects CDK/default-G8 with `--dont-force-G0`, not a transferred SF3
profile. First private4.092s and unchanged first public3.842s each match
whole16 on both retail discs, with no variants or retry. Each emitted
`.text16` MAX is retained as `[800875D4,800875E4)`.

January `0x80085FE4` remains **unqualified and uncompiled**. The peer-reported
raw J at `0x800D6A40` targeting interior `0x80085FE8` is not dismissed using
the large `gPCHan` MAP interval. No new January16/context40 words or caller body
are selected, and no January C target is added.

Only 16 SF3-attributed main bytes are added. Own main stays 224 / 22,832;
shared main is 106 / 6,812 and combined main 330 / 29,644. Physical code is
524 functions / 49,740 bytes; raw525 retains the legacy INIT52 alias.
Overlay code remains 20,096, initialized data 2,032 and all denominators
unchanged. Sibling8/16, context40, canonical140, original16, gaps and word data
earn no extra credit. No original ABI, owner, allocation, initialization or
runtime behavior is inferred; all previous native/emitted MAX holds remain.

## Resumed round 161: first enemy query reset

`npcReturnFirstEnemyNPCID` now matches **36 selected bytes** at retail
`0x80077EFC` on both discs and January `0x80077048`. The immutable public
source is SF3 `7fd9fa7215171c341ba9fb80ff4da25e8102a6a0`,
`src/recovered/npc_return_first_enemy_id.c`, Git blob
`537cf07961d1d2e1af561f4154abfeae1cef90d2`; only its include changes.

Identity comes from the original MAP's complete224-byte
`npcReturnNextEnemyNPCID` immediately followed by this36-byte caller,
not the generic short wrapper alone. Complete260 is unique on all three
authenticated inputs, with closed/reachable native CFGs and strict normalized
SHA-256 `d77a28055d9b88ad86cbc2a9c649a05da660ccb7e5c3514cf956c64c34f81837`.
Normalization clears only the six genuine GP low16 fields, two adjacent
signed HI16/LO16 pairs, four genuine JAL26 fields and the separately verified
internal J26 field recorded in the ledger. All other bits remain fixed.
The224-byte predecessor is **reference-only**, never executed or compiled.

Before public C/API, 3,840 original caller-only cases cover real load and
JAL/JR delays, rawA0 forwarding, opaque provider clobbers/return, outgoing16,
SP/RA/callee-saved preservation, neighboring byte canaries and object+28/cursor
aliases. The caller clears exactly one byte **before** the provider observes
the raw object address and returns its rawV0 unchanged. The native reference
actually consumes A0 through object+28/nested+4: a no-argument thunk is not a
supported view. Existing `SfAddress`/`int32_t` and a minimum extern byte1 are
observational views, not original formal types, arity, structure, ownership,
capacity, return signedness or runtime proof. Data allocation/credit is zero.

The fresh pre-native census resolves 9,928 range observations from2,228 JSONs
and1,110 ELF metadata inventories. A separate finite metadata extension
screens January's prospective full48, resolving9,958 range roles,37 scalars,
21 texts and one authenticated public-source STAT from2,238 JSONs, with no
owned ELF MAX/symbol collision. Only exact unchanged **NONPHYSICAL** role
certificates are reused; no different-root physical clearance is inherited.
Incoming probes retain explicit held/next12 exclusions and do not establish
complete global incoming absence.

The ordinary own `SysScriptEvent` CDK call-frame/RA16 scheduling and
`EGSDebugInit` GP-byte-store recipe fixes gcc2.7.2cdk/defaultG8 with
`--dont-force-G0` **before** public C/API. First private and unchanged first
public builds match all three inputs, without source/type/profile/flag/linker
variants. The exact primitive declarations precede the first private lift;
the header and body remain identical through both first public emissions.

**This is symbol-exact isolated emission with a nonexclusive tail, not an
in-place48-byte patch or exclusive forward-allocation admission.** Each real
linked module has only `.text48`: retail `[80077EFC,80077F2C)` or January
`[80077048,80077078)`, with STT_FUNC36 at offset0 ending77F20/7706C.
The entire allocated sections, symbols and object relocations are inspected:
the final12 are zero alignment **outside** the symbol, with no fallthrough,
branch/relocation, storage or bound API dependency into them. Standard
object-only reginfo/ABI metadata is separately retained, not a runtime
allocation; the unchanged linker discards it.

All first/later full48 extents remain conservative observations for **future
distinct-candidate** guards, never clipped to36. The existing77F20 entry and
unproved target-only212 row remain uncredited, as does January's next MAP
entry7706C. No next12 native bytes are decoded to make padding match.
Reference224, context260, section48, neighboring routines, GP and data gain
no additional credit. R154/R158/R112/Path and every independent hold remain.

An outer first-public driver protected the old private log but failed to
specialize its hyphenated logfile name **after** the actual compiler
completed. That actual raw console/returncode is unrecoverable; it is not
recreated or claimed retained. All first actual ELF/object/generated source,
manifest and build JSON remain, and independently reproduce the exact36 and
full48 zero-tail conditions. The actual first public compiler is **not**
rerun; January's first public compiler runs once with its own retained log.
A temporary metadata-row nesting error is corrected separately; all107 old
root ledger rows and top-level metadata remain value-identical. No C/API,
profile or native-guard change is hidden by these administrative repairs.

Only36 SF3-attributed main bytes are added: shared main107/6,848, combined
main331/29,680, own main224/22,832 unchanged. Physical code is525 functions/
49,776 bytes; raw526 retains the legacy INIT52 alias. Overlay code20,096,
initialized data2,032 and all denominators remain unchanged.

## Resumed round 162: clearing the player no-fall byte

`PlayerClearNoFallFlag` adds16 exact bytes on both retail discs at `0x8004140C`
and January at `0x80040ECC`. Public SF3 source `56af94a6402153813f3e35805c39bdf52f88fe87`,
blob `8913ac7edd3b228d78d7f88b9783d8bebc8ab516`, changes only its include.
Original MAP `ParachuteCAS96` plus selected16 gives the strict complete112
identity in the ledger; the original flag maps to `gPlayerNoFallFlag`.
The parent's separate word is `gParachuteSystemGobjID`, not a joystick actor.
Parent96 is reference-only, never executed/C, and the known `SysPostMessage796`
call target gains no new credit. All metadata roles are resolved before
new words; only exact unchanged nonphysical semantic certificates are reused.

The selected16 performs one minimum byte1/natural1 zero store, clobbers AT
only, preserves V0/SP/A0/RA and returns through JRRA/NOP. There are960 own
original register/memory/delay cases before public C/API. Void/no-prepared-slot
is an authored view, not original formal/return ABI, bool, owner, layout or
runtime proof. Own existing absolute-byte-store and leaf-return precedents
preselect ordinary PSX/defaultG0 before peer source; first private and unchanged
first public match all three inputs without variants. Each actual entire
allocation is exactly `.text16`, symbol16, no padding/hidden allocation/data:
retail `[8004140C,8004141C)`, January `[80040ECC,80040EDC)`. Logs and exit status
are kept at distinct preflighted private/public paths.

Only16 unique main bytes are added: shared main108/6,864, combined main332/
29,696, physical526/49,792 and raw527 including legacy INIT52. Own main224/
22,832, overlay194/20,096, initialized data2,032 and denominators are unchanged.
All R161 full48 observations, neighboring unproved212 and R154/R158/R112/Path
and other historical reservations remain unchanged; no complete incoming
absence is asserted across held exclusions.

## Resumed rounds 163-164: generator maximum-active field

The separate mapped `ParachuteCAS96` research stops at its first private
actual C96-to96 nonmatch. Its complete emitted96 `[800413AC,8004140C)`,
private source, original header, compiler log and exit status remain held.
No January/public compilation, variants, retries, C credit or rollback of the
adjacent confirmed no-fall16 occurs.

`NPCSetGeneratorMaxActive` now adds48 exact main bytes: both retail discs at
`0x80080334`, January at `0x8007EFF0`. SF3 `4dd2552` supplied a source-free
identity lead only; the C is independently reconstructed using the existing
SF2 generator-family source and minimum pointer-word view, not imported peer C.
The original MAP has both named48 occurrences. Only the genuine adjacent
LUI2/LW2 lower16 fields at8/12 differ across the complete48; strict normalized
SHA-256 is `b30a76588d6e6e599ffe7f27a43c8f1e08459d0faf52abdc87539f2877e92dc1`.

The routine computes wrapped32-bit `base+(index<<4)` before dereferencing,
then replaces only bits11..13 of one fullword with the low3 limit bits. Its
sole store executes in the JR delay slot. The pointer word is the existing
generator binding at retail `0x8011F5B8` / January `0x8011D460`; no new storage,
16-byte original record, bounds, ownership or formal/return ABI is claimed.
All4,896 own original cases cover each limit bit, raw-index wrap, pointer-slot
aliasing and real load/JR delays. Scoped incoming queries retain every old
unsearched exclusion; no complete incoming absence is inferred.

Own same-family ordinary CDK/defaultG0/[] is fixed before source. First
private5.8899584s and unchanged first public6.0281168s match all three inputs,
without variants. Each actual full allocation is only `.text48`/STT_FUNC48:
retail `[80080334,80080364)`, January `[8007EFF0,8007F020)`. No tail, hidden
runtime allocation, adjacent code or data gains credit. Distinct preflighted
logs, exit status and full allocation metadata are retained immediately.

Own main becomes225/22,880; shared main remains108/6,864, giving333/29,744
combined main. Physical code becomes527/49,840; raw528 retains the legacy
INIT52 alias. Overlay194/20,096, initialized data2,032 and all denominators
remain unchanged. All527 previous complete positive ELFs, old matched units,
R163 full96, R161 full48/neighbor212 and all other independent holds remain.

### Resumed round 165: generator force flag

The original MAP independently names `NPCSetGeneratorForceFlag`48 at
`8007F020`; both retail discs bind the complete counterpart at `80080364`.
Only the genuine adjacent LUI2/LW2 lower16 fields at8/12 change between
images. The same canonical generator pointer word is read before wrapped
32-bit index/address arithmetic. A single fullword load/store replaces only
bit14 with the input's low bit; the store executes in the JR delay slot.
There is no original16-byte record, bounds, owner, formal-return ABI or data
claim.

Before native bytes, a fresh66.883s query checks2,352 JSONs and1,126 complete
ELF headers with no allocated overlap or interior symbol. All15,718 range
roles, four exact exclusive-END scalars and six original target-only region
mentions are resolved. Eight END-plus-size aliases are finished as deltas
from four immutable R164 nodes without repeating15,710 resolved roles; the
initial STOP remains. Five named source STATs are the existing positive
R16448 emissions, not force-flag C. Unproved target-only native remainder
and every independent reservation remain intact.

### Resumed rounds 167-169: closest equivalent angle

The camera lookup80 remains native-only: its January/retail stride constants
differ, without an existing shared-source target selector. The first actual
`SYSCasInit`36 C attempt did not match; its entire private48 allocation
`[80041C94,80041CC4)` stays frozen, with January/public C unattempted.

`getClosestEquivalentAngle`56 independently qualifies at retail `8002F890` /
January `8002FB90`. A fresh2,446-JSON/1,137-entire-ELF full64 MAX query and
18,325 resolved roles precede native bytes. Both CFGs close; only internal
J26 fields20/36 change, each targeting entry+48. All6,144 own true-delay/
wrapped32/output-word cases pass before public C/API. One minimum4 natural4
output receives the first angle or a single wrapped +/-4096 correction when
the signed wrapped difference lies outside[-2048,2048], not iterative modulo.

Own ordinary CDK/defaultG0/[] controls are fixed before reading immutable
public SF3 `35051590`/blob `ceba7360`. Only its include changes. First private
and unchanged first public match both retail inputs and January. An actual
post-build hex-base/ELF-field bookkeeping error is repaired from the retained
exact ELF/object/stdout/exit; that compiler is never rerun. Complete actual
`.text64[8002F890,8002F8D0)` and January `[8002FB90,8002FBD0)` are retained:
STT_FUNC56, final8 emitted zeros outside the symbol, no hidden allocations.
No native next8 is read; no exclusive64, neighboring body, original formal/
numeric-return ABI or data credit is claimed.

Only56 shared bytes are added: own227/22,944 plus shared109/6,920 gives
336/29,864 main, physical530/49,960 and raw531 including the legacy INIT52
alias. All530 prior entire positive ELFs, old matched units, overlays,
initialized data2,032 and every independent native/emitted hold remain.

All4,896 own original native wrap/alias/real-delay cases pass before C.
The existing own generator-family CDK/defaultG0/[] profile is locked first;
first private6.028472s and unchanged first public11.241s match all three
inputs. Actual allocations are exactly `.text48`/STT_FUNC48, retail
`[80080364,80080394)` and January `[8007F020,8007F050)`, without tails,
hidden runtime allocations, retries or variants. Unique first logs, exit
statuses and whole artifacts remain.

Only48 own bytes are added: own main226/22,928 plus unchanged shared108/
6,864 gives334/29,792 combined main. Physical code becomes528/49,888;
raw529 retains the legacy INIT52 alias. Overlay194/20,096, initialized
data2,032 and all denominators stay unchanged. All528 previous entire
positive ELFs, old matched units, R16396, R161 full48/neighbor212 and every
other hold are preserved.

### Resumed round 166: level-specific object callback word

`UseSetLevSpecObjCallback`16 is independently reconstructed at retail
`800AC6A4` / January `800AAA4C`. Both original MAP occurrences and the
`gObjectInteractionCallback` word label, adjacency to own unchanged
`IsWideDoor`84 and authenticated real GP bind identity; a tiny generic
GP instruction shape alone is not the evidence. Only signed LW2@0/SW4@4
displacement fields change between inputs. Minimum4 natural4 slots are
retail8011F2E8/January8011D194. Native LW captures the prior fullword before
SW writes rawA0; the prior value returns inV0. Nothing calls or dereferences
the stored word.

A fresh53.800s query covers2,387 JSONs/1,131 entire ELF headers without
allocated overlap, interior symbol or named C path. All9,584 range roles,
one entry scalar and three target-only names are resolved; four historical
driver coordinate aliases are delta-closed without repeating9,580 resolved
roles, retaining the initial STOP. All1,536 own native cases preserve real
load/JR delays, other registers and eight neighboring bytes. Own positive
`DamageSetDamagedCallback` supplies the same native16 CDK/defaultG8/
`--dont-force-G0` recipe before source. First private6.290559s and unchanged
first public5.434s match both retail discs and January without variants.
Every real emission is only `.text16`/STT_FUNC16, retail
`[800AC6A4,800AC6B4)` / January `[800AAA4C,800AAA5C)`.

Only16 own bytes are credited, not neighbor84/context100, callback
implementation, original function-pointer signature/formal ABI, validation,
atomicity, ownership, initialization or data. Own main227/22,944 plus
shared108/6,864 gives335/29,808; physical529/49,904 and raw530 preserve the
INIT52 alias. Overlay194/20,096, initialized data2,032 and all denominators
remain unchanged. All529 previous entire positive ELFs, old matched units
and every independent reservation remain intact.

### Resumed round 170: script THIS identity predicate

`ssTHISIsEqual`20 is independently reconstructed at actual75 `800B0A00` /
January `800AEF18`, following only SF3 `d385be9` source-free metadata.
Fresh full32 MAX checks2,486 JSONs/1,142 entire historical-current ELFs,
with zero allocated overlap, symbol or C path. Exact pinned R166 independent
driver-coordinate facts resolve only20 aliases after STOP;11,914 completed
roles are not repeated. All12,288 own cases execute real LW/JR delays:
one minimum4 natural4 full32 word is compared with low16 of raw A0.
Only nativeV0/A0 change; no stores, calls or stack work occur.

Own accepted CDK/G8/no-forceG0 controls are fixed before C. No peer
C/API/profile/vector is read. First private and unchanged first public
match all3 inputs. Each entire `.text32` is retained, actual
`[800B0A00,800B0A20)` / January `[800AEF18,800AEF38)`, STT_FUNC20.
The12 emitted zero tail bytes are nonfunctional/NONexclusive; native next12
remain unread. ONLY THIS20 counts: no paired40/module48, ssDATA C, original
formal/global-name/type/layout/owner or data claim.

Own228/22,964 plus shared109/6,920 gives337/29,884 main, physical531/49,980
and raw532 with the old INIT52 alias. All531 old entire positive ELFs,
matched units/scopes/data2,032 and every private/fullspan hold remain.

### Resumed round 172: script object activation distance

`ssGobjSetActivationDist`32 is independently reconstructed at actual75
`800B1C0C` / January `800B0140`, after SF3 `4a3f529` source-free metadata.
Fresh full32 MAX checks2,536 JSONs/1,148 entire historical-current ELF
headers;12,592 roles resolve with exact unchanged source/node/field-role
facts and no allocated overlap, symbol or C path. No peer C/API/profile/
vector is read. The pointer word independently equals existing own
`npcSetupHooks` bindings for `gGobjArray`, actual8011EEFC/January8011CDBC.

All12,288 own original cases preserve both LW load delays and the JR-delay
byte store, including negative low16 indices, wrapped addresses and byte
aliases of either input word. The routine reads the pointer word and one
selected address word, then changes only low8(rawA1) at object+37. These
are minimum4/natural4 input-word and minimum1/natural1 output-byte views,
not new global ownership, a native4record, table/object allocation, bounds,
original formal/numeric-return ABI, source layout or data credit.

Own canonical CDK/defaultG0/[] is fixed before C. First private and unchanged
first public match all3 inputs without variants. Each entire `.text32`/
STT_FUNC32 is retained, actual `[800B1C0C,800B1C2C)` / January
`[800B0140,800B0160)`, with no emitted tail or hidden runtime allocation.
Only32 own bytes count; SF3-source reuse stays84/5,504.

Own229/22,996 plus shared109/6,920 gives338/29,916 main, physical532/50,012
and raw533 with the old INIT52 alias. All532 previous entire positive ELFs,
matched units/scopes/data2,032 and every private/fullspan hold remain.
The preceding own cheat predicate's first actual native28/C32 nonmatch
remains private/frozen; its whole32 reservation is retained with no retry,
January/public C or credit.

### Resumed round 175: XA frame-callback wrapper

`SysXASetFrameCB`44 is independently reconstructed at actual75 `8008D87C` /
January `8008BF40`, after SF3 `a3bc200` source-free metadata. Fresh full48
MAX checks2,583 JSONs/1,153 entire historical-current ELFs,20,170 exact
source/node/field-role resolutions, one entry scalar and three target-only
names, with zero allocated overlap, symbol or C path. No peer C/API/profile/
vector is read. Own canonical `snd_SetXACallbackFunction`20 already admits
actual800F9354/January800F72B4; its entire ELF and both native bodies remain
independently pinned, not inferred from a peer's narrower provider scope.

All6,144 own cases execute real JAL/LW/JR delays, a24-byte stack frame and
RA word at frame+16. The wrapper calls the canonical receiver once with
fixed opaque code address, rawA0 and zero; an opaque provider stub clobbers
all caller-saved GPRs without preventing SP/RA restoration. The referenced
callback address, actual8008D834/January8008BEF8, is not dereferenced,
invoked or assigned an original callback ABI. Its72-byte MAP interval is
reference-only, unread and uncompiled; the incomplete byte-array extern
is only an address alias, not data/array ownership or a callback definition.

Own ordinary CDK/defaultG0/[] wrapper controls are fixed before C. First
private and unchanged first public match all3 inputs. Each entire `.text48`
is retained, actual `[8008D87C,8008D8AC)` / January `[8008BF40,8008BF70)`,
STT_FUNC44. The final4 source-emitted zero bytes are nonfunctional/
NONexclusive; native next4 remain unread. Only44 new bytes count, not the
provider20, callback72, an exclusive48 allocation, data or original ABI.

Own230/23,040 plus shared109/6,920 gives339/29,960 main, physical533/50,056
and raw534 with the old INIT52 alias. All533 previous entire positive ELFs,
matched units/scopes/data2,032 and every private/fullspan hold remain.
The Show/Hide48 candidates remain native-reference-only at their unresolved
raw incoming-field gates, with no C/profile/API or emitted48 claim.

### December 4: independently gated handoff integration

The unpublished ChatGPT and Claude handoff exports were reviewed against
published base `23f26fe4f8a9d6edb7d43828496afc991c4abd60`, not accepted on
their publication claims. During verification, external commit `7aedd467`
published the ChatGPT batch. Reconciliation preserves that commit and all its
source files: seven already-public eligible entries are retained without
double credit, eleven additional entries add 2,924 bytes, and eight
unsupported mission rows lose 4,568 bytes of coverage. The net change from
that incoming head is -1,644 code bytes, not a new eighteen-function batch.
The accepted unchanged-source subset relative to `23f26fe` contains 17 MAIN
entries: seven C routines (2,852 bytes) and ten original hand-written assembly
reconstructions (2,600 bytes). A separate MOSCOW3 C callback adds 240 mission
bytes. These 18 entries add **5,692 code bytes and zero data bytes**.

| MAIN entry | Retail address | Native bytes | Category |
| --- | --- | ---: | --- |
| `snd_SoundTickHandler` | `80104B40` | 496 | C |
| `UseAddUseString` | `800AAB28` | 336 | C |
| `UseRemoveUseString` | `800AAC78` | 448 | C |
| `iGameCameraGetAdditionalYOffsetDuringHang` | `800319E8` | 144 | C |
| `EGSDisplayRegisterHMD` | `80016204` | 164 | C |
| `EGSDisplayTransformWorldPointToScreen` | `80015B6C` | 288 | C |
| `iTargetProbMotion` | `8004B1F8` | 976 | C |
| `StoreMyGP` | `801052F0` | 16 | Assembly |
| `MyGP` | `80105300` | 24 | Assembly |
| `TheirGP` | `80105318` | 16 | Assembly |
| `GetSp` | `800F9264` | 16 | Assembly |
| `EGSDisplaySetupGTE_SP` | `8001AAE8` | 700 | Assembly |
| `iegsSetupGTE_800D2168` | `8001B380` | 700 | Assembly |
| `EGSDisplaySetupGTENoLight` | `8001D17C` | 476 | Assembly |
| `iegsDisplay_800D5824` | `8001F498` | 424 | Assembly |
| `iegsAddColorSaturate` | `8001D634` | 156 | Assembly |
| `iegsLoadGTEMatrix` | `8001D5EC` | 72 | Assembly |

Every proposed entry first matched its complete native target with unchanged
source and recipe. Exactness alone was insufficient: the complete emitted
allocations were independently compared with historical holds, current native
roots, and each other in their actual image or module namespace. Intersecting
proposals remain uncredited and unregistered; none was cropped, retuned, or given
credit because only its function symbol matched. January-only allocations
remain separate from actual-retail allocations.

In particular, the proposed 528-byte script-event handler starts inside the
existing 92-byte helper's full 96-byte emission. The existing helper's row and
source are preserved; neither the proposed handler nor its companion rename
gets new credit. GARAGE, TRAIN2 and SLUMS2 proposals similarly remain pending
where full emissions intersect other retained roots. All historical
Cheat/CAS/parachute first nonmatches and native-only holds remain independent.
The eight mission source files already published by `7aedd467` are retained
unchanged without coverage; the other 23 new MAIN proposals remain private.

The accepted sources are verified by the repository's actual retail,
SDK-library, data, host-guard and report workflow with one matching worker.
Complete first and integration emissions are retained locally. For example,
`EGSDisplayRegisterHMD` has a 164-byte function and a retained 176-byte text
allocation; its 12 trailing bytes are not additional code credit or native
ownership. No original C ABI, object layout, return contract, or behavior beyond
the independently reproduced retail instructions is inferred.

The 48-byte `_patch1Array` is addressed and written as data by `_Patch1`;
the 96-byte particle slot is zero in retail and populated at runtime by the
existing copy wrapper. These two ranges reduce the code denominator by 144
bytes, receive no C/assembly/data credit, and do not remove the particle
routine's separate 16-byte epilogue. The main report's matched-byte increase
is 5,452; denominator corrections are not presented as recovered bytes.

### Sound-loop stop: independent retail reconstruction

`ObjectSoundBlockLoopStop` at `0x80045244` adds **208 authored C bytes** in
`src/recovered/sf2_object_sound_block_loop_stop.c`. January's authenticated
MAP supplies the name at `0x80044CD8`; existing actual-retail callsites and
the exact neighboring routines supply the retail binding. This is not a new
January-body match or an imported SF3 C/API/profile.

The routine decrements and clamps the count at block offset 4, searches the
remaining signed-word IDs for the descriptor's signed halfword at offset 2,
shifts later IDs left when found, and writes the tail sentinel even when the
ID is absent. Nonzero low-seven descriptor flag bits invoke the existing
canonical `ObjectSndGenStop` with the full opaque word at block offset `0x38`
and the unchanged descriptor pointer.

The unchanged default PSX compiler profile produces one entire 208-byte text
allocation, exactly `[0x80045244,0x80045314)`, with no other allocated section.
All bytes match retail SHA256
`40519041595bb641e819fa0a22bad4a14534ccd94da71e5e17c9a4d9f5624467`.
Three preceding ordinary source versions emitted 192, 192, and 208 bytes but
were not byte-exact. Their complete sources and ELFs remain private and
uncredited; equal length alone did not establish a match.

Actual native execution, each entire emitted guest routine, and the actual
function bodies compiled for high64 hosts under UBSan agree in 8,192 cases
per version. These use genuine load/branch delays, the existing native/C
80-byte provider, guarded disjoint objects, signed ID endpoints, missing IDs,
all counts 0 through 12, selected negative counts down to -32,767, and full
opaque 32-bit handles. Count-zero cases also place two-byte descriptors at a
real guard page so an unnecessary halfword read fails. Only the provider's
external two-word `SysStopSong` boundary is modeled, with controlled memory
effects and caller-saved clobbers; its complete execution is not claimed.
Malformed `INT_MIN` counts, excess capacity, overlapping objects, original
complete layouts, and general host/guest equivalence are outside this domain.
All earlier independent reservations and unsupported mission exclusions remain.

### Sector-depth GTE leaves: assembly only

`EGSDisplaySectorOnScreen` at `0x80020714` and `EGSDisplaySectorNearestZ`
at `0x8002081C` add **604 hand-written-assembly bytes**, not C or data.
Their authored positional labels follow the January MAP leads at `0x8002009C`
and `0x800201A4`; this is not a retail symbol-table or cross-image body-match claim.

The independent retail reconstructions are in
`src/asm/egs_display_sector_on_screen.s` and
`src/asm/egs_display_sector_nearest_z.s`. Both are closed leaves without calls.
Explicit RTPT commands, COP2 transfers, pipeline NOPs, trapping ADD instructions,
and reserved-register comparisons support the existing hand-written-GTE
classification. No C wrapper, inferred complete layout, or new API is introduced.

The unchanged repository assembly profile produces sole complete text allocations
of **264** and **340 bytes**, exactly `[0x80020714,0x8002081C)` and
`[0x8002081C,0x80020970)`. Every emitted byte equals retail SHA256
`a28182d59a671fd7bc0a3091ffd7f05cdc801f1389dde2f66cc3b78e363244c3`
and `eb1bd7963ff8107a48e5c58531e4925d20370361212551b3bd8fbfcfb0d99d5c`,
respectively. There is no padding, overlapping allocation, normalization, or
candidate-specific profile change. Native instruction identity is the evidence;
independent GTE-effects execution, host equivalence, and a C ABI are not claimed.
All previous holds and the unregistered mission-source exclusions remain intact.

### SF3 hand-written assembly ports: assembly only

Eight SF3 hand-written-assembly sources assemble and link exactly at their SF2
retail addresses, adding **2,196 hand-written-assembly bytes**, not C or data.
Each fills its whole unrecovered allocation between existing manifest rows or
retail call-target boundaries; there is no padding, overlap or profile change.

| Routine | SF2 address | Bytes | Source | SF3 address | SF2 SHA256 |
| --- | --- | ---: | --- | --- | --- |
| `__reloc` | `0x80010000` | 16 | `src/asm/reloc.s` | `0x80010000` | `70b0847b92faaef84590d6f18acb020f55723d31ec1c05cee4c009a7f8e4f090` |
| `EGSMiscWordCopy` | `0x8001072C` | 36 | `src/asm/egs_misc_word_copy.s` | `0x8001072C` | `2eeb0c6cb133c59803054b28f0685ba9eaf71a8c51c4e614bda24de6282491af` |
| `iegsDisplay_8001D98C` | `0x8001D358` | 436 | `src/asm/iegs_display_8001d98c.s` | `0x8001D98C` | `b7e5cd298606b6bfa29e9f32d252be6222567022c22cbbaf015a30ca76d9025b` |
| `iegsDisplay_8001DB40` | `0x8001D50C` | 224 | `src/asm/iegs_display_8001db40.s` | `0x8001DB40` | `ca47296dded52679c458ecd03070d8f91555e97f3b3947237e0dfc94a4a02279` |
| `iegsDisplay_8001DD04` | `0x8001D6D0` | 456 | `src/asm/iegs_display_8001dd04.s` | `0x8001DD04` | `588d9be8edc3ec6c7bb34bf4c9f66c1880486901e3489f990f82eecfc4586c8e` |
| `iegsDisplay_8001DECC` | `0x8001D898` | 432 | `src/asm/iegs_display_8001decc.s` | `0x8001DECC` | `bc98bb4c258c76d3db8bb85583f43d98df747de798f45f1465a0f27ebb2f9e5d` |
| `iegsCheckScreenSplit` | `0x8001F404` | 148 | `src/asm/iegs_check_screen_split.s` | `0x8001FAFC` | `b005ed1333a46398dec1e13a5de0c442646cf61249976fe69c7a7f68a98d2719` |
| `iegsDisplay_800213C8` | `0x80020C84` | 448 | `src/asm/iegs_display_800213c8.s` | `0x800213C8` | `d996707f4343a53d497a5c47abcaf0829f6ee9c7ff96f1b02d6ddb1d51de5cde` |

`EGSMiscWordCopy` and the `__reloc` trampoline are byte-identical to SF3
apart from `__reloc`'s relocated `__relocDispatch` target (`0x8002A094`).
The word copy is the previously noted unnamed 36-byte entry filling
`[0x8001072C,0x80010750)`. Natural C under gcc 2.7.2-cdk, 2.7.2-psx and
2.8.1-psx uses `v0`/`v1` and does not match. The display routines keep their SF3
address suffixes. SF2 differs only in relocated `jal` targets and four
SF2-specific operand groups, written into the sources from the SF2 bytes:
the GTE data base `0x8013CC50`, a record field at offset 4, record strides 16
and 28, and the global word `0x8013E6DC`. Trapping arithmetic, explicit `$at`
use, raw GTE command words, non-ABI register interfaces and `addi` on `sp`
support the hand-written classification. No holds or mission exclusions change.

### SF1 hand-written assembly ports: assembly only

A masked comparison of SF1's 60 hand-written-assembly sources against the
remaining SF2 gaps found three more routines. They assemble and link exactly at
their SF2 retail addresses, adding **1,748 hand-written-assembly bytes**, not C
or data. Each fills its whole retail call-target unit with no padding or overlap.

| Routine | SF2 address | Bytes | Source | SF1 address | SF2 SHA256 |
| --- | --- | ---: | --- | --- | --- |
| `EGSDisplaySortSmallHMD` | `0x8001B63C` | 1,068 | `src/asm/egs_display_sort_small_hmd.s` | `0x800D2424` | `307c83b93840932792c8d948390206ee99f1e7709b1139d95a3f4a9d320cec04` |
| `iegsDisplay_800D5680` | `0x8001F2E0` | 292 | `src/asm/iegs_display_800d5680.s` | `0x800D5680` | `a091d4a65caf4f1e31e9d1a4b772ebe82a0b4b75ad4bfa9c1028552093f4f7a9` |
| `iegsDisplay_800D59CC` | `0x8001F640` | 388 | `src/asm/iegs_display_800d59cc.s` | `0x800D59CC` | `46bd4cae6857148130ae81f94ff9971734f1f406b42e525051ce888f5289df0e` |

SF2 differs from SF1 only in relocated calls and data addresses, written into
the sources from the SF2 bytes. The external calls bind to the already-credited
`iegsSetupGTE_800D2168` (`0x8001B380`) and to the unrecovered units at
`0x8001F264`, `0x8001F7C4` and `0x80020E44`. That binding is not an ownership
or C claim. `EGSDisplaySortSmallHMD` lies outside the held HMD interval
`[0x8001ADA4,0x8001B380)`. Trapping arithmetic, `$at` arithmetic, raw GTE
operations, scratchpad addressing and non-ABI register interfaces support the
hand-written classification. No holds or mission exclusions change.

### SF3 C ports: relocation masked

A masked comparison of SF3's matched C functions against the remaining SF2 gaps
found eight functions whose SF3 retail bodies differ from SF2 only in
relocations. Their SF3 sources, ported with block-scope declarations, rebuild
all **3,680 C bytes** exactly at their SF2 retail addresses.

| Function | SF2 address | Bytes | Source |
| --- | --- | ---: | --- |
| `iPickupHandleMatchedWeaponID` | `0x800ABD98` | 240 | `src/recovered/sf2_pickup_handle_matched_weapon_id.c` |
| `CollisionGobjSetFaceDepthInfo` | `0x8008FA8C` | 112 | `src/recovered/sf2_collision_gobj_set_face_depth_info.c` |
| `iFriendlyLinkUpEdges` | `0x800B9EB4` | 1,144 | `src/recovered/sf2_friendly_link_up_edges.c` |
| `iPlayerOpenWeaponMenuCheck` | `0x8003D088` | 324 | `src/recovered/sf2_i_player_open_weapon_menu_check.c` |
| `LevelObjectiveFail` | `0x8002DF04` | 464 | `src/recovered/sf2_level_objective_fail.c` |
| `iMovementUpdateLoop0_2` | `0x800689E4` | 596 | `src/recovered/sf2_i_movement_update_loop0_2.c` |
| `iJoystickSetCamtrollerMode` | `0x80056064` | 160 | `src/recovered/sf2_i_joystick_set_camtroller_mode.c` |
| `iMovementGobjUpdateParentChildRotation` | `0x800675B0` | 640 | `src/recovered/sf2_i_movement_gobj_update_parent_child_rotation.c` |

Call and data targets are decoded from the SF2 bytes and bind to existing SF2
names (`mLevelObjectives` 0x80127CA0, `gWeaponInfo` 0x8012F624, `gPlayerInfo`
0x8012A574 and others). SF2 differs from SF3 in three field offsets, taken from
the SF2 bytes: the player interface pointer is at +216 (SF3 +240), the camera
frames are at `gPlayerInfo` +224 and +1596 (SF3 +248 and +1676), and
`mLevelObjectives.parameterOn` is at +130 (SF3 +139).
`CollisionGobjSetFaceDepthInfo` keeps SF3's `-fno-cse-follow-jumps`. Each whole
linked `.text` allocation stays inside its gap with no neighbour intersection
in either direction, and none lies in a held interval (the movement185 hold
is at 0x80065DC8). Other SF3 hits are withheld: they are held families,
private holds, or allocations that would intersect a neighbour.

### SF3 C port: HotboxIDMatchToObjectID

A ninth relocation-only SF3 hit, `HotboxIDMatchToObjectID` (SF3 retail
`0x800A7E68`), matches the 592-byte SF2 routine at `0x800A541C` once calls and
data addresses decoded from the SF2 bytes are bound (`gLevData`,
`gTerrSector`, `gTerrSectorCount`, `EGSDisplayGetSectorRotBoxList`,
`TerrainSectorIsCached` and others). The ported source,
`src/recovered/sf2_hotbox_id_match_to_object_id.c`, rebuilds all **592 C
bytes**. Its padded linked allocation (`0x800A541C`-`0x800A566C`) touches no
covered interval.

### Original C named from the January SYPHON.MAP

Three gap routines are named by bracketing them between matched retail
neighbours whose prototype addresses appear in the January prototype
`SYPHON.MAP`. Their globals are named by decoding the prototype bodies. Each is
original C that rebuilds the retail bytes exactly (**1,320 C bytes**).

| Function | SF2 address | Bytes | Prototype | Source |
| --- | --- | ---: | --- | --- |
| `iAnimateBarBox` | `0x800596E0` | 272 | between `InterfaceRadarRemoveGobj` and `iAddTargetCursor` | `src/recovered/sf2_ianimate_bar_box.c` |
| `npcReserveGrenade` | `0x8007C640` | 352 | `0x8007B414` | `src/recovered/sf2_npc_reserve_grenade.c` |
| `NPCDoDamage` | `0x80081EBC` | 696 | `0x80080B5C` (696 bytes) | `src/recovered/sf2_npc_do_damage.c` |

- `npcReserveGrenade` is the only retail routine between the matched
  `npcFindGrenade` and `npcFreeGrenade`.
- `NPCDoDamage`'s prototype size equals its retail size. It lies at the same
  offset from the matched `NPCIncapacitate` anchor, and it makes the same calls.
- `iAnimateBarBox` builds with `gcc-2.7.2-cdk`. The other two build with
  `gcc-2.7.2-psx` and gp-relative small data (`-G8`, `_gp` `0x8011EC64`).
- The `_far` names are authored aliases for the same globals. They keep
  retail's absolute LUI addressing for indexed accesses.
- Every padded linked allocation passes the whole-allocation gate.

### SF3 TITLE2 overlay ports

SF3 commit `28d85c1` matched twelve `TITLE2.OVL` routines. A masked
comparison against SF2's `TITLE.OVL` gaps found three relocation-only hits not
already covered. Each fills an SF2 gap whose size equals the routine size, and
the January `SYPHON.MAP` names each one. Their SF3 bodies, with SF2 relocations
decoded from the SF2 bytes, rebuild exactly at their SF2 file offsets (**1,332
C bytes** in `src/recovered/title_overlay_sf3_title2.c`).

| Function | `TITLE.OVL` offset | Bytes | Prototype | SF2 changes from SF3 |
| --- | --- | ---: | --- | --- |
| `AnimateMemCardScreen` | `0x7E0` | 488 | `0x8014D700` (488 bytes) | interface-buffer offsets 4 lower; packet offset `0x19CB4` (SF3 `0x17CE0`) |
| `iQuery` | `0x2554` | 432 | between `iTitleRestart` and `iVerifyFileBuffers` | `InterfaceSetMode(0, 9)` (SF3 mode 10) |
| `iInitializeMpMain` | `0xA014` | 412 | `0x80156AAC` (`0x19C` bytes) | none beyond relocations |

- All three build with `gcc-2.7.2-psx` and are credited in
  `config/overlay_code_scope.json`.
- Overlay units are contiguous by file offset. The new rows overlap no
  existing unit.
- SF3-source reuse is now 96/11,108.
### Five more TITLE.OVL routines

Five further `TITLE.OVL` routines were reconstructed as C from the retail bytes and
rebuild exactly at their SF2 file offsets (**1,092 C bytes**). Names follow the
January `SYPHON.MAP` order, or the `mMpModes` dispatch table for the two
multiplayer handlers; their globals are decoded from the retail `TITLE.OVL` bytes.

| Function | `TITLE.OVL` offset | Bytes | Source |
| --- | --- | ---: | --- |
| `iExecuteNamer` | `0x4BA8` | 296 | `title_overlay_execnamer.c` |
| `iUpdateNewGame` | `0x6948` | 412 | `title_overlay_newgame.c` |
| `iExecuteMpPlayer` | `0x93C0` | 368 | `title_overlay_execmp.c` |
| `iExecuteMpControl` | `0x9530` | 8 | `title_overlay_execmp.c` |
| `iLeaveMpOptions` | `0xA58C` | 8 | `title_overlay_newgame.c` |

- All five build with `gcc-2.7.2-psx` and are credited in
  `config/overlay_code_scope.json`. They overlap no existing unit.
- The verified shared-overlay set is now 270/270 routines (37,128 bytes), and
  the overlay-code total is **46,856** bytes.
### Bulk sweep round 1

An automatic sweep compiled candidate C for every unmatched SF2 routine under
`gcc-2.7.2-psx`, `gcc-2.7.2-cdk` and `gcc-2.8.1-psx`, with and without
`--dont-force-G0`, and kept only byte-identical results. Inputs were SF2-internal
and SF1/SF3 relocation-masked shape clones plus mechanical m2c drafts. Every kept
routine was reviewed for readable C and checked against the whole linked
allocation. Fifteen `MAIN` routines rebuild exactly (**3,752 C bytes**, in
`src/recovered/sf2_sweep_round1.c`):

| Function | Address | Bytes |
| --- | --- | ---: |
| `EGSDisplayFogSort` | `0x800140A0` | 116 |
| `EGSAnimFaceCalculateUnitNormal` | `0x80018010` | 264 |
| `EGSDisplayGMDFindAndApply` | `0x80018524` | 124 |
| `EGSMath_RotationMatrixOrthonormalizeYXZ` | `0x8002330C` | 324 |
| `LevelTimerEndCallback` | `0x8002DCF4` | 140 |
| `LevelCheckpointMsg` | `0x8002DEBC` | 72 |
| `sf_hard_difficulty_notice_80038C50` | `0x80038C50` | 76 |
| `PlayerResetWeaponMode` | `0x80041C60` | 52 |
| `sf_sniper_mode_outside_2_3_8004ABC4` | `0x8004ABC4` | 32 |
| `_LOSPointAlongAngleDirectionYXZ` | `0x80057540` | 248 |
| `sf_return_zero_8005E98C` | `0x8005E98C` | 8 |
| `iMovementGobjUpdateVelocity` | `0x80068290` | 668 |
| `ParticleFireWaveDeath` | `0x80071834` | 624 |
| `HotboxInit` | `0x800A4B80` | 224 |
| `EdgeGobjUpdateAfterDisplay` | `0x800BCFB4` | 780 |

- `EGSDisplayFogSort` and `ParticleFireWaveDeath` need `--dont-force-G0`; the
  others use the default flags.
- `TITLE.OVL` `iKillCursor` (offset `0x16B8`) adds **96 overlay C bytes** in
  `src/recovered/title_overlay_sf3_title2.c`.

### PsyQ LIBPRESS routines removed from authored-C credit

A relocation-masked comparison against the pinned PsyQ 4.4 libraries showed that
six credited `MOVIE.OVL` routines are `LIBPRESS` library code. `DecDCTin`,
`DecDCTout`, `DecDCToutCallback` and `DecDCTBufSize` match the exported library
functions of those names. `MDEC_status` and `MovieResync` match unexported library
routines in full. Their **260 bytes** are no longer counted as authored C, and their
sources are removed. The candidate `movieDCToutStart` also matches `LIBPRESS` in
full and is not credited. Overlays have no separate SDK view yet, so these bytes
are currently unmatched.

- The verified shared-overlay set is now 265/265 routines (36,964 bytes), and the
  overlay-code total is **46,692** bytes. The main-code total is **398,988** bytes.

### Bulk sweep round 2

The second round refined the sweep's ranked near misses by hand: restoring call
arguments that m2c dropped, matching the target's reload and register order, and
naming globals from existing rows. Every routine rebuilds exactly and was checked
against its whole linked allocation. Eight `MAIN` routines add **2,796 C bytes**
in `src/recovered/sf2_sweep_round2.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `sf_xa_reset_state_8008DB48` | `0x8008DB48` | 156 |
| `ParachuteCAS` | `0x800413AC` | 96 |
| `WeaponGetTip` | `0x80063564` | 492 |
| `iGameCameraUpdateTargetCollisionOffset` | `0x80035860` | 228 |
| `iMovementGobjUpdateCollisionAndTranslation` | `0x8006870C` | 480 |
| `WeaponReplace` | `0x800639F4` | 604 |
| `CASGetHipMotion` | `0x80042AB0` | 524 |
| `sf_movement_friendly_update_80068F28` | `0x80068F28` | 216 |

- `WeaponReplace`, `CASGetHipMotion` and `sf_movement_friendly_update_80068F28`
  need `--dont-force-G0`; the others use the default flags.
- Five `INIT.OVL` routines add **1,808 overlay C bytes** in
  `src/recovered/overlay_init_sweep.c`: `CollisionGobjInit` (352), `CameraInit`
  (296), `InitFunction_0A790` (228), `InitFunction_08140` (492) and
  `InitFunction_08D70` (440).
- `MOVIE.OVL` `sf_movie_user_func_step_8014528C` adds **108 overlay C bytes** in
  `src/recovered/movie_overlay_sweep.c`.
- The main-code total is **401,784** bytes and the overlay-code total is
  **48,608** bytes.

### Bulk sweep round 3

The third round continued the hand refinement of ranked near misses. Every
routine rebuilds exactly, was checked against its whole linked allocation and
scored at most 6 matching words in the masked PsyQ 4.4 library scan, so none is
SDK code. Three `MAIN` routines add **3,416 C bytes** in
`src/recovered/sf2_sweep_round3.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `doShootingLogic` | `0x8007BCB0` | 1,432 |
| `iObjectSoundBlockLoopCallback` | `0x800453C4` | 888 |
| `NPCActivate` | `0x80086D4C` | 1,096 |

- `NPCActivate` needs `--dont-force-G0`; the other two use the default flags.
- Three `INIT.OVL` routines add **1,488 overlay C bytes** in
  `src/recovered/overlay_init_sweep.c`: `InitFunction_074F0` (616),
  `InitFunction_07F8C` (436) and `InitFunction_0837C` (436).
- `TITLE.OVL` `sf_title_setup_mp_80151228` adds **988 overlay C bytes** in
  `src/recovered/title_overlay_round51.c`.
- The main-code total is **405,200** bytes and the overlay-code total is
  **51,084** bytes.

### Bulk sweep round 4

The fourth round refined more ranked near misses by hand. Every routine
rebuilds exactly, fills its whole linked allocation and scored at most 6
matching words in the masked PsyQ 4.4 library scan, so none is SDK code. Six
`MAIN` routines add **3,980 C bytes** in `src/recovered/sf2_sweep_round4.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `EGSDisplayHASetCurrentFrame` | `0x80017204` | 300 |
| `checkStreamReadyCallback` | `0x800266D4` | 288 |
| `TargetCalcProb` | `0x8004B9FC` | 1,728 |
| `iMovementUpdateLoop1_0` | `0x80068C38` | 220 |
| `NPCDoShootingSchedule` | `0x80084354` | 1,044 |
| `iAnimateGobjAddToAimList` | `0x800A05D8` | 400 |

- `checkStreamReadyCallback`, `TargetCalcProb`, `iMovementUpdateLoop1_0` and
  `NPCDoShootingSchedule` need `--dont-force-G0`; the other two use the default
  flags.
- `INIT.OVL` `iFinishBeamInit` adds **872 overlay C bytes** in
  `src/recovered/overlay_init_sweep.c`.
- The main-code total is **409,180** bytes and the overlay-code total is
  **51,956** bytes.

### Bulk sweep round 5

The fifth round refined more ranked near misses by hand, including routines
that test bits in unaligned flag sets. Every routine rebuilds exactly, fills its
whole linked allocation and scored only a few matching words in the masked
PsyQ 4.4 library scan, so none is SDK code. Eight `MAIN` routines add
**4,648 C bytes** in `src/recovered/sf2_sweep_round5.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `sf_func_800162A8` | `0x800162A8` | 592 |
| `sf_func_80029194` | `0x80029194` | 572 |
| `sf_func_8003B5FC` | `0x8003B5FC` | 608 |
| `sf_func_80042484` | `0x80042484` | 632 |
| `sf_func_8004CF8C` | `0x8004CF8C` | 640 |
| `sf_func_8007C7E0` | `0x8007C7E0` | 504 |
| `sf_func_8007CAD0` | `0x8007CAD0` | 572 |
| `sf_func_800B36A0` | `0x800B36A0` | 528 |

- `sf_func_800162A8`, `sf_func_8007CAD0` and `sf_func_800B36A0` need
  `--dont-force-G0`; the other five use the default flags.
- The main-code total is **413,828** bytes and the overlay-code total is
  **51,956** bytes.

### Bulk sweep round 6

The sixth round continued the ranked near-miss pass. Every routine rebuilds
exactly, fills its whole linked allocation and scored only a few matching words
in the masked PsyQ 4.4 library scan, so none is SDK code. Seven `MAIN` routines
add **3,664 C bytes** in `src/recovered/sf2_sweep_round6.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `sf_func_8002B4C4` | `0x8002B4C4` | 468 |
| `sf_func_8002DA38` (now [LevelMissionFailed](../../src/main/level.c)) | `0x8002DA38` | 668 |
| `sf_func_8003A478` | `0x8003A478` | 240 |
| `sf_func_8003B85C` | `0x8003B85C` | 976 |
| `sf_func_80041920` | `0x80041920` | 160 |
| `sf_func_8006BA44` | `0x8006BA44` | 764 |
| `sf_func_800BEF78` | `0x800BEF78` | 388 |

Four shared-overlay routines add **1,532 overlay C bytes** in
`src/recovered/overlay_sweep_round6.c`:

| Function | Overlay offset | Bytes |
| --- | --- | ---: |
| `sf_func_801425F0` | `MENU.OVL` `0x4A0` | 40 |
| `sf_func_80145268` | `MENU.OVL` `0x3118` | 444 |
| `sf_func_8014F5EC` | `TITLE.OVL` `0x3C9C` | 488 |
| `sf_func_80153E24` | `TITLE.OVL` `0x84D4` | 560 |

- `sf_func_8002B4C4`, `sf_func_8002DA38` and `sf_func_8003A478` need
  `--dont-force-G0`; the other routines use the default flags.
- `sf_func_801425F0` has the same shape as the SF3 `iGetShownObjectives`
  source; this body was written and compiled independently against the SF2 bytes.
- The main-code total is **417,492** bytes and the overlay-code total is
  **53,488** bytes.

### Bulk sweep rounds 7 and 8

These rounds continue the ranked near-miss pass. Every routine rebuilds exactly,
fills its whole linked allocation and scored only a few matching words in the
masked PsyQ 4.4 library scan, so none is SDK code. Five `MAIN` routines add
**3,312 C bytes** in `src/recovered/sf2_sweep_round7.c`:

| Function | Address | Bytes |
| --- | --- | ---: |
| `sf_func_800644AC` | `0x800644AC` | 1,296 |
| `sf_func_8006F870` | `0x8006F870` | 996 |
| `NPCDoAction` | `0x80082174` | 728 |
| `TextIsStringShowing` | `0x800A7258` | 120 |
| `iCASIsAnimValid` | `0x800422E0` | 172 |

Two shared-overlay routines add **316 overlay C bytes** in
`src/recovered/overlay_sweep_round7.c`, and eleven `INIT.OVL` routines add
**4,236 overlay C bytes** in `src/recovered/overlay_sweep_round8.c`:

| Function | Overlay offset | Bytes |
| --- | --- | ---: |
| `EFFECTSObjInit` | `INIT.OVL` `0x6CEC` | 188 |
| `MovieWaitTillFinishDrawFrame` | `MOVIE.OVL` `0x129C` | 128 |
| `SetupTextures` | `INIT.OVL` `0x3F70` | 276 |
| `iObjectInitCleanupAssociatedFireData` | `INIT.OVL` `0x5FD8` | 368 |
| `iAssociateFireWithObject` | `INIT.OVL` `0x61E0` | 352 |
| `iFinishElevatorDoorsInit` | `INIT.OVL` `0x6E74` | 216 |
| `ELEVATORObjInit` | `INIT.OVL` `0x6F4C` | 368 |
| `sf_func_80160F74` | `INIT.OVL` `0x86FC` | 440 |
| `PICKUPObjInit` | `INIT.OVL` `0x8A7C` | 480 |
| `SWITCHObjInit` | `INIT.OVL` `0x9208` | 448 |
| `TGTObjInit` | `INIT.OVL` `0x93C8` | 488 |
| `iFinishGobjInit` | `INIT.OVL` `0x995C` | 476 |
| `NPCInit` | `INIT.OVL` `0xBC94` | 324 |

- `sf_func_8006F870`, `NPCDoAction` and `TextIsStringShowing` need
  `--dont-force-G0`; the other routines use the default flags.
- Named routines share their names with SF1 or SF3 counterparts; every body was
  written and compiled independently against the SF2 bytes.
- The main-code total is **420,804** bytes and the overlay-code total is
  **58,040** bytes.

### Bulk sweep round 9

This round continues the ranked near-miss pass with the same gates: every
routine rebuilds exactly with the default `gcc-2.7.2-psx` flags, fills its whole
linked allocation, and is not PsyQ 4.4 library code. Two `MAIN` routines add
**792 C bytes** in `src/recovered/sf2_sweep_round9.c`, and eight shared-overlay
routines add **3,080 overlay C bytes** in `src/recovered/overlay_sweep_round9.c`:

| Function | Location | Bytes |
| --- | --- | ---: |
| `egsDisplaySetupDamage` | `0x8001952C` | 224 |
| `LOSSortHits` | `0x8009AA5C` | 568 |
| `iLevFileInitSounds` | `INIT.OVL` `0x1E10` | 260 |
| `iLevFileSOLMSounds` | `INIT.OVL` `0x1F14` | 260 |
| `LevelLoadCallback` | `INIT.OVL` `0x4084` | 356 |
| `CollisionDetectorInitParams` | `INIT.OVL` `0xAB64` | 416 |
| `AnimateLevel` | `TITLE.OVL` `0x111C` | 508 |
| `iRunSelection` | `TITLE.OVL` `0x1468` | 592 |
| `iModifyMpMain` | `TITLE.OVL` `0x9968` | 276 |
| `iModifyMpOptions` | `TITLE.OVL` `0x9A7C` | 412 |

- Names come from the January `SYPHON.MAP` or from SF1/SF3 counterparts; every
  body was written and compiled independently against the SF2 bytes.
- The main-code total is **421,596** bytes and the overlay-code total is
  **61,120** bytes.

### Bulk sweep round 10

This round continues the near-miss and SF1/SF3 twin passes with the same gates:
every routine rebuilds exactly with `gcc-2.7.2-psx` (some with
`--dont-force-G0`, as marked), fills its whole linked allocation, and is not
PsyQ 4.4 library code. Nine `MAIN` routines add **7,400 C bytes** in
`src/recovered/sf2_sweep_round10.c`, and three shared-overlay routines add
**1,496 overlay C bytes** in `src/recovered/overlay_sweep_round10.c`:

| Function | Location | Bytes |
| --- | --- | ---: |
| `iMenuSetMenu` | `MENU.OVL` `0xF8C` | 744 |
| `iTargetProbLos` | `0x8004AE90` | 872 |
| `NPCDeactivate` (G0) | `0x80087194` | 812 |
| `EGSAnimHMDCreate` | `INIT.OVL` `0xE1F8` | 408 |
| `SetupMultiTextures` | `INIT.OVL` `0xD730` | 344 |
| `ParticleGrenadeLauncher` | `0x800714C8` | 496 |
| `NPCViewConeCheck` (G0) | `0x8007B218` | 1,320 |
| `GameCameraSetMode` | `0x8003270C` | 1,044 |
| `InterfaceAddMarker` (G0) | `0x80061464` | 556 |
| `LevelCheckObjectives` (G0) | `0x8002E0D4` | 912 |
| `ParticleSparkShower` (G0) | `0x80071F0C` | 496 |
| `SysPlayXA` (G0) | `0x8008DBE4` | 892 |

- `(G0)` marks routines built with `--dont-force-G0`.
- Names come from the January `SYPHON.MAP` or from SF1/SF3 counterparts; every
  body was written and compiled independently against the SF2 bytes.
- R190 (closed `MENU.OVL` prebody investigation): its candidates were `iMenuPopMenu`
  and `iMenuSetMenu`; `iMenuSetMenu` was later matched, with plain `gcc-2.7.2-psx` and
  no forced flags or layout exceptions. `iMenuPushMenu` (0x801433C4, 260 B) and the
  96-byte predecessor of `iMenuSetMenu` (0x8014307C, now `iMenuSetupTextPointers`)
  were pre-existing credit that the investigation checked against (its records
  `menu190_predecessor_allocations.json` / `menu190_prebody_closure.json` name them
  as the exact manifest's previous registered functions); they stay credited.
  `iMenuPopMenu`'s only recorded blocker was `iMenuPushMenu`'s 12-byte `.text` zero
  fill (the rest of the closure was a RAM resource stop); it was released on
  2026-12-06 under the user-approved alignment-fill rule and was later matched on its
  own 160 bytes (round 21; this single routine, no pad flag). (Corrected 2026-12-06; this note earlier said all three stayed
  closed and uncredited.)
- The main-code total is **428,996** bytes and the overlay-code total is
  **62,616** bytes.

### Bulk sweep round 11

This round continues the near-miss and SF1/SF3 twin passes with the same gates:
every routine rebuilds exactly with `gcc-2.7.2-psx` (some with
`--dont-force-G0`, as marked), fills its whole linked allocation, and is not
PsyQ 4.4 library code. Twelve `MAIN` routines add **6,800 C bytes** in
`src/recovered/sf2_sweep_round11.c`, and six shared-overlay routines add
**1,388 overlay C bytes** in `src/recovered/overlay_sweep_round11.c`:

| Function | Location | Bytes |
| --- | --- | ---: |
| `LOSGetSortOrder` (G0) | `0x8009860C` | 584 |
| `menu_06178` | `MENU.OVL` `0x6178` | 140 |
| `sf_func_80063900` (G0) | `0x80063900` | 244 |
| `iInitializeTitle` | `TITLE.OVL` `0x61E0` | 276 |
| `init_01D44` | `INIT.OVL` `0x1D44` | 204 |
| `init_09CB0` | `INIT.OVL` `0x9CB0` | 352 |
| `sf_func_80016778` (G0) | `0x80016778` | 504 |
| `NPCTryToDeactivate` (G0) | `0x80080F6C` | 808 |
| `iSetupLevel` | `TITLE.OVL` `0x5804` | 212 |
| `menu_02214` | `MENU.OVL` `0x2214` | 204 |
| `NPCInitSlot` (G0) | `0x80086840` | 1,004 |
| `WeaponMakeRoundsString` | `0x80065C24` | 300 |
| `EGSDisplayDeleteAnim` | `0x80012D70` | 160 |
| `WeaponGetPreviousID` | `0x80063770` | 168 |
| `AnimateGobjElectrocute` | `0x800A0F4C` | 1,136 |
| `iGameCameraScriptedCamCreateSplineFromPath` | `0x80038110` | 528 |
| `InterfaceAnimate` | `0x80057B84` | 460 |
| `iCollisionGobjGetFaceBelow` | `0x800A8F54` | 904 |

- `(G0)` marks routines built with `--dont-force-G0`.
- Twin-stage bodies were seeded from SF3 (88d5338) sources and rewritten and
  compiled independently against the SF2 bytes.
- R182 (closed before any C attempt after a resource-guard failure, with
  ownership unresolved): only `iGameCameraScriptedCamCreateSplineFromPath` was
  later matched, with plain `gcc-2.7.2-psx` over its whole 528-byte allocation;
  its predecessor ends exactly at `0x80038110`. The rest of R182 stays closed.
- Movement185 hold: `sf_func_80063900`, `WeaponGetPreviousID` and
  `WeaponMakeRoundsString` lie outside the disputed `0x80065D8C`-`0x80065DCC`
  padding range, so that hold is unaffected.
- The shared-overlay routine at runtime `0x80145128` (`InitCARD`) is PsyQ
  card-library code, so it is excluded as SDK and not credited.
- The main-code total is **435,796** bytes and the overlay-code total is
  **64,004** bytes.

### Bulk sweep round 12

This round continues the near-miss pass with the same gates: every routine
rebuilds exactly with `gcc-2.7.2-psx` (some with `--dont-force-G0` or the
assembler's `--expand-div`, as marked), fills its whole linked allocation, and
is not PsyQ 4.4 library code. Eight `MAIN` routines add **4,496 C bytes** in
`src/recovered/sf2_sweep_round12.c`, and three shared-overlay routines add
**1,388 overlay C bytes** in `src/recovered/overlay_sweep_round12.c`:

| Function | Location | Bytes |
| --- | --- | ---: |
| `EGSGeometry_VectorAlignAlongPlane` | `0x80027F90` | 368 |
| `WeaponUpdate` | `0x80062E00` | 500 |
| `iMovementGobjUpdateParentChildTranslation` | `0x8006739C` | 532 |
| `iFriendlyGetFuzzyDistancePoint2Point` (div) | `0x800B9C50` | 612 |
| `iShadowBuildSlot` | `0x800AEEF8` | 332 |
| `ssEvaluateIf` (G0) | `0x800B2B08` | 612 |
| `menu_0645C` | `MENU.OVL` `0x645C` | 340 |
| `sf_func_80074288` | `0x80074288` | 336 |
| `iLoadSettingsComplete` | `TITLE.OVL` `0x2B6C` | 528 |
| `iExecuteNewGame` | `TITLE.OVL` `0x4D10` | 520 |
| `InterfaceWeaponSelect` (G0) | `0x8005D244` | 1,204 |

- `(G0)` marks routines built with `--dont-force-G0`.
- `(div)` marks a routine assembled with `--expand-div`; its retail divide
  sequence carries the `break 7` / `break 6` trap checks that this authenticated
  assembler setting emits.
- The main-code total is **440,292** bytes and the overlay-code total is
  **65,392** bytes.

### Bulk sweep round 13

This round continues the near-miss pass with the same gates: every routine
rebuilds exactly with plain gcc-2.7.2-psx, fills its whole linked allocation,
and is not PsyQ 4.4 library code. Six MAIN routines add **2,208 C bytes** in
src/recovered/sf2_sweep_round13.c, and one INIT.OVL routine adds
**2,000 overlay C bytes** in src/recovered/overlay_sweep_round13.c:

| Function | Location | Bytes |
| --- | --- | ---: |
| sf_func_80050EC4 | 0x80050EC4 | 488 |
| ssObjectiveAdd (reg) | 0x800B1EEC | 120 |
| EGSDisplayHAnimate | 0x8001A8A8 | 436 |
| EGSDisplayHMDInActiveSector (reg) | 0x800192B8 | 56 |
| sf_func_80060798 | 0x80060798 | 528 |
| sf_func_80040CBC | 0x80040CBC | 580 |
| init_0CD00 | INIT.OVL 0xCD00 | 2,000 |

- (reg) marks a routine with one documented local register-variable hint.
  The hint emits no instructions; it only selects the register retail uses.
- EGSDisplayHMDInActiveSector lies outside the held HMD range.
- The main-code total is **442,500** bytes and the overlay-code total is
  **67,392** bytes.
### Bulk sweep round 14

This round continues hand matching with the same gates: every routine
rebuilds exactly under gcc-2.7.2-psx with its listed assembler flags, fills
its whole linked allocation, and is not PsyQ 4.4 library code. Four MAIN
routines add **4,468 C bytes** in src/recovered/sf2_sweep_round14.c, and
eighteen MENU.OVL routines add **9,628 overlay C bytes** in
src/recovered/overlay_sweep_round14.c:

| Function | Location | Bytes |
| --- | --- | ---: |
| iSndXACB (G) | 0x8008D8A8 | 672 |
| sf_func_8003D1CC | 0x8003D1CC | 968 |
| sf_func_800A7BD4 (G, D, reg) | 0x800A7BD4 | 1,084 |
| sf_func_800836D8 (G8, reg) | 0x800836D8 | 1,744 |
| menu_07BE0 | MENU.OVL 0x7BE0 | 948 |
| menu_0805C | MENU.OVL 0x805C | 1,080 |
| menu_08980 | MENU.OVL 0x8980 | 348 |
| menu_0852C | MENU.OVL 0x852C | 1,108 |
| iExecuteMain | MENU.OVL 0x1AE8 | 228 |
| menu_01C34 | MENU.OVL 0x1C34 | 236 |
| iExecuteOption | MENU.OVL 0x1D54 | 212 |
| iMenuQueryDirect | MENU.OVL 0x1530 | 260 |
| iLeaveCentering | MENU.OVL 0x32D4 | 288 |
| iChangeWeapon | MENU.OVL 0x2F00 | 456 |
| iInitializeController | MENU.OVL 0x66C4 | 388 |
| menu_06204 | MENU.OVL 0x6204 | 460 |
| iMenuMoveCursor | MENU.OVL 0x6C48 | 772 |
| iMenuSetController | MENU.OVL 0x3CFC | 692 |
| menu_05098 | MENU.OVL 0x5098 | 492 |
| menu_05284 | MENU.OVL 0x5284 | 636 |
| menu_05598 | MENU.OVL 0x5598 | 280 |
| menu_05C94 | MENU.OVL 0x5C94 | 744 |

- (G) uses the existing `--dont-force-G0` assembler profile; (G8) adds `-G8`
  so maspsx knows the gp-small targets; (D) adds `--expand-div` for retail's
  divide trap checks. (reg) marks documented local register-variable hints,
  which emit no instructions.
- Five MENU switch routines carry their jump-table `.rdata` slices, checked
  by hash.
- Three MOVIE.OVL routines in the 0x8014353C-0x80145DA0 range rebuild exactly
  under gcc-2.8.1-psx, but a masked whole-function scan identifies them as
  PsyQ LIBMCRD/LIBPRESS code. They stay SDK scope and are not credited.
- The main-code total is **446,968** bytes and the overlay-code total is
  **77,020** bytes.

### Round 15: recovered Claude-branch routines

Seven MAIN routines that earlier Claude matcher branches (`claude/sf2-main-a`,
`claude/sf2-main-b`) had verified, but that never reached `main`, were
re-verified at their SF2 addresses under the current pinned settings and add
**4,140 C bytes**. Each rebuilds exactly with `tools/match_shared.py`, ends
exactly at its retail neighbour (whole-allocation gate), intersects no
existing row, and is not PsyQ 4.4 library code (masked scan at most 8
matching words).

| Function | Address | Bytes | Source |
| --- | --- | ---: | --- |
| `EGSGeometry_UnitVectorToRotationMatrix` | `0x80027B40` | 600 | `src/recovered/sf2_egsgeometry_unit_vector_to_rotation_matrix.c` |
| `EGSGeometry_GetBoxPoints` | `0x800289F8` | 808 | `src/recovered/sf2_egsgeometry_get_box_points.c` |
| `iTargetProbAiming` | `0x8004B5C8` | 1,044 | `src/recovered/sf2_i_target_prob_aiming.c` |
| `MovementGobjJumpCAS` | `0x8006BF08` | 500 | `src/recovered/sf2_movement_gobj_jump_cas.c` |
| `WhichBoneIsHit` (G) | `0x80087DEC` | 732 | `src/recovered/sf2_which_bone_is_hit.c` |
| `SHReq` (G) | `0x800A3170` | 172 | `src/recovered/sh_req.c` |
| `snd_SRAMFree` | `0x80105434` | 284 | `src/recovered/snd_sram_free.c` |

- (G) uses the existing `--dont-force-G0` profile. The two geometry routines
  use the existing `--absolute-externs` form for `gEGSIdentityMatrix`;
  `snd_SRAMFree` uses `gcc-2.8.1-psx` like the other 989snd rows.
- These addresses had private allocation-intersection holds from older build
  images (section padding past the function end). The production build links
  without section padding, and each routine is bounded by its retail
  neighbours, so the intersection no longer exists.
- Withheld from the same branches: `iEGSDisplayGMDFind` (0x80018118, closed
  main179 hold), `EGSMath_VectorModulus` / `EGSMath_VectorFuzzyModulus`
  (closed modulus191 hold), the `EGSFrame*` rows (closed), and the
  layout-blocked `SysStopMovie` (0x8002BE68) and
  `iMovementGobjUpdateCollisionLowestFrame` (0x80066CD4). `SysStopMovie` alone
  was later matched in sweep round 36; 0x80066CD4 remains held.
- The main-code total is **451,108** bytes (about 54.007%) and the
  overlay-code total is unchanged at **77,020** bytes.

### Round 16: Claude matcher batches (MAIN C, MAIN assembly, MENU/TITLE)

Two matcher branches (`claude/sf2-match-main`, `claude/sf2-match-ovl`) were
re-verified together on `main` with the full flow. Every routine rebuilds
exactly at its retail address, is bounded by its retail neighbours, and is not
PsyQ 4.4 library code.

MAIN authored C (**5,600 bytes**):

| Function | Address | Bytes | Source |
| --- | --- | ---: | --- |
| `ServiceCallbacks` (G, barrier) | `0x80022584` | 284 | `src/recovered/sf2_claude_main_r1.c` |
| `EGSFileStreamPause` (G) | `0x80026910` | 336 | `src/recovered/sf2_claude_main_r1.c` |
| `WeaponGetNextID` | `0x80063818` | 232 | `src/recovered/sf2_claude_main_r1.c` |
| `ssBlockExecute` (G) | `0x800B3158` | 1,032 | `src/recovered/sf2_claude_main_r2.c` |
| `ReadController` (G8) | `0x80021898` | 2,204 | `src/recovered/sf2_claude_main_r5.c` |
| `SysLoadData` (G) | `0x8002B0D0` | 464 | `src/recovered/sf2_claude_main_r6.c` |
| `iTextStringRect` (G8) | `0x800A7520` | 424 | `src/recovered/sf2_claude_main_r6.c` |
| `iMovementGobjUpdateExtendedBodyInfo` | `0x80066F38` | 488 | `src/recovered/sf2_claude_main_r7.c` |
| `ssVarSetInfo` (G) | `0x800AFB68` | 136 | `src/recovered/sf2_claude_main_r8.c` |

MAIN hand-written assembly (**12,036 bytes**, `main_asm` view): trapping
`add`/`sub`, `$at` arithmetic, raw GTE operations and non-ABI register
interfaces support the classification; each row records its own counts.

| Routine | Address | Bytes | Source |
| --- | --- | ---: | --- |
| `EGSDisplaySortSector` | `0x8001DA48` | 6,172 | `src/asm/egs_display_sort_sector.s` |
| `iegsGetFaceUVs` | `0x8001F264` | 124 | `src/asm/iegs_get_face_uvs.s` |
| `iegsSubdivideH4` | `0x8001F7C4` | 3,616 | `src/asm/iegs_subdivide_h4.s` |
| `EGSDisplayLOSSectorPolys` | `0x80020970` | 788 | `src/asm/egs_display_los_sector_polys.s` |
| `iegsDisplay_80020E44` (authored name) | `0x80020E44` | 1,336 | `src/asm/iegs_display_80020e44.s` |

Shared overlays (**6,104 overlay C bytes**):

| Function | Location | Bytes | Source |
| --- | --- | ---: | --- |
| `iMenuJoystickHandle` | `MENU.OVL` `0x6F78` | 2,780 | `src/recovered/overlay_claude_co1.c` |
| `iChangeMap` | `MENU.OVL` `0x29AC` | 1,356 | `src/recovered/overlay_claude_co1.c` |
| `iChangeMain` | `MENU.OVL` `0x2494` | 684 | `src/recovered/overlay_claude_co2.c` |
| `iSetupParameters` | `MENU.OVL` `0x5F7C` | 508 | `src/recovered/overlay_claude_co2.c` |
| `title_01718` | `TITLE.OVL` `0x1718` | 776 | `src/recovered/overlay_claude_co2.c` |

- (G) `--dont-force-G0`; (G8) adds `-G8`. `ServiceCallbacks` keeps an empty
  `__asm__("" ::: "memory")` barrier that emits no instruction.
- `EGSDisplaySortSector` contains the retail call target
  `iegsSortSectorPart2` (`0x8001EAFC`) as an internal label, as in SF3.
- `0x80020E44` is a recursive helper with no SYPHON.MAP entry (the MAP's
  `EGSDisplaySortFog` span begins at the `0x80020C84` unit), so it carries an
  authored name with its SF2 address.
- `EGSDisplaySortHMD` (`0x8001ADA4`) also assembles exactly but stays in the
  closed HMD hold and is not credited.
- The main-code total is **468,744** bytes (about 56.118%), with **33,272**
  hand-written-assembly bytes, and the overlay-code total is **83,124** bytes.

### Round 17: reopened holds, flagged alignment fill, matcher batches

By the user's decision of 2026-12-06 (the unowned-alignment-pad rule; see
`docs/BYTEMATCH.md`), routines whose only recorded hold problem was the
per-function `.text` zero fill reaching into the next retail routine are
credited at their own size. Seven held routines were reopened this way; each
rebuilds exactly under unchanged settings, passes the whole-allocation gate,
and is not PsyQ 4.4 library code. Every neighbouring overlap that their holds
recorded is now zero fill only (**3,460 C bytes**):

| Function | Address | Bytes | Fill | Former hold |
| --- | --- | ---: | ---: | --- |
| `EGSFrameRotateYXZ` | `0x800247C8` | 224 | 0 | EGSFrame* (private) |
| `EGSFrameSetRotationMatrix` | `0x800249F4` | 792 | 8 | EGSFrame* (private) |
| `EGSFrameSetMatrix` | `0x80024D48` | 516 | 12 | EGSFrame* (private) |
| `EGSFrameSetOrientation` | `0x800253C0` | 444 | 4 | EGSFrame* (private) |
| `EGSMath_VectorModulus` | `0x80022A18` | 440 | 8 | modulus191 |
| `EGSMath_VectorFuzzyModulus` (D) | `0x80022BD0` | 588 | 4 | modulus191 |
| `iEGSDisplayGMDFind` | `0x80018118` | 456 | 8 | main179 |

- For the two modulus routines the hold also recorded incomplete boundary
  qualification; retail settles it: `EGSMath_VectorModulus` opens with its own
  stack frame right after the preceding routine's return and has 29 call sites;
  the frameless `EGSMath_VectorFuzzyModulus` follows it directly and returns
  just before the existing `EGSMathINT_VectorScaleToLength`; no outside branch
  enters either body. `iEGSDisplayGMDFind`'s main179 overlap is the 8-byte fill
  of `EGSAnimFaceCalculateUnitNormal`. (D) is the existing `--expand-div` profile.
- These rows and the seven round-15 rows carry the explicit
  `unowned_alignment_pad` flag where they have fill (13 rows).
- `EGSDisplaySortHMD`, `SysStopMovie` (0x8002BE68) and 0x80066CD4 stay closed.
  Later note (sweep round 36): this single routine, `SysStopMovie`, was later
  matched exactly under gcc-2.7.2-psx (`src/recovered/sf2_sweep_round36.c`).
  Its closure was layout-only: the production build has no section padding and
  `SysStartLevel` (0x8002BE3C, 44 bytes) and `SysPlayMovieCB` (0x8002C0BC)
  abut it exactly. `EGSDisplaySortHMD` and 0x80066CD4 stay closed.
  Later note (round 178): both were reopened by the owner on 2026-12-13 and are
  now matched; see "Round 178 reopened holds" below.

MAIN authored C from `claude/sf2-match-main` (**4,600 bytes**,
`src/recovered/sf2_claude_main_r9.c` and `_r10.c`): `GameSysMoveOther`
(0x8002CAB8, 508), `ParticleHitFlakJacket` (0x8006FC54, 792, G),
`GameCamDeathViewCASAnimCB` (0x8004141C, 1,144), `iInterfaceThreatAdd`
(0x80058DD0, 312), `EGSDeviceControllerPoll` (0x80022134, 392),
`iGameCameraUpdateShake` (0x80034BEC, 200),
`iGameCameraScriptedCamGetPathFromGobj` (0x80037D8C, 372),
`iJoystickModifyVirtualStickTurn` (0x80051440, 284),
`iInterfaceCountdownPlace` (0x8005C8E4, 120) and `iJoystickUpdateStrafeState`
(0x8005155C, 476). Several use documented local register hints or nested
inline helpers that emit no instructions.

Shared-overlay C from `claude/sf2-match-ovl` (**11,492 bytes**,
`src/recovered/overlay_claude_co3.c` to `co5.c`): TITLE `title_07570` (0x7570,
760), `iSaveCheats` (0x2878, 756), `iSaveSettings` (0x2E6C, 796), `title_071D8`
(0x71D8, 920), `iProgramMpController` (0xA628, 1,500), `title_078FC` (0x78FC,
1,656); INIT `InitFunction_04854` (0x4854, 2,736), `InitFunction_037B0`
(0x37B0, 1,568); MENU `iChangeGeneric` (0x22E0, 436), `iDrawInstructions`
(0xC90, 364). The word after `iProgramMpController`, the last TITLE code
routine, is section fill and is not credited.

- The main-code total is **476,804** bytes (about 57.083%) and the
  overlay-code total is **94,616** bytes.

### Round 18: matcher batches, a header return-type fix, DecDCT assembly

MAIN authored C (**9,048 bytes**): from `claude/sf2-match-main` r11-r15
(`src/recovered/sf2_claude_main_r11.c`, `_r12.c`, `_r13.c`, `_r15.c`):
`iSniperGetLOSPoint_800497A8` (0x800497A8, 408, authored name),
`iGameCameraVector_CameraRelativeToWorldRelative` (0x800311F8, 508),
`iGameCameraUpdateTargetOffsetAngle` (0x80032FBC, 748),
`GameCameraUpdateLeadAndWatchOffsets` (0x80032C38, 900),
`iGameCameraUpdateTargetCircleAngle` (0x80033B18, 1,096),
`EGSDisplaySetAlternateViewpoint` (0x80017330, 556), `NPCCheckGenerators`
(0x80080AFC, 792), `ParticleTaser` (0x8006E22C, 796), `SaveMemoryCardLoaded`
(0x800AE084, 516), `_LOSPoint2Point` (0x800570A0, 992), `SysInit`
(0x8002A518, 712), `JoystickGobjShouldCollideWithEdges` (0x80050448, 676);
and `EGSDeviceControllerVibrate` (0x80022428, 348, with its 20-byte switch
table at 0x801088AC) in `src/recovered/sf2_egsdevice_controller_vibrate.c`.
`include/sf/recovered.h` declared that routine `void`, but retail returns 6 or
7; the prototype now returns `int32_t`, and all eleven matched callers still
rebuild exactly. A withdrawn candidate that needed `volatile` loads of an
ordinary local was not taken.

MAIN hand-written assembly (**1,364 bytes**): `DecDCTvlcBuild3` (0x800C1BA4,
76) and `DecDCTvlc3` (0x800C1BF0, 1,288). A masked PsyQ 4.4 scan finds no
library match, LIBPRESS 4.4 has only `DecDCTvlc`, `DecDCTvlc2` and
`DecDCTvlcBuild`, and SYPHON.MAP places these between
`iBonesModRotateLegsAndArms` and `PlasmaInitPalette` in game code, so they are
a studio-linked variant credited as game assembly, not SDK.

Shared-overlay C (**2,428 bytes**) from `claude/sf2-match-ovl` co6-co7: TITLE
`title_09278` (0x9278, 104) and eight INIT level-file readers
(`iLevFileParameters`, `iLevFileUseStrings`, `iLevFileLockStrings`,
`iLevFileObjectStrings`, `iLevFileNpcStrings`, `iLevFileUseObjectSounds`,
`iLevFileAmbientObjectSounds`, `iLevFileEOLMSounds`; 2,324 bytes).

- The main-code total is **487,216** bytes (about 58.330%), with **34,636**
  hand-written-assembly bytes, and the overlay-code total is **97,044** bytes.

### Round 19: matcher batches r16-r17 and co8-co10

MAIN authored C (**7,336 bytes**) from `claude/sf2-match-main` r16-r17
(`src/recovered/sf2_claude_main_r16.c`, `_r17.c`):
`iGameCameraFixUpLastPathPointOfScriptedCamera` (0x80037954, 1,080),
`snd_StartVoiceAllocation` (0x800FCEA8, 376), `ParticleFree` (0x8006CB4C, 720),
`ParticleUpdateMovement` (0x80074DA0, 844), `ParticleDisplayLine` (0x80075134, 856),
`ParticleDisplayPolyFlat` (0x8007548C, 968), `ParticleExplosion` (0x80070520, 688),
`ParticleInitEffectTexture` (0x8006FF6C, 800) and `snd_MIDINoteOn` (0x800FE4F8, 1,004).
The four particle routines ported from SF3 are rebuilt exactly at their SF2 addresses;
no row needs a register hint, `volatile` or alignment fill.

Shared-overlay C (**6,824 bytes**), all `INIT.OVL`, from `claude/sf2-match-ovl` co8-co10
(`src/recovered/overlay_claude_co8.c`, `_co9.c`, `_co10.c`): `GENObjInit`,
`iProgressSetValue`, `iPlayerCollisionInit`, `iLevelLoadDatFile`, `iLoadCommonDatFile`,
`iLevelLoadStringDatFile`, `AllocateGOBJ`, `FinishSettingUpGameObjects`,
`LevelSpecificInit`, `ParticleInit`, `iLevFileMovieData`, `InitFunction_089DC`,
`InitFunction_0EDC0`, `iFinishAssociatedFireInit`, `SOUNDObjInit`,
`iObjectAssociatedFireObjectModelCheck`, `iCmnFileItemStringTable`, `FindMasterAnim` and
`WeaponInit` (19 routines). Four documented register hints are used in three of them
(`iLoadCommonDatFile`, `iLevelLoadStringDatFile`, `InitFunction_089DC`). The closed
`EGSDisplaySortHMD` hold was not taken from the matcher branch.

- The main-code total is **494,552** bytes (about 59.208%), and the overlay-code
  total is **103,868** bytes.

### Round 20: matcher batches r18-r19 and co11-co12, library audit, R190 records

MAIN authored C (**6,372 bytes**) from `claude/sf2-match-main` r18-r19
(`src/recovered/sf2_claude_main_r18.c`, `_r19.c`): `iInterfaceThreatBlink` (0x8005859C, 776),
`iInterfaceThreatMaxFlash` (0x800581DC, 960), `EGSDisplayBuildPoly4FT` (0x80012A84, 372),
`EGSDisplayRegisterDamage` (0x80016DA4, 908), `particleGlassTexture` (0x8007282C, 680),
`ParticleUpdateShell` (0x800766E4, 768), `FriendlyGobjGetReferenceY` (0x800A9760, 888) and
`sf_func_800FAF08` (0x800FAF08, 1,020; originally ported from the SF3 989snd routine,
now [snd_StartPanSweep](../../src/main/audio/playback.c), an inferred name).

Shared-overlay C (**5,592 bytes**) from `claude/sf2-match-ovl` co11-co12
(`src/recovered/overlay_claude_co11.c`, `_co12.c`): `INIT.OVL` `INTERACTObjInit`, `LIGHTObjInit`,
`EGSAnimCreateHMDCache`, `iCmnFileStringTable`, `iLevelLoadDatFileInit` (3,156 bytes) and
`TITLE.OVL` `title_083E0`, `title_04A18`, `title_0342C` (with its 364-byte jump table),
`title_0369C`, `title_03AB0` (32-byte jump table), `title_06BB0`, `title_04714` (2,436 bytes).
`SysInitSound` (INIT 0xFA20) was not taken: its source keeps an unused 32-byte local array only
for the frame layout, which counts as forcing unless evidence shows the original had it.

Library audit (`tools/audit_library.py`, see [ByteMatch](../BYTEMATCH.md)): 15 credited rows were
PsyQ library code and are no longer credited (**532 bytes**): `MOVIE.OVL` LIBMCRD
`funcEvSpIOE`, `funcEvSpError`, `funcEvSpTimeout`, `funcEvSpNewcard`, `funcEvSpIOEx`,
`funcEvSpErrorx`, `funcEvSpTimeoutx`, `funcEvSpNewcardx` (8 x 20 bytes, same-named BIOS
routines), `UserFuncComplete` (16) and `sf_movie_user_func_step_8014528C` (108, =
`UserFuncExecute`; both inside the placed USERFUNC module), `MemCardInit` (48), `MemCardStop`
(64), `MemCardEventStatusPrimary` / `MemCardEventStatusSecondary` (60 each, = BIOS
`_chk_card_event`), and MAIN `GetSp` (16, LIBAPI `A95/GetSp`, was hand-written assembly). Their
sources are removed and the nine regional manifests drop them; regional reports are regenerated.
`snd_CDPosToLong` (0x800F9A94) equals LIBCD `CdPosToInt` but is a sound-code copy (the library
routine is linked separately at 0x800F836C), as SF1's `CDPosToLong`; the audit records that.

`MenuFunction_00F2C` is renamed `iMenuSetupTextPointers` (rename only, map-order evidence: the
prototype `SYPHON.MAP` symbol sits exactly 96 bytes before `iMenuSetMenu`, as this routine does in
retail). `tools/match_shared.py` now requires per-symbol evidence for overlay link-time constants.

- The main-code total is **500,908** bytes (about 59.969%; +6,372 C bytes, -16 bytes of de-credited GetSp assembly), with **34,620**
  hand-written-assembly bytes, and the overlay-code total is **108,944** bytes (+5,592, -516 de-credited MOVIE library bytes).

### Round 21: matcher batches r20-r22 and co13-co14

MAIN authored C (**4,376 bytes**) from `claude/sf2-match-main` r20-r22
(`src/recovered/sf2_claude_main_r20.c`, `_r21.c`, `_r22.c`):
`EGSMathINT_SolveLinear2VectorEquationForParameters` (0x80023CF0, 324), `iMovementGobjTurn`
(0x8006B720, 804), `ObjectSetSectorLighting` (0x800479A4, 428), `ObjectTeleportPlayer`
(0x80047E3C, 728), `sf_func_800182E0` (0x800182E0, 580), `sf_func_8007B74C` (0x8007B74C, 692)
and `iSniperClearMode` (0x80048B20, 820, with its 36-byte jump table). `sf_func_800182E0` is only
named in the linker symbols of a closed held row; it is not itself held and does not overlap it.

Shared-overlay C (**7,296 bytes**) from `claude/sf2-match-ovl` co13-co14
(`src/recovered/overlay_claude_co13.c`, `_co14.c`): `INIT.OVL` `ScriptInit`, `LevelLoadWorldBin`,
`SysInitSound`, `ClearHeapBelow`, `iLevFileTextures`, `iLevFileBriefing`, `iLevFileObjectives`,
`iLevFileSubobjectives` (4,448 bytes); `TITLE.OVL` `iCardCheckError` (with 64 bytes of jump
tables), `iModifyMpPlayer`, `title_06D34`, `title_048A0` (1,940 bytes); `MENU.OVL`
`iMenuPopMenu`, `iMenuVolumeSfx`, `iMenuSetOption` (908 bytes).
- `iMenuPopMenu` (0x801434C8, 160) is the R190 routine released under the alignment-fill rule;
  it is exact at its own 160 bytes.
- `ClearHeapBelow` (0x8015CF84, 104) loads the link-time constant 0x11B90 (72,592, the byte
  size of retail `BIN/INIT.OVL`) through `absolute_symbols` with per-symbol evidence.
- `SysInitSound` (0x80168298, 944) keeps `char vhName[32]`, unused in SF2: the SF1 prototype
  `SysInitSound` uses that 32-byte buffer at sp+0x10 for its bank-name rewrite, and SF3 retail
  keeps the same frame, so the buffer is the original's leftover, not a dummy.
- Matcher cleanups with no byte change: `overlay_claude_co7.c` loses three `volatile` casts and
  three register hints, and `overlay_claude_co4.c` / `_co5.c` lose unused locals.

- The main-code total is **505,284** bytes (about 60.493%), and the overlay-code total is
  **116,240** bytes.

### Round 22: matcher batches r23-r24, co15 and the first matcher BNR batches (co16-co19)

MAIN authored C (**7,868 bytes**) from `claude/sf2-match-main` r23-r24
(`src/recovered/sf2_claude_main_r23.c`, `_r24.c`): `snd_ProcessMIDITick` (0x800FDD98, 1,816) and
`snd_AMEFunction` (0x800F882C, 2,472, with its 92-byte jump table), both 989snd routines ported
from SF3 and built with `gcc-2.8.1-psx`; `iMovementCharacterRelative` (0x8006B0D8, 828),
`iTargetGobjGetRandomNearbyPoint` (0x8004E8D8, 932), `iJoystickHandleLongJump` (0x80054F4C, 936)
and `MovementLongJumpCASAnimCB` (0x8006C274, 884).

`TITLE.OVL` C (**2,304 bytes**) from `claude/sf2-match-ovl` co15 (`src/recovered/overlay_claude_co15.c`):
`title_01AC0`, `title_052D8`, `title_0555C` and `title_03E84`.

BNR module C (**2,636 bytes**, 38 routines) from co16-co19, inside the existing reviewed module
scopes (no scope change), in `src/recovered/bnr_obj_<module>.c` with the published BNR row form
(`gcc-2.7.2-psx`, `--pic-local-jumps`, `--pic-local-calls` only for in-module BAL): routines in
OBJ_HELI, OBJ_PARA, OBJ_VEH, OBJ_LIT, OBJ_CAT, OBJ_RAIN, OBJ_SNOW, OBJ_SNKF, OBJ_ELEV, OBJ_SCAM and
OBJ_TGT. No register hints, `volatile` or `asm`; the library audit finds none of them in a PsyQ module.

- The main-code total is **513,152** bytes (about 61.435%), and the overlay-code total is
  **121,180** bytes.

### Round 23: matcher batches r25-r26, co20-co27 and a BAL delay-slot fix

MAIN authored C (**4,244 bytes**) from `claude/sf2-match-main` r25-r26
(`src/recovered/sf2_claude_main_r25.c`, `_r26.c`): `iFriendlyGobjClassifyEdge` (0x800BA32C, 848),
`GobjLOSLoop` (0x8009A340, 816; one documented register hint, the list node in `$18`), `InitBxv2`
(0x80098854, 1,008), `iDrawGrenadeCursor` (0x8005B7AC, 1,040) and `SniperUpdate` (0x8004A050, 532).

`TITLE.OVL` C (**256 bytes**): `title_050E4` (0x50E4), a port of the SF3 twin `iChangeChooser`
(`src/recovered/overlay_claude_co27.c`).

BNR module C (**7,772 bytes**, 46 routines) from co20-co26 inside the existing module scopes, in
`src/recovered/bnr_obj_<module>.c` (new files for OBJ_DOOR, OBJ_DORP, OBJ_ELEF, OBJ_GLSS, OBJ_INTR and
OBJ_NVNS). `tools/maspsx_adapter.py` now treats `bal` like the `jal` it replaces when
`--pic-local-calls` is given, so an unfilled BAL delay slot gets the same `nop` (retail has it, for
example OBJ_VEH.BNR +0x23EC); no existing row changes.

- The main-code total is **517,396** bytes (about 61.943%), and the overlay-code total is
  **129,208** bytes.

### Round 24: matcher batches r27-r28 and co28-co31, plus BNR module-base symbols

This round lands the ready batches from the `claude/sf2-match-main` and `claude/sf2-match-ovl`
branches. Each routine was re-verified exact against the current main under the recorded settings
and screened for forcing constructs (only struct padding and symbol aliases are used).

MAIN authored C (**3,488 bytes**, `src/recovered/sf2_claude_main_r27.c`, `_r28.c`):
`CobjHandleHotBox` (0x800978B8, 988), `iCollisionAddFaceToList` (0x800B783C, 1,164) and
`iDrawTargetCursor` (0x8005A9DC, 1,336; `--expand-div`).

`TITLE.OVL` C (**1,208 bytes**): `iUpdateTitle` (0x66B8, 604) and `title_04198` (0x4198, 604)
(`src/recovered/overlay_claude_co31.c`, `overlay_claude_co31b.c`).

Mission and BNR C (**6,016 bytes**, 23 routines): `LABS1DelouseSmokeAction` (LABS1 overlay +0x28, 468;
`src/recovered/mission_claude_co30.c`) and 22 BNR module routines from co28-co30 in
`src/recovered/bnr_obj_<module>.c` (new OBJ_LDET and OBJ_SCEN files). `tools/maspsx_adapter.py` gains the
opt-in `--module-base-symbols` rewrite for BNR module-base (`$23`) accesses, covered by
`tests/matching/test_maspsx_module_base.py`; rows without the flag are unchanged.

- The main-code total is **520,884** bytes (about 62.360%), and the overlay-code total is
  **136,432** bytes.

### Round 25: MovieResync and ten BNR module routines

`MOVIE.OVL` C (**32 bytes**): `MovieResync` (0xF58, 32; `src/recovered/overlay_sweep_round25.c`).

BNR module C (**3,248 bytes**, 10 routines) inside the existing module scopes, in
`src/recovered/bnr_obj_<module>.c` (new OBJ_EFX2, OBJ_EFX4, OBJ_LIR, OBJ_NVIS, OBJ_PART, OBJ_PROP and
OBJ_SND files): the message dispatchers `OBJ_PART_0000` (364), `OBJ_NVIS_0000` (320),
`OBJ_EFX4_0000` (356), `OBJ_SND_0000` (548), `OBJ_LIR_0000` (408) and `OBJ_PROP_0000` (612;
`--expand-div`, already used by other rows), plus the helpers `OBJ_VEH_24C4` (92),
`OBJ_ELEV_086C` (160), `OBJ_LIR_0198` (152) and `OBJ_EFX2_0284` (236). Every routine is exact under
plain `gcc-2.7.2-psx` with the recorded assembler flags. None uses asm, pragmas, register hints or
volatile.

- The main-code total is unchanged at **520,884** bytes (about 62.360%), and the overlay-code total is
  **139,712** bytes.

### Round 26: five SF3-twin MAIN routines and fifteen BNR module routines

MAIN authored C (**3,004 bytes**, `src/recovered/sf2_sweep_round26.c`), ported from the SF3 main
8e1c943 sources with SF2 offsets and callee bindings: `CameraPrepareForDisplay` (0x80030F80, 208;
`--dont-force-G0`), `iJoystickUpdateRetreatState` (0x80054464, 448; keeps SF3's two documented local
register hints, which emit no instructions), `VIRTUALObjDispatch` (0x80048230, 792),
`WeaponDetermineGrenadeInitialVelocity` (0x80040590, 840; `--expand-div`, already used by other rows)
and `ParticleBuildGlass` (0x80072AD4, 716). The January SYPHON.MAP names all five; three keep their
prototype size, while the VIRTUAL and grenade bodies were shortened for retail.

BNR module C (**7,204 bytes**, 15 routines) in the existing `src/recovered/bnr_obj_<module>.c`
files: the message dispatchers `OBJ_PARA_0000`
(444), `OBJ_SNKF_0000` (452), `OBJ_NVNS_0000` (488), `OBJ_LDET_0000` (500), `OBJ_RAIN_0000` (320)
and `OBJ_SCEN_0000` (912), plus `OBJ_HELI_0C70` (284), `OBJ_PARA_2810` (284), `OBJ_PARA_21A0` (468),
`OBJ_HELI_05E0` (500), `OBJ_PARA_1980` (500), `OBJ_SNOW_0330` (696), `OBJ_RAIN_0C18` (760),
`OBJ_RAIN_0140` (132) and `OBJ_RAIN_01C4` (464). The RAIN allocation boundary is +0x140, not +0x144:
the first word is the routine's own HI16 load. `OBJ_SCEN_0000` contains the two retail `break 0` traps
at OBJ_SCEN.BNR +0x104 and +0x160, written as `__asm__ volatile("break 0")`. They are real trap
instructions, not scheduling barriers. `tools/maspsx_adapter.py --module-base-symbols` now also expands
indexed module-base stores (`addu $at,base,idx` plus the `%gp_rel` store), covered by a new case in
`tests/matching/test_maspsx_module_base.py`.

- The main-code total is **523,888** bytes (about 62.720%), and the overlay-code total is
  **146,916** bytes.

### Round 27: three MAIN routines and the TITLE start routine

MAIN authored C (**3,224 bytes**, `src/recovered/sf2_sweep_round27.c`), written from the retail
disassembly: `sf_func_800B8A64` (588; pairwise collision-face pruning), `sf_func_8009FD28` (1,152)
and `iCollisionGobjBasicUpdate_PathPhysics` (0x80092144, 1,484; SYPHON.MAP name, same prototype size). The last
stores the first product of two EGSMathFIXMul blocks through an integer-cast address, following SF3's
matched `iCollisionPhysicsApplySquish` (same gcc 2.7.2 scheduling alias rule). TITLE overlay C (**836
bytes**, `src/recovered/overlay_sweep_round27.c`): `iTitleStart` (0x8014D80C), ported from the SF3
main source with SF2's title-data offsets. None of these routines use register hints, inline asm or
volatile, and the masked PsyQ 4.4 library scan finds no SDK code.

Round 26's per-function sources now put their file-scope typedefs and `static inline` helpers on the
definition's header line (the repo convention), so the shared matcher builds them exactly as the
candidate harness did.

- The main-code total is **527,112** bytes (about 63.106%), and the overlay-code total is
  **147,752** bytes.

### Round 28: six MAIN routines (SF1/SF3 ports and reconstructions)

MAIN authored C (**4,304 bytes**, `src/recovered/sf2_sweep_round28.c`). Two are ported from the SF1
main b34612f sources: `SysPlaySong` (0x8008D21C, 668; `--dont-force-G0`), and `SpriteRecenterMulti`
(0x80056A24, 212; `--expand-div` for the retail divide traps, with a nested `auto inline` helper).
`iMovementGobjUpdateCASBeforeDisplay` (0x8006A7E4, 860) is
ported from the SF3 main 8e1c943 source. Three are written from the retail disassembly:
`iJoystickModifyVirtualStickDestination` (0x80051190, 688; SYPHON.MAP prototype 0x8004ED7C, same size),
`iCobjForceExitFromHotboxesInActiveSectors` (0x800980EC, 764; named by its landed wrapper, which calls it
with `(gobj, 0)`) and `CobjLoop` (0x80097C94, 1,112; uses the shared `SF_SCRATCHPAD_ASM_CALL2` tail, as
in `friendly_gobj_edge_process.c`). Each covers its whole allocation. None use register hints or
volatile, and the masked PsyQ 4.4 library scan finds no SDK code.

- The main-code total is **531,416** bytes (about 63.621%), and the overlay-code total is unchanged at
  **147,752** bytes.

### Round 29: seven MAIN routines (SF3 twins and reconstructions)

MAIN authored C (**7,492 bytes**, `src/recovered/sf2_sweep_round29.c`). Four are ported from the same-size
SF3 main ed90b72 sources, using SF2 addresses and field offsets: `iGameCameraUpdateTargetBasePosition`
(0x80033F9C, 916), `iAnimateLetterbox` (0x800603D8, 960), `ParticlePoolAllocate` (0x8006CE84, 968;
`--dont-force-G0`) and `TextReplaceString` (0x800A8068, 988; `--dont-force-G0`). Three are written
from the retail disassembly, with SYPHON.MAP names: `iJoystickAdjustCameraLag` (0x80053CE0, 1,044),
`ValidateTarget` (0x8004C394, 1,232) and `TargetAcquire` (0x8004D878, 1,384). Each covers its whole
allocation. None use register hints or volatile, and the masked PsyQ 4.4 library scan finds no SDK code.

- The main-code total is **538,908** bytes (about 64.518%), and the overlay-code total is unchanged at
  **147,752** bytes.

### Sweep round 37: nineteen MAIN routines

MAIN authored C (**28,184 bytes**, `src/recovered/sf2_sweep_round37.c`), all under gcc-2.7.2-psx with the
per-row assembler flags recorded in the manifest (`--dont-force-G0 -G8`, `--expand-div` only where retail
has divide traps, `--absolute-externs` for lui/addiu globals). Fourteen are ports of matched SF3 source
re-targeted to SF2 offsets, globals and callees: `iGameCameraCut`, `PhysicsCalculateInitialVelocityForTrajectory`,
`ParticleFireShow`, `ParticleGlassPaneWall`, `ParticleUpdate`, `NPCPickNPCTarget`, `NPCGenerate`,
`iCollisionGobjUpdateRotation`, `iCollisionGobjBasicUpdate_PathLegUpdate`, `iCollisionGobjBasicUpdate_Floor`,
`iFaceCollisionFirstPass_Camera`, `iCollisionGetIntersectSphere2FacePlane`, `iFaceCollisionFirstPass_Human`
and `UpdateScenery`. Five are written from the SF2 disassembly: `NPCPointIQ` (0x8007A240),
`CAMERAObjDispatch` (0x80038DD0, with its jump-table rodata; one documented local register hint plus an
empty asm use that emit no instructions), `GTELOSLoop` (0x80099018, the matched SF1 routine as a skeleton and
the shared scratchpad asm call), `ParticleStart` (0x8006D758, bitfield colour word) and
`NPCPutFireOnNPCMove` (0x80079780). The last was mislabelled `NPCPutFireOnNPCHide` by the twin list:
`NPCPutFireOnNPCHide` already owns 0x800796D8 (168 bytes, ending at this entry), the existing linker
symbols name 0x80079780 `NPCPutFireOnNPCMove`, and SYPHON.MAP orders Show, Hide, Move,
NPCDeadContactTheLiving the same way. Five J/JAL callers all target the entry. Each covers its whole
allocation, and the masked PsyQ 4.4 library scan finds no SDK code.

### Sweep round 38: iEGSLensFlareCalculatePositionsAndRegisterInDisplay

MAIN authored C (**1,020 bytes**, `src/recovered/sf2_sweep_round38.c`), written from the SF2 disassembly
(no SF1/SF3 matched body exists): `iEGSLensFlareCalculatePositionsAndRegisterInDisplay` (0x800BEB28). It is
exact under plain gcc-2.7.2-psx with no assembler flags, register hints or inline asm, covers its whole
allocation, and the masked PsyQ 4.4 library scan finds no SDK code (best 4/255 words, LIBHMD).

### Sweep round 39: iCollisionGobjGrabEdgeInitCallback, iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses

MAIN authored C (**2,516 bytes**, `src/recovered/sf2_sweep_round39.c`), written from the SF2 disassembly
(no SF1/SF3 matched body exists): `iCollisionGobjGrabEdgeInitCallback` (0x80090AEC, 1,080 bytes) and
`iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses` (0x800BE58C, 1,436 bytes). Both are exact
under gcc-2.7.2-psx. The lens-flare routine uses `--expand-div` because retail keeps the divide trap
checks (the same authenticated setting already used by 82 rows); it uses no register hints or inline asm.
Both cover their whole allocations, neighbour boundaries are contiguous, and the masked PsyQ 4.4 library
scan finds no SDK code. The lens-flare callee at 0x80022BD0 is linked as `EGSMath_VectorFuzzyModulus`
without gaining recovered-C credit.

### Sweep round 40: iInterfaceUpdatePointers

MAIN authored C (**1,456 bytes**, `src/recovered/sf2_sweep_round40.c`), written from the SF2 disassembly
(no SF1/SF3 matched body exists): `iInterfaceUpdatePointers` (0x80059FD4). It is exact under gcc-2.7.2-psx
with `--expand-div` (retail keeps the divide trap checks; an authenticated setting used by existing rows).
The packed XY adds use the repo's nested `auto inline` helper form, and one local register-variable hint
(`$4`, documented in the source) reproduces retail register choice; it emits no instructions and there is
no inline asm. The routine covers its whole allocation (the previous routine ends at 0x80059FCC; the next,
`iAddTargetCursor` at 0x8005A584, is owned with no pad), and the masked PsyQ 4.4 library scan finds no SDK
code (best 4/364 words, LIBHMD).

### Sweep round 41: six authored INIT routines, four cross-game ports

INIT.OVL authored C (**4,332 bytes**, `src/recovered/overlay_sweep_round41.c`), each a whole allocation
identified by file offset and SHA-256, exact under plain gcc-2.7.2-psx:
`RestoreSubobjectives` (0x5470, 652 B), `ObjectRaiseTopOfBoxIfTooShort` (0x5C70, 512 B),
`InitFunction_0B198` (0xB198, 816 B), `InitFunction_0EE94` (0xEE94, 808 B), `ShadowCreateTexture`
(0xF740, 360 B) and `InitFunction_085EC` (0x85EC, 272 B) were written from the SF2 disassembly.
`iInterfaceCreateMultiplayer` (0xC970, 912 B) is ported from SF3's exact INIT `InitFunction_0CBEC`.
January SYPHON.MAP names are used only where the span size and neighbour order agree; the rest keep
offset-based `InitFunction_` names. `InitFunction_085EC` reproduces an inlined retail helper with a GNU nested
inline function.

MAIN authored C (**1,800 bytes**, `src/recovered/sf2_sweep_round41.c`): `iCameraSeekToTarget` (0x8003009C), ported
from SF1's exact `sub_8001A0A4`. The January map gives the same 0x708-byte span directly before `seekToTarget`.
The spring scratch blocks link to the BSS records at 0x801282FC (scalar) and 0x8012832C (vector).

MOVIE.OVL authored C (**1,112 bytes**, same source file), both ported from matched SF3 MOVIE routines at the
same offsets: `movieGetFrameFromStream` (0x66C, 528 B, `--expand-div` for the retail `break 7` divide check) and
`MovieOpen` (0xD10, 584 B). The other three peer-shape hits in MOVIE (0x14AC, 0x14CC, 0x1824) are whole PsyQ
library bodies (LIBC2/LIBCD/LIBGPU masked scans) and stay out of authored credit.

### Sweep round 42: one authored MAIN routine

MAIN authored C (**652 bytes**, src/recovered/sf2_sweep_round42.c): iAnimateScopeNoZoom (0x8005DEA4), written
from the SF2 disassembly. It is a whole allocation exact under plain gcc-2.7.2-psx. SF1 (2baa747) and SF3 (10e9a9a)
had no new commits to port this round. Near misses parked in docs/archive/HANDOFF_2026-12-07.md: InterfaceSetupGrid,
INIT InitFunction_0D8E0, ObjectSetLightState and iMovementGobjShouldExitCrawl.

### Sweep round 43: MOVIE.OVL routine

`MovieFunction_1670` at MOVIE.OVL file offset 0x1670 is 140 bytes of authored C
in `src/recovered/movie_function_1670.c`. The source reconstructs the retail
control flow and matches exactly with pinned gcc-2.8.1-psx and no assembler
flags. The name is an offset-based placeholder because a prototype symbol has
not been established. The whole-allocation gate finds one retail reference and
validates its neighbours; the recorded PsyQ placement audit reports no
conflict. SF1 main f0a895b has 1,599 exact functions and 44 unique SF2 byte
hits, with no unregistered match this round.

The separate `config/overlay_code_scope.json` credit row makes the match
visible to ByteMatch: MOVIE matched code rises from 3,540 to 3,680 bytes.
The report was regenerated from the completed exact build artifacts after
this scope-only change, with every credited unit rechecked against retail.

### Sweep round 44: adjacent MOVIE.OVL routine

`MovieFunction_15E0` at MOVIE.OVL file offset 0x15E0 is a further 144 bytes of
authored C in `src/recovered/movie_function_15e0.c`. Its name is an offset-based
placeholder. A reconstruction from SF2 retail disassembly matches byte-for-byte
under pinned gcc-2.8.1-psx with no assembler flags. The whole-allocation gate
finds three retail references and validates both neighbours; the recorded
PsyQ placement audit reports no conflict. Its `config/overlay_code_scope.json`
row credits the routine to ByteMatch separately from the source ledger.
The MOVIE matched-code total rises from 3,680 to 3,824 bytes. All 410 overlay
source routines rebuilt exactly, ByteMatch CI and 60 tests passed. SF1 main
9c0426b has 1,600 exact functions and 44 unique SF2 byte hits, with zero
unregistered matches after this round.

### Sweep round 45: SF1/SF3 shared MENU slider builder

`iMenuBuildSlider` at SF2 retail MENU.OVL +0x1790 is 416 bytes of exact C in
`src/recovered/sf2_menu_build_slider.c`, built with gcc-2.7.2-psx. The January
SF2 prototype MAP supplies the name and places `iMenuSelectSlider` exactly
416 bytes later. Retail has the same next function at +0x1930, and callers
reference both starts. The authored body follows the shared SF1/SF3 slider
logic with SF2's coordinates and packet layout. It was independently compared
against the complete SF2 retail interval, not credited from a peer game alone.
The source ledger and overlay code scope each credit its 416 bytes once.
SF1 main 905424e was checked after the match: 1,603 exact functions, 44 unique
SF2 byte hits, and no newly unregistered match.
The 411/411 overlay source routines rebuilt exactly. ByteMatch MENU matched
code rises from 27,652 to 28,068 bytes; overall overlay matched code rises
from 154,820 to 155,236 bytes. ByteMatch CI, 60 tests, and the library
placement audit passed.

### Sweep round 46: shared MENU controller handler

`iMenuDoController` at SF2 retail MENU.OVL +0x4058 is a 2,668-byte C match
in `src/recovered/sf2_menu_do_controller.c`. The SF2 prototype MAP supplies
the name. Its SF3 MENU and MENU2 counterparts have the same 667-instruction
opcode sequence; 579 instruction words are already identical between the SF2
and SF3 retail files. Every referenced function and global was mapped to its
SF2 retail address before compiling the C, which reproduces all 2,668 SF2
code bytes under gcc-2.7.2-psx. The preceding owned MENU function ends at
+0x4058, and the following routine starts at +0x4AC4 with its own setup.
The assembler's four trailing alignment bytes are explicitly unowned. The
60-byte switch table also matches retail and lies within the already credited
`MenuRdata_00008` object; it receives no duplicate data credit.
SF1 main 9e0c294 was checked afterward: 1,603 exact functions, 44 unique
SF2 byte hits, and no new import.
All 412 overlay source functions rebuilt exactly. ByteMatch MENU matched code
rises from 28,068 to 30,736 bytes; overall overlay matched code rises from
155,236 to 157,904 bytes. ByteMatch CI, all 60 tests, and the library
placement audit passed.

### Sweep round 47: shared floor collision quad in MAIN

`sf_func_800B6A58` is 1,200 bytes of exact C in
`src/recovered/sf2_object_floor_quad.c`. The SF3 retail counterpart
`sf_func_800B9C64` has the same 300-opcode sequence; its three referenced
globals were mapped to SF2 addresses. The whole-allocation gate passes with
one retail reference. The next owned function,
`iFaceCollisionFirstPass_Human`, begins exactly at 0x800B6F08. The source
matches SF2 retail under gcc-2.7.2-psx with `--dont-force-G0`, with no inline
assembly or register hints. The name remains address based because no
prototype symbol has been established. The library placement audit passes.

The SF3 `iSniperUpdateMode` source was also trialed against SF2 MAIN
0x80048588. The adjusted C is 1,420 bytes against SF2's 1,432-byte whole
allocation, so it remains in ignored scratch with no ByteMatch credit.
ByteMatch MAIN matched code rises from 594,348 to 595,548 bytes and overall
matched code from 752,252 to 753,452 bytes. The new unit rebuilt against SF2
retail; 1,897 unchanged retail-exact main objects were reused, and report
generation rechecked every credited target and base ELF against retail.
ByteMatch CI, all 60 tests, and the library audit passed. SF1 main 3e49f22
had 1,614 exact functions and 44 unique SF2 byte hits, with zero new.

### Sweep round 48: shared MOVIE callback and INIT briefing setup

SF3 retail overlay opcode shapes identified two further SF2 functions. The
MOVIE.OVL +0x994 callback `movieDrawDecodedStripOfMovieFrame` is 284 bytes;
the name is attested in the SF2 prototype `SYPHON.MAP`. INIT.OVL +0x4250
`InitFunction_04250` is 1,212 bytes of briefing screen setup; its offset
name is provisional. Both whole-allocation gates passed, with two and one
retail references respectively. Their source and SF2 symbol mappings live in
`src/recovered/sf2_movie_draw_decoded_strip.c`,
`src/recovered/sf2_init_briefing_screen.c`, and
`config/overlay_functions.json`. Both compile to exact retail bytes under
gcc-2.7.2-psx; INIT uses assembler `--expand-div` for the divide checks.

The two focused matcher runs passed at 284/284 and 1,212/1,212 bytes. The
412 previously exact overlay objects were reused unchanged; the report stage
rechecked every credited target and base ELF against retail. The report now
credits 159,400 overlay code bytes and 754,948 total code bytes. The SF1 main
check at 3e49f22 found 44 unique SF2 byte hits and no new match. Another
SF3 INIT shape candidate at SF2 +0xF1F4 compiled to the expected 1,272-byte
size but differs in 12 of 318 words, so it receives no credit.

### Sweep round 49: shared INIT camera setup

The 12 trial differences for INIT.OVL +0xF1F4 all came from the later SF2
camera fields sitting 0x4C bytes earlier than in SF3. Correcting the camera
layout produces a 1,272/1,272 retail byte match in
`src/recovered/sf2_init_camera_setup.c`. Its `InitFunction_0F1F4` name is
based on the SF2 file offset because no prototype name is established. The
tracked matcher confirms exact code under gcc-2.7.2-psx and `--expand-div`.

The apparent next-boundary warning was a leaf function at +0xF6EC with no
stack prologue. The 1,272-byte target ends with JR RA/NOP at +0xF6E4/+0xF6E8;
the 84-byte leaf ends with JR RA/NOP at +0xF738/+0xF73C. SF3 independently
lists the corresponding 84-byte successor at its +0xF960. The SF2 target
has one retail reference and no interior entry. The project now credits
160,672 overlay code bytes and 756,220 overall code bytes. SF1 main 9f24eec
has 1,615 exact functions and 44 SF2 byte hits, with no new match.

### Sweep round 50: common weapon table loader

`iCmnFileWeaponTable` at INIT.OVL +0x2750 is 1,932 bytes of exact SF2 C in
`src/recovered/sf2_init_common_weapon_table.c`. The name follows the SF2
prototype SYPHON.MAP table-loader order. The whole-allocation gate passes
with one retail reference. Its SF3 counterpart has an identical opcode
sequence; only two loop-bound constants differ. SF2 caps the table at 34
weapons, while SF3 caps it at 40. The tracked matcher confirms an exact
retail build under gcc-2.7.2-psx with `--expand-div`.

The 415 old overlay objects were reused unchanged; report generation
rechecked every credited target and base ELF. ByteMatch now credits 162,604
overlay code bytes and 758,152 overall code bytes. SF1 main 4919031 has
1,616 exact functions and 44 SF2 byte hits, with no new match.

### Sweep round 51: INIT scrim setup

`InitFunction_0C254` at INIT.OVL +0xC254 is 1,120 bytes of exact SF2 C in
`src/recovered/sf2_init_scrim_setup.c`; the name is provisional. The SF3
scrim setup has the same 280-instruction shape after removing a final call
that SF2 lacks. SF2 passes signed -1 to `GameCameraSetScrimFlag`. The
tracked matcher confirms 1,120/1,120 retail bytes under gcc-2.7.2-psx.

The target has two retail references and no interior entry. Its JR RA/NOP
ends at +0xC6AC/+0xC6B0; the following function starts at +0xC6B4 with a
load and then a stack prologue. SF3 identifies the corresponding successor
at its +0xC920. The 416 unchanged overlay units were reused, and the
report stage rechecked all credited target and base ELFs. ByteMatch now
credits 163,724 overlay code bytes and 759,272 overall code bytes. SF1
main 4919031 yielded no new SF2 match.

### Sweep round 52: shared MAIN joystick turn

`JoystickGobjTurn` at MAIN 0x80055728 is 1,316 bytes of byte exact C in
`src/recovered/sf2_joystick_gobj_turn.c`. The SF2 prototype SYPHON.MAP
attests the name, and the whole-allocation gate passes with one retail
reference and no interior entry. The SF3 counterpart has the same 329
opcode positions. SF2's controller pointer is at +0xDC in the player
structure, compared with SF3 +0xF4. All other symbol operands mapped to
SF2 retail. The tracked matcher confirms 1,316/1,316 bytes under
gcc-2.7.2-psx with assembler `-G8`.

The 1,898 previously exact MAIN objects were reused unchanged. Report
generation rechecked every credited target and base ELF against retail.
ByteMatch now credits 596,864 MAIN code bytes and 760,588 overall code
bytes. SF1 main 4919031 has 1,616 exact functions, 44 SF2 byte hits,
and no new match. The closed 0x80066CD4 hold remains closed.

### Sweep round 53: MAIN ceiling glass pane

`ParticleGlassPaneCeiling` at MAIN 0x80073C54 is 1,588 bytes of exact SF2
C in `src/recovered/sf2_particle_glass_pane_ceiling.c`. The SF2 prototype
SYPHON.MAP attests the name and the whole-allocation gate passes with one
retail reference. Compared with SF3's counterpart, SF2 omits both
level-specific fallbacks before `ParticleFindFloor`. SF2 also stores the
particle `next` pointer at +0x0C, while SF3 stores it at +0x1C. The
tracked matcher confirms 1,588/1,588 retail bytes under gcc-2.7.2-psx
with assembler `-G8`, `--dont-force-G0`, and `--expand-div`.

The 1,899 unchanged MAIN units were reused; report generation rechecked
every credited target and base ELF. ByteMatch now credits 598,452 MAIN
code bytes and 762,176 overall code bytes. SF1 main 3d50504 has 1,617
exact functions, 44 SF2 byte hits, and no new match.

### Sweep round 55: MAIN continue-save callback

`iSaveCreateContinue` at MAIN 0x800AD48C is 1,384 bytes of exact SF2 C in
`src/recovered/sf2_save_create_continue.c`. Its name is attested by the SF2
prototype SYPHON.MAP. The SF3 counterpart provided the save-record flow;
SF2 removes its null-player guard and uses smaller field offsets, a 100 NPC
limit, and a 130 object limit. All linked calls and globals resolve to the
SF2 retail executable. The tracked matcher confirms 1,384/1,384 bytes under
gcc-2.7.2-psx with the listed assembler flags.

One retail reference enters the target and none enters its interior. Its
JR RA/NOP ends at 0x800AD9EC/0x800AD9F0. The next owned function,
`SaveRestoreContinue`, starts at 0x800AD9F4 with a load before its stack
prologue. The 1,901 unchanged MAIN units were reused; report generation
rechecked all credited target and base ELFs. ByteMatch now credits 601,028
MAIN code bytes and 764,752 overall code bytes. SF1 main 609f6c3 has
1,617 exact functions and 44 SF2 byte hits, with no new match.

### Sweep round 56: MAIN NPC path-mode selector

`sf_func_8007DC80` at MAIN 0x8007DC80 is 1,480 bytes of exact SF2 C in
`src/recovered/sf2_npc_path_mode_action.c`. Its SF3 counterpart supplied
the shared nine-way NPC path-mode selection flow. SF2 adds a halfword guard
at 0x8012B02C before choosing the case-5 action and writes entity type
0x16 where SF3 writes 0x1F. All calls and data references resolve to SF2
retail. The 40-byte jump table at 0x8010A880 also matches retail exactly.

The whole-allocation gate passes with two retail references and no interior
entry. The tracked matcher confirms 1,480/1,480 bytes under gcc-2.7.2-psx.
The 1,902 unchanged MAIN units were reused, and report generation rechecked
every credited target and base ELF. ByteMatch now credits 602,508 MAIN code
bytes and 766,232 overall code bytes. SF1 main 2828249 has 1,620 exact
functions and 44 SF2 byte hits, with no new match.

### Sweep round 59: MENU and TRAIN2 overlay code

`menu_063D0` is 140 bytes of exact C at retail `BIN/MENU.OVL` offset
`0x63D0` (inferred link address 0x80148520). The whole-allocation gate has
one reference and no interior entry. It lies between `menu_06204` and
`menu_0645C`. The name remains offset based because the prototype MAP does
not establish a retail symbol. `src/recovered/sf2_menu_map_availability.c`
rebuilds all 35 instruction words under gcc-2.7.2-psx. The exact row is in
`config/overlay_functions.json` and the credited interval is in
`config/overlay_code_scope.json`.

`iTrain2DamageDestroyedCallback` is 344 bytes of exact C at retail
`MISSION/TRAIN2.OVL` offset `0x7C`, nominal link anchor 0x8014B9CC. Its
source already existed in `src/recovered/mission_train2_damage_destroyed_callback.c`;
the manifest needed the explicit gcc-2.7.2-psx profile. The interval ends
at 0x1D4, where `Train2Init` begins and references the callback. The full
mission matcher confirms 188/188 exact routines and 36,948 bytes.

The tracker report was regenerated from retail-verified units and credits
767,568/1,102,168 code bytes (69.64165%): 603,360 MAIN and 164,208 overlay
code bytes. Overlay data stays 207,218/207,312. SF1 main `4fdf0ee`
has 1,627 exact functions, 44 unique SF2 byte hits, and no new reusable
byte-identical function. The MENU and TRAIN2 source matches are SF2-specific
and do not depend on that peer result.

### Sweep round 60: MOVIE and SLUMS2 overlay code

The authenticated round-62 audit supersedes the MOVIE credit below: the
complete `BIN/MOVIE.OVL` interval `[0x34F0,0x35F8)` matches PsyQ 4.4
`LIBMCRD.LIB:BIOS/_clr_card_event` after applying the library relocation
masks, and all eight calls resolve to the retail SDK `TestEvent` at
`0x8010814C`. A whole-module placement check alone missed this routine.
The source is retained as historical reconstruction, but its 264 bytes
no longer count as game C; the scope boundaries and data credit are unchanged.

`MovieFunction_34F0` at retail `BIN/MOVIE.OVL` offset `0x34F0` is 264
bytes of exact C under gcc-2.7.2-psx. The whole-allocation gate passes
with 28 retail references and no interior entry; no placed PsyQ module
overlaps it. The source in `src/recovered/sf2_movie_event_poll.c` tests
eight movie events and clears volatile status words. Its offset-based
name remains pending symbol evidence. The manifest and overlay code scope
ledger both register the exact interval.

`iSlums2ParticleTimerCallback` is 388 exact bytes at
`MISSION/SLUMS2.OVL` offset `0x28` through `0x1AC`, where the next
routine begins. Its existing source rebuilds byte-for-byte with the
explicit gcc-2.7.2-psx manifest setting. The full mission matcher now
reports 189/189 exact routines and 37,336 overlay bytes.

ByteMatch credits 768,220/1,102,168 code bytes (69.700806%), including
603,360 MAIN and 164,860 overlay code bytes. The 60 unit tests, library
audit, and tracker CI mode pass. SF1 main `4fdf0ee` still has 1,627 exact
functions, 44 unique SF2 byte hits, and no new direct match.

### Sweep round 61: MOVIE MDEC reset and GARAGE mission code

`MovieFunction_183C` at `BIN/MOVIE.OVL` offset `0x183C` is 124 bytes of
exact C under gcc-2.7.2-psx. It clears DMA registers, performs a volatile
readback, and writes MDEC control. Its whole-allocation gate passes with
two retail references and no interior entry; the library audit found no
placed PsyQ overlap. The offset-based name remains pending symbol evidence.
Its exact interval is registered in the overlay manifest and scope ledger.

Six previously held GARAGE mission routines now rebuild their complete
owned retail byte intervals under gcc-2.7.2-psx, adding 3,836 code bytes.
Five standalone objects have 4–12 bytes of GNU as zero alignment fill
beyond the function end. Each affected row declares `unowned_alignment_pad`;
the fill is checked and uncredited under the documented policy. The
complete mission matcher reports 195/195 exact routines and 41,172 bytes.
GARAGE's reviewed code scope is now 3,952/3,952 bytes; its four-byte
module ID stays uncredited.

ByteMatch credits 772,180/1,102,168 code bytes (70.0601%), comprising
603,360 MAIN and 168,820 overlay bytes. The 60 unit tests, library audit,
padding audit, and tracker CI mode pass. SF1 main `4fdf0ee` has 1,627
exact functions, 44 unique SF2 byte hits, and no newly reusable match.

### Sweep round 57: MAIN object lighting state

`ObjectSetLightState` at MAIN 0x80047650 is 852 bytes of exact SF2 C in
`src/recovered/sf2_object_set_light_state.c`. The name is attested by the
SF2 prototype SYPHON.MAP. The SF3 version was adapted from SF1's committed
`ObjectSetLightState`; this SF2 reconstruction shares its control flow and
uses the player render pointer at +0xE0 instead of SF3's +0xF8. All calls
and globals map to SF2 retail. The whole-allocation gate passes with one
retail reference and no interior entry.

The tracked matcher confirms 852/852 bytes under gcc-2.7.2-psx. The 1,903
unchanged MAIN units were reused, and report generation rechecked all
credited target and base ELFs. ByteMatch now credits 603,360 MAIN code bytes
and 767,084 overall code bytes. SF1 main 9fc87cc has 1,622 exact functions
and 44 direct SF2 byte hits, with no new byte-identical match.

### Sweep round 54: MAIN game-frame dispatcher

`sf_func_8002A7E0` at MAIN 0x8002A7E0 is 1,192 bytes of exact SF2 C
in `src/recovered/sf2_game_frame_update.c`. Its SF3 counterpart is a
game-frame task dispatcher. SF2 omits two SF3-only call blocks and uses
a 0x55C player record stride versus SF3 0x594. The whole-allocation
gate passes with one retail reference and no interior entry. The
address-based name remains because no prototype identity was established.
The tracked matcher confirms 1,192/1,192 retail bytes under gcc-2.7.2-psx
with the listed assembler flags and the existing scratchpad macros.

The 1,900 unchanged MAIN units were reused; report generation rechecked
every credited target and base ELF. ByteMatch now credits 599,644 MAIN
code bytes and 763,368 overall code bytes. SF1 main b181528 has 1,617
exact functions, 44 SF2 byte hits, and no new match.

### Round 128 MOVIE ownership correction

PsyQ 4.4 LIBPRESS exports DecDCToutCallback at module text offset 0x29C.
The complete symbol span through 0x690 includes private decoder helpers.
The 1,012 bytes match MOVIE [0x14CC,0x18C0) after resolving 84 patches
with section bases 0x80142180, 0x80143380 and 0x80146730 (sections
0xF001 through 0xF003), DMACallback at 0x800F4C20 and printf at
0x800F41A0. Earlier module code differs, so a whole-module scan missed
this span. The local audit now also places that symbol in MOVIE, and the
recorded placement protects it in CI. The C reconstructions at 0x15E0,
0x1670 and 0x183C remain historical references. They contribute no game
credit, reducing the previous MOVIE total by 408 bytes.

### Round 140 MOVIE library ownership

The LIBMCRD.LIB module LIBMCRD exports MemCardUnformat at .text
offset 0x1988. Relinking the final 528 bytes before the two trailing
alignment words reproduces MOVIE [0x2DC8,0x2FD8) on both discs.
Section bases F001, F002 and F006 are 0x801421D0, 0x80143590 and
0x80147740. External targets are printf 0x800F41A0, _clr_card_event
0x80145640, _new_card 0x80146460, _card_write 0x80146470,
_get_card_event_x 0x80145820, UserFuncComplete 0x801452F8 and
UserFuncExecute 0x8014528C. The two former C rows inside the span
(84 and 92 bytes) no longer count as game code.

### Round 178 reopened holds and SniperCheckLOS

The owner reopened the two remaining closed MAIN holds on 2026-12-13.

- `EGSDisplaySortHMD` (`0x8001ADA4`, 1,428 bytes): reopened by the owner
  2026-12-13, matched as hand-written asm (`src/asm/egs_display_sort_hmd.s`,
  `main_asm` credit only). The earlier 1,500-byte candidate ran through
  `0x8001B380` and intersected `EGSDisplayFixupMPC` (`0x8001B338`, credited C).
  The January map spans exactly 1,428 bytes from `EGSDisplaySortHMD` to
  `EGSDisplayFixupMPC`, so the row now ends at `0x8001B338`. Evidence in the
  retail bytes: 13 trapping `add`/`addi`/`sub` (two of them `neg`), `$at`
  as a working register (`srl $at` at `0x8001B1D4`, `slti`/`slt $at` branch
  macros, `lui $at` scratchpad macros), 56 GTE transfers and commands, and
  152 bytes of branch targets after the only `jr $ra` (`0x8001B298`). SF1 and
  SF3 match the same routine as hand-written assembly.
- `iMovementGobjUpdateCollisionLowestFrame` (`0x80066CD4`, 612 bytes):
  reopened by the owner 2026-12-13; layout closure resolved; matched. Plain
  gcc-2.7.2-psx C without flags rebuilds the allocation between
  `iMovementFindGobjOnList` (ends at `0x80066CD4`) and
  `iMovementGobjUpdateExtendedBodyInfo` (`0x80066F38`). The row carries the
  `unowned_alignment_pad` flag (12 bytes). Retail stores all three words of
  each bone translation to the stack vector (`0x80066D68`-`0x80066D94`), which
  the source reproduces with plain field copies.
- `SniperCheckLOS` (`0x80049940`, 1,808 bytes, `src/recovered/sf2_claude_main_r29.c`)
  is fresh C from the Claude MAIN matcher, named by `SYPHON.MAP` order.
- The main-code total is **732,380** bytes (about 87.682%), with **36,048**
  hand-written-assembly bytes.
