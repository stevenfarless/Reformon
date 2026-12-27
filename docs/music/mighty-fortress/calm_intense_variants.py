#!/usr/bin/env python3
"""Calm overworld and intense debate variants of EIN FESTE BURG."""
import arrangement as base
import title_debate_arrangement as td

def emit(name,ev,total,intro,tempo):
    base.EVENTS=ev; base.TEMPO_BPM=tempo; base.INTRO_BEATS=intro
    base.LOOP_START=intro; base.TOTAL_BEATS=total
    base.write_midi(base.OUT/f'reformon_{name}_mighty_fortress_gba.mid',gba=True)
    base.write_midi(base.OUT/f'reformon_{name}_mighty_fortress_gm_preview.mid',gba=False)
    base.render_wav(base.OUT/f'reformon_{name}_mighty_fortress_preview.wav')
    print(name,tempo,total,round(total*60/tempo,1))

def calm_overworld():
    ev={t[0]:[] for t in base.TRACKS}
    def add(tr,s,d,n,v): ev[tr].append((float(s),float(d),int(n),int(v)))
    intro=4
    add('Programmable wave bass',0,4,38,72)
    add('Alto organ',0,4,66,54); add('Tenor strings organ',0,4,57,50)
    add('Bell accents',0,4,86,48)
    add('Lead brass organ',0,2,62,62); add('Lead brass organ',2,2,69,66)
    for off,dur,mel,chord in base.MELODY:
        s=intro+off; dyn=76 if off<42 else 82
        add('Lead brass organ',s,dur*.98,mel,dyn)
        add('Square 1 lead reinforcement',s,dur*.96,mel-12,dyn-28)
        alto=base.choose_below(chord,mel-3,53); tenor=base.choose_below(chord,alto-3,47)
        add('Alto organ',s,dur,alto,dyn-22); add('Tenor strings organ',s,dur,tenor,dyn-26)
        pcs,root=base.CHORDS[chord]
        if float(off).is_integer():
            add('Programmable wave bass',s,min(dur,2),root+12 if root<36 else root,dyn-12)
        # Gentle broken-chord eighths, quiet and narrow.
        steps=max(1,int(round(dur/.5)))
        for i in range(steps):
            pc=pcs[i%len(pcs)]; note=62+((pc-2)%12)
            add('Square 2 counterline',s+i*.5,.44,note,30)
    for off in [1,21,41,62,80]: add('Bell accents',intro+off,4,86,42)
    for k in ev: ev[k].sort()
    emit('overworld',ev,intro+base.HYMN_BEATS,intro,84)

def intense_debate():
    ev={t[0]:[] for t in base.TRACKS}
    def add(tr,s,d,n,v): ev[tr].append((float(s),float(d),int(n),int(v)))
    intro=4
    add('Programmable wave bass',0,4,36,120)
    add('Bell accents',0,4,84,96); add('Noise percussion',0,.18,60,80)
    sweep=[48,55,60,64,67,72,76,79,84,79,76,72,67,64,60,55]
    for i,n in enumerate(sweep): add('Square 2 counterline',i*.25,.22,n,76)
    for s,n in [(0,60),(1,67),(2,72),(3,76)]:
        add('Lead brass organ',s,1,n,112); add('Square 1 lead reinforcement',s,1,n-12,82)
    for off,dur,mel_d,chord_d in base.MELODY:
        mel=mel_d-2; chord=td.CHORD_MAP[chord_d]; s=intro+off; dyn=118
        add('Lead brass organ',s,dur*.96,mel,dyn)
        add('Square 1 lead reinforcement',s,dur*.94,mel-12,dyn-26)
        alto=base.choose_below(chord,mel-3,51); tenor=base.choose_below(chord,alto-3,45)
        hit=min(dur,.5)
        add('Alto organ',s,hit,alto,dyn-14); add('Tenor strings organ',s,hit,tenor,dyn-18)
        pcs,root=base.CHORDS[chord]; bass=(root if root>=36 else root+12)-12
        # Driving eighth-note bass: root/fifth/octave.
        steps=max(1,int(round(dur/.5)))
        for i in range(steps):
            add('Programmable wave bass',s+i*.5,.44,bass+[0,7,12,7][i%4],104)
        # Continuous wide 16th arpeggios.
        pattern=[pcs[0],pcs[1],pcs[2],pcs[1],pcs[2],pcs[1]]
        for i in range(max(1,int(round(dur/.25)))):
            pc=pattern[i%len(pattern)]; note=60+((pc-0)%12)+(12 if (i//4)%2 else 0)
            add('Square 2 counterline',s+i*.25,.22,note,68+(10 if i%4==0 else 0))
    # Percussion every beat, accent every four.
    for beat in range(base.HYMN_BEATS):
        add('Noise percussion',intro+beat,.14,60,72 if beat%4==0 else 48)
    for off in [1,21,41,54,62,80]: add('Bell accents',intro+off,3,84,92)
    for k in ev: ev[k].sort()
    emit('debate',ev,intro+base.HYMN_BEATS,intro,152)

if __name__=='__main__':
    calm_overworld(); intense_debate()
