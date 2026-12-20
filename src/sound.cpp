#include "sound.h"
#include "raylib.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <vector>
#include <stdexcept>

namespace {
constexpr int rate = 24000;
constexpr float tau = 6.2831853f;
constexpr int ring = S_TEST+1;
constexpr float duration[] = {.11f,.94f,.90f,1.6f,1.9f,.14f,.54f,.51f,.42f,.27f,.33f,.73f,.33f,.31f,2.65f,1.62f,1.62f,1.62f,3.51f,
    1.43f,1.49f,1.46f,2.21f,1.41f,1.52f,1.56f,1.51f,2.24f,3.94f,2.4f,1.15f,.31f,1.62f,2.33f,1.66f,.31f,1.95f};
static_assert(sizeof(duration)/sizeof(*duration)==ring+1);
Sound cues[ring+1]{};
constexpr int snowSteps=4;
Sound snow[snowSteps]{};
AudioStream ambience{};
bool active = false, quiet = false, indoor = false, playingRadio = false;
float nextRing = 17;
std::atomic<float> diesel{0}, gust{0}, radioVolume{0}, presence{1};

float tone(float hz, float t) { return sinf(tau*hz*t); }
float ramp(float x) { return std::clamp(x,0.f,1.f); }
float attenuation(float d, float range) { return 1.f/(1.f+d*d/(range*range)); }

struct Noise {
    uint32_t state;
    float bass=0, mid=0, high=0;
    float tick() {
        state = state*1664525u + 1013904223u;
        float n = (state >> 8)*(1.f/8388608.f) - 1;
        bass += .019f*(n-bass);
        mid += .11f*(n-mid);
        high += .46f*(n-high);
        return n;
    }
    float wind() {
        tick();
        return .46f*bass + .051f*mid + .007f*high;
    }
};

// A distant, drifting tune under a narrow-band radio hiss.
float broadcast() {
    static Noise radio{159};
    static unsigned cursor=0;
    constexpr float melody[] = {
        293.66f,440,392,349.23f, 329.63f,0,293.66f,0,
        261.63f,392,349.23f,329.63f, 220,0,0,0,
        293.66f,349.23f,440,523.25f, 493.88f,0,440,0,
        392,349.23f,329.63f,277.18f, 293.66f,0,0,0
    };
    constexpr unsigned beat = rate*7/12;
    unsigned note = cursor/beat;
    float t = float(cursor%beat)/rate;
    float phase = melody[note]*t + .045f*tone(4.8f,t);
    float signal = (.039f*tone(1,phase)+.011f*tone(2,phase)+.006f*tone(3,phase))
                 * ramp(t*50)*expf(-4*t)*ramp((.582f-t)*30);
    float flutter = tone(.127f,float(cursor)/rate);
    radio.tick();
    cursor = (cursor+1)%(beat*32);
    return signal*(1+.28f*flutter) + (radio.high-radio.mid)*(.026f-.013f*flutter);
}

// Run on the audio thread. Interpolate the distance and gust envelopes
// sample by sample so changes of position never click.
void mix(void *out, unsigned frames) {
    static Noise left{325}, right{3345};
    static float engine=0, storm=0, crank=0, whistle=0, speaker=0,gain=1;
    const float goal=presence.load();
    float target = diesel.load(), air = gust.load(), volume = radioVolume.load();
    float *buf = static_cast<float *>(out);
    for (unsigned i=0; i<frames; ++i) {
        engine += .001f*(target-engine);
        storm += .0007f*(air-storm);
        float l = left.wind(), r = right.wind();
        crank += (35.3f + 4*left.bass)/rate;
        whistle += (188.f + 64*storm + 53*right.bass)/rate;
        if (crank >= 2) crank -= 2;
        if (whistle >= 1) whistle -= 1;
        float chug = .054f*tone(1,crank) + .03f*tone(2,crank) + .022f*tone(3,crank)
                   + (.075f + .065f*tone(1,crank))*left.mid + .007f*tone(5.5f,crank);
        float center = engine*chug + storm*storm*.009f*tone(1,whistle);
        speaker += .002f*(volume-speaker);
        if (speaker>.0001f) center += speaker*broadcast();
        gain+=.00033f*(goal-gain);
        *buf++ = (center + storm*(l+.24f*r))*gain;
        *buf++ = (center + storm*(r+.24f*l))*gain;
    }
}

// A boot compresses the powder, then scuffs it with the toe. Round both
// attacks and use two slow noise bands to keep the surface soft. Alternate
// recordings so a running step never cuts off the tail of the previous one.
std::vector<float> snowStep(int variant){
    Noise n{731u+11117u*unsigned(variant)};
    std::vector<float> pcm(int(rate*.34f));
    float low=0,high=0;
    for(int i=0;i<int(pcm.size());++i){
        float t=float(i)/rate;
        n.tick();
        low+=.056f*(n.mid-low);
        high+=.19f*(n.high-high);
        auto pulse=[](float age,float decay){
            if(age<=0)return 0.f;
            float x=age/decay;
            return x*expf(1-x);
        };
        float heel=pulse(t,.024f+variant*.002f);
        float toe=pulse(t-.073f-variant*.009f,.032f);
        float weight=.006f*tone(86.f-variant*3.f,t)*heel;
        float scuff=(low*.22f+high*.044f)*(.86f*heel+.44f*toe);
        pcm[i]=(weight+scuff)*ramp((.34f-t)*45);
    }
    return pcm;
}

// Pre-render each short sound once at startup. Wave samples are copied
// into the device's playback format by LoadSoundFromWave.
std::vector<float> renderCue(int id) {
    Noise n{931u};
    std::vector<float> pcm(int(rate*duration[id]));
    for (unsigned i=0; i<pcm.size(); ++i) {
        float t = float(i)/rate;
        float noise = n.tick();
        float hiss = noise-n.high;
        float v = 0;
        auto thump = [](float s) {
            return s < 0 ? 0.f : (.21f*tone(112,s)+.13f*tone(243,s))*expf(-31*s);
        };
        switch (id) {
        case S_STEP: {
            // Muffled indoor sole contact. Even at the lowest pitch the
            // envelope ends before the next running step can restart it.
            float heel = ramp(t/.014f)*expf(-27*t);
            float toe = ramp((t-.039f)/.019f)*expf(-29*fmaxf(t-.058f,0));
            v = (.19f*n.bass + .024f*n.mid)*(heel + .34f*toe);
            break;
        }
        case S_DOOR:
            v = .62f*thump(t) + (.23f*hiss+.21f*n.high)*expf(-3.9f*t)
              + .55f*thump(t-.63f) + .36f*thump(t-.72f);
            break;
        case S_KNOCK:
            v = thump(t)+.86f*thump(t-.215f)+.68f*thump(t-.465f);
            break;
        case S_DIAL:
            v = (.074f*tone(350,t)+.054f*tone(440,t)+.012f*hiss)*ramp((t-.08f)*60)*ramp((1.31f-t)*100)
              + .44f*n.high*(expf(-64*t)+expf(-125*fabsf(t-1.326f)));
            break;
        case S_BELL:
            v = (.116f*tone(788,t)+.054f*tone(795,t)+.034f*tone(1617,t))*expf(-3.7f*t);
            break;
        case S_CLICK:
            v = (.64f*n.high + .2f*tone(900,t))*(expf(-160*t)+.43f*expf(-130*fabsf(t-.058f)));
            break;
        case S_PAPER:
            v = (.31f*hiss+.14f*n.high)*(.7f+.3f*tone(22,t))
               *(expf(-25*fabsf(t-.081f))+.75f*expf(-13*fabsf(t-.265f)));
            break;
        case S_HORN:
            for (float f : {339.f,426.f})
                v += (.091f*tone(f,t)+.053f*tone(2*f,t)+.027f*tone(3*f,t))*ramp(42*t)*ramp((.43f-t)*12);
            break;
        case S_BLADE:
            v=.57f*thump(t)+(.069f*tone(1810,t)+.029f*tone(2943,t)+.11f*hiss)*expf(-17*t);
            break;
        case S_SWISH:
            v=(.21f*n.mid+.13f*n.high)*expf(-35*fabsf(t-.124f));
            break;
        case S_IMPACT:
            v=thump(t)+thump(t-.042f)+(.48f*n.mid+.2f*n.high)*expf(-19*t);
            break;
        case S_CLANG:
            for(float s:{0.f,.132f,.207f})if(t>s)
                v+=(.18f*n.high+.09f*tone(1054,t)+.064f*tone(733,t)+.044f*tone(2173,t))*expf(-14*(t-s));
            break;
        case S_PULSE:
            v=.28f*n.mid*expf(-120*fmodf(t,.064f))+.028f*tone(390,t)*ramp((.26f-t)*16);
            break;
        case S_KEY:
            v=(.05f*tone(530,t)+.067f*tone(650,t))*expf(-9*t)+.36f*n.high*expf(-73*t);
            break;
        case S_OPENLINE:
            v=(.036f*tone(63,t)+.046f*tone(65,t)+.012f*tone(127,t)+.041f*n.mid)*ramp(t*10)*ramp((2.6f-t)*3.6f);
            break;
        case S_TIME: case S_LISTENER: case S_PRESS:
            // One clock signal and the same three notes on every circuit.
            // The unguarded extension picks up a throat or keys in the gaps.
            for(float onset:{.09f,.61f,1.13f})
                if(t>=onset&&t<onset+.15f)v=.068f*tone(912,t)*ramp((t-onset)*150)*ramp((onset+.15f-t)*120);
            if(id==S_LISTENER){
                float a=t-.79f;
                if(a>=0){
                    float envelope=ramp(a*20)*ramp((.31f-a)*12);
                    v+=envelope*(.028f*tone(148+24*sin(18*a),a)+.104f*n.mid+.056f*n.bass);
                    v+=.18f*n.high*expf(-133*std::abs(a-.15f));
                }
            }
            if(id==S_PRESS)for(float onset:{.28f,.39f,.52f,.82f,.93f,1.07f,1.38f}){
                float a=t-onset;
                if(a<0)continue;
                v+=(.13f*tone(498,t)+.28f*n.high+.21f*n.mid)*expf(-94*a)
                  +.05f*tone(1515,t)*expf(-35*a)+.34f*thump(a-.035f);
            }
            break;
        case S_TRANSIT:{
            // The third layer fades with the blue point, leaving a slow beat.
            float rise=ramp((t-.4f)*1.1f),fall=ramp((3.5f-t)*1.7f);
            v=rise*fall*(.049f*tone(86,t)+.043f*tone(87.25f,t)
                 +.012f*tone(345.5f,t)*ramp(2.2f-t)+.018f*n.mid);
            break;
        }
        // A different acoustic signature for each breach. Keep all of
        // these within the level range of the existing street effects.
        case S_ANTLER:
            v=.71f*thump(t)+.4f*thump(t-.17f)+.46f*thump(t-.28f);
            for(float f:{308.f,612.f,911.f,1221.f})v+=.042f*tone(f+12*t,t)*expf(-2.2f*t);
            break;
        case S_EAR:
            v=(.21f*n.mid+.25f*n.bass+.07f*tone(467+169*expf(-7*t),t))*expf(-2.6f*t)
              +.05f*tone(172+14*std::sin(10*t),t)*ramp(5*t)*ramp(1.5f-t);
            break;
        case S_WINGS:
            v=(.15f*n.mid+.18f*hiss+.14f*n.bass)*(.38f+.41f*tone(13,t)+.21f*tone(18,t))*ramp(2.1f*(1.46f-t))
              +.52f*thump(t-.032f);
            break;
        case S_CRYSTAL:
            for(float f:{288.f,297.f,571.f,1736.f,2114.f})v+=.044f*tone(f,t)*expf(-1.47f*t);
            v+=.035f*tone(194-23*t,t)*ramp(3*t)*ramp(2.21f-t);
            break;
        case S_LETTERS:
            v=(.24f*n.mid+.147f*n.high+.151f*hiss)*expf(-2.45f*t)*(.76f+.24f*tone(31,t));
            for(float s:{.16f,.34f,.67f})if(t>s)v+=(.13f*hiss+.12f*tone(324,t))*expf(-38*(t-s));
            break;
        case S_MIRROR:
            for(float u:{0.f,.091f,.38f,.49f})if(t>=u)v+=.6f*thump(t-u)+.057f*tone(843,t)*expf(-8*(t-u));
            v+=.058f*tone(61,t)*ramp(4*t)*ramp(1.52f-t);
            break;
        case S_SEAT:
            for(float f:{122.f,163.f,197.f})v+=.072f*tone(f+48*t,t)*expf(-2*t);
            for(float q:{0.f,.083f,.15f,.21f})if(t>=q)v+=(.26f*n.high+.142f*tone(1720,t))*expf(-53*(t-q));
            break;
        case S_SPOOL:
            v=.74f*thump(t)+(.21f*n.mid+.056f*tone(734-214*t,t))*expf(-2.1f*t)
                +.21f*n.high*expf(-140*fmodf(t,.046f))*ramp(1.46f-t);
            break;
        case S_FINGER:
            v=.079f*(tone(102.34f,t)+tone(103.4f,t))*ramp(2*t)*ramp(1.8f*(2.2f-t));
            v+=.058f*n.bass*ramp(7*t)*ramp(2.2f-t);break;
        case S_VALLEY:
            v=(.08f*tone(79.f-5.2f*t,t)+.067f*tone(80.f-5.01f*t,t)+.073f*tone(155.f-9.1f*t,t)+.102f*n.bass)
              *ramp(6*t)*ramp((3.94f-t)*.77f);
            for(float q:{.2f,.418f,1.16f,2.35f})if(t>=q)v+=.21f*n.mid*expf(-5*(t-q));
            break;
        case S_DISTANT:
            v=(.043f*tone(162,t)+.022f*tone(163.8f,t)+.033f*tone(488,t))*ramp(3*t)*expf(-1.6f*t);break;
        case S_FROST:
            for(float u:{.0f,.214f,.362f,.567f,.735f,.993f})if(t>u)
                v+=.38f*thump(t-u)+.091f*n.mid*expf(-38*(t-u));
            break;
        case S_SPLICE:
            v=(.168f*hiss+.23f*n.high+.127f*tone(585,t))*expf(-47*t)+.44f*thump(t-.034f);break;
        case S_SHUNT:
            // Asymmetrical little jacks contacting in succession.
            for(float s:{.00f,.053f,.13f,.229f,.361f,.504f,.71f})if(t>=s)
                v+=(.18f*n.high+.14f*tone(840.f-398*s,t))*expf(-36*(t-s));
            v+=.053f*(tone(150,t)+tone(152.f,t))*ramp(6*t)*ramp(1.62f-t);
            break;
        case S_UNDER:
            // Timber bending under a boot, then another step in answer.
            for(float u:{.0f,.23f,.59f,.8f,1.34f,1.52f})if(t>=u){
                float dt=t-u;
                v+=.45f*thump(dt)+.07f*tone(202-92*dt,dt)*expf(-6*dt);
            }
            v+=.043f*tone(61.f,t)*ramp(t*4)*ramp(2.33f-t);break;
        case S_DRIFT:
            v=(.064f*tone(73+12*t,t)+.22f*n.mid+.25f*n.bass)*(.86f+.14f*tone(19.f,t))*expf(-1.12f*t)
                +.09f*n.high*expf(-5*t)+.6f*thump(t);
            break;
        case S_TEST:
            v=(.073f*tone(552,t)+.044f*tone(1104,t))*ramp(32*t)*ramp(10*(.31f-t));break;
        case ring: {
            float s = fmodf(t,1.03f);
            v = (.088f*tone(901,t)+.063f*tone(1017,t)+.042f*tone(1921,t))
              *(.7f+.3f*tone(21,t))*ramp(50*s)*expf(-14*std::max(0.f,s-.55f));
            break;
        }
        }
        pcm[i] = v*ramp(500*t)*ramp(100*(duration[id]-t));
    }
    return pcm;
}
Sound makeCue(int id) {
    auto pcm=renderCue(id);
    return LoadSoundFromWave({unsigned(pcm.size()),rate,32,1,pcm.data()});
}
}

void verifySoundCues(){
    // No device or speaker required. Exercise every sample at its native rate.
    for(int i=0;i<=ring;i++){
        float peak=0;
        for(float v:renderCue(i)){
            if(!std::isfinite(v))throw std::runtime_error("Nonfinite cue "+std::to_string(i));
            peak=std::max(peak,std::abs(v));
        }
        if(peak<.001f||peak>1.f)throw std::runtime_error("Invalid cue level "+std::to_string(i)+" peak "+std::to_string(peak));
    }
    auto silent=renderCue(S_TIME),listener=renderCue(S_LISTENER),press=renderCue(S_PRESS);
    auto changed=[&](const std::vector<float> &track){
        float difference=0;
        for(int i=rate*.8f;i<rate*1.1f;++i)difference+=std::abs(silent[i]-track[i]);
        return difference>1;
    };
    if(!changed(listener)||!changed(press)||listener==press)throw std::runtime_error("Identical telephone circuits");
}
void soundHush(bool quiet){presence=quiet?.02f:1.f;}
void soundStart() {
    if (active) return;
    InitAudioDevice();
    if (!IsAudioDeviceReady()) return;
    active = true;
    for (int i=0; i<=ring; ++i) cues[i] = makeCue(i);
    for(int i=0;i<snowSteps;i++){
        auto pcm=snowStep(i);
        snow[i]=LoadSoundFromWave({unsigned(pcm.size()),rate,32,1,pcm.data()});
    }
    ambience = LoadAudioStream(rate,32,2);
    if (IsAudioStreamValid(ambience)) {
        SetAudioStreamCallback(ambience,mix);
        PlayAudioStream(ambience);
    }
}

void soundIndoor(bool inside, bool radio) {
    indoor = inside;
    playingRadio = inside && radio;
}

void soundFrame(float time, float dt, float busDist, float phoneDist, bool muted) {
    if (!active) return;
    if (muted && !quiet){
        for (Sound s : cues) if (IsSoundValid(s)) StopSound(s);
        for (Sound s : snow) if (IsSoundValid(s)) StopSound(s);
    }
    quiet = muted;
    radioVolume = !quiet && playingRadio ? 1 : 0;
    diesel = quiet || indoor ? 0 : attenuation(busDist,7.8f);
    float wind = .63f+.21f*tone(.074f,time)+.13f*tone(.171f,time+.5f);
    gust = quiet ? 0 : wind*(indoor ? .19f : 1.f);
    nextRing -= dt;
    if (!quiet && IsSoundValid(cues[ring])) {
        SetSoundVolume(cues[ring],indoor ? 0.f : .62f*attenuation(phoneDist,4.f));
        if (nextRing<=0) {
            if (!indoor && phoneDist<14) PlaySound(cues[ring]);
            nextRing = 39;
        }
    }
}

void soundCue(int id) {
    if (!active || quiet || id<0 || id>=ring || !IsSoundValid(cues[id])) return;
    if (id==S_STEP) {
        static int step = 0;
        step = (step+5)%9;
        if(!indoor){
            static int boot=0;
            Sound &s=snow[boot];
            boot=(boot+1)%snowSteps;
            if(IsSoundValid(s))PlaySound(s);
            return;
        }
        SetSoundPitch(cues[id],.70f+.022f*step);
        SetSoundVolume(cues[id],.43f);
    }
    if(id==S_PULSE&&IsSoundValid(cues[S_DIAL]))StopSound(cues[S_DIAL]);
    if (id==S_DIAL) {
        if (IsSoundValid(cues[ring])) StopSound(cues[ring]);
        nextRing = 52;
    }
    PlaySound(cues[id]);
}

void soundEnd() {
    if (!active) return;
    if (IsAudioStreamValid(ambience)) UnloadAudioStream(ambience);
    for (Sound s : cues) if (IsSoundValid(s)) UnloadSound(s);
    for (Sound s : snow) if (IsSoundValid(s)) UnloadSound(s);
    CloseAudioDevice();
    active = false;
}
