// Interface between the custom-music patch (custom_music.c) and the
// song-selection tables (src/seq_data.c).

#ifndef SEQ_DATA_H
#define SEQ_DATA_H

// 41..63 are the empty in the original game's sequenceRomAddresses table; 
// ids past 63 are served from a mod-side table by the setCurrentAudioSequence patch.
#define SEQ_FIRST_ACTIVE_ID 41

typedef struct {
    unsigned char mapIndex;
    unsigned char column;
} MusicCell;

typedef struct {
    const char *config_id;            
    const MusicCell *cells;
    unsigned int cell_count;
} MusicMapChoice;

typedef struct {
    const char *config_id;
    unsigned short target_seq_id;     // original id from assetIndices/sequences.h
} MusicSeqChoice;

extern const MusicMapChoice gMusicMapChoices[];
extern const unsigned int gMusicMapChoiceCount;

extern const MusicSeqChoice gMusicSeqChoices[];
extern const unsigned int gMusicSeqChoiceCount;

#endif // SEQ_DATA_H
