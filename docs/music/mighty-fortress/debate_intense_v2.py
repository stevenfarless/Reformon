#!/usr/bin/env python3
"""Battle-intense debate variant: D minor, relentless arpeggios and drive."""
import math, random, struct, wave
import arrangement as base

base.CHORDS.update({
 'Dm':([2,5,9],38),'Bb':([10,2,5],34),'F':([5,9,0],29),
 'Gm':([7,10,2],31),'A':([9,1,4],33),'Dm/F':([2,5,9],41),'A/E':([9,1,4],40),
})
NOTE_MAP={74:74,69:69,71:70,73:72,67:67,66:65,64:64,62:62,68:68}
CHORD_MAP={'D':'Dm','A':'A','Bm':'Bb','G':'Gm','D/F#':'Dm/F','A/E':'A/E','E':'A','F#m':'F'}

def build():
    ev={t[0]:[] for t in base.TRACKS}
    def add(tr,s,d,n,v): ev[tr].append((float(s),float(d),int(n),int(v)))
    intro=4
    # Crash intro: chromatic sweep, pedal, bell, noise.
    add('Programmable wave bass',0,4,38,124); add('Bell accents',0,4,86,112)
    add('Noise percussion',0,.3,60,110)
    for s,n in [(0,62),(1,69),(2,74),(3,77)]:
        add('Lead brass organ',s,.9,n,120); add('Square 1 lead reinforcement',s,.9,n-12,96)
    for pass_no in range(2):  # minor statement, then major statement
     for off,dur,mel0,ch0 in base.MELODY:
        mel=NOTE_MAP[mel0] if pass_no==0 else mel0
        chord=CHORD_MAP[ch0] if pass_no==0 else ch0
        s=intro+pass_no*base.HYMN_BEATS+off
        # Staccato octave lead; long notes re-struck every beat.
        hits=max(1,int(dur)) if dur>=2 else 1
        for h in range(hits):
            add('Lead brass organ',s+h,min(.82,dur-h),mel,124)
            add('Square 1 lead reinforcement',s+h,min(.82,dur-h),mel-12,100)
        pcs,root=base.CHORDS[chord]
        alto=base.choose_below(chord,mel-2,53); tenor=base.choose_below(chord,alto-3,45)
        # Syncopated chord stabs on beat and offbeat.
        for t in [0,.5,1,1.5,2,2.5]:
            if t<dur:
                add('Alto organ',s+t,.34,alto,112)
                add('Tenor strings organ',s+t,.34,tenor,108)
        # Relentless 16th bass pedal.
        bass=root-12 if root>=38 else root
        for i in range(max(1,int(round(dur/.25)))):
            add('Programmable wave bass',s+i*.25,.23,bass+[0,0,12,0,7,0,12,10][i%8],116)
    # Driving percussion: every eighth, heavy downbeats.
    for i in range(base.HYMN_BEATS*4):
        add('Noise percussion',intro+i*.5,.13,60,104 if i%8==0 else 72 if i%2==0 else 52)
    for pass_no in range(2):
        for off in [1,8,21,28,38,41,46,54,62,70,80]:
            add('Bell accents',intro+pass_no*base.HYMN_BEATS+off,2,86,104)
    # Constant background arpeggios: every 16th from intro through both
    # statements, including melody rests. Chord follows the hymn harmony,
    # minor pass then major pass, with no gaps.
    total_beats=intro+2*base.HYMN_BEATS
    # Build chord-at-time map from melody harmony, filling rests forward.
    chord_events=[(0,'Dm')]
    for pass_no in range(2):
        for off,dur,mel0,ch0 in base.MELODY:
            chord_events.append((intro+pass_no*base.HYMN_BEATS+off,
                                 CHORD_MAP[ch0] if pass_no==0 else ch0))
    chord_events.sort()
    ci=0
    for i in range(total_beats*4):
        t=i*.25
        while ci+1<len(chord_events) and chord_events[ci+1][0]<=t:
            ci+=1
        pcs,_root=base.CHORDS[chord_events[ci][1]]
        pattern=[pcs[0],pcs[1],pcs[2],pcs[1]]
        pc=pattern[i%4]
        note=50+((pc-2)%12)+12*((i//4)%3)
        add('Square 2 counterline',t,.24,note,104 if i%4==0 else 90)
    for k in ev: ev[k].sort()
    return ev,intro+2*base.HYMN_BEATS,intro

def render(path,ev,total,tempo):
    sr=44100; frames=int((total*60/tempo+1.5)*sr); mix=[[0.,0.] for _ in range(frames)]
    rng=random.Random(1521); noise=[rng.uniform(-1,1) for _ in range(sr)]
    gains={'lead':.30,'square1':.14,'alto':.17,'tenor':.16,'bass':.34,'square2':.17,'bell':.16,'noise':.24}
    for name,ch,gp,mp,vol,pan,role in base.TRACKS:
        pl=math.cos(pan/127*math.pi/2); pr=math.sin(pan/127*math.pi/2)
        for start,dur,note,vel in ev[name]:
            s0=int(start*60/tempo*sr); length=int((dur*60/tempo+(.8 if role=='bell' else .08))*sr)
            f=440*2**((note-69)/12); amp=vel/127
            for i in range(length):
                idx=s0+i
                if idx>=frames: break
                t=i/sr; env=min(1,t*80)*math.exp(-t*(3 if role=='bell' else 1.2))
                if role=='noise': val=noise[i%sr]*math.exp(-t*35)
                elif role in ('square1','square2'): val=.8 if math.sin(2*math.pi*f*t)>=0 else -.8
                elif role=='bass': val=math.sin(2*math.pi*f*t)+.5*math.sin(4*math.pi*f*t)
                elif role=='bell': val=math.sin(2*math.pi*f*t)+.6*math.sin(2*math.pi*f*2.76*t)
                else: val=math.sin(2*math.pi*f*t)+.55*math.sin(4*math.pi*f*t)+.25*math.sin(6*math.pi*f*t)
                v=val*amp*gains[role]*env; mix[idx][0]+=v*pl; mix[idx][1]+=v*pr
    peak=max(max(abs(a),abs(b)) for a,b in mix) or 1; scale=.94/peak
    with wave.open(str(path),'wb') as w:
        w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr)
        w.writeframes(b''.join(struct.pack('<hh',int(max(-1,min(1,a*scale))*32767),int(max(-1,min(1,b*scale))*32767)) for a,b in mix))

if __name__=='__main__':
    ev,total,intro=build(); tempo=176
    base.EVENTS=ev; base.TEMPO_BPM=tempo; base.INTRO_BEATS=intro; base.LOOP_START=intro; base.TOTAL_BEATS=total
    base.write_midi(base.OUT/'reformon_debate_mighty_fortress_gba.mid',gba=True)
    base.write_midi(base.OUT/'reformon_debate_mighty_fortress_gm_preview.mid',gba=False)
    render(base.OUT/'reformon_debate_mighty_fortress_preview.wav',ev,total,tempo)
    print('debate v2',tempo,total,round(total*60/tempo,1),'square2 notes',len(ev['Square 2 counterline']))
