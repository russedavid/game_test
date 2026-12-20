#pragma once

enum { S_STEP, S_DOOR, S_KNOCK, S_DIAL, S_BELL, S_CLICK, S_PAPER, S_HORN,
       S_BLADE, S_SWISH, S_IMPACT, S_CLANG, S_PULSE, S_KEY, S_OPENLINE, S_TIME, S_LISTENER, S_PRESS, S_TRANSIT,
       S_ANTLER, S_EAR, S_WINGS, S_CRYSTAL, S_LETTERS, S_MIRROR, S_SEAT,
       S_SPOOL, S_FINGER, S_VALLEY, S_DISTANT, S_FROST, S_SPLICE, S_SHUNT, S_UNDER, S_DRIFT, S_TEST };

// Also used by the silent audio regression in the game test.
void verifySoundCues();

void soundStart();
void soundIndoor(bool inside, bool radio);
void soundFrame(float time, float dt, float busDist, float phoneDist, bool muted);
void soundCue(int id);
void soundEnd();
void soundHush(bool quiet);
