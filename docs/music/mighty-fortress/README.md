# A Mighty Fortress arrangements

Original GBA m4a arrangements of the public-domain tune *Ein feste Burg* by
Martin Luther (c. 1529). Melody rhythm follows the maintainer-supplied hymnal
skeleton: quarter rests at phrase starts, eighth-note pairs, dotted-half
phrase endings, the 2/4 measure before the B section, and the final half-note
cadence. Harmony and accompaniment are original to Reformon.

## Use cases

### Overworld: calm version

- MuseScore: https://musescore.com/user/33868503/scores/42538020

- Files: `reformon_overworld_mighty_fortress_gba.mid`,
  `reformon_overworld_mighty_fortress_gm_preview.mid`
- D major, quarter note = 84.
- Soft sustained harmony, gentle broken-chord eighths, sparse soft bells,
  no percussion.
- Use for normal overworld exploration. Stop or fade cleanly when entering a
  debate or a menu that uses other music.

### Debate: intense minor/major loop

- MuseScore: https://musescore.com/user/33868503/scores/42538038

- Files: `reformon_debate_mighty_fortress_gba.mid`,
  `reformon_debate_mighty_fortress_gm_preview.mid`
- Quarter note = 176.
- Intro once, intense D-minor statement, repeat in D major, then the loop
  marker returns to the minor statement. Debates therefore alternate
  minor, major, minor, major continuously.
- Staccato octave lead with long notes re-struck, syncopated chord stabs,
  relentless 16th-note bass, eighth-note percussion, frequent bell hits.
- Background arpeggios are constant 16th notes with no gaps, including the
  intro and melody rests, following minor harmony then major harmony.

### Title screen

- Files: `reformon_title_mighty_fortress_gba.mid`,
  `reformon_title_mighty_fortress_gm_preview.mid`
- C major, quarter note = 128, dramatic fanfare and final flourish.
- The maintainer-selected Anthony Burger piano arrangement was a style
  reference only. That modern arrangement is all rights reserved, so no
  material from it is copied here.

## GBA programming

GBA MIDI program numbers are intended Reformon voicegroup slots, not General
MIDI instruments. The GM preview files use ordinary General MIDI programs for
listening outside the game.

| Track | Voice type | Intended sound | GBA program slot |
| --- | --- | --- | ---: |
| Lead | DirectSound | brass/organ principal | 2 |
| Lead reinforcement | Square 1 | octave-down square support | 7 |
| Alto | DirectSound | organ | 1 |
| Tenor | DirectSound | strings/organ | 3 |
| Bass | Programmable Wave | round pedal bass | 9 |
| Arpeggio/harmony | Square 2 | constant debate arpeggios; gentle overworld broken chords | 8 |
| Bell | DirectSound | bell accents | 5 |
| Percussion | Noise | debate percussion; silent in overworld version | 10 |

Polyphony budget: four DirectSound voices maximum, plus one Square 1, one
Square 2, one Programmable Wave, and one Noise voice. Every track is
monophonic. MIDI controls used are program change, CC1, CC7, CC10, velocity,
tempo, and `[` / `]` loop markers for `mid2agb`.

## Integration still required

These source files are not yet wired into the ROM. Integration requires
original or clearly licensed DirectSound samples, a Reformon voicegroup
matching the slots above, overlay song registration, `midi.cfg` volume and
reverb tuning, start/stop behavior for overworld, title, and debates, and
mGBA loop verification. Record every sample origin and licence in
`docs/THIRD_PARTY.md`. Do not copy retail samples into this repository.

## Regenerating

- `arrangement.py` contains the hymnal-skeleton melody and shared MIDI/WAV
  generation.
- `calm_intense_variants.py` regenerates the calm overworld version.
- `debate_intense_v2.py` regenerates the intense minor/major debate loop.
- `title_debate_arrangement.py` regenerates the title version.
- `voicegroup-template.inc.txt` specifies intended voice slots and envelopes.

Preview WAV/MP3 renders are listening aids and are not committed.

## Integration status (2026-12-27)

All three arrangements are wired into the ROM through the overlay:

- `overlay/sound/songs/midi/mus_rf_title.mid` (MUS_RF_TITLE 347), played on
  the boot/title screen and faded out on NEW GAME/CONTINUE.
- `overlay/sound/songs/midi/mus_rf_overworld.mid` (MUS_RF_OVERWORLD 348),
  the Wittenberg map music.
- `overlay/sound/songs/midi/mus_rf_debate.mid` (MUS_RF_DEBATE 349), started
  when a debate begins; map music resumes on return to the field.

Program changes in the overlay copies are remapped to stock voicegroup132
(organ 17, trumpet 56, strings 48, tubular bell 14, square 80/81,
programmable wave 92, noise 126), so no custom samples or voicegroup file
are needed. The `docs/music/` MIDI files keep the original slot numbers as
the arrangement source. Volumes in `midi.cfg`: title -V090, overworld
-V080, debate -V100, reverb -R50; tune after listening in an emulator.
