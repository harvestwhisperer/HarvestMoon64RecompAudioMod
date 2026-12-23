#ifndef SONG_MATCH_H
#define SONG_MATCH_H

// Find the song a player typed into a config text box. `names` is the library in load order
// (entries may be NULL if the file didn't load). Matching ignores case, treats '_' as a space,
// and tries, in order:
//   1. the full filename, with or without ".seq"
//   2. a number, counting from 1 (as listed in the settings' side panel)
//   3. the start of a name, then any part of a name (first song in the library wins)
#define SONG_MATCH_DEFAULT (-1)     // empty or "Default": keep the original music
#define SONG_MATCH_NOT_FOUND (-2)

int song_match(const char *query, const char *const *names, unsigned int count);

#endif // SONG_MATCH_H
