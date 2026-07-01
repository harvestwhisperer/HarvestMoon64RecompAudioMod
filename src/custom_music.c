#include "common.h"

#include "nualstl_n.h"              
#include "system/cutscene.h"        

#include "modding.h"
#include "recompconfig.h"           
#include "recomputils.h"           

#include "seq_data.h"

RECOMP_IMPORT(".", int music_file_size(const char *nrm_path, const char *name));
RECOMP_IMPORT(".", int music_load_file(const char *nrm_path, const char *name, void *dst, int max));

#define MUSFLAG_SONGS 2             
#define MUS_MAX_VOLUME 0x7FFF      
#define TOTAL_SEQUENCES 64        

#define MAX_ACTIVE_SEQUENCES 192

#define MUSIC_LIBRARY_FILE "music/library.txt"
#define MUSIC_DIR_PREFIX "music/"

extern Addresses sequenceRomAddresses[];
extern u8 levelToMusicMappings[][8];

extern void nuPiReadRom(u32 rom_addr, void *buf_ptr, u32 size);

extern unsigned char setAudioSequence(u16 sequenceIndex, u8 *start, u8 *end);
extern unsigned char setAudioSequenceVolumes(u16 index, int maxVolume, short fadeRate);

extern void MusSetMasterVolume(unsigned long flags, int volume);

extern CutsceneExecutor cutsceneExecutors[];

static Addresses gActiveSeq[MAX_ACTIVE_SEQUENCES];
static unsigned char gActiveLoaded[MAX_ACTIVE_SEQUENCES];

static unsigned short gSeqRemap[TOTAL_SEQUENCES];

// optnone keeps clang from turning the loop into a call to memcpy
__attribute__((noinline, optnone))
static void copy_bytes(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

static int slot_loaded(unsigned int k) {
    return k < MAX_ACTIVE_SEQUENCES && gActiveLoaded[k];
}

// Load sequence data into the player's buffer 
// If the source lives in recomp RAM (a mod-loaded buffer), copy it directly
// Otherwise, use ROM DMA.
RECOMP_PATCH void nuAuStlSeqPlayerDataSet(u8 player_no, u8 *seq_addr, u32 seq_size) {

    if (seq_size & 1) {
        seq_size++;
    }

    // kind of hacky
    if ((u32)seq_addr >= 0x80000000u) {
        copy_bytes(nuAuSeqPlayer[player_no].data_ptr, seq_addr, seq_size);
    } else {
        nuPiReadRom((u32)seq_addr, (void *)nuAuSeqPlayer[player_no].data_ptr, seq_size);
    }
    
}

RECOMP_PATCH void setCurrentAudioSequence(u16 sequenceIndex) {
    u32 start = 0;
    u32 end = 0;

    if (sequenceIndex < TOTAL_SEQUENCES && gSeqRemap[sequenceIndex] != 0) {
        sequenceIndex = gSeqRemap[sequenceIndex];
    }

    if (sequenceIndex >= SEQ_FIRST_ACTIVE_ID &&
        sequenceIndex < SEQ_FIRST_ACTIVE_ID + MAX_ACTIVE_SEQUENCES) {
        unsigned int k = (unsigned int)(sequenceIndex - SEQ_FIRST_ACTIVE_ID);
        if (gActiveLoaded[k]) {
            start = gActiveSeq[k].romAddrStart;
            end = gActiveSeq[k].romAddrEnd;
        }
    } else if (sequenceIndex < TOTAL_SEQUENCES) {
        start = sequenceRomAddresses[sequenceIndex].romAddrStart;
        end = sequenceRomAddresses[sequenceIndex].romAddrEnd;
    }

    if (start != 0) {
        setAudioSequence(0, (u8 *)start, (u8 *)end);
    }
    setAudioSequenceVolumes(0, 0, 0);
}

static unsigned int seq_id_for_rom_start(u32 start) {

    unsigned int i;
    
    for (i = 0; i < TOTAL_SEQUENCES; i++) {
        if ((u32)sequenceRomAddresses[i].romAddrStart == start) {
            return i;
        }
    }
    
    return TOTAL_SEQUENCES;

}

RECOMP_PATCH void cutsceneHandlerSetAudioSequence(u16 index) {

    u16 sequenceIndex;
    u8 *sequenceStart;
    u8 *sequenceEnd;
    unsigned int id;

    CutsceneSetAudioSequenceCmd *ptr = (CutsceneSetAudioSequenceCmd *)cutsceneExecutors[index].bytecodePtr;

    cutsceneExecutors[index].bytecodePtr += 2;
    sequenceIndex = ptr->sequenceIndex;
    cutsceneExecutors[index].bytecodePtr += 2;
    sequenceStart = ptr->sequenceStart;
    cutsceneExecutors[index].bytecodePtr += 4;
    sequenceEnd = ptr->sequenceEnd;
    cutsceneExecutors[index].bytecodePtr += 4;

    id = seq_id_for_rom_start((u32)sequenceStart);

    if (id < TOTAL_SEQUENCES && gSeqRemap[id] != 0) {
        unsigned int k = (unsigned int)(gSeqRemap[id] - SEQ_FIRST_ACTIVE_ID);
        if (slot_loaded(k)) {
            sequenceStart = (u8 *)gActiveSeq[k].romAddrStart;
            sequenceEnd = (u8 *)gActiveSeq[k].romAddrEnd;
        }
    }

    setAudioSequence(sequenceIndex, sequenceStart, sequenceEnd);
    setAudioSequenceVolumes(sequenceIndex, 0, 0);

}

static void load_active_slot(unsigned char *nrm_path, unsigned int k, const char *path) {

    int size;
    void *buf;

    if (k >= MAX_ACTIVE_SEQUENCES) {
        return;
    }

    size = music_file_size((const char *)nrm_path, path);

    if (size <= 0) {
        return;
    }

    buf = recomp_alloc(size);

    if (buf == NULL) {
        return;
    }

    if (music_load_file((const char *)nrm_path, path, buf, size) == size) {
        gActiveSeq[k].romAddrStart = (u32)buf;
        gActiveSeq[k].romAddrEnd = (u32)buf + (u32)size;
        gActiveLoaded[k] = 1;
    } else {
        recomp_free(buf);
    }

}

// Parse the library list (one filename per line, "#" comments) and load each file into the next active slot in order
static void load_library(unsigned char *nrm_path, const char *text, int len) {

    int i = 0;
    unsigned int slot = 0;

    while (i < len && slot < MAX_ACTIVE_SEQUENCES) {

        char name[160];
        char path[176];
        int j;
        int p;

        // Skip leading whitespace / blank lines.
        while (i < len && (text[i] == '\n' || text[i] == '\r' ||
                           text[i] == ' ' || text[i] == '\t')) {
            i++;
        }

        // Comments
        if (i < len && text[i] == '#') {
            while (i < len && text[i] != '\n') {
                i++;
            }
            continue;
        }

        j = 0;

        while (i < len && text[i] != '\n' && text[i] != '\r' &&
               j < (int)sizeof(name) - 1) {
            name[j++] = text[i++];
        }

        while (j > 0 && (name[j - 1] == ' ' || name[j - 1] == '\t')) {
            j--;
        }

        name[j] = '\0';

        while (i < len && text[i] != '\n') {
            i++;
        }

        if (j == 0) {
            continue;
        }

        p = 0;

        {
            const char *pre = MUSIC_DIR_PREFIX;
            int q = 0;
            while (pre[q] != '\0' && p < (int)sizeof(path) - 1) {
                path[p++] = pre[q++];
            }
        }

        {
            int q = 0;
            while (name[q] != '\0' && p < (int)sizeof(path) - 1) {
                path[p++] = name[q++];
            }
        }

        path[p] = '\0';
        load_active_slot(nrm_path, slot, path);
        slot++;
    
    }

}

static unsigned short slot_id_for_option(unsigned long idx) {

    unsigned int k;

    if (idx == 0) {
        return 0;
    }

    k = (unsigned int)(idx - 1);

    if (!slot_loaded(k)) {
        return 0;
    }

    return (unsigned short)(SEQ_FIRST_ACTIVE_ID + k);

}

// Run after audio init: load the library, then apply the per-map and per-sequence song choices from the mod menu.
RECOMP_HOOK_RETURN("initializeAudio")
void custom_music_register(void *config) {

    unsigned int i;
    double volume;
    unsigned char *nrm_path;
    int lib_size;

    if (recomp_get_config_u32("enabled") == 0) {
        return;
    }

    for (i = 0; i < MAX_ACTIVE_SEQUENCES; i++) {
        gActiveSeq[i].romAddrStart = 0;
        gActiveSeq[i].romAddrEnd = 0;
        gActiveLoaded[i] = 0;
    }
    for (i = 0; i < TOTAL_SEQUENCES; i++) {
        gSeqRemap[i] = 0;
    }

    // Read music/library.txt and load the songs into active slots in order.
    nrm_path = recomp_get_mod_file_path();
    lib_size = music_file_size((const char *)nrm_path, MUSIC_LIBRARY_FILE);

    if (lib_size > 0) {

        char *text = recomp_alloc(lib_size + 1);

        if (text != NULL) {

            if (music_load_file((const char *)nrm_path, MUSIC_LIBRARY_FILE, text, lib_size) == lib_size) {
                text[lib_size] = '\0';
                load_library(nrm_path, text, lib_size);
            }

            recomp_free(text);
        }

    }

    recomp_free(nrm_path);

    for (i = 0; i < gMusicMapChoiceCount; i++) {
        
        const MusicMapChoice *c = &gMusicMapChoices[i];
        unsigned short slot = slot_id_for_option(recomp_get_config_u32(c->config_id));
        unsigned int j;
        
        if (slot == 0) {
            continue;   // "Default"; use original game track
        }
        
        for (j = 0; j < c->cell_count; j++) {
            levelToMusicMappings[c->cells[j].mapIndex][c->cells[j].column] = (u8)slot;
        }

    }

    for (i = 0; i < gMusicSeqChoiceCount; i++) {

        const MusicSeqChoice *c = &gMusicSeqChoices[i];
        unsigned short slot = slot_id_for_option(recomp_get_config_u32(c->config_id));
        
        if (slot == 0 || c->target_seq_id >= TOTAL_SEQUENCES) {
            continue;
        }
    
        gSeqRemap[c->target_seq_id] = slot;
    
    }

    volume = recomp_get_config_double("music_volume");  // 0..100 (percent)
    
    if (volume < 0.0) {
        volume = 0.0;
    } else if (volume > 100.0) {
        volume = 100.0;
    }
    
    MusSetMasterVolume(MUSFLAG_SONGS, (int)(MUS_MAX_VOLUME * (volume / 100.0)));

}
