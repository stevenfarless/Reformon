#!/usr/bin/env python3
"""Original dramatic GBA title/debate arrangement of EIN FESTE BURG.

Style reference only: Allegro piano grandeur, low pedal, arpeggio sweeps,
marcato hymn chords, Alberti-like middle texture. Melody rhythm follows the
maintainer-supplied hymnal skeleton, transposed to C major. No material is
copied from any modern arrangement.
"""
import arrangement as base

base.CHORDS.update({
    'C': ([0,4,7], 36), 'G': ([7,11,2], 31), 'Am': ([9,0,4], 33),
    'F': ([5,9,0], 29), 'D': ([2,6,9], 38), 'Em': ([4,7,11], 40),
    'C/E': ([0,4,7], 40), 'G/D': ([7,11,2], 38),
})
CHORD_MAP = {'D':'C','A':'G','Bm':'Am','G':'F','E':'D','F#m':'Em','D/F#':'C/E','A/E':'G/D'}

def build(intro_beats=8, flourish=True):
    ev = {t[0]: [] for t in base.TRACKS}
    def add(track,start,dur,note,vel):
        ev[track].append((float(start),float(dur),int(note),int(vel)))
    # Fanfare intro: low pedal, ascending arpeggio sweep, bell.
    add('Programmable wave bass',0,intro_beats,36,116)
    add('Alto organ',0,intro_beats,64,72)
    add('Tenor strings organ',0,intro_beats,55,68)
    add('Bell accents',0,4,84,88)
    sweep=[60,64,67,72,76,79,84,79,76,72,67,64]
    steps=int(intro_beats*4)
    for i in range(steps):
        add('Square 2 counterline',i*.25,.22,sweep[i%len(sweep)]+(12 if i>=steps//2 else 0),58+min(30,i))
    for s,n in [(0,60),(1,67),(2,72),(3,76)]:
        if s<intro_beats:
            add('Lead brass organ',s,1,n,104)
            add('Square 1 lead reinforcement',s,1,n-12,72)
    add('Noise percussion',0,.18,60,64)
    if intro_beats>=8: add('Noise percussion',4,.18,60,72)

    start=intro_beats
    for off,dur,mel_d,chord_d in base.MELODY:
        mel=mel_d-2; chord=CHORD_MAP[chord_d]; s=start+off
        dyn=104 if off<20 else 112 if off<42 else 118
        add('Lead brass organ',s,dur*.96,mel,dyn)
        add('Square 1 lead reinforcement',s,dur*.94,mel-12,dyn-30)
        alto=base.choose_below(chord,mel-3,51)
        tenor=base.choose_below(chord,alto-3,45)
        # Marcato chord hits rather than sustained chorale harmony.
        hit=min(dur,.55)
        add('Alto organ',s,hit,alto,dyn-18)
        add('Tenor strings organ',s,hit,tenor,dyn-22)
        pcs,root=base.CHORDS[chord]
        if float(off).is_integer():
            bass=root if root>=36 else root+12
            add('Programmable wave bass',s,min(dur,2),bass-12,dyn-4)
            if dur>=3: add('Programmable wave bass',s+2,1,bass-5,dyn-16)
        # Original 16th-note arpeggio figuration; Alberti-like eighths in middle.
        if off<42:
            step=.25; length=.22; vel=52
        else:
            step=.5; length=.42; vel=48
        nsteps=max(1,int(round(dur/step)))
        pattern=[pcs[0],pcs[1],pcs[2],pcs[1]]
        for i in range(nsteps):
            pc=pattern[i%4]
            note=72+((pc-0)%12)
            if note>79: note-=12
            add('Square 2 counterline',s+i*step,length,note,vel+(8 if i%4==0 else 0))
    for off,vel in [(1,80),(21,86),(41,92),(62,96),(80,104)]:
        add('Bell accents',start+off,4,84,vel)
        add('Noise percussion',start+off,.16,60,56)
    total=start+base.HYMN_BEATS
    if flourish:
        # Original final sweep and sustained tonic sonority.
        notes=[60,64,67,72,76,79,84,79,76,72,67,64,60,64,67,72]
        for i,n in enumerate(notes):
            add('Square 2 counterline',total+i*.25,.22,n,72)
        add('Lead brass organ',total+4,4,72,118)
        add('Square 1 lead reinforcement',total+4,4,60,84)
        add('Alto organ',total+4,4,64,96)
        add('Tenor strings organ',total+4,4,55,92)
        add('Programmable wave bass',total+4,4,36,116)
        add('Bell accents',total+4,4,84,104)
        total+=8
    for k in ev: ev[k].sort()
    return ev,total

def emit(name,intro,tempo,flourish):
    ev,total=build(intro,flourish)
    base.EVENTS=ev; base.TEMPO_BPM=tempo
    base.INTRO_BEATS=intro; base.LOOP_START=intro; base.TOTAL_BEATS=total
    base.write_midi(base.OUT/f'reformon_{name}_mighty_fortress_gba.mid',gba=True)
    base.write_midi(base.OUT/f'reformon_{name}_mighty_fortress_gm_preview.mid',gba=False)
    base.render_wav(base.OUT/f'reformon_{name}_mighty_fortress_preview.wav')
    print(name,'tempo',tempo,'beats',total,'seconds',round(total*60/tempo,1))

if __name__=='__main__':
    emit('title',8,128,True)
    emit('debate',4,132,False)
