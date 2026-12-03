/* Particle update and draw function tables. Retail .data 0x80114C68-0x80114C98.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

extern void ParticleUpdateTaser();
extern void ParticleUpdateGrenadeLauncher();
extern void ParticleUpdateExplosion();
extern void ParticleDisplayLine();
extern void ParticleDisplayPolyFlat();
extern void func_80075A20();
extern void ParticleDisplayPolyWorld();
extern void func_8007650C();
extern void ParticleUpdateShell();

void *updateFunc[7] = {
    ParticleUpdateExplosion, 0, 0, func_8007650C,
    ParticleUpdateTaser, ParticleUpdateShell, ParticleUpdateGrenadeLauncher,
};

void *drawFunc[5] = {
    ParticleDisplayLine, ParticleDisplayLine, ParticleDisplayPolyFlat, ParticleDisplayPolyWorld,
    func_80075A20,
};
