#!/usr/bin/env python3
"""Original GBA m4a arrangement of the public-domain tune EIN FESTE BURG.

Outputs a GBA-program MIDI (program numbers are Reformon voicegroup slots),
a General MIDI preview MIDI, and a synthesized WAV preview. Standard library only.
"""
import math, random, struct, wave
from pathlib import Path

OUT = Path(__file__).resolve().parent
TPQ = 480
TEMPO_BPM = 104
# MIDI note numbers: D4=62, D5=74.
CHORDS = {
    'D': ([2,6,9], 38), 'A': ([9,1,4], 33), 'Bm': ([11,2,6], 35),
    'G': ([7,11,2], 31), 'Em': ([4,7,11], 40), 'E': ([4,8,11], 40),
    'F#m': ([6,9,1], 42), 'D/F#': ([2,6,9], 42), 'A/E': ([9,1,4], 40),
}

# Main-melody rhythm transcribed from the maintainer-supplied hymnal PDF
# skeleton: quarter rests, eighth-note pairs, dotted-half phrase endings,
# the 2/4 measure before the B section, and final half-note cadence.
# (offset beats, duration, melody midi, chord)  Rests are gaps with no event.
MELODY = [
 # A phrase, first statement (beats 0-19; beat 0 is a quarter rest)
 (1,1,74,'D'),(2,1,74,'D'),(3,1,74,'D'),
 (4,.5,69,'A'),(4.5,.5,71,'Bm'),(5,1,73,'A'),
 (6,.5,74,'D'),(6.5,.5,73,'A'),(7,1,71,'G'),
 (8,3,69,'A'),(11,1,74,'D'),
 (12,1,73,'A'),(13,1,71,'Bm'),(14,1,69,'A'),(15,1,71,'Bm'),
 (16,.5,67,'G'),(16.5,.5,66,'D/F#'),(17,1,64,'A/E'),(18,2,62,'D'),
 # A phrase, second statement (beats 20-41; beat 20 rest, beat 40 rest)
 (21,1,74,'D'),(22,1,74,'D'),(23,1,74,'D'),
 (24,.5,69,'A'),(24.5,.5,71,'Bm'),(25,1,73,'A'),
 (26,.5,74,'D'),(26.5,.5,73,'A'),(27,1,71,'G'),
 (28,3,69,'A'),(31,1,74,'D'),
 (32,1,73,'A'),(33,1,71,'Bm'),(34,1,69,'A'),(35,1,71,'Bm'),
 (36,.5,67,'G'),(36.5,.5,66,'D/F#'),(37,1,64,'A/E'),
 (38,2,62,'D'),(41,1,62,'D'),
 # B section (beats 42-81)
 (42,1,66,'D'),(43,1,69,'D'),(44,1,71,'Bm'),
 (45,.5,68,'E'),(45.5,.5,69,'A'),(46,3,69,'A'),(49,1,62,'D'),
 (50,1,69,'A'),(51,1,69,'F#m'),(52,1,71,'Bm'),(53,1,73,'A'),
 (54,3,74,'D'),(57,1,73,'A'),
 (58,1,74,'D'),(59,1,73,'A'),(60,1,71,'Bm'),
 (61,.5,71,'G'),(61.5,.5,69,'A'),(62,3,69,'A'),(65,1,71,'Bm'),
 (66,1,71,'Bm'),(67,1,69,'A'),(68,1,71,'Bm'),(69,1,67,'G'),
 (70,3,66,'D/F#'),(73,1,74,'D'),
 (74,1,73,'A'),(75,1,71,'Bm'),(76,1,69,'A'),(77,1,71,'Bm'),
 (78,.5,67,'G'),(78.5,.5,66,'D/F#'),(79,1,64,'A/E'),(80,2,62,'D'),
]
HYMN_BEATS = 82

INTRO_BEATS = 8
LOOP_START = INTRO_BEATS
TOTAL_BEATS = INTRO_BEATS + HYMN_BEATS

# Track roles. GBA program = intended voicegroup slot; GM program = preview only.
TRACKS = [
    # name, channel, gba program, gm program, volume, pan, role
    ('Lead brass organ', 0, 2, 56, 112, 64, 'lead'),
    ('Square 1 lead reinforcement', 1, 7, 80, 54, 58, 'square1'),
    ('Alto organ', 2, 1, 19, 82, 46, 'alto'),
    ('Tenor strings organ', 3, 3, 48, 76, 82, 'tenor'),
    ('Programmable wave bass', 4, 9, 32, 104, 64, 'bass'),
    ('Square 2 counterline', 5, 8, 81, 48, 88, 'square2'),
    ('Bell accents', 6, 5, 14, 72, 64, 'bell'),
    ('Noise percussion', 7, 10, 0, 42, 64, 'noise'),
]
# In GM preview, noise track is remapped to channel 9 (MIDI channel 10).

def choose_below(chord, ceiling, floor):
    pcs,_ = CHORDS[chord]
    for n in range(ceiling, floor-1, -1):
        if n % 12 in pcs:
            return n
    return floor

def build_events():
    ev = {t[0]: [] for t in TRACKS}  # (start,dur,note,velocity)
    def add(track,start,dur,note,vel):
        if dur > 0:
            ev[track].append((float(start),float(dur),int(note),int(vel)))
    # Intro: pedal, fanfare, bell, restrained percussion.
    add('Programmable wave bass',0,4,38,112); add('Programmable wave bass',4,4,45,104)
    add('Alto organ',0,8,66,70); add('Tenor strings organ',0,8,57,66)
    for s,d,n,v in [(0,1,62,92),(1,1,69,96),(2,1,74,108),(3,1,78,104),(4,4,74,112)]:
        add('Lead brass organ',s,d,n,v); add('Square 1 lead reinforcement',s,d,n-12,v-28)
    add('Bell accents',0,4,86,76); add('Bell accents',4,4,86,88)
    for s in [0,4]:
        add('Noise percussion',s,.18,60,52)

    base = INTRO_BEATS
    for off,dur,mel,chord in MELODY:
        s = base + off
        dyn = 96 if off < 20 else 106 if off < 42 else 112
        add('Lead brass organ',s,dur*.97,mel,dyn)
        add('Square 1 lead reinforcement',s,dur*.94,mel-12,dyn-34)
        alto=choose_below(chord,mel-3,53)
        tenor=choose_below(chord,alto-3,47)
        add('Alto organ',s,dur*.98,alto,dyn-24)
        add('Tenor strings organ',s,dur*.98,tenor,dyn-28)
        pcs,root=CHORDS[chord]
        if float(off).is_integer():
            bass=root+12 if root<36 else root
            add('Programmable wave bass',s,min(dur,2),bass,dyn-2)
            if dur>=3:
                add('Programmable wave bass',s+2,1,bass+7,dyn-14)
    # Sustained Square 2 harmony in the fuller statements.
    for off,note in [(21,66),(28,64),(36,62),(42,66),(50,64),(58,66),(66,62),(74,64)]:
        add('Square 2 counterline',base+off,4,note,42)
    # Bells and percussion only at broad phrase points.
    for off,vel in [(1,72),(21,78),(41,84),(62,88),(80,96)]:
        add('Bell accents',base+off,4,86,vel)
    for off in [1,21,41,62]:
        add('Noise percussion',base+off,.16,60,44)
    for k in ev: ev[k].sort()
    return ev

EVENTS=build_events()

def vlq(n):
    b=[n&0x7f]; n>>=7
    while n:
        b.append((n&0x7f)|0x80); n>>=7
    return bytes(reversed(b))

def meta(kind,data):
    if isinstance(data,str): data=data.encode()
    return b'\xff'+bytes([kind])+vlq(len(data))+data

def track_bytes(events):
    out=b''; last=0
    for tick,data,_order in sorted(events,key=lambda x:(x[0],x[2])):
        out += vlq(tick-last)+data; last=tick
    out += vlq(0)+meta(0x2f,b'')
    return b'MTrk'+struct.pack('>I',len(out))+out

def write_midi(path,gba=True):
    tracks=[]
    # Conductor track with tempo, time signature, loop markers.
    conductor=[(0,meta(0x03,'Reformon title - A Mighty Fortress'),0),
               (0,meta(0x51,struct.pack('>I',round(60_000_000/TEMPO_BPM))[1:]),0),
               (0,meta(0x58,bytes([4,2,24,8])),0),
               (int(LOOP_START*TPQ),meta(0x06,'['),0),
               (int(TOTAL_BEATS*TPQ),meta(0x06,']'),0)]
    tracks.append(track_bytes(conductor))
    for name,ch,gba_prog,gm_prog,vol,pan,role in TRACKS:
        channel=ch
        prog=gba_prog if gba else gm_prog
        if not gba and role=='noise': channel=9
        ev=[(0,meta(0x03,name),0),
            (0,bytes([0xc0|channel,prog]),1),
            (0,bytes([0xb0|channel,7,vol]),1),
            (0,bytes([0xb0|channel,10,pan]),1),
            (0,bytes([0xb0|channel,1,8 if role in ('lead','alto','tenor') else 0]),1)]
        for start,dur,note,vel in EVENTS[name]:
            n=note
            if not gba and role=='noise': n=41 if vel<60 else 36
            ev.append((int(start*TPQ),bytes([0x90|channel,n,max(1,min(127,vel))]),2))
            ev.append((int((start+dur)*TPQ),bytes([0x80|channel,n,0]),1))
        tracks.append(track_bytes(ev))
    header=b'MThd'+struct.pack('>IHHH',6,1,len(tracks),TPQ)
    path.write_bytes(header+b''.join(tracks))

def freq(note): return 440*2**((note-69)/12)

def render_wav(path):
    sr=44100; seconds=TOTAL_BEATS*60/TEMPO_BPM+2
    frames=int(seconds*sr); mix=[[0.0,0.0] for _ in range(frames)]
    rng=random.Random(1517)
    noise=[rng.uniform(-1,1) for _ in range(sr*2)]
    for name,ch,gba_prog,gm_prog,vol,pan,role in TRACKS:
        pan_l=math.cos((pan/127)*(math.pi/2)); pan_r=math.sin((pan/127)*(math.pi/2))
        for start,dur,note,vel in EVENTS[name]:
            s0=int(start*60/TEMPO_BPM*sr); length=int((dur*60/TEMPO_BPM+ (1.2 if role=='bell' else .18))*sr)
            f=freq(note); amp=(vel/127)*(vol/127)
            gains={'lead':.20,'square1':.055,'alto':.10,'tenor':.09,'bass':.20,'square2':.045,'bell':.13,'noise':.10}[role]
            for i in range(length):
                idx=s0+i
                if idx>=frames: break
                t=i/sr; env=min(1,t*45)*math.exp(-t*(2.8 if role=='bell' else .55 if role in ('lead','alto','tenor') else 1.4))
                if role=='noise': val=noise[i%len(noise)]*math.exp(-t*28)
                elif role in ('square1','square2'): val=1 if math.sin(2*math.pi*f*t)>=0 else -1; val*=.55
                elif role=='bass': val=math.sin(2*math.pi*f*t)+.35*math.sin(4*math.pi*f*t)
                elif role=='bell': val=math.sin(2*math.pi*f*t)+.55*math.sin(2*math.pi*f*2.76*t)+.25*math.sin(2*math.pi*f*5.4*t)
                elif role=='lead': val=math.sin(2*math.pi*f*t)+.45*math.sin(4*math.pi*f*t)+.18*math.sin(6*math.pi*f*t)
                else: val=math.sin(2*math.pi*f*t)+.28*math.sin(4*math.pi*f*t)+.12*math.sin(6*math.pi*f*t)
                v=val*amp*gains*env
                mix[idx][0]+=v*pan_l; mix[idx][1]+=v*pan_r
    # Simple stereo echo as a hall suggestion; preview only, not part of GBA data.
    delay=int(.23*sr)
    for i in range(delay,frames):
        mix[i][0]+=mix[i-delay][0]*.16; mix[i][1]+=mix[i-delay][1]*.16
    peak=max(max(abs(a),abs(b)) for a,b in mix) or 1
    scale=.88/peak
    with wave.open(str(path),'wb') as w:
        w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr)
        data=bytearray()
        for a,b in mix:
            data+=struct.pack('<hh',int(max(-1,min(1,a*scale))*32767),int(max(-1,min(1,b*scale))*32767))
        w.writeframes(data)

if __name__=='__main__':
    write_midi(OUT/'reformon_title_mighty_fortress_gba.mid',gba=True)
    write_midi(OUT/'reformon_title_mighty_fortress_gm_preview.mid',gba=False)
    render_wav(OUT/'reformon_title_mighty_fortress_preview.wav')
    print(f'beats={TOTAL_BEATS} loop_start_beat={LOOP_START} seconds={TOTAL_BEATS*60/TEMPO_BPM:.1f}')
    for name in EVENTS: print(name,len(EVENTS[name]),'notes')
